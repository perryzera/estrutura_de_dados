#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Estrutura do no da arvore - representa um funcionario */
typedef struct No {
    int matricula;
    char nome[100];
    char cargo[60];
    float salario;
    struct No *left;   /* filho esquerdo (matricula menor) */
    struct No *right;  /* filho direito  (matricula maior) */
} No;

/* Cria e retorna um novo no com os dados do funcionario */
No* criarNo(int matricula, char *nome, char *cargo, float salario) {
    No *novo = (No*) malloc(sizeof(No));
    novo->matricula = matricula;
    strcpy(novo->nome,  nome);
    strcpy(novo->cargo, cargo);
    novo->salario = salario;
    novo->left  = NULL;
    novo->right = NULL;
    return novo;
}

/* Insere um funcionario na arvore usando a matricula como chave */
No* inserir(No *raiz, int matricula, char *nome, char *cargo, float salario) {
    /* Posicao vazia encontrada: insere o novo no aqui */
    if (raiz == NULL)
        return criarNo(matricula, nome, cargo, salario);

    if (matricula < raiz->matricula)
        raiz->left  = inserir(raiz->left,  matricula, nome, cargo, salario);
    else if (matricula > raiz->matricula)
        raiz->right = inserir(raiz->right, matricula, nome, cargo, salario);
    else
        printf("Matricula %d ja cadastrada.\n", matricula);

    return raiz;
}

/* Busca e retorna o no com a matricula informada, ou NULL se nao existir */
No* buscar(No *raiz, int matricula) {
    if (raiz == NULL)
        return NULL;
    if (matricula == raiz->matricula)
        return raiz;
    if (matricula < raiz->matricula)
        return buscar(raiz->left,  matricula);
    else
        return buscar(raiz->right, matricula);
}

/* Localiza o funcionario e permite alterar nome, cargo e salario */
void atualizar(No *raiz, int matricula) {
    No *alvo = buscar(raiz, matricula);

    if (alvo == NULL) {
        printf("Funcionario nao encontrado.\n");
        return;
    }

    char buf[100];
    float sal;

    printf("Novo nome  (Enter para manter): ");
    getchar();
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    if (strlen(buf) > 0) strcpy(alvo->nome, buf);

    printf("Novo cargo (Enter para manter): ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    if (strlen(buf) > 0) strcpy(alvo->cargo, buf);

    printf("Novo salario (0 para manter): ");
    scanf("%f", &sal);
    if (sal > 0) alvo->salario = sal;

    printf("Dados atualizados!\n");
}

/* Lista todos os funcionarios em ordem crescente de matricula (in-ordem) */
void listar(No *raiz) {
    if (raiz == NULL) return;
    listar(raiz->left);
    printf("Matricula: %d | Nome: %s | Cargo: %s | Salario: R$ %.2f\n",
           raiz->matricula, raiz->nome, raiz->cargo, raiz->salario);
    listar(raiz->right);
}

/* Libera toda a memoria da arvore ao encerrar o programa */
void liberar(No *raiz) {
    if (raiz == NULL) return;
    liberar(raiz->left);
    liberar(raiz->right);
    free(raiz);
}

int main() {
    No *raiz = NULL;
    int opcao, mat;
    char nome[100], cargo[60];
    float sal;

    do {
        printf("\n1. Inserir  2. Buscar  3. Atualizar  4. Listar  0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            printf("Matricula: "); scanf("%d", &mat);
            printf("Nome: ");      getchar(); fgets(nome,  sizeof(nome),  stdin); nome[strcspn(nome,   "\n")] = '\0';
            printf("Cargo: ");     fgets(cargo, sizeof(cargo), stdin);             cargo[strcspn(cargo, "\n")] = '\0';
            printf("Salario: ");   scanf("%f", &sal);
            raiz = inserir(raiz, mat, nome, cargo, sal);
            printf("Inserido com sucesso!\n");

        } else if (opcao == 2) {
            printf("Matricula: "); scanf("%d", &mat);
            No *f = buscar(raiz, mat);
            if (f) printf("Nome: %s | Cargo: %s | Salario: R$ %.2f\n", f->nome, f->cargo, f->salario);
            else   printf("Funcionario nao encontrado.\n");

        } else if (opcao == 3) {
            printf("Matricula: "); scanf("%d", &mat);
            atualizar(raiz, mat);

        } else if (opcao == 4) {
            printf("\n--- Funcionarios cadastrados ---\n");
            listar(raiz);
        }

    } while (opcao != 0);

    liberar(raiz);
    printf("Sistema encerrado.\n");
    return 0;
}