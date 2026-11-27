#include <stdio.h>
#include <stdlib.h> //Random number generation (rand, srand)
#include <time.h> //Current time for random seed (time)
#include <math.h> //Mathematical functions (sqrt)

/*
* Author: Andrii Khaustovych
* Date: 25.11.2026
* MATRIX
*/

void FillArray(int rows, int cols, int array[rows][cols]);
void PrintArray(int rows, int cols, int array[rows][cols]);
void CalculateStatistics(int rows, int cols, int array[rows][cols], double *mean, double *std_dev);

int main(void){
    int rows, cols;
    srand((unsigned int)time(NULL));
    while (1) {
        printf("Enter number rows: ");
        if (scanf("%d", &rows) != 1) {
            printf("Error: You must enter an integer!\n");
            int c;
            while ((c = getchar()) != '\n');
            continue;
        }
        printf("Enter number colums: ");
        if (scanf("%d", &cols) != 1) {
            printf("Error: You must enter an integer!\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        if (rows <=1 || cols <=1){
            printf("Error: Rows and columsmust be greater than 1 (1D array is not allowed).\n\n");
        } else if (rows == cols){
            printf("Error: Squar array is not allowed (rows cannot equal colums).\n\n");
        } else {
            break;
        }
    }
 int matrix[rows][cols];
 FillArray(rows, cols, matrix);
 printf("\nGenerated matrix (%d x %d):\n", rows, cols);
 PrintArray(rows, cols, matrix);
 double mean = 0.0;
 double std_dev = 0.0;
 CalculateStatistics(rows, cols, matrix, &mean, &std_dev);
 printf("\nResults:\n");
 printf("Mean: %.2f\n", mean);
 printf("Standard devition: %.2f\n", std_dev);
 return 0;
}
void FillArray(int rows, int cols, int array[rows][cols]){
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
           array[i][j] = rand() % 51 + 25;
        }
    }
}
void PrintArray(int rows, int cols, int array[rows][cols]){
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            printf("%4d", array[i][j]);
        }
        printf("\n");
    }
}
void CalculateStatistics(int rows, int cols, int array[rows][cols], double *mean, double *std_dev){
    int total_elements = rows * cols;
    long sum = 0;
    double sum_sq_diff = 0.0;
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            sum += array[i][j];
        }
    }
    *mean = (double)sum / total_elements;
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            double diff = array[i][j] - (*mean);
            sum_sq_diff += diff * diff;
        }
    }
    *std_dev = sqrt(sum_sq_diff / total_elements);
}
