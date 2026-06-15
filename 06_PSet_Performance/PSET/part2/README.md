# Data Oriented Design 

<img align="right" width="400px" src="./media/heading.jpg">

> "Data-Oriented Design"

In this portion of the PSET you are going to run a small experiment to emphasize the point of data-oriented design. We will measure to see if it makes any different in how we lay out data within a data structure.

# Resources to help

Provided below are a list of curated resources to help you complete the tasks below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| [Nomad Game Engine](https://medium.com/@savas/nomad-game-engine-part-4-3-aos-vs-soa-storage-5bec879aa38c) | Article on Array of Structure vs Structure of Array |

# Task 1 - AoS vs SoA

In this section I want to further expose you to data-oriented design. Start by reviewing the following article: https://medium.com/@savas/nomad-game-engine-part-4-3-aos-vs-soa-storage-5bec879aa38c

Within the article the author presents two different ways to present the same data.

```cpp
//Array of structs
struct Transform {
	int    x;
	float  y;
	double z;
}
std::array<Transform, 1024> aos;

//Struct of arrays
struct soa {
	std::array<int   , 1024> x;
	std::array<float , 1024> y;
	std::array<double, 1024> z;
}
```

In [./src/](./src/) you will find a small program which simply iterates through each of the structures. Your task will be to see if there is any noticeable difference. You may increase the DATA_SIZE value to see if there is any further difference. 

# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- A completed [./exercise.md](./exercise.md) file

# F.A.Q. (Instructor Anticipated Questions)

1. Q: N/A 
	- A: N/A

# Going Further

An optional task(if any) that will reinforce your learning throughout the semester--this is not graded.

1. Check out Brendan Gregg's perf tutorial: https://www.brendangregg.com/perf.html 
