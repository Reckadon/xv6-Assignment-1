[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/h2nLSOuW)
---

# Operating Systems Assignment-1

## Team Details 
Team Name - MaxSachs

Team Members:
- Shardul Junagade (23110297)
- Romit Mohane (23110279)
- Nilay Verma (23110219)
- Harsh Jamgaonkar (23110130)

## Setup Instructions

#### WSL
1. start wsl using `wsl` in your terminal
1. run 
    ```bash
    sudo apt update
    sudo apt install qemu-system gcc-arm-none-eabi make git 
    ```
    This will install the necessary packages, like __qemu__ in your wsl system.
1. clone the repository in your `home` directory of wsl. (you need github ssh for this).
1. go into your repo, and run 
    ```bash
    make clean
    make qemu
    ```
    to build and start a qemu session with the OS' code.