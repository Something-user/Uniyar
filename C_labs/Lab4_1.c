#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE_M 100
#define MAX_SIZE_J 10000
#define MAX_DISTANCE 10000
#define MAX_ID 10000
#define MAX_WEIGHT 1000

typedef struct{
    int id;
    int district;
    int weight;
} Journal;

typedef struct{
    int** array;
    int w;
    int d;
} Matrix;

typedef struct Node{
    Journal data;
    struct Node *next;
} Node;


Matrix *construct_matrix(int n, int m);
Matrix *read_matrix();
void delete_matrix(Matrix *mat);

Node *make_node(Journal jour);
Node *list_init(FILE *in, int n, int d);
void free_list(Node *head);

int main()
{
/*
    FILE *in = fopen("matrix.txt", "r");
    if(in == NULL){
        perror("matrix.txt");
        return 1;
    }

    int w = 0, d = 0;
    if(fscanf(in, "%d %d", &w, &d) != 2){
        fprintf(stderr, "Could not count the number of items");
        if(fclose(in) != 0){
            perror("matrix.txt");
            return 1;
        }
        return 1;
    }

    // Проверка w и d
    if(w <= 0 || w > MAX_SIZE_M){
        printf("Check the size of the matrix");
        // Пояснить, почему так
        if(fclose(in) != 0){
            perror("matrix.txt");
            return 1;
        }
        return 0;
    }
    if(d <= 0 || d > MAX_SIZE_M){
        printf("Check the size of the matrix");
        // Пояснить, почему так
        if(fclose(in) != 0){
            perror("matrix.txt");
            return 1;
        }
        return 0;
    }
    */

    int status_m = 0;
    Matrix *mat = read_matrix();


    delete_matrix(mat);


/*
    if(fclose(in) != 0){
        perror("matrix.txt");
        return 1;
    }
*/
    FILE *injour = fopen("journal.txt", "r");
    if(injour == NULL){
        perror("journal.txt");
        return 1;
    }
    int n = 0;
    if(fscanf(injour, "%d", &n) != 1){
        fprintf(stderr, "");
        if(fclose(injour) != 0){
            perror("journal.txt");
            return 1;
        }
        return 1;
    }



    Node *head = list_init(injour, n, d);

    free_list(head);

    if(fclose(injour) != 0){
        perror("journal.txt");
        return 1;
    }


    printf("Hello World!\n");
    return 0;
}

Matrix *construct_matrix(int w, int d){
    Matrix *mat = malloc(sizeof(Matrix));
    if(!mat){
        return NULL;
    }
    mat->array = calloc(w, sizeof(int*));
    for(int i = 0; i < w; i++){
        mat->array[i] = calloc(d, sizeof(int));
    }
    mat->w = w;
    mat->d = d;
    return mat;
}

Matrix *read_matrix(){
    FILE *in = fopen("matrix.txt", "r");
    if(in == NULL){
        perror("matrix.txt");
        return NULL;
    }

    int w = 0, d = 0;
    if(fscanf(in, "%d %d", &w, &d) != 2){
        fprintf(stderr, "Could not count the number of items");
        if(fclose(in) != 0){
            perror("matrix.txt");
            return NULL;
        }
        return NULL;
    }

    // Проверка w и d
    if(w <= 0 || w > MAX_SIZE_M){
        printf("Check the size of the matrix");
        // Пояснить, почему так
        if(fclose(in) != 0){
            perror("matrix.txt");
            return NULL;
        }
        return 0; // ПОЧЕМУ?????
    }
    if(d <= 0 || d > MAX_SIZE_M){
        printf("Check the size of the matrix");
        // Пояснить, почему так
        if(fclose(in) != 0){
            perror("matrix.txt");
            return NULL;
        }
        return 0; // ПОЧЕМУ?????
    }

    Matrix *mat = construct_matrix(w, d);

    for(int i = 0; i < mat->w; i++){
        for(int j = 0; j < mat->d; j++){
            int num = 0;
            if(fscanf(in, "%d", &num) != 1){
                delete_matrix(mat);
                return NULL;
            }
            mat->array[i][j] = num;
        }
    }
    if(fclose(in) != 0){
        perror("matrix.txt");
        return NULL;
    }
    return mat;
}

Node *make_node(Journal jour)
{
    Node *node = malloc(sizeof(*node));
    if (node == NULL)
    {
        return NULL;
    }

    node->data = jour;
    node->next = NULL;
    return node;
}

Node *list_init(FILE *in, int n, int d){
    Node *head = NULL;
    Node *tail = NULL;

    for(int i = 0; i < n; i++){
        Journal jour;
        if(fscanf(in, "%d %d %d", &jour.id, &jour.district, &jour.weight) != 3){
            free_list(head);
            return NULL;
        }

        // Возможно нужна проверка данных
        if(jour.weight < 1 || jour.weight > MAX_WEIGHT){
            // Прописать return для некритического выхода из программы
            // в main прописать пояснение выхода
        }
        if(jour.district < 1 || jour.district > d){
            // Прописать return для некритического выхода из программы
            // в main прописать пояснение выхода
        }

        Node *node = make_node(jour);
        if(node == NULL){
            free_list(head);
            return NULL;
        }

        if(tail == NULL){
            head = tail = node;
        }
        else{
            tail->next = node;
            tail = node;
        }

    }
    return head;
}

void delete_matrix(Matrix *mat){
    for(int i = 0; i < mat->w; i++){
        free(mat->array[i]);
    }
    free(mat->array);
    free(mat);
}

void free_list(Node *head)
{
    while(head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}
