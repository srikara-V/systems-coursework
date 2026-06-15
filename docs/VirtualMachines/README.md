# Introduction

<img align="right" width="350px" src="./media/header.png">

Supporting Mac, Windows, and Linux development platforms is an interesting real world engineering challenge. One way to work around supporting (and testing) all operating systems is for us to use a common operating system -- linux is that preferred development environment.

# Running multiple operating systems

In order to run multiple operating systems, you have a choice of either:

1. Dual booting your machine
	- i.e. you choose an operating system when you power on your machine, and effectively 'partition' (split) your hard drive.
2. You use a virtual machine.
   	- A virtual machine allows you to run an operating system in another 'application' emulating a full operating system (and allowing you to use your Mac or Windows machine to run an operating system).

# Virtual Machine Setup

For this course, I will provide instructions on setting up Linux using a virtual machine. You will use a software such as [Virtual Box](https://www.virtualbox.org/) (freely available on Intel-based Windows and Mac machines), [VMWare Fusion](https://blogs.vmware.com/workstation/2024/05/vmware-workstation-pro-now-available-free-for-personal-use.html) (freely available for personal use on Macs),  or [Parallels](https://www.parallels.com/products/desktop/trial/). 

Keep an eye on this space, as new Virtual Machine software may support more platforms over time as well!

## Why use a virtual machine?

My default environment is on linux, and it can benefit you to learn a new skill (i.e. using Linux) as well as synchronize to what I think is the easiest platform to create software on. For courses with team projects, it is also nice to work on a common platform. Of course, you are welcome to work on your own Windows or Mac environment (usually I'll provide instructions for it) -- but life is easier if we're all on one platform.

### Resources for Help

Note: I have provided some video tutorials for more information on getting started with virtual machines -- **please otherwise** read the directions below.

* [A 15 Minute Briefing for Getting Setup and Navigating Linux in Virtual Box](https://www.youtube.com/watch?v=ln0bxbDkzPY&list=PLvv0ScY6vfd8YRjgGvXKJRAMZQAxNypcH&index=2)
	* Quick 15 minute introduction to getting setup a Virtual machine and using the terminal in Linux
* [Setting up Ubuntu on Apple Silicon with Virtual Box](https://youtu.be/y-L1cHsBgyI)
  	* For Mac M1/M2/M3/etc. using Arm-based Apple Silicon with freely available virtualbox 7.1 or later 
* [Setting up Ubuntu on Apple Silicon with VMWare](https://youtu.be/zDgSwcAOSq8)
	* For Mac M1/M2/M3/etc. using Arm-based Apple Silicon with VMWare Fusion 

### Virtual Machines

A [virtual machine](https://en.wikipedia.org/wiki/Virtual_machine) (VM) is a tool that allows you to emulate an operating system from within your current operating system. For example, if you have a Windows machine you can run a complete Linux operating system. The entire operating system will aappear like it is in a separate application in its own window, but in reality, the virtual machine is emulating an entire operating system.

You can learn more about what you're doing through this video - [A 15 Minute Briefing for Getting Setup and Navigating Linux in Virtual Box](https://www.youtube.com/watch?v=ln0bxbDkzPY&list=PLvv0ScY6vfd8YRjgGvXKJRAMZQAxNypcH&index=2)

# Take action (For you to do)

Follow one of the following steps below, based on your operating system.

1. [click here -- If you have an x86 Machines (Most likely if you're on a Windows machines, or an Older Intel-Based Macs)](./docs/x86.md)
2. [click here -- If you have Apple Silicon (Mac M1/M2/M3/etc.)](./docs/applesilicon.md)


### After Starting the Virtual Machine (i.e. after the Download of Virtual Box and the .ova file for Ubuntu)

Once you have imported successfully the .ova file and the operating system has been loaded, you can login.

* username: user
* password: user

Note: If you setup Ubuntu on your own, then you can obviously choose your own password and username.
Note: There is a 'notes.txt' file on the desktop with some general notes about the course if you used my pre-packaged virtual machine.

### Installing software manually on a clean Linux Virtual machine

[click here -- to see the expected setup of your virtual machine](./docs/os_setup.md)


## Basic Linux Commands

See the [Terminal Cheatsheet](./../docs/Cheatsheets/terminal.md) for getting started on the terminal.

# Random Notes

- Occassionally I have seen folks copy files between Windows and Linux and little ^M's will show up at the end of the line. Be careful if you see these and they cause syntax errors. 
	- These line endings may be operating system or editor specific. Often text editors can remove these automatically for you.
- You may otherwise choose to use a Mac and using the terminal or XCode, or on windows using either mysy2 or the [Windows Linux Subsystem](https://docs.microsoft.com/en-us/windows/wsl/install-win10) (which is a wonderful tool). 
	- But with all those options in mind, the terminal in the linux environment will be the preferred work method.
	- I am providing the class with a virtual machine that should suffice for all of our basic programming needs.
# F.A.Q

Q: I got this error: E_INVALIDARG (0X80070057)
	A. This might help:  https://www.youtube.com/watch?v=7CpkRbVOrpw 


# Archive (Older Information below that may still be helpful)

I have some older Virtual machines that I will keep here for a while.

Both of these are relatively large files that hold an entire operating system. These files are .ova files (Open Virtualization Appliances) which are basically an collection of files (i.e. archive, or a fancy way of saying a '.zip' file). So essentially an entire operating system in a single file, and a virtual machine (i.e. virtual box, VMWare, QEMU, etc.) understands how to load this file that you are going to download.

1. The download of the Ubuntu 20 virtual machine is here (9 GB Download + 10-20ish GB of space once installed): 
	- https://storage.cloud.google.com/elevated-nuance-167519.appspot.com/Ubuntu20-ShahCourse.ova
2. A second option is an ~10 GB lighter weight version of a VM called Xubuntu. 
	- This is a linux environment as well *that should* work, although the space on the VM is fairly limited.
	- Consider using this option if you have very limited space on your hard drive.
 	- https://storage.googleapis.com/elevated-nuance-167519.appspot.com/xubuntu21-ShahCourse.ova

### Setting up Virtual Box

An [archived](./docs/archive.md) set of instructions for other virtual machines may otherwise be helpful here.

