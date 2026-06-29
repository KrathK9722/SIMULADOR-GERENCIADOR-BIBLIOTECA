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
void listagem(int MAX, Biblioteca livro[MAX],int idTotal);






int main(){
    int MAX, opcao=-1, idTotal=0;

    printf("Quantos livros existem na biblioteca:");
    scanf("%d",&MAX);

    Biblioteca livro[MAX];

    printf("Sua biblioteca tem espaço para %d livros.",MAX);

    mostrarMenu();

}


// Funções:
void mostrarMenu(){
    printf("============== | MENU DE GESTÃO | ==========");
    printf("1 - Cadastro");
}

void listagem(int MAX, Biblioteca livro[MAX],int idTotal){

    if(idTotal==0){
        printf("---Você nâo tem nenhum livro cadastrado---");
        return;
    }

    printf("-----LISTAGEM DE LIVROS-----");

    for(int i=0;i<idTotal;i++){
        printf("\n|--código: %d  |",livro[i].codigo);
        printf("\n|--titulo: %s  |",livro[i].titulo);
        printf("\n|--autor: %s  |",livro[i].autor);
        printf("\n|--categoria: %d  ",livro[i].categoria);
        printf("\n--ano: %d  |",livro[i].ano);
        printf("\n--quantidade total: %d  |",livro[i].quantidade_disponivel);
        printf("\n--quantidade diponível: %d  |",livro[i].quantidade_disponivel);
        printf("\n");
    }
}