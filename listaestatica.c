#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUTOS 100

typedef struct
{
    int codigo;
    char nome[30];
    float preco;
} Produto;

Produto lista_produtos[MAX_PRODUTOS];
int total_produtos = 0;

void exibir_menu()
{
    printf("\n--- Sistema de Gerenciamento de Produtos ---\n");
    printf("1. Inserir Produto\n");
    printf("2. Exibir Produtos\n");
    printf("3. Remover Produto\n");
    printf("0. Sair\n");
    printf("Escolha uma opcao: ");
}

void inserir_produto()
{

    if (total_produtos >= MAX_PRODUTOS)
    {
        printf("\nERRO: Lista de produtos cheia. Nao e possivel inserir mais itens.\n");
        return;
    }

    Produto novo;

    printf("\n--- Inserir Novo Produto ---\n");
    printf("Codigo (int): ");
    fflush(stdin);
    if (scanf("%d", &novo.codigo) != 1)
    {
        printf("ERRO: Entrada invalida para codigo.\n");
        while (getchar() != '\n')
            ;
        return;
    }

    printf("Nome (max 29 caracteres): ");
    fflush(stdin);
    fgets(novo.nome, 30, stdin);
    if (novo.nome[strlen(novo.nome) - 1] == '\n')
    {
        novo.nome[strlen(novo.nome) - 1] = '\0';
    }

    printf("Preco (float): ");
    fflush(stdin);
    if (scanf("%f", &novo.preco) != 1)
    {
        printf("ERRO: Entrada invalida para preco.\n");
        while (getchar() != '\n')
            ;
        return;
    }
    lista_produtos[total_produtos] = novo;
    total_produtos++; 
    printf("\nProduto '%s' inserido com sucesso na posicao %d.\n", novo.nome, total_produtos - 1);
}

void exibir_produtos()
{
    if (total_produtos == 0)
    {
        printf("\nA lista de produtos esta vazia.\n");
        return;
    }

    printf("\n--- Produtos Cadastrados (%d Itens) ---\n", total_produtos);
    printf("Posicao | Codigo | Nome                          | Preco\n");
    printf("--------|--------|-------------------------------|---------\n");

    for (int i = 0; i < total_produtos; i++)
    {
        printf("%7d | %6d | %-29s | R$ %.2f\n",
               i,
               lista_produtos[i].codigo,
               lista_produtos[i].nome,
               lista_produtos[i].preco);
    }
    printf("-----------------------------------------------------------\n");
}

void remover_produto()
{
    if (total_produtos == 0)
    {
        printf("\nA lista de produtos esta vazia. Nada a remover.\n");
        return;
    }

    int codigo_remover;
    printf("\n--- Remover Produto ---\n");
    printf("Digite o codigo do produto a ser removido: ");
    if (scanf("%d", &codigo_remover) != 1)
    {
        printf("ERRO: Entrada invalida.\n");
        while (getchar() != '\n')
            ;
        return;
    }

    int indice_encontrado = -1;

    for (int i = 0; i < total_produtos; i++)
    {
        if (lista_produtos[i].codigo == codigo_remover)
        {
            indice_encontrado = i;
            break;
        }
    }

    if (indice_encontrado == -1)
    {
        printf("\nERRO: Produto com codigo %d nao encontrado.\n", codigo_remover);
        return;
    }
    printf("\nProduto '%s' (Codigo: %d) removido com sucesso.\n",
           lista_produtos[indice_encontrado].nome, codigo_remover);

    for (int i = indice_encontrado; i < total_produtos - 1; i++)
    {
        lista_produtos[i] = lista_produtos[i + 1];
    }

    total_produtos--;
}

int main()
{
    int opcao;

    do
    {
        exibir_menu();

        if (scanf("%d", &opcao) != 1)
        {
            printf("\nOpcao invalida! Digite um numero.\n");
            while (getchar() != '\n')
                ;
            opcao = -1;
            continue;
        }

        switch (opcao)
        {
        case 1:
            inserir_produto();
            break;
        case 2:
            exibir_produtos();
            break;
        case 3:
            remover_produto();
            break;
        case 0:
            printf("\nSaindo do programa. Ate mais!\n");
            break;
        default:
            printf("\nOpcao invalida! Por favor, escolha uma das opcoes do menu.\n");
        }
    } while (opcao != 0);

    return 0;
}
