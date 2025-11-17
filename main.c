#include <stdio.h>
#include <string.h>

#define MAX_CLIENTES 100
#define MAX_SERVICOS 200
#define MAX_PECAS 200

typedef struct {
    char nome[50];
    char telefone[20];
    char email[50];
} Cliente;

typedef struct {
    char clienteNome[50];
    char descricao[200];
    char status[30];
    float valor;
} Servico;

typedef struct {
    char nome[50];
    int quantidade;
    float custo;
} Peca;

Cliente clientes[MAX_CLIENTES];
Servico servicos[MAX_SERVICOS];
Peca pecas[MAX_PECAS];

int totalClientes = 0;
int totalServicos = 0;
int totalPecas = 0;

// -------- SALVAR E CARREGAR ----------
void salvarClientes() {
    FILE *f = fopen("clientes.txt", "w");
    int i;
    for(i = 0; i < totalClientes; i++){
        fprintf(f, "%s;%s;%s\n", clientes[i].nome, clientes[i].telefone, clientes[i].email);
    }
    fclose(f);
}

void carregarClientes() {
    FILE *f = fopen("clientes.txt", "r");
    if(!f) return;
    while(fscanf(f, "%49[^;];%19[^;];%49[^\n]\n",
        clientes[totalClientes].nome,
        clientes[totalClientes].telefone,
        clientes[totalClientes].email) == 3)
    {
        totalClientes++;
    }
    fclose(f);
}

void salvarServicos() {
    FILE *f = fopen("servicos.txt", "w");
    int i;
    for(i = 0; i < totalServicos; i++){
        fprintf(f, "%s;%s;%s;%.2f\n",
            servicos[i].clienteNome,
            servicos[i].descricao,
            servicos[i].status,
            servicos[i].valor);
    }
    fclose(f);
}

void carregarServicos() {
    FILE *f = fopen("servicos.txt", "r");
    if(!f) return;
    while(fscanf(f, "%49[^;];%199[^;];%29[^;];%f\n",
        servicos[totalServicos].clienteNome,
        servicos[totalServicos].descricao,
        servicos[totalServicos].status,
        &servicos[totalServicos].valor) == 4)
    {
        totalServicos++;
    }
    fclose(f);
}

void salvarPecas() {
    FILE *f = fopen("pecas.txt", "w");
    int i;
    for(i = 0; i < totalPecas; i++){
        fprintf(f, "%s;%d;%.2f\n",
            pecas[i].nome, pecas[i].quantidade, pecas[i].custo);
    }
    fclose(f);
}

void carregarPecas() {
    FILE *f = fopen("pecas.txt", "r");
    if(!f) return;
    while(fscanf(f, "%49[^;];%d;%f\n",
        pecas[totalPecas].nome,
        &pecas[totalPecas].quantidade,
        &pecas[totalPecas].custo) == 3)
    {
        totalPecas++;
    }
    fclose(f);
}

// ---------------- CLIENTES ----------------
void cadastrarCliente() {
    if(totalClientes >= MAX_CLIENTES){
        printf("Limite de clientes atingido.\n");
        return;
    }

    printf("Nome: ");
    fflush(stdin); gets(clientes[totalClientes].nome);

    printf("Telefone: ");
    fflush(stdin); gets(clientes[totalClientes].telefone);

    printf("Email: ");
    fflush(stdin); gets(clientes[totalClientes].email);

    totalClientes++;
    salvarClientes();
    printf("Cliente cadastrado!\n");
}

void listarClientes() {
    int i;
    for(i = 0; i < totalClientes; i++){
        printf("\nCliente %d\nNome: %s\nTelefone: %s\nEmail: %s\n",
            i+1, clientes[i].nome, clientes[i].telefone, clientes[i].email);
    }
}

void buscarCliente() {
    char nome[50];
    int i;
    printf("Nome para buscar: ");
    fflush(stdin); gets(nome);

    for(i = 0; i < totalClientes; i++){
        if(strcmp(clientes[i].nome, nome) == 0){
            printf("\nEncontrado:\nNome: %s\nTelefone: %s\nEmail: %s\n",
                clientes[i].nome, clientes[i].telefone, clientes[i].email);
            return;
        }
    }

    printf("Cliente nao encontrado.\n");
}

void removerCliente() {
    char nome[50];
    int i, j;

    printf("Nome do cliente a remover: ");
    fflush(stdin); gets(nome);

    for(i = 0; i < totalClientes; i++){
        if(strcmp(clientes[i].nome, nome) == 0){

            for(j = i; j < totalClientes - 1; j++){
                clientes[j] = clientes[j + 1];
            }

            totalClientes--;
            salvarClientes();
            printf("Cliente removido!\n");
            return;
        }
    }

    printf("Cliente nao encontrado.\n");
}

// ---------------- SERVIÇOS ----------------
void registrarServico() {
    char nome[50];
    int i;

    printf("Nome do cliente: ");
    fflush(stdin); gets(nome);

    for(i = 0; i < totalClientes; i++){
        if(strcmp(clientes[i].nome, nome) == 0){

            strcpy(servicos[totalServicos].clienteNome, nome);

            printf("Descricao: ");
            fflush(stdin); gets(servicos[totalServicos].descricao);

            printf("Valor: ");
            scanf("%f", &servicos[totalServicos].valor);

            strcpy(servicos[totalServicos].status, "Na bancada");

            totalServicos++;
            salvarServicos();
            printf("Servico registrado!\n");
            return;
        }
    }

    printf("Cliente nao encontrado.\n");
}

void atualizarStatusServico() {
    char nome[50];
    int i, opc;

    printf("Nome do cliente: ");
    fflush(stdin); gets(nome);

    for(i = 0; i < totalServicos; i++){
        if(strcmp(servicos[i].clienteNome, nome) == 0){

            printf("\nEscolha o novo status:\n");
            printf("1 - Na bancada\n");
            printf("2 - Aguardando peca\n");
            printf("3 - Pronto para retirada\n");
            printf("4 - Entregue\n");
            scanf("%d", &opc);

            switch(opc){
                case 1: strcpy(servicos[i].status, "Na bancada"); break;
                case 2: strcpy(servicos[i].status, "Aguardando peca"); break;
                case 3: strcpy(servicos[i].status, "Pronto para retirada"); break;
                case 4: strcpy(servicos[i].status, "Entregue"); break;
                default: printf("Opcao invalida.\n"); return;
            }

            salvarServicos();
            printf("Status atualizado!\n");
            return;
        }
    }

    printf("Servico nao encontrado.\n");
}

void listarServicos() {
    int i;
    for(i = 0; i < totalServicos; i++){
        printf("\nServico %d\nCliente: %s\nDescricao: %s\nValor: %.2f\nStatus: %s\n",
            i+1,
            servicos[i].clienteNome,
            servicos[i].descricao,
            servicos[i].valor,
            servicos[i].status);
    }
}

void removerServico() {
    char nome[50];
    int i, j;

    printf("Nome do cliente do servico a remover: ");
    fflush(stdin); gets(nome);

    for(i = 0; i < totalServicos; i++){
        if(strcmp(servicos[i].clienteNome, nome) == 0){

            for(j = i; j < totalServicos - 1; j++){
                servicos[j] = servicos[j + 1];
            }

            totalServicos--;
            salvarServicos();
            printf("Servico removido.\n");
            return;
        }
    }

    printf("Servico nao encontrado.\n");
}

// ---------------- PEÇAS ----------------
void cadastrarPeca() {
    printf("Nome da peca: ");
    fflush(stdin); gets(pecas[totalPecas].nome);

    printf("Quantidade: ");
    scanf("%d", &pecas[totalPecas].quantidade);

    printf("Custo: ");
    scanf("%f", &pecas[totalPecas].custo);

    totalPecas++;
    salvarPecas();
    printf("Peca cadastrada!\n");
}

void listarPecas() {
    int i;
    for(i = 0; i < totalPecas; i++){
        printf("\nPeca %d\nNome: %s\nQtd: %d\nCusto: %.2f\n",
            i+1,
            pecas[i].nome,
            pecas[i].quantidade,
            pecas[i].custo);
    }
}

void removerPeca() {
    char nome[50];
    int i, j;

    printf("Nome da peca a remover: ");
    fflush(stdin); gets(nome);

    for(i = 0; i < totalPecas; i++){
        if(strcmp(pecas[i].nome, nome) == 0){

            for(j = i; j < totalPecas - 1; j++){
                pecas[j] = pecas[j + 1];
            }

            totalPecas--;
            salvarPecas();
            printf("Peca removida.\n");
            return;
        }
    }

    printf("Peca nao encontrada.\n");
}

// ---------------- RELATÓRIOS ----------------
void relatorioProntos() {
    int i;
    printf("\nServicos prontos para retirada:\n");
    for(i = 0; i < totalServicos; i++){
        if(strcmp(servicos[i].status, "Pronto para retirada") == 0){
            printf("Cliente: %s | Problema: %s | Valor: %.2f\n",
                servicos[i].clienteNome,
                servicos[i].descricao,
                servicos[i].valor);
        }
    }
}

void relatorioEstoqueBaixo() {
    int i;
    printf("\nPecas com estoque baixo (<5):\n");
    for(i = 0; i < totalPecas; i++){
        if(pecas[i].quantidade < 5){
            printf("Peca: %s | Quantidade: %d\n",
                pecas[i].nome,
                pecas[i].quantidade);
        }
    }
}

// ---------------- MENU ----------------
int main() {
    int opc;

    carregarClientes();
    carregarServicos();
    carregarPecas();

    do {
        printf("\n=== SISTEMA DE OFICINA ===\n");
        printf("1 - Cadastrar cliente\n");
        printf("2 - Listar clientes\n");
        printf("3 - Buscar cliente\n");
        printf("4 - Remover cliente\n");
        printf("5 - Registrar servico\n");
        printf("6 - Atualizar status\n");
        printf("7 - Listar servicos\n");
        printf("8 - Remover servico\n");
        printf("9 - Cadastrar peca\n");
        printf("10 - Listar pecas\n");
        printf("11 - Remover peca\n");
        printf("12 - Relatorio (Pronto para retirada)\n");
        printf("13 - Relatorio (Estoque baixo)\n");
        printf("0 - Sair\n");
        scanf("%d", &opc);

        switch(opc){
            case 1: cadastrarCliente(); break;
            case 2: listarClientes(); break;
            case 3: buscarCliente(); break;
            case 4: removerCliente(); break;
            case 5: registrarServico(); break;
            case 6: atualizarStatusServico(); break;
            case 7: listarServicos(); break;
            case 8: removerServico(); break;
            case 9: cadastrarPeca(); break;
            case 10: listarPecas(); break;
            case 11: removerPeca(); break;
            case 12: relatorioProntos(); break;
            case 13: relatorioEstoqueBaixo(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opcao invalida.\n");
        }

    } while(opc != 0);

    return 0;
}