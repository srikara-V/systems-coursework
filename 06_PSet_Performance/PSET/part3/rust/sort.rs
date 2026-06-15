// Compile with   : rustc -O sort.rs -o prog 
// LDC2 is the LLVM based optimizing compiler, whereas DMD is a fast
// compiler, but skips many aggresive optimizations
//
// Run with: ./prog


use std::fs;
use std::time::Instant;
use std::io;

// The struct holds the data to be sorted.
pub struct Sort {
    // Assume integers for our data
    data: Vec<i32>,
}

impl Sort {
	// Populate the data file
    pub fn new(filename: &str) -> io::Result<Self> {
		// Read contents of file ...
		// https://doc.rust-lang.org/book/ch12-02-reading-a-file.html
		// ...
        // TODO: Implement
        let contents = fs::read_to_string(filename)?;
		
		// Populate vector
        //let data = Vec::new();

        let data: Vec<i32> = contents
            .split_whitespace()
            .filter_map(|s| s.parse::<i32>().ok())
            .collect();

        // Return the new struct instance wrapped in 'Ok'
        Ok(Sort { data })
    }

    // insertionsort: takes a mutable reference to self because it modifies the data.
    pub fn insertionsort_range(&mut self, left: usize, right: usize) {        
        // TODO: Implement insertion sort logic here
        for i in (left+1)..=right {
            let key = self.data[i];
            let mut j = i as usize;
            while j > left && self.data[j-1] > key {
                self.data[j] = self.data[j-1];
                j -= 1;
            }
            self.data[j] = key;
        }
    }

    fn insertionsort(&mut self) {
        let start = Instant::now();
        self.insertionsort_range(0, self.data.len() - 1);
        let elapsed = start.elapsed().as_nanos();
        println!("insertion - Elapsed time in nanoseconds: {}ns", elapsed);
    }

    fn merge(&mut self, left: usize, mid: usize, right: usize) {
        // let left_vec = self.data[left..=mid].to_vec();
        // let right_vec = self.data[mid + 1..=right].to_vec();

        let n1 = mid - left + 1;
        let n2 = right - mid;

        let mut left_vec = vec![0; n1];
        let mut right_vec = vec![0; n2];

        for i in 0..n1 {
            left_vec[i] = self.data[left + i];
        }
        for j in 0..n2 {
            right_vec[j] = self.data[mid + 1 + j];
        }

        let mut i = 0;
        let mut j = 0;
        let mut k = left;
        while i < left_vec.len() && j < right_vec.len() {
            if left_vec[i] <= right_vec[j] {
                self.data[k] = left_vec[i];
                i += 1;
            } else {
                self.data[k] = right_vec[j];
                j += 1;
            }
            k += 1;
        }
        while i < left_vec.len() {
            self.data[k] = left_vec[i];
            i += 1;
            k += 1;
        }
        while j < right_vec.len() {
            self.data[k] = right_vec[j];
            j += 1;
            k += 1;
        }
    }

    fn faster_merge(&mut self, left: usize, mid: usize, right: usize) {
        let mut temp = Vec::with_capacity(right - left + 1);

        let mut i = left;
        let mut j = mid + 1;

        while i <= mid && j <= right {
            if self.data[i] <= self.data[j] {
                temp.push(self.data[i]);
                i += 1;
            } else {
                temp.push(self.data[j]);
                j += 1;
            }
        }
        while i <= mid {
            temp.push(self.data[i]);
            i += 1;
        }
        while j <= right {
            temp.push(self.data[j]);
            j += 1;
        }
        for (k, val) in temp.into_iter().enumerate() {
            self.data[left + k] = val;
        }
    }

    fn merge_with_temp(&mut self, temp: &mut [i32], left: usize, mid: usize, right: usize) {
        temp[left..=right].copy_from_slice(&self.data[left..=right]);

        let mut i = left;
        let mut j = mid + 1;
        let mut k = left;

        while i <= mid && j <= right {
            if temp[i] <= temp[j] {
                self.data[k] = temp[i];
                i += 1;
            } else {
                self.data[k] = temp[j];
                j += 1;
            }
            k += 1;
        }

        while i <= mid {
            self.data[k] = temp[i];
            i += 1;
            k += 1;
        }

        while j <= right {
            self.data[k] = temp[j];
            j += 1;
            k += 1;
        }
    }

    fn msort(&mut self, left: usize, right: usize) {
        if right <= left {
            return;
        }

        let mid = (left + right) / 2;
        self.msort(left, mid);
        self.msort(mid + 1, right);
        self.merge(left, mid, right);
    }

    fn t_msort(&mut self, left: usize, right: usize) {
        if right <= left {
            return;
        }

        const THRESHOLD: usize = 7;
        if right - left <= THRESHOLD {
            self.insertionsort_range(left, right);
            return;
        }

        let mid = (left + right) / 2;
        self.t_msort(left, mid);
        self.t_msort(mid + 1, right);
        self.faster_merge(left, mid, right);
    }

    // mergesort
    pub fn mergesort(&mut self) {
        let start = Instant::now();
        
        // TODO: Implement merge sort logic here
        self.msort(0, self.data.len() - 1);
        //self.mergesort_iterative();

        let elapsed = start.elapsed().as_nanos();
        println!("mergesort - Elapsed time in nanoseconds: {}ns", elapsed);
    }

    // fn regular_sort(&mut self) {
    //     let start = Instant::now();
    //     self.data.sort();
    //     let elapsed = start.elapsed().as_nanos();
    //     println!("regular sort - Elapsed time in nanoseconds: {}ns", elapsed);
    // }

    // timsort
    pub fn timsort_recursive(&mut self) {
        let start = Instant::now();
        
        // TODO: Implement tim sort logic here
        self.t_msort(0, self.data.len() - 1);

        let elapsed = start.elapsed().as_nanos();
        println!("timsort - Elapsed time in nanoseconds  : {}ns", elapsed);
    }

    pub fn timsort(&mut self) {
        let start = Instant::now();

        let n = self.data.len();
        let mut size = 32;

        for left in (0..n).step_by(size) {
            let right = usize::min(left + size - 1, n - 1);
            self.insertionsort_range(left, right);
        }

        while size < n {
            for left in (0..n).step_by(2 * size) {
                let mid = usize::min(left + size - 1, n - 1);
                let right = usize::min(left + 2 * size - 1, n - 1);

                if mid >= right {
                    continue;
                }

                self.faster_merge(left, mid, right);
            }
            size *= 2;
        }
        let elapsed = start.elapsed().as_nanos();
        println!("timsort - Elapsed time in nanoseconds  : {}ns", elapsed);
    }
}

fn main() -> Result<(), Box<dyn std::error::Error>> {
    // To make this example runnable, we create a dummy file.
    let filename = "../data.txt";

    let mut s1 = Sort::new(filename)?;
    let mut s2 = Sort::new(filename)?;
    let mut s3 = Sort::new(filename)?;

    s1.insertionsort();
    s2.mergesort();
    s3.timsort();

    Ok(())
}
