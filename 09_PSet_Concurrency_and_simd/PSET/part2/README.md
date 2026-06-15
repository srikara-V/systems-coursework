# Concurrent Artists

# Resources to help

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| https://www.cs.swarthmore.edu/~newhall/unixhelp/howto_makefiles.html | Makefile tutorial |

# Description

<img align="right" src="./media/monet.jpg" width="200px" alt="picture">

The artists from our previous part are frustrated! They did not believe they got to be creative enough in how they were constrained on painting on the previous canvas. 

> Artists: "We are very frustrated!"
>
> You: You calmly explain, "We were exploiting data parallelism, you had one whole row of pixels to draw on without interruption."
>
> You: "Did you not enjoy working so efficiently(without the use of locks) without interfering with the other artists?"
>
> Artists: "We did not! This time we want to use threads, locks, ... , whatever it takes for our masterpiece!"

## Task 1 - Multiprocessing with Threads (Investigating the support code)

The artists have spoken...for this portion of the PSET you will be be working with [posix threads](https://computing.llnl.gov/tutorials/pthreads/) to help them create a masterpiece. This time, you will start working with exactly four artists: Michelangelo, Donatello, Raphael, and Leonardo. These artists egos have grown out of control and they want to move around and paint in more directions on the canvas. And as we know when there is a shared resource we will have to coordinate the artists much more carefully using locks!

### Prompt/Specification

Michelangelo, Raphael, Donatello, and Leonardo are among the great artists who have been commissioned to paint on a shared 256x256 pixel canvas (ppm image). The canvas itself starts with RGB values of (255,255,255) on each pixel.  Read on for more specifications:

- 4 total artists will paint on one canvas (until we add more artists in the next part).
- Each artist wants to paint as much as possible, and they each start in their own corner.
- Artists are not allowed to 'jump' to different locations. They may only paint next to pixels that are white, or pixels that are the same brush color the artist has. 
		- Michelangelo paints in orange: rgb(255,140,0)
		- Leonardo paints in blue: rgb(0,0,255)
		- Donatello paints in Purple: rgb(128,0,128)
		- Raphael paints in red: rgb(255,0,0)
	- Because artists cannot jump around, there should be no "islands" where the artist has painted.
		- Again, to be clear, this means each color should be continuous.
- Artists only carry so much paint with them. They may attempt to 'paint' on the canvas 5000 times maximum. 
	- This also ensures the program eventually terminates.

Provided below are some snippets from the support code.

An artist struct stores its paint color and its current position where they are painting on the campus.
```c
// This is our data structure for each artist
typedef struct artist{
	int x,y;	// Store the position of where an artist is painting
	int r,g,b;	// The color an artist paints in.
}artist_t;
```

An artist moves around to adjacent and diagonal pixels. This is done by randomly selecting where the next move will be after trying to paint.
```c
const int movement[][2] ={
    {-1, 0}, // to the left 
    {-1, 1}, // to the left and down
    {0, 1}, // down
    {1, 1}, // to the right and down
    {1, 0}, // to the right
    {1, -1}, // to the right and up
    {0, -1}, // up
    {-1, -1} // to the left and up
};
```

Creating a new artist is done using malloc and populating an artists attributes. Each artist also has a separate thread id.
```c
	artist_t* Michelangelo = malloc(sizeof(artist_t));
	
	Michelangelo->x = 0;
	Michelangelo->y = 0;
	Michelangelo->r = 255;
	Michelangelo->g = 0;
	Michelangelo->b = 165;
	
	pthread_t Michelangelo_tid;
```

This is a reminder on how to launch a single thread and how to join the thread.
```c
	pthread_create(&Michelangelo_tid,NULL,(void*)paint,Michelangelo);
	pthread_join(Michelangelo_tid, NULL);		   

```

**Investigate and run the support code provided in painters.c before proceeding**

- compile your program by typing in : `make cbuild` from the root directory. 
- You can then use `make run` to execute the program and you should see a 'canvas.ppm' generated.

## Task 2 - 50 More artists.

Unfortunately the work the four artists are doing is not fast enough. Lets add 50 more rookie artists to speed up the work being done. All artists however do not want their work to be painted over by others(especially our four great artists), so you will have to enforce this with some locking mechanism as well.

### Specifications (The assignment requirements)

- Add 50 more 'rookieArtists' threads that paint.
	- You may initialize their paint colors and starting positions randomly in a for-loop.
	- Artists should not have the same color (Think about what this would mean when debugging!)
- Each artist has also agreed that they will not paint over each others work (the artists do respect each other--even the rookies). 
This means you need to enforce some locking mechanism.
	- I suggest using a 'trylock' 
	- An example is provided under [./support/trylock.c](./support/trylock.c)
- There should be no deadlock in this program.
	- Note: Care should be taken to minimize and only put locks around code that needs to be protected. 
		- Locals in threads for example, do not need to be locked if they are not shared. 
- All of the artists should congregate (i.e. join) at the end of the program to admire their work.
- You should output an image called "canvas.ppm" at the end of the program.
	- You may reference code from previous portions of this PSET to understand the PPM format.
- Come up with your own algorithm to randomly generate unique artist paintbrush colors (i.e. the pixel they draw in).

### Starvation

Think to yourself if there is any way if starvation could occur in your program. How could possibly fix it? (You may modify your solution to avoid starving any threads--the art may become more beautiful! (or at least more fair))

# Submission/Deliverables

### Submission

- Commit all of your files to GitHub, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.
	- **Do not commit any .ppm** files.

### Deliverables

1. A working program that generates art with 54 artists (the 4 professionals and 50 rookie artists) adhering to the specification. 
	- The image generated should be exactly named **canvas.ppm**.

# F.A.Q. (Instructor Anticipated Questions)

1. Q: My painting looks quite sparse, can I increase the number of paint strokes each artist makes.
	- A: Yes--in fact that is a good way to test your locking mechanism is working.
2. Q: You said there can be no 'islands' what does that mean?
	- A: In the diagram below artists should not be able to 'hop' across pixels. See where the `O` hopped over a pixel. It is possible an artists paint stroke draws diagonal, but they should not be able to hop to different places. This would imply a data race if this were to happen.
	- 	```
		O X X
		X X X
		X X O
		```
   
3. Q: My painting is ugly--can I do cooler patterns for the artists?
	- A: Sure, although I recommend completing the regular assignment first. Let us know if you do something cool.
4. Q: How can I debug this assignment
	- A: One other tip may be to *fix* one of the artists to be a particular color, say artist '5' will always draw in black pixels (r,g,b values of 0,0,0), then you can study the behavior of particular artists.

5. Q: Any other general tips
	1. Do not duplicate code (i.e. you should only have 1 function in which artists 'paint' in a loop)
	2. It may be useful to have some struct that holds artists current position, how many attempts/brushes they have made, and what color they paint in.
	3. Write as many helper functions as you like (getPixelColor(), checkIfPixelIsMyPaintColor(), etc.)
	4. Make sure you join all of your threads
	5. When passing arguments you should allocate memory
		- See some examples here: https://courses.engr.illinois.edu/cs241/fa2010/ppt/10-pthread-examples.pdf

## Going Further (Optional Notes)

(An optional task that will reinforce your learning throughout the semester)

- Check out [The Little Book of Semaphores](https://greenteapress.com/wp/semaphores/) by Allen Downey.
