// Compile with: g++ dataaccess_aos.cpp -o prog
// Run with    : ./prog

#include <iostream>
#include <array>
#include <chrono> // For timing

#define DATA_SIZE 8192

// Generic transformations
// Objects in 3D have position, rotation, and scale
struct Transform{
    float x,y,z;    // Position
    float rx,ry,rz; // Rotation
    float sx,sy,sz; // Scale
};
// An array of structures
std::array<Transform, DATA_SIZE> ArrayOfStructures;

int main(){

    auto start1 = std::chrono::steady_clock::now();

	for(int i=0; i < DATA_SIZE; i++){
		ArrayOfStructures[i].x=0;
		ArrayOfStructures[i].y=0;
		ArrayOfStructures[i].z=0;
		ArrayOfStructures[i].rx=0;
		ArrayOfStructures[i].ry=0;
		ArrayOfStructures[i].rz=0;
		ArrayOfStructures[i].sx=0;
		ArrayOfStructures[i].sy=0;
		ArrayOfStructures[i].sz=0;
	}

    auto end1 = std::chrono::steady_clock::now();

    std::cout   << "Elapsed time in nanoseconds AoS: "
				<< std::chrono::duration_cast<std::chrono::nanoseconds>(end1 - start1).count()
                << " ns" << std::endl;

    return 0;
}
