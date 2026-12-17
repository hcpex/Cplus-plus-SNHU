# Grocery Item Tracker

This program that I wrote in C++ reads a text file of grocery transactions and prints in an output how frequently an item in the file is purchased. On startup, a file named `frequency.dat` is opened and used to backup the resulting output of the program. This program solves the problem of manually counting and sorting the items purchased and their count.

I feel like I did a good job of structuring the program in classes with accessors and mutators as well as using an `std::map` to store items with their purchase counts to easily count how many times an item was purchased.

At its current state, searching for an item will fail if the capitalization does not match the item's name. Normalizing strings to either uppercase or lowercase would solve this issue.

The most challenging part of the program for me to write was the I/O portion of the code. I was constantly having to read C++ documentation and test this portion of the code to make sure that I was not breaking the code after adding something new.

Working on this project strengthened skills that transfer into a career in software development: Reading and writing files, using `std::map` to store the item count and name, and working on input validation.

To keep the code maintainable, I attempted to use descriptive names for variables and functions, as well as indenting 4 spaces wherever necessary. 
