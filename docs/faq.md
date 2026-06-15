## The Monorepo

Welcome! This repository will be the main mechanism for retrieving PSETS, in-class labs, and (if applicable) final projects for this course.

Okay, let's get started!

## How the Monorepo works?

- At the start of the course, you will create a private github account and accept an invitation one time to this monorepo.
	- The monorepo will be named something like 'monorepo-your_github_name' and be **private** to only you and the instructors.
- You will then do a `git clone your_repository_url` to your local machine.
  	- You can do this on as many locations as you like if you ave multiple machines.
- You will need to do a 'git pull' to retrieve new PSETs and materials.
  	- Typically, the instructor will push a new PSET/Lab/FinalProject into a new directory to minimize merge conflicts.
- When submitting your work you will need:
  	- To do a `git add` to select the work you want to move upstream.
  	  	- The word 'upstream' in this case means onto github.com, which is 'upstream' from your local (i.e. your computer).
  	- You will then do `git commit -m "some message about the changes"`
  	- Then finally a `git push` to upload the changes upstream.
  		- Note: If this fails, often it is because your repositories are not in sync.
  	   	- You will need to read the error message to see. Often, it is because you have not done a `git pull` and resolved any conflicts with the upstream and your local version.

### Learning git

If you are not familiar with git, you can quickly learn the basics of how it works in about 15 minutes.

* Video explanation of Git and Github
	* [The 23 Minute Introduction to Git and Github](https://www.youtube.com/watch?v=PgNTp71sl0I)
* Video explanation of more git commands
	* [Git Beginner Masterclass](https://www.youtube.com/watch?v=HlYJpuwaXiE)
* An interactive tutorial: 
  * https://www.codecademy.com/learn/learn-git

### Github and this course

This course utilizes 'git' and the online git host 'github' because:

- It is good real world skill to have.
- Github is the website which provides a service to store our files, and 'git' is the version control system.
- It is easy for me to monitor your progress and receive your assignments for grading.
  - (You will also never e-mail me code snippets, I can just look!)
- In order to receive your assignments, you simply do 'git pull' after I have released them.
  - This will make sense after trying the tutorial if you are new to git.

That being said, I can only grade what you have **pushed** to your repo by the due date. Make sure to push your latest changes to your repo. The timestamp tells me when your file was submitted as well.

## What is a Monorepo?

A monorepo is known as a 'monolithic' repository. Companies like Google for instance have nearly all of their code from every single employee in one single repository. Some companies choose to have many separate repositories. Which strategy would you think is better? Take a moment to think about it, and you can read more on the 'why' (at least for Google) and other companies below: 

* https://cacm.acm.org/magazines/2016/7/204032-why-google-stores-billions-of-lines-of-code-in-a-single-repository/fulltext
* https://danluu.com/monorepo/

## FAQ

- Q: How do I ask for help using this repository?
  - A: On piazza you can link to your repository, or otherwise let us know your github name (another reason to edit this [readme](./README.md) with your name) so we can find your code quickly.
- Q: May I upload the github to a public repository for prospective employers to see?
  - A: **No. You may not upload any assignments or labs.** 
  - This is for your protection in case assignments or parts of assignments are reused. 
  - You *may* list the project on your resume/CV if you like, and provide the code upon request to the employer. 
  - You could additionally provide a web page describing the project, showing screenshots, and discussing high-level ideas of how you solved the project.
- Q: May I upload 'gists', pastebins, or other snippets of code to external websites(like stackoverflow) to share when I ask questions.
  - A: **No** You may not upload any part of an assignment to the world wide web or other shared storage where other students or prospective students would see the assignments. You and any students who copy your work are violating academic integrity policies of this course, and can get in trouble.
- Q: May I upload my final project to a public repository after the semester is over? (Applicable only to my courses with final projects)
  - A: **Yes under the following conditions**
    - The course actually has a final project, which is a unique idea (i.e. not assignment or series of assignments) that you or a team developed from scratch.
    - You acknowledge your team members for their contributions.
    - You remove the README.md provided with the final project from the course (delete it entirely from your github history), as you'll want your own readme anyway.
