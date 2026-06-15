# Obtaining your PSETs

The purpose of this part of the PSET is to help you understand how to use git throughout this course.

# Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Git Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| https://www.youtube.com/watch?v=PgNTp71sl0I | Mike's introduction to git and github in 23 minutes (useful for this course) |
| https://www.youtube.com/watch?v=HlYJpuwaXiE | Mike's Git Beginner Masterclass |
| https://www.youtube.com/watch?v=3RjQznt-8kE&list=PL4cUxeGkcC9goXbgTDQ0n_4TBzOO0ocPR | A Useful playlist of git tutorials. |
| https://www.youtube.com/watch?v=QV0kVNvkMxc | Tutorial on creating branches |
| https://www.youtube.com/watch?v=XX-Kct0PfFc | Tutorial on merging branches |
| https://www.git-tower.com/learn/git/faq/set-upstream | Moving branches upstream |
| https://guides.github.com/introduction/git-handbook/ | Book on git |
| https://www.youtube.com/githubguides | More video lessons on git and github |

## Source Control

Below is a write up about source control and how we will be using it throughout this course.

### Git and Github

<img src="./images/GitHub-How-to-use-GitHub-Edureka-300x241.png"/>

For this course we will be using the [git](https://en.wikipedia.org/wiki/Git) version control system. Git is one of many version control systems that exists, and is the dominant source control system (Note: Other types of files (e.g. assets in video games may use different systems like Perforce)). What makes git particularly useful is its speed for otherwise creating and maintaining code in a non-linear fashion -- better mirroring how software can often be 'cobbled' together from my own personal experience. You may already be familiar with Git, but provided in this section is a refresher I encourage you to read over to help you get started with obtaining your repository on your local machine.

> Note: In this course I will be showing and working in the command line, as that is the way to maximize the power of tools like git. The commandline in general will also be my recommended way of working in this course. I won't evaluate you on your git usage if you decide to use a GUI tool, but I believe it's important to understand the command line.

- Git: [What is Git](https://www.atlassian.com/git/tutorials/what-is-git)? Git is the most widely used  version control system. Typically it is used to manage different versions of text-based files (though it can manage any set of data).
- Github: is the webhost for a software version control system called 'git'. Github is simply the website which you are on now.

### Source code history

The purpose of git is primarily to store the 'changes' or 'history' with text files (i.e. source code). We can actually use it to store changes or 'diffs' (short for differences) with any type of file. As alluded to above, git does a good job with text files, and other technologies exist for storing other types of file types.

The primary advantage that all 'source control' systems provides are that they tracks the history of our files. This allows us to 'rollback' changes if we make a mistake. I've personally found this to be very nice, because then I can more aggressively test out new ideas without fear of losing code (or otherwise cluttering code with comments). One important mechanism is to allow us to 'branch' and create separate potential paths of file changes.

The second major advantage of 'source control' is providing a way to 'back up' files. For us, this means being able to create copies of our code repositories and the history of changes on multiple machines. We will also have a copy of our code repository backed up on github.com (which they further perform backups of our data on multiple hard drives).

> It's actually been a while since I've lost my source code -- thanks to git and github!

### Distributed Version Control System (DVCS)

<img src="./images/dvcs.png"/>

Git is a 'distributed version control system' -- so what does that mean?

A distributed version control system provides the advantage of a 'non-centralized' repository of code. This means that we can have a **local copy** of the code on our computer (known as the 'code repository' or 'repo' for short). Each local copy of the repo has the entire history of how that collection of files has changed (Note: there are effectively 'hidden' files that manage the state within the directory if you would like to learn more).

Now the interesting part with git is that we then typically have at least one other 'highly accessible' repository -- this is usually stored on the internet somewhere -- somewhere like 'github.com' which is a 'host' of a git repository. In practice, this is literally just another local repo, but hosting it online forms a 'client-server' relationship. I think it's easier to just think of github.com as a host with a 'remote machine' or 'remote copy' with our git repository. The technology of 'git' then allows us to 'sync' two or more repositories (this effectively boils down to some 'tree-based' algorithms), and github provides a nice interface to otherwise browse changes.

> If you spend some time thinking about it -- hopefully you see there's not much magic there. You could create your own 'git' host if you really wanted. I think where github (now owned by Microsoft) probably makes there $$$ is by good storage technology and security -- and now of course inference on data for AI applications (i.e. co-pilot).
 
I know many of you may already be familiar with git and github, but I hope that otherwise paints a picture of the tool created by [Linus Torvalds](https://en.wikipedia.org/wiki/Linus_Torvalds).

## Working with git and github in this course

Now that we understand git, let's obtain your monorepo...which if you are reading this you have already done (*You remembered to edit the README with your name at root of your repository right?*).

### Cloning your repository (git clone) locally

1. Open up a terminal window on your system and run:
	- `git --version`
	- This will ensure you have git installed on your system.
		- Mac users can use the [brew](https://brew.sh/) package manager to 'brew install git' if needed.
		- Windows users can use Windows Subsystem for Linux (WSL) for a Linux environment, or otherwise use something like https://gitforwindows.org/.
		- Linux users can run `apt install git` or `sudo apt install git` on their machines to install git (Note: You will not be able to use 'sudo' on Yale Zoo machines).
2. Now it is time to clone your git repository on your machine. Run `git clone your_repository_url` to download a local copy of your git repository on your system.
	-  *your_repository_url* is found by clicking the 'green' button on you Monorepo homepage(move one directory up from this folder).
		- *your_repository_urL* will be of the form: `https://github.com/CourseName/Monorepo-yourname.git`
3. Try making a change to any file within the repo (e.g. adding your phonetic pronunciation of your name to your README.md in the root directory).
4. Now run `git status` to see what you have changed locally on your computer. 
	- Changes you have made locally have not yet been saved to github's servers. 
	- You can prove this by refreshing your 'www.github.com/CourseName/Monorepo-yourname' page.
	- To push changes 'upstream' -- or otherwise 'sync' your local repo with what is on github.com, we will stage our changes with 'git add'
5. Run `git add README.md` 
	- This prepares a specific file (or set of files) to be committed to the main branch. Docs on [[git add documentation](https://git-scm.com/docs/git-add)].
6. Run `git status` again to see the 'changes to be committed' should include your README.md
7. Next, you will do `git commit -m "some informative message about your changes"` 
	- This records changes in your repository. Docs on [[git-commit documentation](https://git-scm.com/docs/git-commit)].
	- Running `git status` again will reveal you are now 'ahead of 'origin/main' by 1 commit.
		- This means that we have made '1 snapshot', '1 save', or '1 commit' (all mean the same idea) from the repo we cloned from github.
8. Finally, do a `git push` to publish our local commits.
	- Docs for [git push documentation](https://git-scm.com/docs/git-push)
	- Every commit we have made will now be pushed to the github server. You can check your github.com repository to see exactly what I will see or otherwise run `git status` to ensure everything is working.
9. The final note is that when you want to retrieve content from the 'origin' 'upstream' (i.e. what is on github.com), then you will need to do a `git pull`.
	- This will bring down changes and sync them to your local repository.
	- For this course, I will 'push' new directories to otherwise your github.com repositories, so that you can 'pull' them down to your local repos, and then 'push' your local changes to github.com for grading.

**Note on best practices with git**:

- Leave your repository in a clean state.
	-  What this means is, typically when you are done working, you should run `git status` and make sure your local repository is synced with upstream(github). This means that if you lose your laptop you have not lost your code -- it is preserved on github.com.
- Do not make 1 huge commit
	- What this means is, you should make small commits, perhaps at a function granularity as you make changes that you want to keep.
	- A huge 'commit' containing all of your weeks worth of code will not be acceptable in industry. Why? Someone will have to code review and merge your code in a shared repo -- this becomes quite the chore to do for thousands of lines of code that you and a colleague may have both edited.

### Mail analogy

To put this all together, you can think of git and githubs relationship like 'sending mail'. `git add` is like putting a letter (or multiple letters if you do `git add file1 file2 file3 etc`) into the envelope. `git commit -m "message"` is closing the envelope, stamping it, and writing a destination. `git push` sends the mail upstream to github.com.

To continue the analogy, my delivery of PSETs to you, is me effectively me reversing the process and sending you a letter. You'll then 'write on top of the letter' your changes (or stuff in more letters in the envelope) and send it back.

> Send your friends a postcard every once in a while -- it's fun! You'll also be reinforcing your knowledge of how git works.

# ssh clients for each operating system

Now that we have cloned our git repository on our local machine, I hope it is clear we can clone our repo effectively anywhere we want and sync it up with github.com. Since we will be grading your PSETs on the zoo, it would be a good idea for you to also test your code on the Zoo. The [https://zoo.cs.yale.edu/](https://zoo.cs.yale.edu/) provides a bunch of nice machines and a common operating system environment for us all to use.

Since we have access to the zoo, this means that it does not really matter what operating system you use/prefer locally as long as you have a terminal (though I have a recommendation on installing virtual machine coming up in the next section) and internet access. In practice, working locally if you have the same environment is ideal. A local Linux environment avoids any latency when connecting to other computers, and if a networked machine (i.e. on the Yale Zoo) is not working, you can still make progress on your PSET locally -- that said, let me tell you a little about SSH and how to connect to the Zoo machines.


## SSH

<img src="./images/ssh.jpg"/>

[How SSH Works in 1 minute 42 seconds](https://www.youtube.com/watch?v=zlv9dI-9g1U)

> I worked at a startup while in graduate school, and one of the larger tech companies that was our client was in California while I was in Boston. Flying to California daily was not pragmatic, so luckily we had SSH -- the "Secure SHell" (SSH).

In many ways we live in an incredible technological time! From your phone you can connect to a supercomputer across the world (assuming you have permission...). SSH is a client (i.e. a program run on your machine) that allows you to send and execute commands on a remote machine. We often say we "are ssh'ing" into another machine, and accessing it through the terminal, and issuing terminal commands on that machine.

## ssh clients for each operating system

1. Open up a terminal and try running
	- `ssh your_user_name@node.zoo.cs.yale.edu` (replace *your_user_name* with your Yale CS credentials)
		- You may then be prompted to type in your password associated with your account.
		- You will likely notice your prompt changes if you are successfully connected.
		- Then try running a terminal command like `ls` or `pwd` to list the contents.
			- You can run `lscpu` to see if you are on a more or less powerful machine by investigating the specifications.
		- Note: If you are off campus, you may need to use a VPN server to make a secure connection.
			- See https://zoo.cs.yale.edu/ for more details.
2. If you would like to use FastX otherwise for a full graphical environment, you can set it up provided the instructions at the Yale Zoo website.
   	- Additionally, I have provided a video here: https://drive.google.com/file/d/1kI2IkBezOpbsjgPEoc95jVR5V5YLOqhm/view?usp=sharing

### ssh clients

If you prefer to use an ssh client you can try the following

- For Windows Users installing Putty is sufficient. (https://www.putty.org/)
- For Windows I have also used https://mobaxterm.mobatek.net/download-home-edition.html
- For Linux/Mac users, you already have a terminal available! Just search for 'terminal'.
- VSCode users may also be able to use the 'terminal' in the editor otherwise to do much of the work for this course. Talk to your ULAs/TFs/instructors otherwise for tips on how folks work.
- We additionally will install a virtual machine which you may work from, and which has a terminal -- coming up in a later section of this write up!

## Virtualization and Virtual Box

<img src="./images/virtual-machine-diagram-containers-vs-virtual-machines-update.png"/>

Okay, so let's say you don't want to use SSH to work on the zoo and otherwise prefer to work locally but do not have a Linux environment and you prefer to work locally. What I suggest is 'virtualization' or 'emulation'.

The idea of virtualization is that we can 'emulate' or run an operating system within another operating system. This is really awesome for many reasons (such as testing and running different software on the same machine). For us, this gives us another consistent way to run software in the same environment.

The way virtualization works (or an easy way to say it is -- to 'run a virtual machine') is that we need some program called a 'hypervisor' that will be in charge of running 1 or more virtual machines. Our 'Host OS' (Mac, Windows 11, Ubuntu, or whatever you is currently on your desktop now) needs to install a 'Hypervisor' software. An example 'Hypervisor' that is freely available is 'Virtual Box'. Virtual Box can then run (or emulate) one or more virtual machines. These virtual machines simply appear in their own re-sizable window, running a full operating system -- pretty cool!

[More information and Virtual Machines are provided in the docs section of this repository.](./../../../docs/VirtualMachines)

### Additional resources on virtualization

Here are some other notes on setting up a Linux virtual machine that may be helpful.

- Linux Users
	- If you are already running a Linux machine (preferably Ubuntu or something close), then you are all set! 
- Windows Users
	- For Windows users, I would recommend setting up the 'Windows Subsystem for Linux'
		- https://learn.microsoft.com/en-us/windows/wsl/install
- Mac Users
	- Generally speaking, most stuff we are going to do will 'just work' on Mac. However, I probably recommend trying to install Linux through virtual box on your Mac.
		- Provided is an example video: [Run Linux on Apple Silicon (and other OS) with Virtual Box 7.1 - Finally!](https://www.youtube.com/watch?v=y-L1cHsBgyI)

I have a general video on Virtual Box installation otherwise here: [A 15 Minute Briefing for Getting Setup and Navigating Linux in Virtual Box](https://www.youtube.com/watch?v=ln0bxbDkzPY)


# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- We will check that you have at least 1 commit for this portion of the PSET
- Your [README.md](./../../../README.md) in the root directory should have your name.

# F.A.Q. (Instructor Anticipated Questions)

1. Q: Should I use branching, stashing, and all those other git features in this course?
	- A: Sure -- you are welcome to do that! Often times companies I have worked at recommend each new feature (in this case, a PSET) should be in its own branch, and then merged to the main branch when tested. Just keep in mind, we will only grade what is in your 'main' branch in this course.
