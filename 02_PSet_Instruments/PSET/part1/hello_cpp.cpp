// filename: hello_cpp.cpp
// compile with: g++ -g -c hello_cpp.cpp
// Investigate with:  objdump -t hello_cpp.o 
int foo(int a, int b){
	return a+b;
}

int main(){

	foo(1,2);       

	return 0;
}

