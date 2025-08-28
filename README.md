# Parallel_Computing_Lab

This repository contains implementations of parallel algorithms and concepts using **C/C++** with **OpenMP**.  
All programs were tested on **Windows (MinGW-w64 GCC)**, but should also work on Linux/macOS with OpenMP support.

---

## Prerequisites
Make sure you have the following installed:

- [MinGW-w64 (GCC/G++)](https://winlibs.com/) or any compiler with OpenMP support
- Git Bash / PowerShell / Linux terminal

Check installation:

```bash
g++ --version
gcc --version

# How to Compile and Run
1. Navigate to the project folder
cd Parallel_Computing_Lab

2. Compile the program (example: mergesort.cpp)
g++ mergesort.cpp -fopenmp -o mergesort

3. Run the executable

# On Git Bash / Linux / macOS:

./mergesort.exe


# On PowerShell / CMD:

.\mergesort.exe

 Example: Parallel Merge Sort

Program: mergesort.cpp

Output Example
Sequential sort time: 2.145623 seconds
Parallel sort time:   0.987654 seconds
Speedup: 2.17x

 # Controlling Threads

By default, OpenMP chooses the number of threads equal to your CPU cores.
You can manually set it before running:

export OMP_NUM_THREADS=8   # Git Bash / Linux / macOS
set OMP_NUM_THREADS=8      # CMD
$env:OMP_NUM_THREADS=8     # PowerShell

# Lab Programs List

-Parallel Merge Sort (mergesort.cpp)
-More programs will be added as part of the lab

# Notes

-Always compile with -fopenmp flag to enable parallelism.
-Use sequential vs parallel execution times to measure speedup.

