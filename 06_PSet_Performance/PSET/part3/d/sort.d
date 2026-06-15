// Compile with   : dmd sort.d -of=prog 
// Or Compile with: ldc2 -O2 sort.d -of=prog
// LDC2 is the LLVM based optimizing compiler, whereas DMD is a fast
// compiler, but skips many aggresive optimizations
//
// Run with: ./prog

import std.stdio;
import std.datetime.stopwatch;

// A D struct 
struct Sort{
    // *hint* You will need to store in the data you read construct
	// the object.
	// e.g. int[] data...
    
    // The constructor
    this(string filename){
        // Read in a file of data
		// - https://ddili.org/ders/d.en/files.html
		// - https://www.youtube.com/watch?v=DoC1SAxtim0
		// TODO: Implement
    }

    // Destructor
    ~this(){
    }

    // insertionsort
    void insertionsort(){
		auto sw = StopWatch(AutoStart.yes);
        // TODO: Implement
        
        
        
        
		sw.stop();
        writeln("Insertion - Elapsed time in nanoseconds: ",sw.peek.total!"nsecs","ns");
    }

    // mergesort
    void mergesort(){
		auto sw = StopWatch(AutoStart.yes);
        // TODO: Implement
        
        
        
        
		sw.stop();
        writeln("Mergesort - Elapsed time in nanoseconds: ",sw.peek.total!"nsecs","ns");
    }

    // timsort
    void timsort(){
		auto sw = StopWatch(AutoStart.yes);
        // TODO: Implement
        
        
        
        
		sw.stop();
        writeln("Timsort - Elapsed time in nanoseconds  : ",sw.peek.total!"nsecs","ns");
    }
}

int main(){

    Sort s1 = Sort("../data.txt");
    Sort s2 = Sort("../data.txt");
    Sort s3 = Sort("../data.txt");

    s1.insertionsort();
    s2.mergesort();
    s3.timsort();

    return 0;
}
