#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int id;
    int district;
    int weight;
} Journal;

typedef struct{
    int** array;
    int n;
    int m;
} Matrix;

typedef struct Node{
    Journal data;
    struct Node *next;
} NodeJ;

Matrix* constructMatrix(int n, int m)

int main()
{
    printf("Hello World!\n");
    return 0;
}

Matrix* constructMatrix(int n, int m){
    Matrix *mat = malloc(sizeof(Matrix));
    if(!mat){
        return NULL;
    }
    mat->array = calloc(n, sizeof(int*));
    for(int i = 0; i < n; i++){
        mat->array[i] = calloc(m, sizeof(int));
    }
    mat->n = n;
    mat->m = m;
    return mat;
}
