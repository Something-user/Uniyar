/* Данная программа выполнена студентом ЯРГУ имени П.Г.Демидова направления программная инженерия Стрижовым Михаилом Николаевичем.
 * Предназначение программы: Расчитать стоимость доставки из района district, который лежит в journal.txt, до ближайшего к этому району склада
*/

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

typedef enum{
    CRIT_JOUR, REC_JOUR, ID_PROB, DISTRICT_PROB, WEIGHT_PROB
} Problems_with_jour; /* Градация ошибок при работе с журналом */

typedef enum{
    CRIT_MAT, SIZE_MAT, REC_MAT
} Problems_with_mat; /* Градация ошибок при работе с матрицей */


Matrix *construct_matrix(int n, int m); /* Функция создания матрицы и заполнения её нулями */
Matrix *read_matrix(int *status_m); /* Функкция считывания матрицы */
void delete_matrix(Matrix *mat); /* Функция очистки матрицы */

Node *make_node(Journal jour); /* Функция создания узла списка */
Node *list_init(FILE *in, int n, int d, int *status_j); /* Функция считывания списка из файла */
void free_list(Node *head); /* Функция очистки списка */

int id_is_unic(Node *head); /* Функция проверки уникальности ID */
int logistics(Matrix *mat, Node *head); /* Функция расчета стоимости доставки */


int main()
{
    int status_m = CRIT_MAT;
    Matrix *mat = read_matrix(&status_m);
    if(mat == NULL && status_m == CRIT_MAT){
        fprintf(stderr, "Problems with matrix\n");
        return 1;
    }
    else if(mat == NULL && status_m == SIZE_MAT){
        printf("Check the size of the matrix\n");
        return 0;
    }
    else if(mat == NULL && status_m == REC_MAT){
        printf("The matrix must be composed of integers\n");
        return 0;
    }

    FILE *injour = fopen("journal.txt", "r");
    if(injour == NULL){
        perror("journal.txt");
        delete_matrix(mat);
        return 1;
    }
    int n = 0;
    if(fscanf(injour, "%d", &n) != 1){ /* Считывание размера журнала */
        fprintf(stderr, "The journal size must be an integer\n");
        if(fclose(injour) != 0){
            perror("journal.txt");
            return 1;
        }
        return 0;
    }

    int status_j = CRIT_JOUR;
    Node *head = list_init(injour, n, mat->d, &status_j);
    if(id_is_unic(head) == 1){
        printf("id must be unic\n");
        free_list(head);
        delete_matrix(mat);
        if(fclose(injour) != 0){
            perror("journal.txt");
            return 1;
        }
        return 0;
    }
    if(head == NULL && status_j == CRIT_JOUR){
        fprintf(stderr, "Issues with creating a journal\n");
        delete_matrix(mat);
        if(fclose(injour) != 0){
            perror("journal.txt");
            return 1;
        }
        return 1;
    }
    else if(head == NULL && status_j == REC_JOUR){
        printf("The log must consist of integers\n");
        delete_matrix(mat);
        if(fclose(injour) != 0){
            perror("journal.txt");
            return 1;
        }
        return 0;
    }
    else if(head == NULL && status_j == ID_PROB){
        printf("Problems with id\n");
        delete_matrix(mat);
        if(fclose(injour) != 0){
            perror("journal.txt");
            return 1;
        }
        return 0;
    }
    else if(head == NULL && status_j == DISTRICT_PROB){
        printf("Problems with district num.Please check the entered value\n");
        delete_matrix(mat);
        if(fclose(injour) != 0){
            perror("journal.txt");
            return 1;
        }
        return 0;
    }
    else if(head == NULL && status_j == WEIGHT_PROB){
        printf("Problems with weight. Please check the entered value\n");
        delete_matrix(mat);
        if(fclose(injour) != 0){
            perror("journal.txt");
            return 1;
        }
        return 0;
    }

    if(logistics(mat, head) == 1){
        free_list(head);
        delete_matrix(mat);
        if(fclose(injour) != 0){
            perror("journal.txt");
            return 1;
        }
        return 1;
    }

    free_list(head);
    delete_matrix(mat);

    if(fclose(injour) != 0){
        perror("journal.txt");
        return 1;
    }
    return 0;
}

Matrix *construct_matrix(int w, int d)
{
    Matrix *mat = malloc(sizeof(Matrix));
    if(!mat){
        return NULL;
    }
    mat->array = calloc(w, sizeof(int*));
    if(!(mat->array)){
        free(mat->array);
        free(mat);
        return NULL;
    }
    for(int i = 0; i < w; i++){
        mat->array[i] = calloc(d, sizeof(int));
        if(!(mat->array[i])){
            delete_matrix(mat);
            return NULL;
        }
    }
    mat->w = w;
    mat->d = d;
    return mat;
}

Matrix *read_matrix(int *status_m)
{
    FILE *in = fopen("matrix.txt", "r");
    if(in == NULL){
        perror("matrix.txt");
        return NULL;
    }

    int w = 0, d = 0;
    if(fscanf(in, "%d %d", &w, &d) != 2){
        fprintf(stderr, "Could not count the number of items\n");
        if(fclose(in) != 0){
            perror("matrix.txt");
            return NULL;
        }
        *status_m = SIZE_MAT;
        return NULL;
    }

    if(w <= 0 || w > MAX_SIZE_M){
        if(fclose(in) != 0){
            perror("matrix.txt");
            return NULL;
        }
        *status_m = SIZE_MAT;
        return NULL;
    }
    if(d <= 0 || d > MAX_SIZE_M){
        if(fclose(in) != 0){
            perror("matrix.txt");
            return NULL;
        }
        *status_m = SIZE_MAT;
        return NULL;
    }

    Matrix *mat = construct_matrix(w, d);
    if(mat == NULL){
        fprintf(stderr, "Failed to allocate memory\n");
        if(fclose(in) != 0){
            perror("matrix.txt");
            return NULL;
        }
        return NULL;
    }

    for(int i = 0; i < mat->w; i++){
        for(int j = 0; j < mat->d; j++){
            int num = 0;
            if(fscanf(in, "%d", &num) != 1){
                fprintf(stderr, "The matrix must consist of integers\n");
                if(fclose(in) != 0){
                    delete_matrix(mat);
                    perror("matrix.txt");
                    return NULL;
                }
                delete_matrix(mat);
                *status_m = REC_MAT;
                return NULL;
            }
            mat->array[i][j] = num;
        }
    }
    if(fclose(in) != 0){
        delete_matrix(mat);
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

Node *list_init(FILE *in, int n, int d, int *status_j)
{
    Node *head = NULL;
    Node *tail = NULL;

    for(int i = 0; i < n; i++){
        Journal jour;
        if(fscanf(in, "%d %d %d", &jour.id, &jour.district, &jour.weight) != 3){
            *status_j = REC_JOUR;
            free_list(head);
            return NULL;
        }

        if(jour.weight < 1 || jour.weight > MAX_WEIGHT){
            *status_j = WEIGHT_PROB;
            free_list(head);
            return NULL;
        }
        if(jour.district < 1 || jour.district > d){
            *status_j = DISTRICT_PROB;
            free_list(head);
            return NULL;
        }
        if(jour.id < 1 || jour.id > MAX_ID){
            *status_j = ID_PROB;
            free_list(head);
            return NULL;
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

int logistics(Matrix *mat, Node *head)
{
    FILE *out = fopen("output.txt", "w");
    if(out == NULL){
        perror("output.txt");
        return 1;
    }
    for(Node *p = head; p != NULL; p = p->next){
        int warehouseId = 1;
        int min_dist = mat->array[0][p->data.district - 1];
        for(int i = 0; i < mat->w; i++){
            if(mat->array[i][p->data.district - 1] < min_dist){
                min_dist = mat->array[i][p->data.district - 1];
                warehouseId = i + 1;
            }
        }
        long long cost = p->data.weight * min_dist;
        fprintf(out, "%d %d %lld\n", p->data.id, warehouseId, cost);
    }
    if(fclose(out) != 0){
        perror("output.txt");
        return 1;
    }
    return 0;
}

int id_is_unic(Node *head)
{
    for(Node *p = head; p != NULL; p = p->next){
        if(p->next != NULL){
            for(Node *v = p->next; v != NULL; v = v->next){
                if(p->data.id == v->data.id){
                    return 1;
                }
            }
        }
    }
    return 0;
}

void delete_matrix(Matrix *mat)
{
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
