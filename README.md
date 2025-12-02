[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/9_Rfnskp)
# Hash table testbed

This repository contains unit tests for the Hash Table implementation.

We test the code with
[`CTest`](https://cmake.org/cmake/help/book/mastering-cmake/chapter/Testing%20With%20CMake%20and%20CTest.html)
and `cmake`.

## Repository organization

This repository has the following tree structure:

```
.
├── CMakeLists.txt
├── docs
│   ├── expected_output.txt
│   └── projeto_hashtable.pdf
├── include
│   └── hashtable.hpp
├── lib
│   ├── account.cpp
│   ├── account.hpp
│   └── CMakeLists.txt
├── README.md
├── saida
├── src
│   ├── CMakeLists.txt
│   └── main.cpp
└── tests
    ├── acc_db.cpp
    ├── acc_db.hpp
    ├── assign_initializer.cpp
    ├── assign_operator.cpp
    ├── clear.cpp
    ├── CMakeLists.txt
    ├── copy_constructor.cpp
    ├── count.cpp
    ├── erase_existing.cpp
    ├── erase_no_existing.cpp
    ├── initialize_constructor.cpp
    ├── initial_state.cpp
    ├── insert_basic.cpp
    ├── inserting_accounts.cpp
    ├── insert_updating.cpp
    ├── main.cpp
    ├── op_at_assigning_2.cpp
    ├── op_at_assigning.cpp
    ├── op_at_exception.cpp
    ├── op_at_retrieving.cpp
    ├── op_brackets_assigning_2.cpp
    ├── op_brackets_assigning.cpp
    ├── op_brackets_retrieving.cpp
    ├── rehash.cpp
    └── retrieve_basic.cpp
```

The folder [`include`](./include) contains the hashtable source code [`hashtable.hpp`](./include/hashtable.hpp), which is the file where you must implemente the hash table as a **class template**, as described in this [document](./docs/projeto_hashtable.pdf).

The folder [`lib`](./lib) contains the source code for the class that represents a bank account.
This class is used both to build a test application as well as in some of the unit tests.
The cmake compiles the class into a library, `libaccount.a`.

The folder [`src`](./src) contains the source file necessary to build the
`account_simulation` program that simulates the manipulation of bank accounts
with the hash table.
This program is just a driver example that works as the client code for testing
the hash table. The program outputs the state of the hash table in several
situations after applying some opertions over a hash table holding several accounts.

The folder [`docs`](./docs) contains a PDF file with the description of the hash table implementation assignment.
It also contains the expected output of the driver application, `account_simulation`.

The [tests](./tests) folder contains all the individual test code for each
of the hash table's methods. There, you will find the `cmake`[script](./tests/CMakeLists.txt)
where the tests are registered.

## How to create a new test

It's possible to create new unit tests if you want to.
Recall that [**unit test**](https://www.geeksforgeeks.org/unit-testing-software-testing/) is designed to test a method under a controlled sitution.
Usually the unit test checks if the hash table produces the expected results under specific situations.

To do that you need to create a new source code inside the folder [`tests`](./tests) with the name of the function you wish to create a test for.
For example, suppose you want to test the method `max_loading_factor()` that retrieves or changes the max load factor value of the hash table.
The steps you need to follow are:

1. Create the source file `max_load_factor.cpp` inside `tests`.
2. Edit `max_load_factor.cpp` and create your testing conditions for the method so that if all goes well your program prints only "`All ok`" at the end. If anything goes wrong, your code just return `1`, printing nothing. Please use any of the other source code files already available in the `tests` folder as a "template" for your new test code.
3. Edit the [`CMakeLists.txt`](./tests/CMakeLists.txt) file and register the new test by adding a line such as
   `add_custom_test("Testing max_load_factor()" max_load max_load_factor.cpp)` at the end of the file.
4. Finally, compile and run the tests (see below).

## Compiling and Running the Tests

At the root folder of the project run the command below to prepare the project for compilation.

```
$ cmake -S . -B build
```

Usually you only need to run the command above once.

If all goes well, `cmake` creates the folder `build` with all the scripts necessary to compile the project.

Now enter the command below to compile the project.

```
$ cmake --build build
```

To run the tests just execute:

```
$ ctest --test-dir build
```

A possible output may be something like:

```
 gh-SOLVED (U! main) ➜ ctest --test-dir build
Internal ctest changing into directory: /home/selan/Teaching/EDB1/coursework/Associative_Container/Project_Hash_table/gh-SOLVED/build
Test project /home/selan/Teaching/EDB1/coursework/Associative_Container/Project_Hash_table/gh-SOLVED/build
      Start  1: empty()
 1/20 Test  #1: empty() ..........................   Passed    0.00 sec
      Start  2: insertion()
 2/20 Test  #2: insertion() ......................   Passed    0.00 sec
      Start  3: operator[]() retrieve
 3/20 Test  #3: operator[]() retrieve ............   Passed    0.00 sec
      Start  4: operator[]() assign 1
 4/20 Test  #4: operator[]() assign 1 ............   Passed    0.00 sec
      Start  5: operator[]() assign 2
 5/20 Test  #5: operator[]() assign 2 ............   Passed    0.00 sec
      Start  6: at() retrieve
 6/20 Test  #6: at() retrieve ....................   Passed    0.00 sec
      Start  7: at() assign 1
 7/20 Test  #7: at() assign 1 ....................   Passed    0.00 sec
      Start  8: at() assign 2
 8/20 Test  #8: at() assign 2 ....................   Passed    0.00 sec
      Start  9: at() exception
 9/20 Test  #9: at() exception ...................   Passed    0.00 sec
      Start 10: Copy Ctro.
10/20 Test #10: Copy Ctro. .......................   Passed    0.00 sec
      Start 11: Initialize Ctro.
11/20 Test #11: Initialize Ctro. .................   Passed    0.00 sec
      Start 12: Assignment operator
12/20 Test #12: Assignment operator ..............   Passed    0.00 sec
      Start 13: Assignment initilizer
13/20 Test #13: Assignment initilizer ............   Passed    0.00 sec
      Start 14: Regular insert
14/20 Test #14: Regular insert ...................   Passed    0.00 sec
      Start 15: Insert updating
15/20 Test #15: Insert updating ..................   Passed    0.00 sec
      Start 16: Regular retrieve
16/20 Test #16: Regular retrieve .................   Passed    0.00 sec
      Start 17: Erase existing
17/20 Test #17: Erase existing ...................   Passed    0.00 sec
      Start 18: Erase no existing
18/20 Test #18: Erase no existing ................   Passed    0.00 sec
      Start 19: Rehash
19/20 Test #19: Rehash ...........................   Passed    0.00 sec
      Start 20: Count
20/20 Test #20: Count ............................   Passed    0.00 sec

100% tests passed, 0 tests failed out of 20

Total Test time (real) =   0.04 sec
```

---

The End
