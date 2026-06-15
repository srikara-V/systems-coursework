// filename: hello_c.c
// compile with: g++ -g -c hello_c.c
// Investigate with:  objdump -t hello_c.o 
int foo(int a, int b){
	return a+b;
}

int main(){

	foo(1,2);       

	return 0;
}
