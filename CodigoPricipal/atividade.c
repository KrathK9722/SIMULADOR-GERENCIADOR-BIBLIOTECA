/*
## Atividade em Grupo

Inicio:29/06
Grupo: 
- Arthur Henrique
- Arthur Ferreira
- Arthur Deivid
- Lucas Goulart
*/

// ============================
//  IMPORTAÇÃO DAS BIBLIOTECAS
// ============================
#include <stdio.h>
#include <windows.h>


// =====================
//  CRIAÇÃO DAS STRUCTS
// =====================
typedef struct {
    int codigo;
    char titulo[50];
    char autor[50];
    int categoria[10];
    int ano;
    int quantidade_total;
    int quantidade_disponivel;
}Biblioteca;


// ========================
//  PROTÓTIPOS DAS FUNÇÕES
// ========================
void mostrarMenu();
void esperarEnter();
void listagem(int MAX, Biblioteca livro[MAX],int idTotal);
Biblioteca buscarLivro(int MAX, Biblioteca livro[MAX],int idTotal);



// =============
//  FUNÇÃO MAIN
// =============
int main(){
    // Console em português
    SetConsoleOutputCP(65001);
    
    // Variáveis
    int MAX, opcao=-1, idTotal=0;

    // Inicializando struct biblioteca
    printf("Quantos livros existem na biblioteca:");
    scanf("%d",&MAX);
    Biblioteca livro[MAX];
    printf("Sua biblioteca tem espaço para %d livros.",MAX);


    // Menu
    mostrarMenu();

    do{
        switch(opcao){
            case 1: // Cadastrar livro
                //SEU CODIGO/FUNÇÃO AQUI
                esperarEnter();
                break;
            case 2: // Listagem dos livros
                //SEU CODIGO/FUNÇÃO AQUI
                esperarEnter();
                break;
            case 3: // Buscar livro
                buscarLivro(MAX, livro, idTotal);
                esperarEnter();
                //SEU CODIGO/FUNÇÃO AQUI
                break;
            case 4: // Alterar dados do livro
                //SEU CODIGO/FUNÇÃO AQUI
                esperarEnter();
                break;
            case 5: //Excluir livro
                //SEU CODIGO/FUNÇÃO AQUI
                esperarEnter();
                break;
            case 0: // Sair do sistema
                break;
            default:
                break;
        }
    }while(opcao != 0);
    printf("Saindo do sistema...");
    esperarEnter();
}


// =======================
//  ESTRUTURA DAS FUNÇÕES
// =======================

// Função para mosrar a parte visual do menu
void mostrarMenu(){
    printf("\n============== | MENU DE GESTÃO | ==========");
    printf("\n1 - Cadastrar livro");
    printf("\n2 - Listagem dos livros");
    printf("\n3 - Buscar livro");
    printf("\n4 - Alterar dados do livro");
    printf("\n5 - Excluir livro");
    printf("\n0 - Sair do sistema");
}

// Função para esperar o enter
void esperarEnter(){
    while (getchar() != '\n'); 
    printf("Digite enter para continuar: ");
    getchar();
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


Biblioteca buscarLivro(int MAX, Biblioteca livro[MAX],int idTotal)
{
    int i;
    int buscar;
    int encontrado = 0; 

    printf("Digite o ID do livro que queira buscar: ");
    scanf("%s", buscar);

    for(i=0; i < idTotal; i++){
        if(livro[i].codigo==buscar){
        printf("-- Livro encontrado! --")
        mostrarLivro();
        return livro[i];
    }}
    return NULL;
}