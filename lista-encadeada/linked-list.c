#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *next_ptr;
} Node;

Node *initNode(int data);
void addNode(Node **head, int data);
void removeNode(Node **head, int valueToRemove);
int findNode(Node *head, int valueToFind);
void printList(Node *head);
void freeList(Node **head);

int main(int argc, char const *argv[])
{
    Node *head = NULL;
    int opcao, valor;

    while (1)
    {
        printf("\n=== MENU ===\n");
        printf("1. Adicionar um nó\n");
        printf("2. Remover um nó\n");
        printf("3. Procurar um nó (valor)\n");
        printf("4. Imprimir a lista\n");
        printf("5. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            printf("Digite o valor a adicionar: ");
            scanf("%d", &valor);
            addNode(&head, valor);
            printf("Nó com valor %d adicionado!\n", valor);
            break;

        case 2:
            printf("Digite o valor a remover: ");
            scanf("%d", &valor);
            removeNode(&head, valor);
            break;

        case 3:
            printf("Digite o valor a procurar: ");
            scanf("%d", &valor);
            int found = findNode(head, valor);
            if (found != -1)
            {
                printf("Valor %d encontrado na lista!\n", found);
            }
            else
            {
                printf("Valor %d não encontrado na lista!\n", valor);
            }
            break;

        case 4:
            printf("Lista: ");
            printList(head);
            break;

        case 5:
            printf("Finalizando programa...\n");
            freeList(&head);
            return 0;

        default:
            printf("Opção inválida! Tente novamente.\n");
        }
    }

    return 0;
}

// Implementação das funções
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

void addNode(Node **head, int data)
{
    Node *newNode = initNode(data);

    if (newNode == NULL)
    {
        printf("\nFalha ao alocar memoria\n");
        return;
    }

    if (*head == NULL)
    {
        *head = newNode;
        return;
    }

    Node *currentNode = *head;
    while (currentNode->next_ptr != NULL)
    {
        currentNode = currentNode->next_ptr;
    }
    currentNode->next_ptr = newNode;
}

void removeNode(Node **head, int valueToRemove)
{
    if (*head == NULL)
    {
        printf("Lista vazia!\n");
        return;
    }

    if ((*head)->data == valueToRemove)
    {
        Node *temp = *head;
        *head = (*head)->next_ptr;
        free(temp);
        printf("Nó com valor %d removido!\n", valueToRemove);
        return;
    }

    Node *current = *head;
    while (current->next_ptr != NULL)
    {
        if (current->next_ptr->data == valueToRemove)
        {
            Node *temp = current->next_ptr;
            current->next_ptr = current->next_ptr->next_ptr;
            free(temp);
            printf("Nó com valor %d removido!\n", valueToRemove);
            return;
        }
        current = current->next_ptr;
    }

    printf("Valor %d não encontrado na lista!\n", valueToRemove);
}

int findNode(Node *head, int valueToFind)
{
    if (head == NULL)
    {
        return -1;
    }

    while (head != NULL)
    {
        if (head->data == valueToFind)
        {
            return head->data;
        }
        head = head->next_ptr;
    }

    return -1;
}

void printList(Node *head)
{
    if (head == NULL)
    {
        printf("A lista esta vazia!!");
        return;
    }

    Node *auxiliar = head;
    while (auxiliar != NULL)
    {
        printf("%d -> ", auxiliar->data);
        auxiliar = auxiliar->next_ptr;
    }
    printf("NULL\n");
}

void freeList(Node **head)
{
    if (*head == NULL)
    {
        return;
    }

    while ((*head)->next_ptr != NULL)
    {
        Node *aux = (*head)->next_ptr;
        free((*head));
        *head = aux;
    }

    free(*head);
    *head = NULL;
}
