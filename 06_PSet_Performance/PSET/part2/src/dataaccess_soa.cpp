// Compile with: g++ dataaccess_soa.cpp -o prog
// Run with    : ./prog

#include <iostream>
#include <array>
#include <chrono> // For timing

#define DATA_SIZE 8192 

// Structure of arrays
struct ComponentCollection{
    std::array<float, DATA_SIZE> x;
    std::array<float, DATA_SIZE> y;
    std::array<float, DATA_SIZE> z;
    std::array<float, DATA_SIZE> rx;
    std::array<float, DATA_SIZE> ry;
    std::array<float, DATA_SIZE> rz;
    std::array<float, DATA_SIZE> sx;
    std::array<float, DATA_SIZE> sy;
    std::array<float, DATA_SIZE> sz;
};

ComponentCollection StructureOfArrays;

int main(){

    auto start2 = std::chrono::steady_clock::now();

    for(int i=0; i < DATA_SIZE; i++){
		StructureOfArrays.x[i]=0;
		StructureOfArrays.y[i]=0;
        StructureOfArrays.z[i]=0;
		StructureOfArrays.rx[i]=0;
		StructureOfArrays.ry[i]=0;
        StructureOfArrays.rz[i]=0;
		StructureOfArrays.rx[i]=0;
		StructureOfArrays.ry[i]=0;
        StructureOfArrays.rz[i]=0;        
	}

    auto end2 = std::chrono::steady_clock::now();

    std::cout   << "Elapsed time in nanoseconds SoA: "
                        << std::chrono::duration_cast<std::chrono::nanoseconds>(end2 - start2).count()
                        << " ns" << std::endl;

    return 0;
}
