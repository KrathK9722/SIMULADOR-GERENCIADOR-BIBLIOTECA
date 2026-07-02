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
#include <string.h>
#define MAX1 =50



// =====================
//  CRIAÇÃO DAS STRUCTS
// =====================
typedef struct {
    int codigo;
    char titulo[81];
    char autor[81];
    int categoria;
    int ano;
    int quantidadeTotal;
    int quantidadeDisponivel;
}Biblioteca;

// ====================================
//  PROTÓTIPOS DAS FUNÇÕES DE CADASTRO
// ====================================

int cadastroDeusuarios(int total, usuario pessoa[]);



// ========================
//  PROTÓTIPOS DAS FUNÇÕES
// ========================
void mostrarMenu();
void esperarEnter();
void listagem(int MAX, Biblioteca livro[MAX],int idTotal);
void alteracao(int MAX, Biblioteca livro[MAX],int idTotal);
void buscarLivro(int MAX,Biblioteca livro[MAX],int idTotal);
void mostrarLivro(Biblioteca livro);
void limpar();
void cadastro(int MAX, Biblioteca *livro[MAX], int *idTotal, int *idUltimo);

// =============
//  FUNÇÃO MAIN
// =============
int main(){
    // Console em português
    SetConsoleOutputCP(65001);
    
    // Variáveis
    int MAX, opcao=-1, idTotal=0, idUltimo=0;

    // Inicializando struct biblioteca
    printf("\nQuantos livros existem na biblioteca:");
    scanf("%d",&MAX);
    Biblioteca livro[MAX];
    usuario pessoa [MAX1];
    printf("\nSua biblioteca tem espaço para %d livros.",MAX);


    // Menu
    do{ 
        limpar();
        mostrarMenu();
        scanf("%d",&opcao);
        switch(opcao){
            case 1: // Cadastrar livro
                limpar();
                cadastro(MAX, livro, &idTotal, &idUltimo);
                esperarEnter();
                break;
            case 2: // Listagem dos livros
                limpar();
                listagem(MAX, livro, idTotal);
                esperarEnter();
                break;
            case 3: // Buscar livro
                limpar();
                buscarLivro(MAX, livro, idTotal);
                esperarEnter();
                break;
            case 4: // Alterar dados do livro
                limpar();
                alteracao(MAX, livro, idTotal);
                esperarEnter();
                break;
            case 5: //Excluir livro
                limpar();
                //SEU CODIGO/FUNÇÃO AQUI
                esperarEnter();
                break;
            case 0: // Sair do sistema
                break;
            default:
                break;
        }
    }while(opcao != 0);
    printf("\nSaindo do sistema...");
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
    printf("\nDigite enter para continuar: ");
    getchar();
}

// Cadastro do livro
void cadastro(int MAX, Biblioteca *livro[MAX], int *idTotal, int *idUltimo){
    char texto[200];
    int valor;

    // Criar novo ID
    idUltimo++;

    // Verificar número de livros
    if(*idTotal<MAX){
        *idTotal ++;
    }

    else{
        printf("Número máximo de livros diferentes alcançado, exclua um livro para adicionar um novo.");
    }

    // Cadastro de livro
    printf("\n===== | CADASTRO DE LIVRO | =====");
    printf("\n|Código do novo livro: %d",*idUltimo);

    // Cadastrar Título
    do{
        do{
            printf("\n|Digite o título do livro (MAX 80 CARACTERES): ");
            if(fgets(texto,200,stdin) != NULL){
                texto[strcspn(texto, "\n")] = '\0';
            }
            if(strlen(texto) == 0){
                printf("|O Título não pode ser vazio.");
            }
        }while(strlen(texto) == 0);
        if (strlen(texto) < 81){
            *livro[*idUltimo]->titulo = texto;
        }
        else{
            printf("|Número de caracteres excedeu o número requisitado");
        }
    }while(texto>=81);

    // Cadastrar Autor
    do{
        do{
            printf("\n|Digite o Autor do livro(MAX 80 CARACTERES: ");
            if(fgets(texto,200,stdin) != NULL){
                texto[strcspn(texto, "\n")] = '\0';
            }
            if(strlen(texto) == 0){
                printf("|O Título não pode ser vazio.");
            }
        }while(strlen(texto) == 0);
        if (strlen(texto) < 81){
            *livro[*idUltimo]->autor = texto;
        }
        else{
            printf("|Número de caracteres excedeu o número requisitado");
        }
    }while(texto>=81);

    // Cadastrar Ano
    do{
        printf("|Digite o Ano de publicação do livro: ");
        scanf("%d",&valor);
        if(valor <= 0){
            printf("|Valor inválido digite um valor acima de 0.");
        }
    }while(valor <= 0);

    // Cadastrar categoria
    do{
        printf("|Qual a categoria do livro: ");
        printf("\n|1 - Romance");
        printf("\n|2 - Conto");
        printf("\n|3 - Poesia / Poema");
        printf("\n|4 - Crônica");
        printf("\n|5 - Biografia e Autobiografia");
        printf("\n|6 - Memórias e Diários");
        printf("\n|7 - Jornalismo Literário");
        printf("\n|8 - Ensaio e Filosofia");
        printf("\n|9 - Teatro/Dramaturgia");
        printf("\n|10 - História e Divulgação Científica");
        printf("\n|Digite a opção: ");
        scanf("%d",&valor);
        if(valor >= 1 || valor <= 10){
            livro[*idUltimo]->categoria = valor-1;
        } 
        else{
            printf("|Opção inválida.");
        } 
    }while(valor < 1 || valor > 10);

    // Cadastrar Quantidade total
    do{
        printf("|Digite a quantidade total de livros na biblioteca");
        scanf("%d",&valor);
        if(valor >0){
            livro[*idUltimo]->quantidadeTotal = valor;
        }
        else{
            printf("|Valor inválido, deve ser maior que 0.");
        }
    }while(valor < 0);

    // Cadastrar Quantidade disponivel
    do{
        printf("|Digite a quantidade disponivel desses livros na biblioteca");
        scanf("%d",&valor);
        if(valor >0 & valor < livro[*idUltimo]->quantidadeTotal){
            livro[*idUltimo]->quantidadeTotal = valor;
        }
        else{
            printf("|Valor inválido, deve ser maior que 0 e menor que a quantidade total.");
        }
    }while(valor < 0);

    printf("Cadastro feito com sucesso!");
}

//função para listar livros
void listagem(int MAX, Biblioteca livro[MAX],int idTotal){
    if(idTotal==0){
        printf("Você não tem nenhum livro cadastrado");
        return;
    }

    printf("======= | LISTAGEM DE LIVROS | ======");

    for(int i=0;i<idTotal;i++){
        mostrarLivro(livro[i]);
    }
}

//Função visual para mostrar todo o livro:
void mostrarLivro(Biblioteca livro){
        printf("\n|Código: %d  ",livro.codigo);
        printf("\n|Titulo: %s  ",livro.titulo);
        printf("\n|Autor: %s  ",livro.autor);
        printf("\n|Categoria: ");
        if(livro.categoria == 0){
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
        printf("\n|Ano do Livro: %d  ",livro.ano);
        printf("\n|Quantidade total: %d  ",livro.quantidadeTotal);
        printf("\n|Quantidade diponível: %d  ",livro.quantidadeDisponivel);
}

// Função para buscar livro:
void buscarLivro(int MAX,Biblioteca livro[MAX],int idTotal){
  char busca[81];
  int opcao;
  int buscar;

  if(idTotal==0){
        printf("Você não tem nenhum livro cadastrado");
        return;
  }
  do{
    printf("\nQuer buscar o livro de qual maneira?");
    printf("\n1 - Buscar por título");
    printf("\n2 - Buscar pelo código");
    scanf("%d",&opcao);
  }while(opcao < 1 || opcao >2);
  
  if(opcao == 1){
    // BUSCA POR TÍTULO
    printf("\nDigite o titulo do livro que quer buscar: ");
    do{
      if(fgets(busca,81,stdin) != NULL){
        busca[strcspn(busca, "\n")] = '\0';
      }
      if(strlen(busca) == 0){
        printf("O Título não pode ser vazio.");
      }
    }while(strlen(busca) == 0);
  
    for(int i=0;i<idTotal;i++){
      if(strcmp(livro[i].titulo, busca)==0){
        printf("\n===== LIVRO ENCONTRADO =====");
        mostrarLivro(livro[i]);
      }
      else{
        printf("\nLIVRO NÃO ENCONTRADO");
      }
    }
  }
  // BUSCA POR ID
  else if(opcao == 2){
    printf("Digite o ID do livro que você quer buscar: ");
    scanf("%d", &buscar);

    for(int i=0; i < idTotal; i++){
        if(livro[i].codigo==buscar){
          printf("\n===== LIVRO ENCONTRADO =====");
          mostrarLivro(livro[i]);
        }
        else{
          printf("Opção inválida, retornando ao menu.");
        }
    }
  }
}

// Função para alterar os dados do livro:
void alteracao(int MAX, Biblioteca livro[MAX],int idTotal){
    int opcao;
    if(idTotal==0){
        printf("Você não tem nenhum livro cadastrado");
        return;
    }

    do{
        printf("======= ALTERAÇÃO DE DADOS =======");
        printf("\n1 - Código");
        printf("\n2 - Título");
        printf("\n3 - Autor");
        printf("\n4 - Categoria");
        printf("\n5 - Ano");
        printf("\n6 - Quantidade Total");
        printf("\n7 - Quantidade Disponível");
        printf("\n0 - Retornar ao menu inicial.");
        printf("\nOpcao:");
        scanf("%d",&opcao);
        switch (opcao){
        }
    }while(opcao != 0);
    printf("Retornando ao menu inicial.");
}

void limpar(){
    system("clear");
    system("cls");
}

// =========================
//  FUNÇÕES ALTERAÇÃO LIVRO
// =========================

//Alterar título
void AlterarTitulo(int MAX, Biblioteca *livro[MAX],int idTotal){
        int codigo;
        int encontrado = 0;
        
        printf("Digite o ID do livro que você deseja alterar o autor: ");
        scanf("%d",&codigo);

        for (int i=0;i < idTotal;i++){
            if (livro[i]->codigo == codigo){
                encontrado = 1;

            printf("Digite o NOVO título do livro: ");
            fgets(livro[codigo]->titulo, 80 ,stdin);

            // VALIDAÇÃO DE STRING 

            }
    }
    if(!encontrado){
        printf("\nLivro não encontrado.\n");
    }
    }

//Alterar autor
 void AlterarAutor(int MAX, Biblioteca *livro[MAX],int idTotal){
    int codigo;
    int encontrado = 0;
        
    printf("Digite o ID do livro que você deseja alterar o autor: ");
    scanf("%d",&codigo);

    for (int i=0;i < idTotal;i++){
      if (livro[i]->codigo == codigo){
        encontrado = 1;
        printf("Digite o NOVO nome do autor do livro: ");
        fgets(livro[codigo]->autor, 80 ,stdin);
      }
    }
    if(!encontrado){
        printf("\nLivro não encontrado.\n");
    }
}

//Alterar categoria
void AlterarCategoria(int MAX, Biblioteca *livro[MAX],int idTotal){
        int codigo;
        int encontrado = 0;
        int valor;

        printf("Digite o ID do livro que você deseja alterar a categoria: ");
        scanf("%d",&codigo);

        for (int i=0;i < idTotal;i++){
            if (livro[i]->codigo == codigo){
                encontrado = 1;

                printf("\n===== CATEGORIAS =====");
                printf("\n1 - Romance");
                printf("\n2 - Conto");
                printf("\n3 - Poesia / Poema");
                printf("\n4 - Crônica");
                printf("\n5 - Biografia e Autobiografia");
                printf("\n6 - Memórias e Diários");
                printf("\n7 - Jornalismo Literário");
                printf("\n8 - Ensaio e Filosofia");
                printf("\n9 - Teatro/Dramaturgia");
                printf("\n10 - História e Divulgação Científica");

                do{
                    printf("\n\nDigite o número que será a nova categoria do livro: ");
                    scanf("%d",&valor);
                    livro[codigo]->categoria=valor-1;

                    if (valor < 1 || valor > 10){
                        printf("Categoria inválida!");
                    }
                }while (valor < 1 || valor > 10);

                livro[i]->categoria = valor;

                printf("Categoria alterada com sucesso.");  
            }
        }
        if (!encontrado){
            printf("\nLivro não encontrado.\n");
        }
    }
//Alterar Ano
void alterarAno(int MAX, Biblioteca *livro[MAX],int idTotal)
{
    int codigo; 
    int valor_digitado;

    printf("\n==== Alterar ano do livro====");
    printf("Digite o codigo do livro que queira alterar: ");
    scanf("%d",  &codigo);

    for (int i=0; i < idTotal; i++){
        if (codigo == livro[i]->codigo){
            printf("\n-- Livro encontrado! --\n");
            break;
        }
        else if(i == idTotal) {
            printf("-- Código do livro não encontrado! --");
            return;
        }
    }

    printf("\nAno atual cadastrado do livro: %d", livro[codigo]->ano);
    printf("Digite o novo ano do livro: ");
    scanf("%d", &valor_digitado);

    printf("\n-- Ano do livro alterado com sucesso! --\n");
}
//Alterar Quantidade total
void alterarQuantidadeTotal(int MAX, int idTotal,Biblioteca livro[MAX]){

    int opcao;
    int novo;

    for(int i=0;i<idTotal;i++){
        printf("livro %d : %s",i+1,livro[i].titulo);
    }
    
        printf("\nqual livro você gostaria de alterar a quantidade total??");
        scanf("%d",&opcao);

        if(opcao < 1 || opcao > idTotal){
        printf("Número inválido!\n");
        return;
        }
       

        else if(opcao>= 1 && opcao<= idTotal){
            opcao--;
        for(int i=0;i<idTotal;i++){
            if(opcao==i){
                do{
                    printf("qual sera a nova quantidade total desse livro?");
                    scanf("%d",&novo);

                    if(novo<livro[i].quantidadeDisponivel){
                        printf("\nnumero inválido");
                    }
                    if(novo==livro[i].quantidadeTotal){
                        printf("livro ja cadastrado com essa quantidade!!");
                    }
                    else if(novo<0){
                        printf("numero invalido, digite novamente");
                    }
                } while(novo==livro[i].quantidadeTotal || novo<0  || novo<livro[i].quantidadeDisponivel);
                
                livro[i].quantidadeTotal=novo;
                printf("quantidade alterada com suceso do livro %s",livro[i].titulo);
            }
        }
        
    }
}

//Alterar Quantidade disponivel
void alterarQuantidadeDisponivel(int MAX, int idTotal,Biblioteca livro[MAX]){

    int opcao;
    int novo;

    for(int i=0;i<idTotal;i++){
        printf("livro %d : %s",i+1,livro[i].titulo);
    }
   
        printf("\nqual livro você gostaria de alterar a quantidade disponível??");
        scanf("%d",&opcao);

        if(opcao < 1 || opcao > idTotal){
        printf("Número inválido!\n");
        return;
        }
        
        if(opcao>= 1 && opcao<= idTotal){
            opcao--;
        for(int i=0;i<idTotal;i++){
            if(opcao==i){
                do{
                    printf("qual sera a nova quantidade disponivel desse livro?");
                    scanf("%d",&novo);

                    if(novo>livro[i].quantidadeTotal){
                        printf("numero inválido");
                    }
                    if(novo==livro[i].quantidadeDisponivel){
                        printf("livro ja cadastrado com essa quantidade!!");
                    }
                    else if(novo<0){
                        printf("numero invalido, digite novamente");
                    }
                } while(novo==livro[i].quantidadeDisponivel || novo<0 || novo>livro[i].quantidadeTotal);
                
                livro[i].quantidadeDisponivel=novo;
                printf("quantidade alterada com suceso do livro %s",livro[i].titulo);
            }
        }
        
    }
}

// INICIO DO MODULO 2//======================================================================================



typedef struct{
    int codigo;
    char nome[50];
    int telefone;
    char email[80];
}usuario;

int cadastroDeusuarios(int total, usuario pessoa[]){

    int i=total;

    if(total>=MAX1){
        printf("número máximo de usuarios cadastrados!!");
        return total;
    }

    int repetido;
    

    do{
        repetido=0;

        printf("digite o id do usuário: ");
        scanf("%d", & pessoa[i].codigo);

        if(pessoa[i].codigo<=0){
            printf("id nao pode ser 0 ou menor que 0");            
        }

        for(int f=0;f<total;f++){
            if(pessoa[i].codigo==pessoa[f].codigo){
                printf("codigo ja cadastrado anteriorimente");
                repetido++;
            }
        }
    } while(pessoa[i].codigo<=0 || repetido!=0);


    //funções de cadastrado----------------------------
}

//CADASTRADO CIRAÇÃO DE FUNÇÕES=====

void  cadastrarNome(int total,usuario pessoa[], char nome){

    do{
        printf("digite seu nome: ");
        fgets(nome,50,stdin);
        nome[strcspn(nome, "\n")] = 0;

        if(strlen(nome)==0){
            printf("nome não pode ser vazio!!");
        }
    }while((strlen(nome)==0));
}

void cadastrarTelefone(int total ,usuario pessoa[], char telefone){

    int nada;
    do{
        printf("digite seu numero de telefone: ");
        fgets(telefone,50,stdin);
        telefone[strcspn(telefone,"\n")]=0;

        if(strlen(telefone)<=10){
            printf("numero invalido!!");
            return;
        }
        else{
            printf("numero cadastrado com suceso!, pressione a tecla enter para continuar");
            scanf("%d",&nada);
        }
    }
    

    

}


