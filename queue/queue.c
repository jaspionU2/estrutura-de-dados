#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *next_ptr;
} Node;

Node *initNode(int data);
void insert(Node **front, Node **rear, int data);
void removeFromQueue(Node **front, Node **rear);
void showQueue(Node *front);
void freeList(Node **front, Node **rear);

int main(int argc, char const *argv[])
{
    Node *front = NULL;
    Node *rear = NULL;
    int option, value;
    int running = 1;

    while (running)
    {
        printf("\n========== MENU FILA (FIFO) ==========\n");
        printf("1. Enfileirar um elemento\n");
        printf("2. Desenfileirar um elemento\n");
        printf("3. Mostrar fila\n");
        printf("4. Sair\n");
        printf("=======================================\n");
        printf("Escolha uma opção: ");
        scanf("%d", &option);

        switch (option)
        {
        case 1:
            printf("Digite o valor a enfileirar: ");
            scanf("%d", &value);
            insert(&front, &rear, value);
            printf("Elemento %d enfileirado com sucesso!\n", value);
            break;

        case 2:
            if (front == NULL)
            {
                printf("A fila está vazia! Nada a desenfileirar.\n");
            }
            else
            {
                printf("Elemento desenfileirado com sucesso!\n");
                removeFromQueue(&front, &rear);
            }
            break;

        case 3:
            printf("=== Fila Atual ===\n");
            showQueue(front);
            break;

        case 4:
            printf("Limpando a fila e encerrando o programa...\n");
            freeList(&front, &rear);
            running = 0;
            break;

        default:
            printf("Opção inválida! Tente novamente.\n");
        }
    }

    return 0;
}

Node *initNode(int data)
{
    Node *newNode;

    newNode = (Node *)malloc(sizeof(Node));

    if (newNode == NULL)
    {
        printf("\nFalha ao alocar memoria\n");
        return NULL;
    }

    newNode->data = data;
    newNode->next_ptr = NULL;

    return newNode;
}

void insert(Node **front, Node **rear, int data)
{
    Node *newNode = initNode(data);

    if (*rear == NULL)
    {
        *front = *rear = newNode;
        return;
    }

    (*rear)->next_ptr = newNode;
    *rear = newNode;
}

void removeFromQueue(Node **front, Node **rear)
{
    if (*front == NULL)
    {
        printf("A fila está vazia!!!.\n");
        *front = *rear = NULL;
        return;
    }

    Node *temp = *front;
    *front = (*front)->next_ptr;

    free(temp);
}

void showQueue(Node *front)
{
    if (front == NULL)
    {
        printf("A fila está vazia!!!.\n");
        return;
    }

    Node *currrent = front;
    int count = 1;
    while (currrent != NULL)
    {
        printf("%d.| %d |\n", count, currrent->data);
        currrent = currrent->next_ptr;

        count++;
    }
}

void freeList(Node **front, Node **rear)
{
    if (*front == NULL)
    {
        printf("A lista está vazia!!!.");
        *front = *rear = NULL;
        return;
    }

    while ((*front)->next_ptr != NULL)
    {
        Node *aux = (*front)->next_ptr;
        free((*front));
        *front = aux;
    }

    free(*front);
    *front = *rear = NULL;
}
