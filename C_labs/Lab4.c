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
} Node;


Matrix *constructMatrix(int n, int m);
Node *make_node(Journal jour);
void free_list(Node *head);

int main()
{
    printf("Hello World!\n");
    return 0;
}

Matrix *constructMatrix(int n, int m){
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

Node *list_init(FILE *in, int n){
    Node *head = NULL;
    Node *tail = NULL;

    for(int i = 0; i < n; i++){
        Journal jour;
        if(fscanf(in, "%d %d %d", &jour.id, &jour.district, &jour.weight) != 3){
            free_list(head);
            return NULL;
        }

        // Возможно нужна проверка данных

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

void free_list(Node *head)
{
    while(head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}
