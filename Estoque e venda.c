#include <stdio.h>
#include <string.h>

#define TAMANHO_ESTOQUE 100

typedef struct {
    int codigo;
    char nome[50];
    float preco;
    int quantidade;
} Produto;

Produto estoque[TAMANHO_ESTOQUE];
int totalProdutos = 0;

void inicializarEstoque() {
    totalProdutos = 0;
}

void exibirEstoque() {
    printf("Estoque Atual:\n");
    printf("Codigo\tNome\t\tPreco\t\tQuantidade\n");
    for (int i = 0; i < totalProdutos; i++) {
        printf("%d\t%s\t\t%.2f\t\t%d\n", estoque[i].codigo, estoque[i].nome, estoque[i].preco, estoque[i].quantidade);
    }
}

void adicionarProduto() {
    if (totalProdutos >= TAMANHO_ESTOQUE) {
        printf("Estoque cheio! Nao é possivel adicionar mais produtos.\n");
        return;
    }

    Produto novoProduto;
    novoProduto.codigo = totalProdutos + 1;
    printf("Digite o nome do produto: ");
    scanf(" %[^\n]s", novoProduto.nome);
    printf("Digite o preco do produto: ");
    scanf("%f", &novoProduto.preco);
    printf("Digite a quantidade em estoque: ");
    scanf("%d", &novoProduto.quantidade);

    estoque[totalProdutos] = novoProduto;
    totalProdutos++;
    printf("Produto adicionado com sucesso!\n");
}

float realizarCompra(int codigo, int quantidade) {
    for (int i = 0; i < totalProdutos; i++) {
        if (estoque[i].codigo == codigo) {
            if (estoque[i].quantidade >= quantidade) {
                estoque[i].quantidade -= quantidade;
                return estoque[i].preco * quantidade;
            } else {
                printf("Quantidade insuficiente em estoque para o produto %s.\n", estoque[i].nome);
                return 0;
            }
        }
    }
    printf("Produto nao encontrado!\n");
    return 0;
}

void menu() {
    int opcao;
    do {
        printf("\nMenu Principal:\n");
        printf("1. Exibir Estoque\n");
        printf("2. Adicionar Produto\n");
        printf("3. Realizar Compra\n");
        printf("4. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao) {
            case 1:
                exibirEstoque();
                break;
            case 2:
                adicionarProduto();
                break;
            case 3: {
                int codigo, quantidade;
                printf("Digite o codigo do produto que deseja comprar: ");
                scanf("%d", &codigo);
                printf("Digite a quantidade que deseja comprar: ");
                scanf("%d", &quantidade);
                float totalParcial = realizarCompra(codigo, quantidade);
                if (totalParcial > 0) {
                    printf("Compra realizada com sucesso! Total: R$ %.2f\n", totalParcial);
                }
                break;
            }
            case 4:
                printf("Saindo do sistema...\n");
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 4);
}

int main() {
    inicializarEstoque();
    menu();
    return 0;
}
