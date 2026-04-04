# You Get an A (C++)

You can find the instructions for this lab at [More Than Equations][more-than-equations]. Create a new repository on GitHub to house your code. Be sure to make the repository public so that I can view and grade it.

We will use [CMake][cmake] to build executables (e.g. tests, the driver program, the benchmarks, etc.). Additionally, we will use [Catch2][catch2] for unit testing and benchmarking.

# How to Use the Gradebook

The gradebook contains three distinct maps; one for students, one for assignments, and one for storing grades for students and assignments. I decided to include an studentID so that students of the same name could be tracked. If you want to use the gradebook class, first, add students: you cannot add two students with the same id (an exception will be thrown if this is attempted). To add a student you can do the following.

```c++
gradebook.add_student("Bob","Bobberson", "ABC123");
```

After defining the students, you can then add the assignments for the class, providing the assignment name and total points as shown below. The assignment name is essentially its ID, so I didn't create a separate ID value. So, if you try to add two assignments with the same name, the program will throw an exception.

```c++
gradebook.add_assignment("Quiz 1", 100);
```

Lastly, to enter a grade for a student, you need to pass the studentID, assignment name, and grade. If the grade value is more than the maximum amount of points for an assignment, an exception will be thrown. However, you can grade the same student twice, which will result in the student having a corrected grade.

```c++
gradebook.enter_grade("ABC123", "Quiz 1", 85);
```

To display the gradebook, the following code can be used to print out all the students in the order of their ID along with their grade for each assignment. The assignments are also listen in order of their name.

```c++
gradebook.report();
```

## Building Executables With CMake

You can use CMake to compile and build the executables for the project. First, you need to create a `build/` directory in the project. The build directory will house all of the compiled files as well as the `Makefile` for the project. Note that we do NOT check the `build/` directory into version control since each person will have to regenerate the executables on their own machine.

```bash
mkdir build
cd build
```

Once you are inside of the build directory, you can run the following command to build all of the executables for the project:

```bash
cmake .. && make
```

## Testing the App

Any tests that you define in the `tests/` directory must have a corresponding entry in `CMakeLists.txt`. After you build executables using CMake, you can run the corresponding test files from within the `build/` directory.

## Running the App

The `main.cpp` file at the root of the project must have a corresponding entry in `CMakeLists.txt`. After you build executables using CMake, you can run the driver program from within the `build/` directory.

## Running Benchmarks

Benchmarking is provided with Catch2. You can write benchmarking assertions alongside test assertions right in your test files.

[catch2]: https://github.com/catchorg/Catch2
[cmake]: https://cmake.org/
[more-than-equations]: https://morethanequations.com/Computer-Science/Labs/You-Get-an-A
