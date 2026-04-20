#include <stdio.h>

#define MAX_SIZE 100

typedef struct stack
{
    int stack[MAX_SIZE];
    int top;
} Stack;

void initialize(Stack *stack);
int pop(Stack *stack);
void push(Stack *stack, int data);
int peek(Stack *stack);
void showStack(Stack *stack);

int main(int argc, char const *argv[])
{
    Stack stack;
    initialize(&stack);

    int choice, value;

    while (1)
    {
        printf("\n========== MENU DA PILHA ==========\n");
        printf("1. Inserir elemento (PUSH)\n");
        printf("2. Remover elemento (POP)\n");
        printf("3. Ver topo (PEEK)\n");
        printf("4. Mostrar pilha\n");
        printf("5. Sair\n");
        printf("==================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Digite o valor a inserir: ");
            scanf("%d", &value);
            push(&stack, value);
            printf("Elemento %d inserido com sucesso!\n", value);
            break;

        case 2:
        {
            int removed = pop(&stack);
            if (removed != -1)
                printf("Elemento removido: %d\n", removed);
            break;
        }

        case 3:
        {
            int top_value = peek(&stack);
            if (top_value != -1)
                printf("Topo da pilha: %d\n", top_value);
            break;
        }

        case 4:
            printf("\n--- Conteudo da pilha ---\n");
            showStack(&stack);
            printf("--- Fim da pilha ---\n\n");
            break;

        case 5:
            printf("Encerrando programa...\n");
            return 0;

        default:
            printf("Opcao invalida! Tente novamente.\n");
            break;
        }
    }

    return 0;
}

void initialize(Stack *stack)
{
    stack->top = -1;
}

void push(Stack *stack, int data)
{
    if (stack->top == MAX_SIZE - 1)
    {
        printf("A pilha ja está cheia\n");
        return;
    }

    stack->stack[++stack->top] = data;
}

int pop(Stack *stack)
{
    if (stack->top == -1)
    {
        printf("A pilha está vazia!!!.\n");
        return -1;
    }

    return stack->stack[stack->top--];
}

int peek(Stack *stack)
{
    if (stack->top == -1)
    {
        printf("A pilha está vazia!!!.\n");
        return -1;
    }

    return stack->stack[stack->top];
}

void showStack(Stack *stack)
{
    if (stack->top == -1)
    {
        printf("A pilha está vazia!!!.\n");
        return;
    }

    for (int i = stack->top; i >= 0; i--)
    {
        printf("| %d |\n", stack->stack[i]);
    }
}