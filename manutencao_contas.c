#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_NOME       50
#define TOTAL_POSICOES 100
#define ARQUIVO        "contas.dat"

typedef struct {
    int   ativo;
    int   numero_conta;
    char  nome[MAX_NOME];
    float saldo;
} Cliente;

int lerInteiro(int *destino) {
    int ok = scanf("%d", destino);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    return ok == 1;
}

int lerFloat(float *destino) {
    int ok = scanf("%f", destino);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    return ok == 1;
}

void lerNome(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) != NULL) {
        destino[strcspn(destino, "\n")] = '\0';
    } else {
        strcpy(destino, "Sem Nome");
    }
}

void inicializarArquivo(void) {
    FILE *teste = fopen(ARQUIVO, "rb");
    if (teste != NULL) {
        fclose(teste);
        return;
    }

    FILE *arquivo = fopen(ARQUIVO, "wb");
    if (arquivo == NULL) {
        printf("Erro ao criar o arquivo \"%s\"!\n", ARQUIVO);
        exit(1);
    }

    Cliente vazio;
    vazio.ativo = 0;
    vazio.numero_conta = 0;
    vazio.nome[0] = '\0';
    vazio.saldo = 0.0f;

    for (int i = 0; i < TOTAL_POSICOES; i++) {
        fwrite(&vazio, sizeof(Cliente), 1, arquivo);
    }

    fclose(arquivo);
    printf("Arquivo \"%s\" criado com %d posições disponíveis.\n", ARQUIVO, TOTAL_POSICOES);
}

FILE *abrirArquivo(void) {
    inicializarArquivo();
    FILE *arquivo = fopen(ARQUIVO, "rb+");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo \"%s\"!\n", ARQUIVO);
        exit(1);
    }
    return arquivo;
}

void cadastrarCliente(FILE *arquivo) {
    int posicao;
    printf("\n--- Cadastrar cliente ---\n");
    printf("Informe a posição (1 a %d): ", TOTAL_POSICOES);
    if (!lerInteiro(&posicao) || posicao < 1 || posicao > TOTAL_POSICOES) {
        printf("Posição inválida!\n");
        return;
    }

    int indice = posicao - 1;

    fseek(arquivo, (long)indice * sizeof(Cliente), SEEK_SET);

    Cliente existente;
    if (fread(&existente, sizeof(Cliente), 1, arquivo) == 1 && existente.ativo) {
        printf("A posição %d já está ocupada pela conta %d (%s).\n",
               posicao, existente.numero_conta, existente.nome);
        printf("Deseja sobrescrever? (1 - Sim / 0 - Não): ");
        int opcao;
        if (!lerInteiro(&opcao) || opcao != 1) {
            printf("Cadastro cancelado.\n");
            return;
        }
    }

    Cliente novo;
    novo.ativo = 1;

    printf("Digite o número da conta: ");
    if (!lerInteiro(&novo.numero_conta)) {
        printf("Número de conta inválido!\n");
        return;
    }

    printf("Digite o nome do cliente: ");
    lerNome(novo.nome, sizeof(novo.nome));

    printf("Digite o saldo da conta: ");
    if (!lerFloat(&novo.saldo)) {
        printf("Saldo inválido!\n");
        return;
    }

    fseek(arquivo, (long)indice * sizeof(Cliente), SEEK_SET);
    if (fwrite(&novo, sizeof(Cliente), 1, arquivo) == 1) {
        fflush(arquivo);
        printf("Cliente cadastrado na posição %d com sucesso!\n", posicao);
    } else {
        printf("Erro ao gravar o cliente!\n");
    }
}

void consultarCliente(FILE *arquivo) {
    int conta;
    printf("\n--- Consultar cliente ---\n");
    printf("Digite o número da conta: ");
    if (!lerInteiro(&conta)) {
        printf("Número inválido!\n");
        return;
    }

    rewind(arquivo);

    Cliente c;
    int posicao = 0;
    while (fread(&c, sizeof(Cliente), 1, arquivo) == 1) {
        posicao++;
        if (c.ativo && c.numero_conta == conta) {
            printf("Encontrado na posição %d:\n", posicao);
            printf("  Conta: %d | Nome: %s | Saldo: R$ %.2f\n",
                   c.numero_conta, c.nome, c.saldo);
            return;
        }
    }

    printf("Conta %d não encontrada.\n", conta);
}

void atualizarSaldo(FILE *arquivo) {
    int conta;
    printf("\n--- Atualizar saldo ---\n");
    printf("Digite o número da conta: ");
    if (!lerInteiro(&conta)) {
        printf("Número inválido!\n");
        return;
    }

    rewind(arquivo);

    Cliente c;
    int indice = 0;
    while (fread(&c, sizeof(Cliente), 1, arquivo) == 1) {
        if (c.ativo && c.numero_conta == conta) {
            printf("Saldo atual: R$ %.2f\n", c.saldo);
            printf("Digite o novo saldo: ");
            if (!lerFloat(&c.saldo)) {
                printf("Saldo inválido!\n");
                return;
            }
            fseek(arquivo, (long)indice * sizeof(Cliente), SEEK_SET);
            if (fwrite(&c, sizeof(Cliente), 1, arquivo) == 1) {
                fflush(arquivo);
                printf("Saldo atualizado com sucesso!\n");
            } else {
                printf("Erro ao atualizar o saldo!\n");
            }
            return;
        }
        indice++;
    }

    printf("Conta %d não encontrada.\n", conta);
}

void encerrarConta(FILE *arquivo) {
    int conta;
    printf("\n--- Encerrar conta ---\n");
    printf("Digite o número da conta: ");
    if (!lerInteiro(&conta)) {
        printf("Número inválido!\n");
        return;
    }

    rewind(arquivo);

    Cliente c;
    int indice = 0;
    while (fread(&c, sizeof(Cliente), 1, arquivo) == 1) {
        if (c.ativo && c.numero_conta == conta) {
            c.ativo = 0;
            fseek(arquivo, (long)indice * sizeof(Cliente), SEEK_SET);
            if (fwrite(&c, sizeof(Cliente), 1, arquivo) == 1) {
                fflush(arquivo);
                printf("Conta %d encerrada com sucesso. Posição %d liberada.\n",
                       conta, indice + 1);
            } else {
                printf("Erro ao encerrar a conta!\n");
            }
            return;
        }
        indice++;
    }

    printf("Conta %d não encontrada.\n", conta);
}

void listarClientes(FILE *arquivo) {
    rewind(arquivo);

    Cliente c;
    int posicao = 0;
    int encontrados = 0;

    printf("\n=== LISTA DE CLIENTES ===\n");
    while (fread(&c, sizeof(Cliente), 1, arquivo) == 1) {
        posicao++;
        if (c.ativo) {
            printf("Pos %3d | Conta: %-6d | Nome: %-20s | Saldo: R$ %.2f\n",
                   posicao, c.numero_conta, c.nome, c.saldo);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("(Nenhum cliente cadastrado.)\n");
    }
    printf("=========================\n");
}

int main(void) {
    SetConsoleOutputCP(CP_UTF8);

    FILE *arquivo = abrirArquivo();
    int opcao;

    do {
        printf("\n========= MENU =========\n");
        printf("1 - Cadastrar novo cliente (posição específica)\n");
        printf("2 - Consultar cliente pelo número da conta\n");
        printf("3 - Atualizar saldo de um cliente\n");
        printf("4 - Encerrar conta (remover cliente)\n");
        printf("5 - Listar todos os clientes\n");
        printf("6 - Repetir listagem do início (rewind)\n");
        printf("7 - Encerrar programa\n");
        printf("========================\n");
        printf("Escolha uma opção: ");

        if (!lerInteiro(&opcao)) {
            printf("Opção inválida!\n");
            continue;
        }

        switch (opcao) {
            case 1: cadastrarCliente(arquivo); break;
            case 2: consultarCliente(arquivo); break;
            case 3: atualizarSaldo(arquivo);   break;
            case 4: encerrarConta(arquivo);    break;
            case 5: listarClientes(arquivo);   break;
            case 6:
                printf("\n(Reiniciando a leitura do arquivo com rewind...)\n");
                rewind(arquivo);
                listarClientes(arquivo);
                break;
            case 7: printf("\nEncerrando o programa. Até logo!\n"); break;
            default: printf("Opção inexistente. Tente novamente.\n"); break;
        }
    } while (opcao != 7);

    fclose(arquivo);
    return 0;
}
