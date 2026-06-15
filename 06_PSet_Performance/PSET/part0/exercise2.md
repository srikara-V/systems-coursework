1. In the first few minutes of the talk Chandler suggests Java could be faster than C++. Do a little research, and report on some benchmarks or a specific scenario where Java can be faster than C++. Cite any sources you find here.

In the `nsieve` (input 12) benchmark program (implements Sieve of Eratosthenes to count some prime numbers), the Java program (openjdk 23) took 387 ms and C++ program (g++ 11.4.0) 485 ms. (https://programming-language-benchmarks.vercel.app/java-vs-cpp).

2. What is Chandler's High Level thesis (I am expecting your response to be related to Chandler's comments around the 11 minute mark--there are two points!)

His high level thesis is that there are 2 sides to performance: that efficiency comes from algorithms but performance you get through data structures.

3. Chandler does a little trick in the snippet below to make the code performance improve. What is the trick and why would it make code run faster? (*hint* a std::vector can resize if it is not big enough)

Context: https://youtu.be/fHNmRkzxHWs?t=1388

```cpp
std::vector<X> f(int){
  std::vector<X> result;
  result.reserve(n);
  for(int i=0; i < n; ++i){
    result.push_back(X());
  }
  return result;
}
```

The trick is to reserve the memory ahead of time because we know how many elements are coming in, so it removes wasted effort: "we don't need an amortized growth construct to do this efficiently".

4. Does Chandler (in your opinion) like Linked Lists for performance? State why or why not with an example.

Chandler doesn't like linked lists that much for performances and encourages the use of vectors (arraylists) instead. He states how traversal of linked lists requires chasing pointers which leads to cache misses and significantly slows down performance.

