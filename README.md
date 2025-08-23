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

- __Uptime command (2 pts)__
    - Syntax: 'uptime'
    - Prints how long the system has been running since boot in seconds.
    - uptime.c file can be used by the user to call the uptime() system call which invokes the sys_uptime()       defined in sysproc.c.sys_uptime reads the clock ticks since the boot and returns it. uptime.c converts the ticks to seconds(10 ticks = 1 second) adn then prints it.
  
- __Pause command (3 pts)__
    - Syntax: `pause <seconds>`
    - Sleeps for the specified number of seconds using the `sleep` system call and exits with status 0 on completion.
    - Implementation details:
        - Validates the user input: check time arguement is present and a single time arguement is present.
        - No need to test for non-numeric or negative inputs since `atoi` returns `0` for such cases.
        - Calls the `sleep` system call, passing `seconds * 10` as arguement since `sleep` expects number of ticks.
        - Notifies the user when process is awake.
    - Usage:
        ```bash
        $ pause 5
        ```

- __Shell tab completion (3 pts)__
    - Pressing Tab attempts to auto-complete a unique command.
    - If multiple matches exist, it prints all the possible commands matching the current prefix, and reprints the already typed part for the user to complete.
    - Applies to available user programs in the file system.
    - _Changelog:_
        - Firstly, we made the autocomplete a kernel level feature, by modifying the `consoleintr()` function and making a new file `autocomplete.c`. This worked perfectly (commit [b2856af](https://github.com/IITGN-Operating-Systems/programming-assignment-1-maxsachs/commit/b2856afba92c720e6ecca81f75b49177f1318d25)) but didn't have dynamic user programs parsing and just relied on a hardcoded list of commands.
        - Moved input handling from `console.c`(kernel level) to `sh.c` (user level) by editing the `consoleintr()` function which handles keyboard interupts. Instead of only `Enter` waking up the sleeping processes, as was originally the case, now every key wakes up the processes on a specific channel. (commit [82e24eb](https://github.com/IITGN-Operating-Systems/programming-assignment-1-maxsachs/commit/82e24eb4caeff1f4b53cf7b47e2396c3e8481438))
        - Then, the user level program - shell (`sh.c`) tries to read from the input buffer, using the `consoleread()` kernel level function. The pointers responsible for specifying the position from where the reading takes place are `input.r`, `input.e` and `input.w` in `console.c`. This gives the `sh.c` program the current line in its `buf` variable.
        - The `getcmd()` function was modified to handle all the logic of the key inputs similar to the logic in the original `consoleintr()` function (printable letters and special keys). The __tab__ key is mapped to call the `autocomplete()` function present in `autocomplete.c`
        - The `autocomplete()` function firstly tries to build the commands list by parsing the OS' file system using the `get_cmds()` function. This function uses similar logic like `ls.c` user program. (commit [adaa87f](https://github.com/IITGN-Operating-Systems/programming-assignment-1-maxsachs/commit/adaa87fb191f6f1bb446dd961f8674a9d0a05838))
        - A loop iterates over all the commands and checks for a prefix match with the current `word` from the input buffer. It then completes the word if only 1 unique command matched, otherwise prints all the possible commands, whilst reprinting the already typed letters.
        - Then, we used `tries` data structure, popularly used for this exact purpose of autocomplete suggestions, to store the available user commands.`build_cmd_trie()` function is called to build the trie by parsing the root directory of the OS. Then, traversal is performed on the trie, and `trie_collect()` function is used to provide autocomplete functionality by getting all matching commands. (commit [07613f0](https://github.com/IITGN-Operating-Systems/programming-assignment-1-maxsachs/commit/07613f0888e94c8a83aa7a3bbd21a82c8c3c907a))
        



- __ps command (4 pts)__
    - Prints details of all running processes: PID, PPID, process name, state, and the number of system calls invoked by each process.
    - Includes kernel-side support to expose process information and per-process syscall counts to user space.
    - Usage:
        ```bash
        $ ps
        # Outputs a table with PID, PPID, STATE, NAME, SYSCALLS
        ```
