#include <stdio.h>

#define MAX 10

void readMatrix(int rows, int cols, int mat[MAX][MAX], const char *name) {
    printf("Enter elements of %s (%dx%d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &mat[i][j]);
        }
    }
}

void printMatrix(int rows, int cols, int mat[MAX][MAX]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%6d ", mat[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int rows, int cols, int a[MAX][MAX], int b[MAX][MAX], int res[MAX][MAX]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            res[i][j] = a[i][j] + b[i][j];
        }
    }
}

void multiplyMatrices(int r1, int c1, int a[MAX][MAX], int c2, int b[MAX][MAX], int res[MAX][MAX]) {
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            res[i][j] = 0;
            for (int k = 0; k < c1; k++) {
                res[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

void transposeMatrix(int rows, int cols, int mat[MAX][MAX], int trans[MAX][MAX]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            trans[j][i] = mat[i][j];
        }
    }
}

int main(void) {
    int choice;
    int a[MAX][MAX], b[MAX][MAX], res[MAX][MAX];
    int r1, c1, r2, c2;

    do {
        printf("\n=== Matrix Operations ===\n");
        printf("1. Matrix Addition\n");
        printf("2. Matrix Multiplication\n");
        printf("3. Transpose\n");
        printf("4. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) return 1;

        switch (choice) {
            case 1:
                printf("Enter rows and cols (max %d): ", MAX);
                scanf("%d %d", &r1, &c1);
                if (r1 <= 0 || c1 <= 0 || r1 > MAX || c1 > MAX) {
                    printf("Invalid dimensions.\n");
                    break;
                }
                readMatrix(r1, c1, a, "Matrix A");
                readMatrix(r1, c1, b, "Matrix B");
                addMatrices(r1, c1, a, b, res);
                printf("Sum:\n");
                printMatrix(r1, c1, res);
                break;

            case 2:
                printf("Enter rows and cols of Matrix A (max %d): ", MAX);
                scanf("%d %d", &r1, &c1);
                printf("Enter rows and cols of Matrix B (max %d): ", MAX);
                scanf("%d %d", &r2, &c2);
                if (c1 != r2 || r1 <= 0 || c1 <= 0 || c2 <= 0 || r1 > MAX || c1 > MAX || c2 > MAX) {
                    printf("Incompatible or invalid dimensions for multiplication.\n");
                    break;
                }
                readMatrix(r1, c1, a, "Matrix A");
                readMatrix(r2, c2, b, "Matrix B");
                multiplyMatrices(r1, c1, a, c2, b, res);
                printf("Product:\n");
                printMatrix(r1, c2, res);
                break;

            case 3:
                printf("Enter rows and cols (max %d): ", MAX);
                scanf("%d %d", &r1, &c1);
                if (r1 <= 0 || c1 <= 0 || r1 > MAX || c1 > MAX) {
                    printf("Invalid dimensions.\n");
                    break;
                }
                readMatrix(r1, c1, a, "Matrix");
                transposeMatrix(r1, c1, a, res);
                printf("Transpose:\n");
                printMatrix(c1, r1, res);
                break;

            case 4:
                printf("Exiting.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}