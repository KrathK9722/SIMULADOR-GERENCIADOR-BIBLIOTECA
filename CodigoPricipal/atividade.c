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
    int categoria;
    int ano;
    int quantidadeTotal;
    int quantidadeDisponivel;
}Biblioteca;


// ========================
//  PROTÓTIPOS DAS FUNÇÕES
// ========================
void mostrarMenu();
void esperarEnter();
void listagem(int MAX, Biblioteca livro[MAX],int idTotal);
void buscarLivro(int MAX,Biblioteca livro[MAX],int idTotal);
void mostrarLivro(int MAX,Biblioteca livro[MAX],int idTotal);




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
    do{ 
        mostrarMenu();
        scanf("%d",&opcao);
        switch(opcao){
            case 1: // Cadastrar livro
                //SEU CODIGO/FUNÇÃO AQUI
                esperarEnter();
                break;
            case 2: // Listagem dos livros
                listagem(MAX, livro, idTotal);
                esperarEnter();
                break;
            case 3: // Buscar livro
                //SEU CODIGO/FUNÇÃO AQUI
                esperarEnter();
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
    printf("\nDigite a opção: ");
}

// Função para esperar o enter
void esperarEnter(){
    while (getchar() != '\n'); 
    printf("Digite enter para continuar: ");
    getchar();
}

//função para listar livros
void listagem(int MAX, Biblioteca livro[MAX],int idTotal){

    if(idTotal==0){
        printf("Você nâo tem nenhum livro cadastrado");
        return;
    }

    printf("======= | LISTAGEM DE LIVROS | ======");

    for(int i=0;i<idTotal;i++){
        mostrarLivro(MAX,livro[i],idTotal))
    }
}

void mostrarLivro(int MAX, Biblioteca livro,int idTotal){
        printf("\n|Código: %d  |",livro.codigo);
        printf("\n|Titulo: %s  |",livro.titulo);
        printf("\n|Autor: %s  |",livro.autor);
        printf("\n|Categoria: ");
        if(livro[i].categoria == 0){
            printf("Romance");
        }
        else if(livro.categoria == 1){
            printf("Conto");
        }
        else if(livro.categoria == 2){
            printf("Poesia / Poema");
        }
        else if(livro.categoria == 3){
            printf("Crônica");
        }
        else if(livro.categoria == 4){
            printf("Biografia e Autobiografia");
        }
        else if(livro.categoria == 5){
            printf("Memórias e Diários");
        }
        else if(livro.categoria == 6){
            printf("Jornalismo Literário ");
        }
        else if(livro.categoria == 7){
            printf("Ensaio e Filosofia");
        }
        else if(livro.categoria == 8){
            printf("Teatro/Dramaturgia");
        }
        else if(livro.categoria == 9){
            printf("História e Divulgação Científica");
        }
        printf("\n|Ano do Livro: %d  |",livro.ano);
        printf("\n|Quantidade total: %d  |",livro.quantidade_total);
        printf("\n|Quantidade diponível: %d  |",livro.quantidade_disponivel);
        printf("\n");
}

void buscarLivro(int MAX,Biblioteca livro[MAX],int idTotal){
    
    char busca[50];
    printf("\n--título que quer buscar: ");
    fgets(busca,50,stdin);
    busca[strcspn(busca, "\n")] = '\0';

    for(int i=0;i<idTotal;i++){
        if(strcmp(livro[i].titulo, busca)==0){
            printf("\n--LIVRO ENCONTRADO--");

        printf("\n|--código: %d  |",livro[i].codigo);
        printf("\n|--titulo: %s  |",livro[i].titulo);
        printf("\n|--autor: %s  |",livro[i].autor);
        printf("\n|--categoria: %d  ",livro[i].categoria);
        printf("\n--ano: %d  |",livro[i].ano);
        printf("\n--quantidade total: %d  |",livro[i].quantidadeTotal);
        printf("\n--quantidade diponível: %d  |",livro[i].quantidadeDisponivel);
        printf("\n");

        }
        else{
            printf("\n--LIVRO NÃO ENCONTRADO--");
        }
    }


}