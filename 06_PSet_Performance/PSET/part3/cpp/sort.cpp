// Compile with: g++ -std=c++20 -O2 sort.cpp -o prog
// We are compiling with '-O2' for optimizations.
// Run with: ./prog 

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include <chrono> // For timing


// A C++ class
class Sort{
    private:
    // Any private data member variables or functions here
    // *hint* You will need to store in the data you read when you construct the object.
	// e.g. std::vector<int> ...
    public:
    
    // The constructor
    Sort(std:: string filename){
        // Read in a file of data
        // Tutorial: http://www.cplusplus.com/doc/tutorial/files/
		// TODO: Implement
    }

    // Destructor
    ~Sort(){
    }

    // insertionsort
    void insertionsort(){
        auto start = std::chrono::steady_clock::now();    
        // TODO: Implement
        
        
        
        
        auto end = std::chrono::steady_clock::now();
        std::cout << "Insertion - Elapsed time in nanoseconds: " 
		<< std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count()
		<< " ns" << std::endl;
    }

    // mergesort
    void mergesort(){
        auto start = std::chrono::steady_clock::now();    
        // TODO: Implement
        
        
        
        
        auto end = std::chrono::steady_clock::now();
        std::cout << "Mergesort - Elapsed time in nanoseconds: " 
		<< std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count()
		<< " ns" << std::endl;
    }

    
    void timsort(){
        auto start = std::chrono::steady_clock::now();    
        // TODO: Implement
        
        
        
        
        auto end = std::chrono::steady_clock::now();
        std::cout << "Timsort - Elapsed time in nanoseconds  : " 
		<< std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count()
		<< " ns" << std::endl;
    }


};




int main(){

    Sort s1("../data.txt");
    Sort s2("../data.txt");
    Sort s3("../data.txt");

    s1.insertionsort();
    s2.mergesort();
    s3.timsort();

    return 0;
}

