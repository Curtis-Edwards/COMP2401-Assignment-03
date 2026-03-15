# Name:
Curtis Edwards

# Student Number:
101346818

# Description:
This program simulates a simple black-and-white camera system that captures, displays, and compresses images. It converts raw ASCII pixel data into a compact bit-packed format and then applies Run-Length Encoding (RLE) for further compression. The program outputs the original ASCII image, its packed representation, and the RLE-encoded version, along with the byte size of each format to illustrate the efficiency of different compression methods in C.


# Files:
* main.c
* photo.c
* photo.h
* camera.h
* camera.o

# Compilation and Execution
Assuming all the files are in your current directory, entering  *gcc -Wall main.c photo.c camera.o -o a3* 
into the command line will create an executable file called *a3*. Entering *./a3* into the command line will run the program.