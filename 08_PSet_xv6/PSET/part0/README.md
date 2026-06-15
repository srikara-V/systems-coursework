# Introduction

This file contains important information for installing and running xv6 that you will need for this PSET. I **strongly** recommend following the instructions for Linux (i.e. you should be building and running xv6 on a Linux machine or within virtual box that is otherwise running Linux). You may otherwise try to run on other operating systems if you choose.  

# Task 0 - Terminating QEMU

Note: When you run the QEMU emulator within a terminal session, ctrl+c or ctrl+D will not normally work to terminate the emulator. Instead you need to do: <kbd>ctrl+a</kbd> and then hit <kbd>x</kbd> to terminate.

# Task 1 - Install the QEMU emulator

For this PSET we need to install an [emulator/hypervisor/virtual machine](https://en.wikipedia.org/wiki/Hypervisor) that can can setup an environment for us to boot an operating system in. We are using an emulator because we do not want necessarily want to dedicate our personal machines to installing xv6 (although you could dedicate your entire computer or a partition to xv6 if you really wanted!). You will the [QEMU](https://www.qemu.org/) open source emulator on your local machine.

Note: You need only to click and follow one set of directions below -- with the preference being for Linux.

<details>
<summary>Setting up QEMU on Linux (or otherwise within Virtual Box)</summary>
	
Installing qemu on Linux should be possible from your terminal .

- Run the following on the terminal:
- `sudo apt update`
- `sudo apt install qemu qemu-system-x86` (or `sudo apt install qemu qemu-system`)

See: [https://www.qemu.org/download](https://www.qemu.org/download) for any additional instructions.
</details>

<details>
<summary>Setting up QEMU on Windows 7 or earlier.</summary>
	
(If you have Windows 10, you can skip these steps and navigate below to 'Install xv6')

- Download the appropriate binary from: https://www.qemu.org/download/#windows
- The exact download I used for my Windows x86_64 machine was: https://qemu.weilnetz.de/w64/2018/qemu-w64-setup-20180711.exe
- Run the installer with the default settings.
- You can launch the executable to test it out (e.g. from C:\Program Files\qemu\qemu-system-x86_64w.exe)
- However, we do not have xv6 installed quite yet! Keep reading.

See: https://www.qemu.org/download/#windows for the official instructions.
</details>

<details>
<summary>Setting up QEMU on Mac</summary>
For setting up on Mac see below:

- You will need either [brew](https://brew.sh/) or 'ports' to install QEMU
	- I recommend installing brew which can be done here: https://brew.sh/
	- Close and then open your terminal after installing.
	- Then run: 'brew install qemu' from a terminal.
  
See: https://www.qemu.org/download/#macos for the official instructions.
</details>

<details>
<summary>Setting up QEMU on Mac - second attempt (If above instructions do not work--may be required for newer Macs)</summary>
If the above instructions do not work, try:
	
- Install needed tools (at minimum you will need the following): `brew install pkg_config, i386-elf-gcc, i386-elf-binutils`
- To build xv6, follow instructions at https://pdos.csail.mit.edu/6.828/2018/xv6.html
- Once the repository has downloaded, cd to the xv6-public folder.
	- Note: If qemu was not installed in /usr/local, then edit Makefile and set QEMU to its location make TOOLPREFIX=i386-elf-
- Install any missing tools needed, and retry the make command.
- After a successful build, to boot xv6 type: `make TOOLPREFIX=i386-elf- qemu-nox`
</details>

<details>
<summary>Setting up QEMU on -- Building from source</summary>
	
If none of the above options work, you can try to build from source for your architecture. This is a good skill to have, but may take some time and additional configuring. See (https://www.qemu.org/download/#source) for directions.
</details>

# Task 2 - Install xv6 (already provided for you)

The official instructions are here: https://pdos.csail.mit.edu/6.828/2017/xv6.html regarding xv6 with the original repository here: [github.com/mit-pdos/xv6-public](https://github.com/mit-pdos/xv6-public). However, xv6 for the x86 architecture is no longer maintained. I have otherwise provided a forked repository (https://github.com/swetland/xv6) that will build on most modern x86_64 machines already in your git monorepo. You should not need to download anything, but I have otherwise provided that repository link if you need to do additional troubleshooting.

We are going to run xv6 in an emulator--specifically the QEMU emulator that you built above. What this means is we now need to compile the xv6 operating system into a format that our emulator understands. If you are using Linux, this is relatively straight forward by running 'make'. If you are not using Linux, then we need to 'cross-compile' the binary (which you may have completed above if you built for Mac).

> Cross-compiling means to generate a binary file that is not necessarily for our native platform. That is, if you are windows normally when you compile, executables are generated that run on windows. So what is different if we are on windows, is we want to generate a binary that actually is of the ELF format (which windows does not understand, but our emulator will).

Proceed to the directions below to build xv6 and run in qemu.

# Task 3 - Building xv6

<details>
<summary>Building xv6 on Linux</summary>
	
Building xv6 on Linux

1. Navigate to the `xv6` folder.
2. Type `make` and wait a few seconds for the OS to compile. 

</details>


<details>
<summary>Building xv6 on Mac</summary>
	
Building xv6 on Mac

- I recommend trying this automatic script from: https://gcallah.github.io/OperatingSystems/xv6Install.html (You then simply run `bash install_cross.sh`)
- If there are errors, you may follow more specific instructions here: https://doesnotscale.com/compiling-xv6-on-os-x-10-9/
- Otherwise the general steps are below.

1. Install gcc (Clang will not work)
2. Once the repository has downloaded run navigate inside the `public-xv6` folder.
3. Within the xv6 directory you have cloned, type: 'make TOOLPREFIX=i386-jos-elf-'
4. Install any missing tools needed, and retry the make command.
</details>

<details>
<summary>Building xv6 on Windows</summary>
	
Building xv6 on Windows

If you have Windows 10 64-bit follow the directions below.

- Follow the instructions here: https://gcallah.github.io/OperatingSystems/xv6Install.html (I have also written them below)

1. From within Bash on on windows(https://www.howtogeek.com/249966/how-to-install-and-use-the-linux-bash-shell-on-windows-10/) type the following: `sudo apt-get update && sudo apt-get install git nasm build-essential qemu gdb`
2. Then within the MakeFile in the directory modify `QEMUOPTS = -hdb fs.img xv6.img -smp $(CPUS) -m 512 $(QEMUEXTRA)` **to** `QEMUOPTS = -hdb fs.img xv6.img -smp $(CPUS) -m 512 $(QEMUEXTRA) -display none`

If you have Windows 7 or earlier, you will need to install cygwin or some other terminal, and follow similar instructions to the Mac.
</details>

# Task 4 - Running xv6 (After building xv6 and downloading QEMU)

Okay great, what did we achieve? After building xv6 you should see the `fs.img and xv6.img` This is an 'image' of your operating system. In other words, you whole operating system wrapped up into a single file. The emulator (qemu) will then boot up the operating system from within this image file, and host it in a virtualized environment. Please note, you **should not** commit the fs.img and xv6.img files to your repository -- they are binary files which we can otherwise generate from source.

Okay, final step from whatever terminal you are working in.

- For working on the zoo in a terminal (recommended enviornment), simply type: `make qemu-nox` or `make qemu-nox-gdb`
- If you are working in Unix, or on Mac, it should be as simple as typing `make qemu` or `make qemu-nox` and the operating system will begin in qemu or your current shell respectively. 
	- Note: If you are running in the Windows Linux subsystem, you may need to run: `make qemu fs.img`
