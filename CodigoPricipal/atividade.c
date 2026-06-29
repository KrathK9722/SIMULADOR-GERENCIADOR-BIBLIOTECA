/*
## Atividade em Grupo

Inicio:29/06
Grupo: 
- Arthur Henrique
- Arthur Ferreira
- Arthur Deivid
- Lucas Goulart
*/

// Importação de bibliotecas
#include <stdio.h>
#include <windows.h>


// Estruturas

typedef struct {
    int codigo;
    char titulo[50];
    char autor[50];
    int categoria[10];
    int ano;
    int quantidade_total;
    int quantidade_disponivel;
}Biblioteca;


// Protótipos:
void mostrarMenu();






int main(){
    SetConsoleOutputCP(65001);

    int MAX, opcao=-1, idTotal=0;

    printf("Quantos livros existem na biblioteca:");
    scanf("%d",&MAX);

    Biblioteca livro[MAX];

    printf("Sua biblioteca tem espaço para %d livros.",MAX);

    mostrarMenu();

    switch(opcao){
        case 1:
            break;
        case 0:
            break;
        default:
            break;
    }
}


// Funções:
void mostrarMenu(){
    printf("\n============== | MENU DE GESTÃO | ==========");
    printf("\n1 - Cadastro");
}