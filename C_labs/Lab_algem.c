#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_M 256
#define MAX_N 256

struct Matrix {
  double** array;
  unsigned int m; //Высота, количество строк
  unsigned int n; //Ширина, число столбцов
};

void deleteMatrix(struct Matrix* mat);

//Создаёт матрицу, заполненную нулями
struct Matrix* constructMatrix (unsigned int m, unsigned int n) {

  /* TODO:Добавить проверки для m и n */
    if(m > MAX_M || n > MAX_N){
      return NULL;
    }

  struct Matrix *mat = malloc(sizeof(struct Matrix)); //Выделяется память под структуру
    if(!mat){
        return NULL;
    }
  mat->array = calloc(m, sizeof(double*)); //Выделяется память под массив указателей на строки
  if(!(mat->array)){
    deleteMatrix(mat);
    return NULL;
  }
  for(int i=0;i<m;i++){
    mat->array[i] = calloc(n, sizeof(double)); //Выделяется память под i-ую строку
    if(!(mat->array[i])){
      deleteMatrix(mat);
      return NULL;
    }
  }
  mat->m = m;
  mat->n = n;
  return mat;
}

// Домножение матрицы на скаляр, создаётся новая матрица
struct Matrix* scaleMatrix(struct Matrix* mat, double scalar) {
  struct Matrix* result = constructMatrix(mat->m, mat->n);
    if(!result){
        return NULL;
    }

  /* TODO: Заполнить result->array */
    for(unsigned int i = 0; i < mat->m; i++){
        for(unsigned int j = 0; j < mat->n; j++){
            result->array[i][j] = mat->array[i][j] * scalar;
        }
    }

  return result;
}

// Домножение матрицы на скаляр с её изменением
void scaleMatrixInplace(struct Matrix* mat, double scalar) {
  /* TODO: Изменить матрицу по указателю mat */
    for(unsigned int i = 0; i < mat->m; i++){
        for(unsigned int j = 0; j < mat->n; j++){
            mat->array[i][j] = mat->array[i][j] * scalar;
        }
    }

  return;
}

//Транспонирование матрицы
struct Matrix* transpose(struct Matrix* mat) {
  struct Matrix* result = constructMatrix(mat->n, mat->m);
    if(!result){
        return NULL;
    }
  /* TODO: Заполнить result->array */
    for(unsigned int i = 0; i < result->m; i++){
        for(unsigned int j = 0; j < result->n; j++){
            result->array[i][j] = mat->array[j][i];
        }
    }
  return result;
}

// Сумма двух матриц
struct Matrix* sum(struct Matrix* l, struct Matrix* r) {
  /* TODO: Добавить проверку возможности суммы. Вернуть NULL, если сложить матрицы нельзя */
    if(l->m != r->m || l->n != r->n){
        fprintf(stderr, "Matrices cannot be added");
        return NULL;
    }

  struct Matrix* result = constructMatrix(l->m, l->n);
    if(!result){
        fprintf(stderr, "An error occurred while creating the matrix");
        return NULL;
    }
  /* TODO: Заполнить result->array */
    for(unsigned int i = 0; i < l->m; i++){
        for(unsigned int j = 0; j < l->n; j++){
            result->array[i][j] = l->array[i][j] + r->array[i][j];
        }
    }
  return result;
}

// Произведение двух матриц
struct Matrix* multiply(struct Matrix* l, struct Matrix* r) {
  /* TODO: Добавить проверку возможности произведения. Вернуть NULL, если перемножить матрицы нельзя */
    if(l->n != r->m){
        return NULL;
    }
  struct Matrix* result = constructMatrix(l->m, r->n);
    if(!result){
        fprintf(stderr, "An error occurred while creating the matrix");
        return NULL;
    }

    double summa = 0.0;
  /* TODO: Заполнить result->array */
    for(unsigned int k = 0; k < result->m; k++){
        for(unsigned int i = 0; i < result->n; i++){
            summa = 0.0;
            for(unsigned int j = 0; j < l->n; j++){
                summa += l->array[k][j] * r->array[j][i];
            }
            result->array[k][i] = summa;
        }
    }
  return result;
}

//Удалить матрицу, освободить память
void deleteMatrix(struct Matrix* mat) {
  for(int i = 0; i < mat->m; i++){
    free(mat->array[i]); //Удаляется i-я строка
  }
  free(mat->array);
  free(mat);
  return;
}

//Служебная функция для чтения матрицы из текстового файла
/*
Файл для единичной матрицы 3x3 будет выглядеть так:
1.0 0.0 0.0
0.0 1.0 0.0
0.0 0.0 1.0
*/

struct Matrix* readMatrixFromFile(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        return NULL;
    }

    // Первый проход: считаем число строк и столбцов
    unsigned int m = 0, n = 0;
    char line[2048];

    while (fgets(line, sizeof(line), file)) {
        if (strlen(line) <= 1) continue;
        m++;
        if (m == 1) {
            char* token = strtok(line, " \t\n");
            while (token) {
                n++;
                token = strtok(NULL, " \t\n");
            }
        }
    }

    if (m == 0 || n == 0) {
        fprintf(stderr, "Error: Empty matrix in file '%s'\n", filename);
        fclose(file);
        return NULL;
    }

    // Вернемся назад для повторного прохода
    rewind(file);

    // Создание матрицы
    struct Matrix* matrix = constructMatrix(m, n);
    if (!matrix) {
        fclose(file);
        return NULL;
    }

    // Второй проход: читаем данные
    for (unsigned int i = 0; i < m; i++) {
        if (!fgets(line, sizeof(line), file)) {
            fprintf(stderr, "Error: File ended prematurely at row %u\n", i);
            deleteMatrix(matrix);
            fclose(file);
            return NULL;
        }
        char* token = strtok(line, " \t\n");
        for (unsigned int j = 0; j < n; j++) {
            if (!token) {
                fprintf(stderr, "Error: Not enough columns in row %u\n", i);
                deleteMatrix(matrix);
                fclose(file);
                return NULL;
            }
            char* endptr;
            matrix->array[i][j] = strtod(token, &endptr);
            if (*endptr != '\0' && *endptr != '\n') {
                fprintf(stderr, "Error: Invalid number format at row %u, col %u\n", i, j);
                deleteMatrix(matrix);
                fclose(file);
                return NULL;
            }
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
    return matrix;
}

//Служебная функция для вывода небольшой матрицы в консоль
void printMatrix(const struct Matrix* mat) {
    if (!mat || !mat->array) {
        printf("(Invalid matrix)\n");
        return;
    }

    for (unsigned int i = 0; i < mat->m; i++) {
        for (unsigned int j = 0; j < mat->n; j++) {
            printf("%10.2f", mat->array[i][j]);
            if (j < mat->n - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

/*TODO: можно добавить дополнительные функции, здесь или выше*/

int main() {
    struct Matrix* mat = readMatrixFromFile("input.txt");
    if(mat == NULL){
        return 1;
    }
    printf("Original matrix:\n");
    printMatrix(mat);

//// Умножение матрицы на скаляр ////
    double scalar = 0.0;
    printf("Enter the number by which the matrix should be multiplied: ");
    scanf("%lf", &scalar);
    struct Matrix* scalemat = scaleMatrix(mat, scalar);
    if(scalemat == NULL){
        fprintf(stderr, "An error occurred while creating the matrix");
        deleteMatrix(mat);
        return 1;
    }
    printMatrix(scalemat);
    deleteMatrix(scalemat);

//// Произведение двух матриц ////
    printf("The product of two matrices:\n");
    struct Matrix* mat1 = readMatrixFromFile("input_pro.txt");
    if(mat1 == NULL){
        deleteMatrix(mat);
        return 1;
    }
    struct Matrix* multi_mat = multiply(mat, mat1);
    if(multi_mat == NULL){
        fprintf(stderr, "It is impossible to multiply the matrices");
        deleteMatrix(mat1);
        deleteMatrix(mat);
        return 0;
    }
    printMatrix(multi_mat);
    deleteMatrix(multi_mat);
    deleteMatrix(mat1);

//// Сумма двух матриц ////
    printf("The sum of two matrices:\n");
    struct Matrix* mat2 = readMatrixFromFile("input_sum.txt");
    if(mat2 == NULL){
        deleteMatrix(mat);
        return 1;
    }
    struct Matrix* sum_mat = sum(mat, mat2);
    if(sum_mat == NULL){
        fprintf(stderr, "Matrices cannot be added");
        deleteMatrix(mat2);
        deleteMatrix(mat);
        return 0;
    }
    printMatrix(sum_mat);
    deleteMatrix(sum_mat);
    deleteMatrix(mat2);

//// Умножение матрицы на скаляр с её изменением ////
    printf("A matrix multiplied by a scalar:\n");
    scaleMatrixInplace(mat, scalar);
    printMatrix(mat);

//// Транспонирование матрицы ////
    printf("Transposed matrix:\n");
    struct Matrix* tronspos = transpose(mat);
    if(tronspos == NULL){
        fprintf(stderr, "An error occurred while creating the matrix");
        deleteMatrix(mat);
        return 1;
    }
    printMatrix(tronspos);
    deleteMatrix(tronspos);

    deleteMatrix(mat);
    /*TODO: Написать демонстрацию работы всех функций*/
    return 0;
}
