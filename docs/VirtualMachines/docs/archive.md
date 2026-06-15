# Archive (old sets of instructions)

Listed below are some Virtual Machines (The actual application that can import the .ova file that I have posted above).

1. For Windows and Mac (Pre M1) users
	- I recommend Virtual Box--  https://www.virtualbox.org/
		- (Navigate to Downloads)
			- Choose Windows hosts for windows users
			- Choose OS X hosts for Mac users
	- Once you have virtual box installed, you should be able to launch the application and find the .ova file, or otherwise just click on the .ova file to launch to virtual machine.
2. For Windows and Mac (Pre M1) users who cannot get Virtual Box to work.
	- In the instance that virtual box does not work, you can try another tool by VMWare Workstation which should also work.
3. For Mac and M1 Users who definitely want something that works but is **not free**
	- Parallels also officially supports M1--though it is not free to my knowledge.
	- Student edition (discounted) https://www.parallels.com/landingpage/pd/education/
4. For Mac and Mac M1 Users who want something that is **free but may be slow**
	- First try:
		- For Mac Users, who have a really new Mac (from 2020 with the M1 processor), you may need to use a different virtual machine.
		- (Try the following lnk below) 
		- https://eshop.macsales.com/blog/72081-utm-virtual-machine-on-m1-mac/
	- Second try QEMU (another emulator) **Note** in QEMU if you run into trouble press (ctrl+alt+g) to get the mouse back.
		- Visit https://www.qemu.org/download/#macos
		- ([Install brew here](https://brew.sh/) if you do not have it)
		- Run: `brew install qemu` `
			- This will install QEMU
			- Then we need to convert the .ova file to a format QEMU understands (I had trouble getting the .ova to run without [these directions](https://kevrocks67.github.io/blog/running-vmware-images-in-qemu.html))
			- `tar -xvf Ubuntu20-ShahCourse.ova` Extract the contents
			- `qemu-img convert -O qcow2 Ubuntu20-ShahCourse-disk001.vmdk Ubuntu20-ShahCourse.qcow2` Convert to a proper file
			- `qemu-system-x86_64 -accel tcg -usb -m 4096 -drive file="/Users/mike/Downloads/Ubuntu20-ShahCourse.qcow2"` Finally run the emulator
				- Note, if this runs slow, try increasing memory from 4096 to something higher.
				- Note, if this runs slow, try replacing `-accel tcg` with `-accel hvf` to use hardware acceleration.
				- **NOTE** Without hardware acceleration, it is likely that the VM will run very slow--feel free to open up a piazza discussion regarding this.
