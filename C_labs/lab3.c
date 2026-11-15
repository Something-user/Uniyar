/* Данная программа выполнена студентом ЯРГУ имени П.Г.Демидова направления программная инженерия Стрижовым Михаилом Николаевичем.
 * Предназначение программы: Поменять местами первую и вторую половины двусвязного списка Student
*/

#include <stdio.h>
#include <stdlib.h>


typedef struct
{
    int id;
    int course;
    double score;
} Student;

typedef struct DNode
{
    struct DNode *prev;
    Student data;
    struct DNode *next;
} DNode;

typedef struct
{
    DNode *head;
    DNode *tail;
} DList;

typedef enum
{
    MEMORY_ERROR = 1, FILE_ERRROR
} errors;


DNode *make_node(Student s); /* Создание узла списка */
void make_list(DList *list); /* Функция создания и очистки списка */
void list_init(FILE *in, int n, DList *list); /* Функция считывания списка из файла */
void free_list(DList *list); /* Функция очистки паямти */
void print_list(FILE *out, const DNode *head); /* Функция вывода обработанного списка в файл */
void swap(DList *list, int n); /* Функция перестановки половин */

int main()
{
    FILE *in = fopen("input.txt", "r"); /* Открытие читаемого файла */
    if(in == NULL){
        perror("input.txt");
        return 1;
    }

    int n = 0;
    if(fscanf(in, "%d", &n) != 1){
        if(fclose(in) != 0){
            perror("input.txt");
            return 1;
        }
        return 1;
    }

    if(n <= 0){ /* Проверка, что кол-во элементов больше 0 */
        fprintf(stderr, "The number must be greater than 0");
        if(fclose(in) != 0){
            perror("input.txt");
            return 1;
        }
        return 1;
    }


    DList list;
    list_init(in, n, &list);

    if(list.head == NULL){ /* Проверка, что функция list_init не смогла выполниться */
        perror("Problems with make list");
        if(fclose(in) != 0){
            perror("input.txt");
            return 1;
        }
        return 1;
    }

    if(fclose(in) != 0){
        perror("input.txt");
        free_list(&list);
        return 1;
    }


    swap(&list, n);


  FILE *out = fopen("output.txt", "w"); /* Открытие файла для вывода */
    if(out == NULL){
        perror("output.txt");
        free_list(&list);
        return 1;
    }

    print_list(out, list.head);

    if(fclose(out) != 0){
        free_list(&list);
        return 1;
    }

    free_list(&list);
    return 0;
}


DNode *make_node(Student s)
{
    DNode *node = malloc(sizeof(*node));
    if(node == NULL){
        return NULL;
    }
    node->data = s;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

void make_list(DList *list)
{
    list->head = NULL;
    list->tail = NULL;
}


void list_init(FILE *in, int n, DList *list)
{
    make_list(list);

    for(int i = 0; i < n; i++){
        Student s;
        if(fscanf(in, "%d %d %lf", &s.id, &s.course, &s.score) != 3){
            free_list(list);
            make_list(list);
            return;
        }

        DNode *node = make_node(s);
        if(node == NULL){
            free_list(list);
            make_list(list);
            return;
        }

        node->data = s;
        node->prev = NULL;
        node->next = NULL;

        if(list->tail == NULL){
            list->head = list->tail = node;
        }
        else{
            node->prev = list->tail;
            list->tail->next = node;

            list->tail = node;
        }
    }
}

void free_list(DList *list)
{
    DNode *p = list->head;
    while(p != NULL){
        DNode *next = p->next;
        free(p);
        p = next;
    }
    make_list(list);
}

void swap(DList *list, int n)
{
    if(n == 1){ /* Частный случай */
        return;
    }

    else if(n == 2){ /* Частный случай */
        list->head->next = NULL;
        list->tail->prev = NULL;

        list->head->prev = list->tail;
        list->tail->next = list->head;

        list->head = list->tail;
        list->tail = list->head;
        return;
    }

    else if(n % 2 == 0){
        DNode *node = list->head;
        for(int i = 1; i < n/2; i++){
            node = node->next;
        }

        DNode *cur = node->next;
        cur->prev = NULL;
        node->next = NULL;

        list->head->prev = list->tail;
        list->tail->next = list->head;

        list->head = cur;
        list->tail = node;
        return;
    }

    else if(n % 2 != 0){
        DNode *node = list->head;
        for(int i = 1; i < (n/2 + 1); i++){
            node = node->next;
        }

        DNode *cur = node->next;
        cur->prev = NULL;
        node->next = NULL;

        list->head->prev = list->tail;
        list->tail->next = list->head;

        list->head = cur;
        list->tail = node;
        return;
    }
}


void print_list(FILE *out, const DNode *head)
{
    for (const DNode *p = head; p != NULL; p = p->next)
    {
        fprintf(out ,"%d %d %.2f\n", p->data.id, p->data.course, p->data.score);
    }
}
