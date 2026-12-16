# Fundamental Algorithms - Homework Collection

This repository contains the practical assignments for the **Fundamental Algorithms** course.
Each lab is a small C++ project that combines algorithm implementation, a correctness demo,
and operation-count or runtime measurements.

## Homework overview

| Lab | Topic | What you can try |
| --- | --- | --- |
| [lab01](./lab01/) | Direct sorting | Bubble sort, insertion sort, selection sort, case analysis, and HTML charts |
| [lab02](./lab02/) | Iterative sorting and heaps | Recursive and iterative sorting, bottom-up/top-down heap construction, and heap sort |
| [lab03](./lab03/) | Advanced sorting | Quick sort, hybrid quick sort, threshold tuning, heapsort comparison, and quick select |
| [lab04](./lab04/) | Merging sorted lists | Efficiently merge several sorted linked lists using heap operations |
| [lab05](./lab05/) | Hash tables | Quadratic probing, insert/search/delete, and fill-factor evaluation |
| [lab06](./lab06/) | Trees | Tree traversals and transformations between parent, multi-way, and binary representations |
| [lab07](./lab07/) | Order-statistics trees | Build, select, and delete operations with augmented BST nodes |
| [lab08](./lab08/) | Disjoint sets | MAKE/UNION/FIND operations and Kruskal's minimum spanning tree algorithm |
| [lab09](./lab09/) | Breadth-first search | Grid neighbours, BFS layers, paths, BFS trees, and interactive visualisation |
| [lab10](./lab10/) | Depth-first search | DFS, topological sorting, strongly connected components, and graph reports |

Assignments 1–8 also have an original assignment description in their local `Readme.md` file.

## Repository layout

- `labXX/` - source code and reports for one homework
- `common/` - shared C++ helper code used by several labs
- `*.html` - generated operation or performance reports
- `CMakeLists.txt` - CMake build configuration for labs 1–9
- `Makefile` - alternative Unix-like build for supported labs
- `*.sln` / `*.vcxproj` - Visual Studio project files

Most report files are created by the code's `Profiler`/performance functions. Running the
selected demo or benchmark writes an HTML report in the current lab directory.

## Getting started

Requirements:

- A C++ compiler with C++11 support
- CMake 3.5 or newer for CMake builds
- Visual Studio for the included `.sln` projects
- `make` for the Makefile workflow

### Build with CMake

Run CMake from inside the lab you want to test:

```powershell
cd lab01
cmake -S . -B build
cmake --build build

# Execute the generated lab01 program
.\build\lab01.exe
```

Replace `lab01` with `lab02`, `lab03`, and so on.

This repository contains CMake projects for labs 1–9.

### Build with Make

On Windows with a compatible MinGW environment, or on Linux/macOS:

```sh
cd lab01
make
./bin/main
```

The Makefile output location is usually `labXX/bin/main`.
Several Makefiles create a `main` executable in the lab directory instead.

### Build with Visual Studio

1. Open the `.sln` file in the desired lab folder.
2. Choose `Debug` or `Release`.
3. Build the solution.
4. Run the project from Visual Studio or from the lab folder.

Lab 10 is organised as a Visual Studio project at [lab10/lab10.sln](./lab10/lab10.sln).

## How to test each homework

### 1. Run the small demo

The `main()` function in each homework normally runs a small, hard-coded example.
The demo checks that the implementation behaves correctly on a readable input:

- Sorting labs display or verify the sorted array.
- Tree and graph labs print a small structure or traversal.
- Hash-table labs demonstrate insert, search, and delete behaviour.
- Heap and list labs show their intermediate or final structures.

If a lab has multiple demos, run the executable and look for its menu or printed section
headings. No external test framework is required.

### 2. Run correctness tests

Where unit-style checks are implemented, they compare algorithm results with known or
simple reference cases. Use small inputs first, then run the randomized checks included in
the lab.

Good manual checks are:

- Empty or one-element input
- Already sorted input
- Reverse-sorted input
- Duplicate values
- Random arrays with several seeds
- Values not present in a search structure

For lab 9, run from [lab09](./lab09/) because `main.cpp` reads `grid.txt` with a relative path.

### 3. Run performance or operation-count measurements

Some labs expose a `performance()` function or equivalent benchmark. To enable it, change
the call in `main()`, for example:

```cpp
int main() {
    demo();
    performance();
    return 0;
}
```

Then rebuild and run the executable. The generated HTML report can be opened in a browser.
Close other programs before timing-based benchmarks for more stable results.

Existing report files are useful examples, but a rebuild or rerun produces a fresh report
from the current implementation.

## Lab 9 quick guide

Lab 9 has an interactive grid-based BFS program. Start it from the lab folder, then use commands such as:

```text
neighbors 2 3
bfs 0 0
bfs_step 0 0
bfs_tree 0 0
path 0 0 4 4
perf
exit
```

The grid in [lab09/grid.txt](./lab09/grid.txt) defines walls and open cells.

## Lab 10 quick guide

Lab 10 demonstrates DFS, topological sorting, and Tarjan's strongly connected components.
The default `main()` runs the demo. Uncomment `performance()` to generate the DFS HTML
report:

```cpp
int main() {
    demo();
    // performance();
    return 0;
}
```
