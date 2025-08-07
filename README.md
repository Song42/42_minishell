# minishell - Custom Shell Implementation

## About

**minishell** is a comprehensive systems programming project at École 42 that involves creating a functional shell interpreter similar to bash. This project combines multiple advanced programming concepts including parsing, process management, signal handling, and system calls to create a fully interactive command-line interface.

The project demonstrates deep understanding of Unix systems, process control, and shell internals while implementing essential features like command execution, pipes, redirections, and environment variable management.

## Learning Objectives

- **Shell Programming**: Understanding shell internals and command interpretation
- **Process Management**: Mastering fork, exec, wait, and process lifecycle
- **Parsing Techniques**: Implementing robust command-line parsing and tokenization
- **Signal Handling**: Managing Unix signals and process interruption
- **File Descriptor Management**: Working with pipes, redirections, and file operations
- **Environment Management**: Handling environment variables and shell state
- **Error Handling**: Comprehensive error detection and user feedback
- **System Programming**: Advanced Unix system calls and process control

## Core Features

### Command Execution
- **Built-in Commands**: Implementation of essential shell built-ins
- **External Programs**: Execution of system programs and user binaries
- **Path Resolution**: Automatic program location using PATH environment variable
- **Argument Processing**: Proper handling of command arguments and parameters

### Input/Output Redirection
- **Output Redirection**: `>` redirect stdout to file
- **Append Redirection**: `>>` append stdout to file
- **Input Redirection**: `<` redirect stdin from file
- **Here Document**: `<<` implement heredoc functionality for multi-line input

### Pipeline Implementation
- **Pipe Operators**: `|` connecting command output to next command input
- **Multi-stage Pipelines**: Support for multiple connected commands
- **Process Coordination**: Proper process synchronization in pipelines
- **Error Propagation**: Correct error handling across pipeline stages

### Environment Management
- **Variable Expansion**: `$VAR` environment variable substitution
- **Exit Status**: `$?` access to last command's exit status
- **Variable Assignment**: Setting and modifying environment variables
- **Export Functionality**: Making variables available to child processes

### Built-in Commands
- **echo**: Output text with option handling (`-n` flag)
- **cd**: Directory navigation with path resolution
- **pwd**: Current working directory display
- **export**: Environment variable export functionality
- **unset**: Environment variable removal
- **env**: Environment variable listing
- **exit**: Shell termination with optional exit codes

## Technical Implementation

### Parsing Engine

#### Lexical Analysis
The shell implements a sophisticated tokenizer that handles:
- **Quote Processing**: Single and double quote parsing with different rules
- **Variable Expansion**: Environment variable substitution within tokens
- **Special Characters**: Proper handling of pipes, redirections, and operators
- **Whitespace Handling**: Intelligent whitespace and delimiter processing

#### Syntax Analysis
Command parsing includes:
- **Command Identification**: Distinguishing between built-ins and external programs
- **Argument Parsing**: Extracting and organizing command arguments
- **Redirection Analysis**: Parsing input/output redirection specifications
- **Pipeline Structure**: Building command pipeline representations

#### Quote Handling Rules
- **Single Quotes**: Preserve literal values of all characters
- **Double Quotes**: Allow variable expansion while preserving spaces
- **Escape Sequences**: Handle backslash escaping outside quotes
- **Nested Quoting**: Proper handling of quotes within quotes

### Process Management

#### Built-in Command Execution
Built-in commands are executed directly in the shell process:
- **No Fork Required**: Built-ins modify shell state directly
- **Immediate Execution**: No process creation overhead
- **State Management**: Direct access to shell environment and variables
- **Error Handling**: Immediate error reporting and status setting

### Signal Management

#### Signal Handling Strategy
The shell implements comprehensive signal handling:
- **SIGINT (Ctrl+C)**: Interrupt current command while preserving shell
- **SIGQUIT (Ctrl+\)**: Quit signal handling with proper cleanup
- **Interactive Mode**: Different behavior for interactive vs non-interactive use
- **Child Process Signals**: Proper signal forwarding to child processes

### File Descriptor Management

#### Redirection Implementation
The shell handles multiple types of I/O redirection:
- **File Opening**: Proper file permissions and error handling
- **Descriptor Duplication**: Using dup2 for redirection setup
- **Cleanup Management**: Ensuring proper file descriptor closure
- **Error Recovery**: Restoring original descriptors on failure

#### Pipe Management
Pipeline implementation requires careful file descriptor handling:
- **Pipe Creation**: Creating communication channels between processes
- **Descriptor Passing**: Proper setup in child processes
- **Resource Cleanup**: Closing unused descriptors to prevent leaks
- **Synchronization**: Ensuring proper data flow through pipelines

## Usage Examples

### Basic Command Execution
```bash
# Simple commands
minishell$ ls -la
minishell$ pwd
minishell$ echo "Hello, World!"

# Built-in commands
minishell$ cd /home/user
minishell$ export TEST_VAR=value
minishell$ env | grep TEST
```

### Pipeline Operations
```bash
# Simple pipes
minishell$ ls -la | grep ".c"
minishell$ cat file.txt | wc -l

# Multi-stage pipelines
minishell$ ps aux | grep bash | wc -l
minishell$ find . -name "*.c" | head -10 | sort
```

### Redirection Examples
```bash
# Output redirection
minishell$ echo "test" > output.txt
minishell$ ls -la >> logfile.txt

# Input redirection
minishell$ wc -l < input.txt
minishell$ sort < unsorted.txt > sorted.txt

# Here document
minishell$ cat << EOF
This is a multi-line
input using heredoc
EOF
```

### Environment Variables
```bash
# Variable usage
minishell$ echo $HOME
minishell$ echo $PATH
minishell$ echo $?

# Variable assignment and export
minishell$ MY_VAR="test value"
minishell$ export MY_VAR
minishell$ echo $MY_VAR
```

### Complex Command Combinations
```bash
# Complex pipeline with redirections
minishell$ cat file1.txt file2.txt | grep "pattern" | sort > results.txt

# Environment variable in commands
minishell$ export GREP_OPTIONS="--color=auto"
minishell$ ls -la | grep $USER

# Exit status usage
minishell$ ls nonexistent_file
minishell$ echo "Exit status: $?"
```

## Built-in Commands Implementation

### echo Command
```bash
# Basic echo functionality
minishell$ echo Hello World
Hello World

# With -n flag (no trailing newline)
minishell$ echo -n "No newline"
No newline$

# Variable expansion
minishell$ echo "Current user: $USER"
```

### cd Command
```bash
# Absolute path
minishell$ cd /home/user

# Relative path
minishell$ cd ../documents

# Home directory
minishell$ cd
minishell$ cd ~
```

### export/unset Commands
```bash
# Export variables
minishell$ export PATH="/usr/local/bin:$PATH"
minishell$ export DEBUG=1

# List exported variables
minishell$ export

# Remove variables
minishell$ unset DEBUG
```

## Error Handling and Edge Cases

### Comprehensive Error Detection
- **Command Not Found**: Clear error messages for invalid commands
- **Permission Denied**: Proper handling of access restrictions
- **File Operations**: Detailed error reporting for file access issues
- **Syntax Errors**: User-friendly parsing error messages

### Memory Management
- **Dynamic Allocation**: Proper memory allocation for variable-length data
- **Cleanup Procedures**: Systematic cleanup on error conditions
- **Leak Prevention**: Comprehensive memory leak detection and prevention
- **Resource Management**: Proper handling of system resources

### Edge Case Handling
- **Empty Commands**: Graceful handling of empty input
- **Quote Mismatches**: Error detection for unclosed quotes
- **Invalid Redirections**: Validation of redirection syntax
- **Signal Interruption**: Proper cleanup when interrupted

## Compilation and Testing

### Build Process
```bash
# Standard compilation
make

# Clean build
make clean && make
```

## Key Challenges & Solutions

### Parsing Complexity
- **Challenge**: Robust parsing of complex shell syntax with quotes and operators
- **Solution**: Multi-stage parsing with lexical analysis and syntax validation

### Process Synchronization
- **Challenge**: Coordinating multiple processes in pipelines with proper cleanup
- **Solution**: Careful fork/exec/wait management with comprehensive error handling

### Signal Handling Complexity
- **Challenge**: Managing signals in both parent shell and child processes
- **Solution**: Context-aware signal handlers with proper signal masking

### Memory Management
- **Challenge**: Dynamic memory allocation for variable-length commands and arguments
- **Solution**: Systematic allocation/deallocation with comprehensive cleanup procedures

## Skills Demonstrated

- **Systems Programming**: Advanced Unix system programming with processes and signals
- **Parser Implementation**: Complex parsing and tokenization algorithm development
- **Process Management**: Mastery of Unix process model and inter-process communication
- **Shell Programming**: Deep understanding of shell internals and command interpretation
- **Error Handling**: Comprehensive error detection, reporting, and recovery
- **Resource Management**: Proper handling of file descriptors, memory, and system resources
- **Software Architecture**: Clean, maintainable code structure for complex applications

## Real-World Applications

The concepts learned in minishell are essential for numerous professional scenarios:
- **DevOps Tools**: Command-line utilities and automation scripts
- **System Administration**: Shell scripting and system management tools
- **Build Systems**: Custom build tools and deployment scripts
- **Container Orchestration**: Understanding process management in containerized environments
- **Embedded Systems**: Command interfaces for embedded applications
- **Network Tools**: Command-line network utilities and diagnostic tools

## Notes

The minishell project represents a culmination of systems programming knowledge, combining multiple advanced concepts into a cohesive, functional application. It demonstrates the ability to understand and implement complex system software while maintaining compatibility with established standards.

The project emphasizes the importance of robust error handling, proper resource management, and user experience in system software. The implementation requires deep understanding of Unix fundamentals and careful attention to edge cases and error conditions.

This project showcases readiness for professional systems programming work and demonstrates the ability to create complex, user-facing applications that interact directly with the operating system.

---

*Developed as part of the École 42 curriculum - mastering systems programming through shell implementation and Unix process management.*
