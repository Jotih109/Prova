#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define ARQ "funcionarios.txt"

typedef struct {
    char cpf[20];
    char nome[50];
    char sobrenome[50];
    int ano;
    float salario;
} Funcionario;

void inserir(Funcionario v[], int *n) {
    if (*n >= MAX) return;

    printf("CPF: ");
    fgets(v[*n].cpf, 20, stdin); v[*n].cpf[strcspn(v[*n].cpf,"\n")] = 0;

    printf("Nome: ");
    fgets(v[*n].nome, 50, stdin); v[*n].nome[strcspn(v[*n].nome,"\n")] = 0;

    printf("Sobrenome: ");
    fgets(v[*n].sobrenome, 50, stdin); v[*n].sobrenome[strcspn(v[*n].sobrenome,"\n")] = 0;

    printf("Ano: ");
    scanf("%d", &v[*n].ano); getchar();

    printf("Salario: ");
    scanf("%f", &v[*n].salario); getchar();

    (*n)++;
}

void salvar(Funcionario v[], int n) {
    FILE *fp = fopen(ARQ, "w");
    for (int i = 0; i < n; i++)
        fprintf(fp, "%s;%s;%s;%d;%.2f\n",
            v[i].cpf, v[i].nome, v[i].sobrenome, v[i].ano, v[i].salario);
    fclose(fp);
}

void ler(Funcionario v[], int *n) {
    FILE *fp = fopen(ARQ, "r");
    if (!fp) return;

    *n = 0;
    while (fscanf(fp, "%[^;];%[^;];%[^;];%d;%f\n",
                  v[*n].cpf, v[*n].nome, v[*n].sobrenome,
                  &v[*n].ano, &v[*n].salario) == 5) {
        (*n)++;
        if (*n >= MAX) break;
    }
    fclose(fp);
}

void mostrar(Funcionario v[], int n) {
    for (int i = 0; i < n; i++)
        printf("%s %s %s | Ano: %d | Salario: %.2f\n",
               v[i].cpf, v[i].nome, v[i].sobrenome, v[i].ano, v[i].salario);
}

void ordenarSalario(Funcionario v[], int n) {
    Funcionario aux;
    for (int i = 0; i < n-1; i++)
        for (int j = i+1; j < n; j++)
            if (v[i].salario < v[j].salario) {
                aux = v[i]; v[i] = v[j]; v[j] = aux;
            }
}

void ordenarAno(Funcionario v[], int n) {
    Funcionario aux;
    for (int i = 0; i < n-1; i++)
        for (int j = i+1; j < n; j++)
            if (v[i].ano > v[j].ano) {
                aux = v[i]; v[i] = v[j]; v[j] = aux;
            }
}

int main() {
    Funcionario v[MAX];
    int n = 0, op;

    do {
        printf("\n1 Inserir\n2 Salvar\n3 Ler\n4 Mostrar\n5 Ord. Salario\n6 Ord. Ano\n7 Sair\nOpcao: ");
        scanf("%d", &op); getchar();

        switch (op) {
            case 1: inserir(v, &n); break;
            case 2: salvar(v, n); break;
            case 3: ler(v, &n); break;
            case 4: mostrar(v, n); break;
            case 5: ordenarSalario(v, n); mostrar(v, n); break;
            case 6: ordenarAno(v, n); mostrar(v, n); break;
        }

    } while (op != 7);

    return 0;
}
