#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *next_ptr;
    struct Node *previous_ptr;
} Node;

Node *initNode(int data);
void addNodeInHead(Node **head, Node **tail, int data);
void addNodeInTail(Node **tail, Node **head, int data);
void traverseForward(Node *head);
void traverseBackward(Node *tail);
Node *findNode(Node *head, int data);
void insertAfter(Node **tail, Node *prevNode, int data);
void insertBefore(Node **head, Node *nextNode, int data);
void removeFromStart(Node **head);
void removeFromEnd(Node **tail);
void removeGiveNode(Node **head, Node *nodeToRemove);
void updateNode(Node *head, int oldData, int newData);
void swap(Node *nodeA, Node *nodeB);
void bubbleSort(Node **head);
void freeList(Node **head);

int main(int argc, char const *argv[])
{
    Node *head = NULL;
    Node *tail = NULL;
    int opcao, watcher, data, oldData, newData;
    Node *node;

    watcher = 1;
    while (watcher)
    {
        printf("\n========== MENU LISTA DUPLAMENTE ENCADEADA ==========\n");
        printf("1. Adicionar nó no início\n");
        printf("2. Adicionar nó no final\n");
        printf("3. Inserir nó antes de um valor\n");
        printf("4. Inserir nó após um valor\n");
        printf("5. Atualizar valor de um nó\n");
        printf("6. Remover nó do início\n");
        printf("7. Remover nó do final\n");
        printf("8. Remover um nó específico\n");
        printf("9. Buscar um nó\n");
        printf("10. Ordernar lista(menor para maior)\n");
        printf("11. Mostrar lista (início para fim)\n");
        printf("12. Mostrar lista (fim para início)\n");
        printf("0. Sair\n");
        printf("====================================================\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            printf("Digite o valor a adicionar no início: ");
            scanf("%d", &data);
            addNodeInHead(&head, &tail, data);
            printf("Nó adicionado no início com sucesso!\n");
            break;

        case 2:
            printf("Digite o valor a adicionar no final: ");
            scanf("%d", &data);
            addNodeInTail(&tail, &head, data);
            printf("Nó adicionado no final com sucesso!\n");
            break;

        case 3:
            printf("Digite o valor do nó PRÓXIMO: ");
            scanf("%d", &data);
            node = findNode(head, data);
            if (node != NULL)
            {
                printf("Digite o valor a inserir: ");
                scanf("%d", &data);
                insertBefore(&head, node, data);
                printf("Nó inserido com sucesso!\n");
            }
            else
            {
                printf("Nó não encontrado!\n");
            }
            break;

        case 4:
            printf("Digite o valor do nó ANTERIOR: ");
            scanf("%d", &data);
            node = findNode(head, data);
            if (node != NULL)
            {
                printf("Digite o valor a inserir: ");
                scanf("%d", &data);
                insertAfter(&tail, node, data);
                printf("Nó inserido com sucesso!\n");
            }
            else
            {
                printf("Nó não encontrado!\n");
            }
            break;

        case 5:
            printf("Digite o valor antigo: ");
            scanf("%d", &oldData);
            printf("Digite o novo valor: ");
            scanf("%d", &newData);
            updateNode(head, oldData, newData);
            printf("Nó atualizado!\n");
            break;

        case 6:
            removeFromStart(&head);
            printf("Nó removido do início!\n");
            break;

        case 7:
            removeFromEnd(&tail);
            printf("Nó removido do final!\n");
            break;

        case 8:
            printf("Digite o valor do nó a remover: ");
            scanf("%d", &data);
            node = findNode(head, data);
            if (node != NULL)
            {
                removeGiveNode(&head, node);
                printf("Nó removido com sucesso!\n");
            }
            else
            {
                printf("Nó não encontrado!\n");
            }
            break;

        case 9:
            printf("Digite o valor a buscar: ");
            scanf("%d", &data);
            node = findNode(head, data);
            if (node != NULL)
            {
                printf("Nó encontrado com valor: %d\n", node->data);
            }
            else
            {
                printf("Nó não encontrado!\n");
            }
            break;

        case 10:
            if (head != NULL)
            {
                printf("A lista será ordenada...\n");
                bubbleSort(&head);
                printf("resultado: ");
                traverseForward(head);
            }
            else
            {
                printf("Não foi possivel ordenar a lista. Lista vazia!!.\n");
            }
            break;
        case 11:
            printf("Lista (início para fim): ");
            traverseForward(head);
            break;

        case 12:
            printf("Lista (fim para início): ");
            traverseBackward(tail);
            break;

        case 0:
            printf("Saindo do programa...\n");
            freeList(&head);
            watcher = 0;
            break;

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
    newNode->next_ptr = NULL;

    return newNode;
}

void addNodeInHead(Node **head, Node **tail, int data)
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
        *tail = newNode;
        return;
    }

    newNode->next_ptr = *head;
    (*head)->previous_ptr = newNode;
    (*head) = newNode;
}

void addNodeInTail(Node **tail, Node **head, int data)
{
    Node *newNode = initNode(data);

    if (newNode == NULL)
    {
        printf("\nFalha ao alocar memoria\n");
        return;
    }

    if (*tail == NULL)
    {
        *tail = newNode;
        *head = newNode;
        return;
    }

    newNode->previous_ptr = *tail;
    (*tail)->next_ptr = newNode;
    (*tail) = newNode;
}

void traverseForward(Node *head)
{
    if (head == NULL)
    {
        printf("\nA lista esta vazia.\n");
        return;
    }

    Node *temp = head;
    while (temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next_ptr;
    }
    printf("NULL\n");
}

void traverseBackward(Node *tail)
{
    if (tail == NULL)
    {
        printf("\nA lista esta vazia.\n");
        return;
    }

    Node *temp = tail;
    while (temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->previous_ptr;
    }
    printf("NULL\n");
}

Node *findNode(Node *head, int data)
{
    if (head == NULL)
    {
        printf("\nA lista esta vazia.\n");
        return NULL;
    }

    Node *temp = head;
    while (temp != NULL)
    {
        if (temp->data == data)
        {
            return temp;
        }
        temp = temp->next_ptr;
    }

    return NULL;
}

void insertAfter(Node **tail, Node *prevNode, int data)
{
    if (prevNode == NULL)
    {
        printf("\nO nó recebido não pode ser NULL\n");
        return;
    }

    Node *newNode = initNode(data);

    if (newNode == NULL)
    {
        printf("\nFalha ao alocar memoria\n");
        return;
    }

    if (prevNode->next_ptr != NULL)
    {
        prevNode->next_ptr->previous_ptr = newNode;
    }
    else
    {
        *tail = newNode;
    }

    newNode->next_ptr = prevNode->next_ptr;
    newNode->previous_ptr = prevNode;
    prevNode->next_ptr = newNode;
}

void insertBefore(Node **head, Node *nextNode, int data)
{
    if (nextNode == NULL)
    {
        printf("\nO nó recebido não pode ser NULL\n");
        return;
    }

    Node *newNode = initNode(data);

    if (newNode == NULL)
    {
        printf("\nFalha ao alocar memoria\n");
        return;
    }

    if (nextNode->previous_ptr != NULL)
    {
        nextNode->previous_ptr->next_ptr = newNode;
    }
    else
    {
        *head = newNode;
    }

    newNode->previous_ptr = nextNode->previous_ptr;
    newNode->next_ptr = nextNode;
    nextNode->previous_ptr = newNode;
}

void removeFromStart(Node **head)
{
    if (*head == NULL)
    {
        printf("\nA lista esta vazia.\n");
        return;
    }

    if ((*head)->next_ptr == NULL)
    {
        *head = NULL;

        free(*head);

        return;
    }

    Node *temp = *head;
    *head = (*head)->next_ptr;

    (*head)->previous_ptr = NULL;

    free(temp);
}

void removeFromEnd(Node **tail)
{
    if (*tail == NULL)
    {
        printf("\nA lista esta vazia.\n");
        return;
    }

    if ((*tail)->previous_ptr == NULL)
    {
        *tail = NULL;

        free(*tail);

        return;
    }

    Node *temp = (*tail);
    *tail = (*tail)->previous_ptr;

    (*tail)->next_ptr = NULL;

    free(temp);
}

void removeGiveNode(Node **head, Node *nodeToRemove)
{
    if (*head == NULL || nodeToRemove == NULL)
    {
        printf("\nA lista ou nó fornecido esta vazio.\n");
        return;
    }

    if (*head == nodeToRemove)
    {
        *head = nodeToRemove->next_ptr;
    }

    if (nodeToRemove->next_ptr != NULL)
    {
        nodeToRemove->next_ptr->previous_ptr = nodeToRemove->previous_ptr;
    }

    if (nodeToRemove->previous_ptr != NULL)
    {
        nodeToRemove->previous_ptr->next_ptr = nodeToRemove->next_ptr;
    }

    free(nodeToRemove);
}

void updateNode(Node *head, int oldData, int newData)
{
    if (head == NULL)
    {
        printf("\nNão foi possivel atualizar. A lista ou nó fornecido esta vazio.\n");
        return;
    }

    Node *node = findNode(head, oldData);
    if (node == NULL)
    {
        printf("\nNão foi possivel atualizar o nó com dado: %d\n", oldData);
        return;
    }

    node->data = newData;
}

void swap(Node *nodeA, Node *nodeB)
{
    if (nodeA == NULL || nodeB == NULL)
    {
        printf("\n O(s) nó(s) informados não podem ter valor NULL");
        return;
    }

    int temp = nodeA->data;
    nodeA->data = nodeB->data;
    nodeB->data = temp;
}

void bubbleSort(Node **head)
{
    if (*head == NULL)
    {
        printf("\nA lista esta vazia.\n");
        return;
    }

    int swapped;
    Node *ltpr, *ptrNav;

    ltpr = NULL;

    do
    {
        swapped = 0;
        ptrNav = *head;

        while (ptrNav->next_ptr != ltpr)
        {
            if (ptrNav->data > ptrNav->next_ptr->data)
            {
                swap(ptrNav, ptrNav->next_ptr);
                swapped = 1;
            }
            ptrNav = ptrNav->next_ptr;
        }
        ltpr = ptrNav;
    } while (swapped);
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
