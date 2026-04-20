#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define DELIMITER NULL

typedef struct Node
{
    int data;
    struct Node *left_ptr;
    struct Node *right_ptr;
} Node;

Node *initNode(int data);
void insertNode(Node **root, int data);
Node *getPredecessor(Node *curr);
void deleteNode(Node **root, int data);
int getDepth(Node *root, int targeNode);
int getHeight(Node *root);
int getTotalNodes(Node *root);
void showTree(Node *root);
void freeTree(Node **root);

int main(int argc, char const *argv[])
{
    Node *root = NULL;
    int option, value, targetNode;
    int running = 1;

    printf("========================================\n");
    printf("SISTEMA DE ARVORE BINARIA DE BUSCA (BST)\n");
    printf("========================================\n\n");

    while (running)
    {
        printf("\n========== MENU ==========\n");
        printf("1. Inserir elemento\n");
        printf("2. Deletar elemento\n");
        printf("3. Exibir arvore (level-order)\n");
        printf("4. Ver caracteristicas da arvore\n");
        printf("5. Encontrar profundidade de um no\n");
        printf("6. Sair\n");
        printf("==========================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &option);

        switch (option)
        {
        case 1:
            printf("Digite o valor a inserir: ");
            scanf("%d", &value);
            insertNode(&root, value);
            printf("Elemento %d inserido com sucesso!\n", value);
            break;

        case 2:
            printf("Digite o valor a deletar: ");
            scanf("%d", &value);
            deleteNode(&root, value);
            printf("Elemento %d deletado com sucesso!\n", value);
            break;

        case 3:
            showTree(root);
            break;

        case 4:
        {
            if (root == NULL)
            {
                printf("Arvore vazia! Nenhuma caracteristica a exibir.\n");
            }
            else
            {
                int totalNodes = getTotalNodes(root);
                int height = getHeight(root);

                printf("\n===== Caracteristicas da Arvore =====\n");
                printf("Total de nos: %d\n", totalNodes);
                printf("Altura da arvore: %d\n", height);
                printf("=====================================\n\n");
            }
            break;
        }

        case 5:
            if (root == NULL)
            {
                printf("Arvore vazia!\n");
            }
            else
            {
                printf("Digite o valor do no: ");
                scanf("%d", &targetNode);
                int depth = getDepth(root, targetNode);

                if (depth == -1)
                {
                    printf("No com valor %d nao encontrado na arvore!\n", targetNode);
                }
                else
                {
                    printf("Profundidade do no %d: %d\n", targetNode, depth);
                }
            }
            break;

        case 6:
            printf("Limpando a arvore e encerrando...\n");
            freeTree(&root);
            running = 0;
            break;

        default:
            printf("Opcao invalida! Tente novamente.\n");
        }
    }

    printf("Programa finalizado!\n");
    return 0;
}

Node *initNode(int data)
{
    Node *newNode_ptr = (Node *)malloc(sizeof(Node));

    if (newNode_ptr == NULL)
    {
        return NULL;
    }

    newNode_ptr->data = data;
    newNode_ptr->left_ptr = NULL;
    newNode_ptr->right_ptr = NULL;

    return newNode_ptr;
}

void insertNode(Node **root, int data)
{
    if (*root == NULL)
    {
        *root = initNode(data);
        return;
    }

    if ((*root)->data == data)
    {
        return;
    }

    if ((*root)->data > data)
    {
        insertNode(&((*root)->left_ptr), data);
    }
    else if ((*root)->data < data)
    {
        insertNode(&((*root)->right_ptr), data);
    }
}

Node *getPredecessor(Node *curr)
{
    Node *temp = curr->left_ptr;

    while (temp != NULL && temp->right_ptr != NULL)
    {
        temp = temp->right_ptr;
    }

    return temp;
}

void deleteNode(Node **root, int data)
{
    if (*root == NULL)
    {
        return;
    }

    if ((*root)->data > data)
    {
        deleteNode(&((*root)->left_ptr), data);
    }
    else if ((*root)->data < data)
    {
        deleteNode(&((*root)->right_ptr), data);
    }
    else
    {
        if ((*root)->left_ptr == NULL)
        {
            Node *temp = (*root)->right_ptr;
            free(*root);
            *root = temp;
            return;
        }
        if ((*root)->right_ptr == NULL)
        {
            Node *temp = (*root)->left_ptr;
            free(*root);
            *root = temp;
            return;
        }

        Node *pred = getPredecessor(*root);
        (*root)->data = pred->data;
        deleteNode(&(*root)->left_ptr, pred->data);
        return;
    }
}

int getDepth(Node *root, int targeNode)
{
    if (root == NULL)
    {
        return -1;
    }

    int aux = -1;

    if (root->data == targeNode || (aux = getDepth(root->left_ptr, targeNode)) >= 0 || (aux = getDepth(root->right_ptr, targeNode)) >= 0)
    {
        return aux + 1;
    }

    return aux;
}

int getHeight(Node *root)
{
    if (root == NULL)
    {
        return -1;
    }

    int heightLeft = getHeight(root->left_ptr);
    int heightRight = getHeight(root->right_ptr);

    return (heightLeft > heightRight ? heightLeft : heightRight) + 1;
}

int getTotalNodes(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }

    return (getTotalNodes(root->left_ptr) + getTotalNodes(root->right_ptr)) + 1;
}

void freeTree(Node **root)
{
    if ((*root) == NULL)
    {
        return;
    }

    if ((*root)->left_ptr != NULL)
    {
        freeTree(&((*root)->left_ptr));
    }

    if ((*root)->right_ptr != NULL)
    {
        freeTree(&((*root)->right_ptr));
    }

    free(*root);
    *root = NULL;
}

void showTree(Node *root)
{
    if (root == NULL)
    {
        printf("Arvore vazia!\n");
        return;
    }

    printf("\n===== Impressao por Niveis (Level-Order) =====\n");

    // Array temporário para armazenar nós de cada nível
    Node **currentLevel = (Node **)malloc(sizeof(Node *) * getTotalNodes(root));
    Node **nextLevel = (Node **)malloc(sizeof(Node *) * getTotalNodes(root));

    int currentCount = 1;
    int nextCount = 0;
    int level = 0;

    currentLevel[0] = root;

    while (currentCount > 0)
    {
        printf("Nivel %d: ", level);

        nextCount = 0;

        // Processa todos os nós do nível atual
        for (int i = 0; i < currentCount; i++)
        {
            Node *curr = currentLevel[i];
            printf("%d ", curr->data);

            // Adiciona filhos ao próximo nível
            if (curr->left_ptr != NULL)
            {
                nextLevel[nextCount++] = curr->left_ptr;
            }
            if (curr->right_ptr != NULL)
            {
                nextLevel[nextCount++] = curr->right_ptr;
            }
        }

        printf("\n");

        // Troca os arrays
        Node **temp = currentLevel;
        currentLevel = nextLevel;
        nextLevel = temp;

        currentCount = nextCount;
        level++;
    }

    printf("============================================\n\n");

    free(currentLevel);
    free(nextLevel);
}