////////////////////////////////////////////////////////////////////////////////
// Main File: My_magic_square
// This File: My_magic_square.c
// Other Files: (name of all other files if any)
// 
// Author: Srijan Gupta
// Email: sgupta285@wisc.edu
//
/////////////////////////// OPTIONAL WORK LOG //////////////////////////////
// Document your work sessions here or on your copy http://tiny.cc/work-log
// Keep track of commands, structures, code that you have learned.
// This will help you focus your review on this from each program that
// are new to you. There is no need to submit work log.
/////////////////////////// OTHER SOURCES OF HELP ////////////////////////////// 
// Persons: Identify persons by name, relationship to you, and email.
// Describe in detail the the ideas and help they provided.
//
// Online sources: avoid web searches to solve your problems, but if you do
// search, be sure to include Web URLs and description of 
// of any information you find.
// 
// AI chats: save a transcript and submit with project.
//////////////////////////// 80 columns wide ///////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure that represents a magic square
typedef struct {
 int size; // dimension of the square
 int **magic_square; // 2D heap array that stores magic square
} MagicSquare;

void clean_up(MagicSquare *magic_square);

/* TODO:
 * Prompts the user for the magic square's size, read size,
 * check if it's an odd number >= 3 
 * (if not valid size, display the required error message and exit)
 *
 * return the valid number
 */
int getSize() {
 int size;
 printf("Enter magic square's size (odd integer >=3)\n");
 scanf("%d", &size);
 while (size < 3 || size % 2 == 0) {
 if (size < 3) {
 fprintf(stderr, "Magic square size must be >= 3.\n");
 } else {
 fprintf(stderr, "Magic square size must be odd.\n");
 }
 printf("Enter magic square's size (odd integer >=3)\n");
 scanf("%d", &size);
 }
 return size;
}

/* TODO:
 * Creates a magic square of size n on the heap.
 *
 * May use the Siamese magic square algorithm or alternate
 * valid algorithm that produces a magic square. 
 *
 * n - the number of rows and columns
 *
 * returns a pointer to the completed MagicSquare struct.
 */
MagicSquare *generateMagicSquare(int n) {
 MagicSquare *magic_square = malloc(sizeof(MagicSquare));
 if (!magic_square) {
 fprintf(stderr, "Malloc failed for MagicSquare struct.\n");
 exit(1);
 }

 magic_square->size = n;
 magic_square->magic_square = malloc(n * sizeof(int *));
 if (!magic_square->magic_square) {
 fprintf(stderr, "Malloc failed for magic_square data.\n");
 free(magic_square);
 exit(1);
 }

 for (int i = 0; i < n; ++i) {
 *(magic_square->magic_square + i) = malloc(n * sizeof(int));
 if (!*(magic_square->magic_square + i)) {
 fprintf(stderr, "Malloc failed for magic_square row.\n");
 for (int j = 0; j < i; ++j) {
 free(*(magic_square->magic_square + j));
 }
 free(magic_square->magic_square);
 free(magic_square);
 exit(1);
 }
 }

 int row = 0;
 int col = n / 2;

 for (int num = 1; num <= n * n; ++num) {
 *(*(magic_square->magic_square + row) + col) = num;
 int newRow = (row - 1 + n) % n;
 int newCol = (col + 1) % n;

 if (*(*(magic_square->magic_square + newRow) + newCol) == 0) {
 row = newRow;
 col = newCol;
 } else {
 row = (row + 1) % n;
 }
 }

 return magic_square;
}

/* TODO: 
 * Open a new file (or overwrites the existing file)
 * and write the magic square values to the file
 * in the format specified by assignment.
 *
 * See assigntment for required file format.
 *
 * magic_square - the magic square to write to a file
 * filename - the name of the output file
 */
void fileOutputMagicSquare(MagicSquare *magic_square, char *filename) {
 FILE *file = fopen(filename, "w");
 if (!file) {
 fprintf(stderr, "Failed to open file for writing.\n");
 exit(1);
 }
 fprintf(file, "%d\n", magic_square->size);
 for (int i = 0; i < magic_square->size; ++i) {
 for (int j = 0; j < magic_square->size; ++j) {
 fprintf(file, "%d", *(*(magic_square->magic_square + i) + j));
 if (j < magic_square->size - 1) {
 fprintf(file, ",");
 }
 }
 fprintf(file, "\n");
 }
 fclose(file);
}

/* TODO:
 * Call other functions to generate a magic square 
 * of the user specified size and outputs 
 * the created square to the output filename.
 * 
 * Add description of required CLAs here
 */
int main(int argc, char **argv) {
 if (argc != 2) {
 fprintf(stderr, "Usage: %s <output_filename>\n", *argv); 
 exit(1);
 }
 int size = getSize();
 MagicSquare *magic_square = generateMagicSquare(size);

 fileOutputMagicSquare(magic_square, *(argv + 1)); 
 clean_up(magic_square);
 return 0;
}


void clean_up(MagicSquare *magic_square) {
 for (int i = 0; i < magic_square->size; ++i) {
 free(*(magic_square->magic_square + i));
 }
 free(magic_square->magic_square);
 free(magic_square);
}
// 202409
