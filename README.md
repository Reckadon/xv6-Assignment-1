[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/h2nLSOuW)
---

# Operating Systems Assignment-1

## Team Details 
Team Name - MaxSachs

<!-- Team Members:
- Shardul Junagade (23110297)
- Romit Mohane (23110279)
- Nilay Verma (23110219)
- Harsh Jamgaonkar (23110130) -->

## Setup Instructions

1. Start WSL by running `wsl` in your terminal.
2. Run 
    ```bash
    sudo apt update
    sudo apt install qemu-system gcc-arm-none-eabi make git 
    ```
    This will install the necessary packages, like __qemu__ in your WSL system.
3. Clone the repository in your `home` directory of WSL. 
    > you need GitHub SSH for this.
    ```bash
    git clone git@github.com:IITGN-Operating-Systems/programming-assignment-1-maxsachs.git
    ```
4. Go into your repo, and run
    ```bash
    make clean
    make qemu
    ```
    to build and start a QEMU session with the OS code.


## Available Commands
Once the shell starts, you can use these commands:
```bash
$ ls                    # List files
$ cat filename          # Display file contents
$ echo "hello world"    # Print text
$ mkdir dirname         # Create directory
$ rm filename          # Remove file
$ usertests            # Run system tests
$ grep pattern file    # Search for patterns
$ wc filename          # Count words/lines

## implemented by us
$ uptime               # Print time since boot
$ pause <seconds>      # Sleep for the specified number of seconds
$ ps                   # List processes with details
```

## Assignment 1: Implemented features

- Uptime command (2 pts)
    - Prints how long the system has been running since boot.
    - Usage:
        ```bash
        $ uptime
        # e.g., outputs uptime in ticks and/or seconds
        ```

- Pause command
    - Syntax: `pause <seconds>`
    - Sleeps for the specified number of seconds using the `sleep` system call and exits with status 0 on completion.
    - Implementation details:
        - Validates the user input: check time arguement is present, time argurement is valid and a single time arguement is present.
        - Calls the `sleep` system call, passing `seconds * 10` as arguement since `sleep` expects number of ticks.
        - Notifies the user when process is awake.
    - Usage:
        ```bash
        $ pause 5
        ```

- Shell tab completion (3 pts)
    - Pressing Tab attempts to auto-complete a unique command.
    - If multiple matches exist, it lists possible commands matching the current prefix.
    - Applies to available user programs in the file system.

- ps command (4 pts)
    - Prints details of all running processes: PID, PPID, process name, state, and the number of system calls invoked by each process.
    - Includes kernel-side support to expose process information and per-process syscall counts to user space.
    - Usage:
        ```bash
        $ ps
        # Outputs a table with PID, PPID, STATE, NAME, SYSCALLS
        ```
