/*
## Atividade em Grupo

Módulo 1 — Livros
Cadastro

Código
Título
Autor
Categoria
Ano
Quantidade
Quantidade disponível

Operações

Cadastrar

Listar

Buscar

Alterar

Excluir



Módulo 2 — Usuários
Cadastro

Código
Nome
Telefone
Email

Operações

Cadastrar

Listar

Buscar

Alterar

Excluir



Módulo 3 — Empréstimos
Aqui começa a lógica de verdade.
Fluxo:

Usuário existe?

↓

Livro existe?

↓

Está disponível?

↓

Registrar empréstimo

↓

Quantidade disponível--

Depois:

Devolver livro

↓

Quantidade disponível++


Módulo 4 — Relatórios
Os alunos normalmente adoram essa parte porque finalmente "faz sentido".
Relatórios possíveis:

Todos os livros

Livros disponíveis

Livros emprestados

Usuários cadastrados

Usuários com empréstimos

Quantidade total de livros

Livro mais emprestado (bônus)



Regras de negócio
Cadastro
✔ Código não pode repetir
✔ Quantidade ≥ 0
✔ Nome obrigatório


Empréstimo
✔ Usuário deve existir
✔ Livro deve existir
✔ Deve haver exemplares disponíveis
✔ O mesmo usuário não pode pegar o mesmo livro duas vezes ao mesmo tempo


Exclusão
✔ Não excluir livro emprestado
✔ Não excluir usuário com empréstimos ativos


Devolução
✔ Só devolver livros realmente emprestados


Estrutura dos menus
============ BIBLIOTECA ============

1 - Gerenciar Livros

2 - Gerenciar Usuários

3 - Empréstimos

4 - Relatórios

0 - Sair

Cada opção abre um submenu.


Limites do sistema
Para evitar alocação dinâmica, definir constantes:

#define MAX_LIVROS 100
#define MAX_USUARIOS 50
#define MAX_EMPRESTIMOS 200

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
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#define UMAX 50



// =====================
//  CRIAÇÃO DAS STRUCTS
// =====================

//LIVROS
typedef struct{
    int codigo;
    char titulo[81];
    char autor[81];
    int categoria;
    int ano;
    int quantidadeTotal;
    int quantidadeDisponivel;
    int excluido;
    int emprestados;
}Biblioteca;

//USUARIOS
typedef struct{
    int codigo;
    char nome[81];
    char telefone[81];
    char email[81];
    int excluido;
    int emprestado;
}Usuario;


// ========================
//  PROTÓTIPOS DAS FUNÇÕES
// ========================
void esperarEnter();
void limparBuffer();
void limpar();
void lerTexto(char destino[], int tamanho, const char rotulo[]);

void menuLivros(int MAX,Biblioteca livro[MAX],int *livroTotal, int *livroUltimo );
void listagemLivro(int MAX, Biblioteca livro[MAX], int idTotal);
void alteracaoLivro(int MAX, Biblioteca livro[MAX], int idTotal);
void buscarLivro(int MAX, Biblioteca livro[MAX], int idTotal);
void mostrarLivro(Biblioteca livro);
void cadastroLivro(int MAX, Biblioteca livro[MAX], int *idTotal, int *idUltimo);
void excluirLivro(int MAX, Biblioteca livro[MAX], int idTotal);
void listarCodigoLivro(int MAX, int idTotal, Biblioteca livro[MAX]);

void alterarTitulo(int MAX, Biblioteca livro[MAX], int idTotal);
void alterarAutor(int MAX, Biblioteca livro[MAX], int idTotal);
void alterarCategoria(int MAX, Biblioteca livro[MAX], int idTotal);
void alterarAno(int MAX, Biblioteca livro[MAX], int idTotal);
void alterarQuantidadeTotal(int MAX, int idTotal, Biblioteca livro[MAX]);
void alterarQuantidadeDisponivel(int MAX, int idTotal, Biblioteca livro[MAX]);

void menuUsuario(Usuario pessoa[UMAX], int *total);
void cadastroUsuarios(int *total,Usuario pessoa[UMAX]);
void cadastrarNome(int total,Usuario pessoa[UMAX]);
void cadastrarTelefone(int total ,Usuario pessoa[UMAX]);
void cadastrarEmail(int total,Usuario pessoa[UMAX]);
void listagemUsuario(Usuario pessoa[UMAX], int total);
void mostrarUsuario(Usuario pessoa);

void emprestarLivros(Biblioteca livro[],Usuario pessoa[UMAX], int MAX);
void devolverLivros(Biblioteca livro[],Usuario pessoa[UMAX], int MAX);


// =============
//  FUNÇÃO MAIN
// =============
int main(){
    // Console em português
    SetConsoleOutputCP(65001);

    // Variáveis
    int MAX, opcao = -1, livroTotal = 0, livroUltimo = 0, usuarioTotal=0;

    // Inicializando struct biblioteca
    printf("\nQuantos livros existem na biblioteca: ");
    scanf("%d", &MAX);
   
    // Definindo Estruturas
    limparBuffer();
    Biblioteca livro[MAX];
    Usuario pessoa[UMAX];

    // Inicializar todos os espaços como livres
    for (int i = 0; i < MAX; i++){
        livro[i].excluido = 1; // 1 = excluído, 0 = ocupado
    }

    for (int i = 0; i < UMAX; i++){
        pessoa[i].excluido = 1; // 1 = excluído, 0 = ocupado
    }
  

    // Menu
    do{
        limpar();
        printf("\n============== | BIBLIOTECA | ==========");
        printf("\n1 - Gerenciar Livros");
        printf("\n2 - Gerenciar Usuários");
        printf("\n3 - Emprestimos");
        printf("\n4 - Relatórios");
        printf("\n0 - Sair do sistema");
        printf("\nDigite a opção: ");
        scanf("%d", &opcao);
        limparBuffer();
        switch(opcao){
            case 1: // MEN LIVROS
                limpar();
                menuLivros(MAX, livro, &livroTotal, &livroUltimo);
                esperarEnter();
                break;
            case 2: // MENU USUARIOS
                limpar();
                menuUsuario(pessoa, &usuarioTotal);
                esperarEnter();
                break;
            case 3: // MENU EMPRESTIMOS
                limpar();
                // FUNÇÃO AQUI
                esperarEnter();
                break;
            case 4: // MENU RELATORIOS
                limpar();
                // FUNÇÃO AQUI
                esperarEnter();
                break;
            case 0: // Sair do sistema
                break;
            default:
                printf("\nOpção inválida.\n");
                esperarEnter();
                break;
        }
    }while(opcao != 0);
    printf("\nSaindo do sistema...");
    esperarEnter();
}

// MENUS

void menuLivros(int MAX,Biblioteca livro[MAX],int *livroTotal, int *livroUltimo ){
    int opcao=-1;

    do{
        limpar();
        printf("\n============== | GESTÃO DE LIVROS | ==========");
        printf("\n1 - Cadastrar livro");
        printf("\n2 - Listagem dos livros");
        printf("\n3 - Buscar livro");
        printf("\n4 - Alterar dados do livro");
        printf("\n5 - Excluir livro");
        printf("\n0 - Voltar ao menu");
        printf("\nDigite a opção: ");
        scanf("%d", &opcao);
        limparBuffer();
        switch(opcao){
            case 1: // Cadastrar livro
                limpar();
                cadastroLivro(MAX, livro, livroTotal, livroUltimo);
                esperarEnter();
                break;
            case 2: // Listagem dos livros
                limpar();
                listagemLivro(MAX, livro, *livroTotal);
                esperarEnter();
                break;
            case 3: // Buscar livro
                limpar();
                buscarLivro(MAX, livro, *livroTotal);
                esperarEnter();
                break;
            case 4: // Alterar dados do livro
                limpar();
                alteracaoLivro(MAX, livro, *livroTotal);
                esperarEnter();
                break;
            case 5: // Excluir livro
                limpar();
                excluirLivro(MAX, livro, *livroTotal);
                esperarEnter();
                break;
            case 0: // Sair do sistema
                break;
            default:
                printf("\nOpção inválida.\n");
                esperarEnter();
                break;
        }
    }while(opcao != 0);
}

void menuUsuario(Usuario pessoa[UMAX], int *total){
    int opcao=-1;

    do{
        limpar();
        printf("\n============== | GESTÃO DE USUÁRIOS | ==========");
        printf("\n1 - Cadastrar Usuário");
        printf("\n2 - Listagem de usuários");
        printf("\n3 - Buscar usuário");
        printf("\n4 - Alterar de usuário");
        printf("\n5 - Excluir usuário");
        printf("\n0 - Voltar ao menu");
        printf("\nDigite a opção: ");
        scanf("%d", &opcao);
        limparBuffer();
        switch(opcao){
            case 1: // Cadastrar usuario
                limpar();
                cadastroUsuarios(total, pessoa);
                esperarEnter();
                break;
            case 2: // Listagem dos usuarios
                limpar();
                listagemUsuario(pessoa, *total);
                esperarEnter();
                break;
            case 3: // Buscar usuario
                limpar();
                esperarEnter();
                break;
            case 4: // Alterar dados do usuario
                limpar();
                esperarEnter();
                break;
            case 5: // Excluir usuario
                limpar();
                esperarEnter();
                break;
            case 0: // Sair do sistema
                break;
            default:
                printf("\nOpção inválida.\n");
                esperarEnter();
                break;
        }
    }while(opcao != 0);
}

// =======================
//  FUNÇÕES GERAIS:
// =======================

// Função para mostrar a parte visual do menu
void mostrarMenu(){
    printf("\n============== | GESTÃO DE LIVROS | ==========");
    printf("\n1 - Cadastrar livro");
    printf("\n2 - Listagem dos livros");
    printf("\n3 - Buscar livro");
    printf("\n4 - Alterar dados do livro");
    printf("\n5 - Excluir livro");
    printf("\n0 - Sair do sistema");
    printf("\nDigite a opção: ");
}

// Limpa Buffer
void limparBuffer(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Função para esperar o enter
void esperarEnter(){
    printf("\nDigite enter para continuar: ");
    getchar();
}

// Lê uma linha de texto validando que não é vazia s
void lerTexto(char destino[], int tamanho, const char rotulo[]){
    char texto[200];
    do{
        printf("%s", rotulo);
        if (fgets(texto, sizeof(texto), stdin) != NULL){
            texto[strcspn(texto, "\n")] = '\0';
        }
        if (strlen(texto) == 0){
            printf("|O campo não pode ser vazio.\n");
        }
        else if (strlen(texto) >= (size_t)tamanho){
            printf("|Número de caracteres excedeu o número máximo.\n");
            texto[0] = '\0';
        }
    }while(strlen(texto) == 0);
    strcpy(destino, texto);
}

// Limpar CMD
void limpar(){
    system("cls");
}

// =======================
//  FUNÇÕES DOS LIVROS:
// =======================

// Cadastro do livro
void cadastroLivro(int MAX, Biblioteca livro[MAX], int *idTotal, int *idUltimo){
    int valor;
    int pos = -1;

    // Procura um slot livre excluido
    for (int i = 0; i < *idTotal; i++){
        if (livro[i].excluido){
            pos = i;
            break;
        }
    }

    // Se não achar slot livre usa uma posição nova 
    if (pos == -1){
        if (*idTotal < MAX){
            pos = *idTotal;
            (*idTotal)++;
        }
        else{
            printf("\nNúmero máximo de livros diferentes alcançado, exclua um livro para adicionar um novo.\n");
            return;
        }
    }

    printf("\n===== | CADASTRO DE LIVRO | =====");

    (*idUltimo)++;
    livro[pos].codigo = *idUltimo;
    printf("\n|Código do novo livro: %d", livro[pos].codigo);

    // Título
    lerTexto(livro[pos].titulo, 81, "\n|Digite o título do livro (MAX 80 CARACTERES): ");

    // Autor
    lerTexto(livro[pos].autor, 81, "\n|Digite o Autor do livro (MAX 80 CARACTERES): ");

    // Ano
    do{
        printf("\n|Digite o Ano de publicação do livro: ");
        scanf("%d", &valor);
        limparBuffer();
        if (valor <= 0){
            printf("\n|Valor inválido, digite um valor acima de 0.\n");
        }
    }while(valor <= 0);
    livro[pos].ano = valor;

    // Categoria
    do{
        printf("\n|Qual a categoria do livro: ");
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
        scanf("%d", &valor);
        limparBuffer();
        if (valor < 1 || valor > 10){
            printf("\n|Opção inválida.\n");
        }
    }while(valor < 1 || valor > 10);
    livro[pos].categoria = valor - 1;

    // Quantidade total
    do{
        printf("\n|Digite a quantidade total desse livro na biblioteca: ");
        scanf("%d", &valor);
        limparBuffer();
        if (valor <= 0){
            printf("\n|Valor inválido, deve ser maior que 0.\n");
        }
    }while(valor <= 0);
    livro[pos].quantidadeTotal = valor;

    // Quantidade disponível
    do{
        printf("\n|Digite a quantidade disponível desse livro na biblioteca: ");
        scanf("%d", &valor);
        limparBuffer();
        if (valor < 0 || valor > livro[pos].quantidadeTotal){
            printf("\n|Valor inválido, deve ser entre 0 e a quantidade total.\n");
        }
    }while(valor < 0 || valor > livro[pos].quantidadeTotal);
    livro[pos].quantidadeDisponivel = valor;

    livro[pos].excluido = 0;

    printf("\nCadastro feito com sucesso!\n");
    printf("\nSua biblioteca tem espaço para mais %d livros.",MAX-*idTotal);
}

// Função para listar livros
void listagemLivro(int MAX, Biblioteca livro[MAX], int idTotal){
    int algumAtivo = 0;

    printf("======= | LISTAGEM DE LIVROS | ======");

    for (int i = 0; i < idTotal; i++){
        if (!livro[i].excluido){
            mostrarLivro(livro[i]);
            algumAtivo = 1;
        }
    }

    if (!algumAtivo){
        printf("\nVocê não tem nenhum livro cadastrado.\n");
    }
}

// Função visual para mostrar todo o livro:
void mostrarLivro(Biblioteca livro){
    printf("\n----------------------------------------");
    printf("\n|Código: %d", livro.codigo);
    printf("\n|Titulo: %s", livro.titulo);
    printf("\n|Autor: %s", livro.autor);
    printf("\n|Categoria: ");
    switch(livro.categoria){
        case 0: 
            printf("Romance"); 
            break;
        case 1: 
            printf("Conto"); 
            break;
        case 2: 
            printf("Poesia / Poema"); 
            break;
        case 3: 
            printf("Crônica"); 
            break;
        case 4: 
            printf("Biografia e Autobiografia"); 
            break;
        case 5: 
            printf("Memórias e Diários"); 
            break;
        case 6: 
            printf("Jornalismo Literário"); 
            break;
        case 7: 
            printf("Ensaio e Filosofia"); 
            break;
        case 8: 
            printf("Teatro/Dramaturgia"); 
            break;
        case 9: 
            printf("História e Divulgação Científica"); 
            break;
        default: 
            printf("Desconhecida"); 
            break;
    }
    printf("\n|Ano do Livro: %d", livro.ano);
    printf("\n|Quantidade total: %d", livro.quantidadeTotal);
    printf("\n|Quantidade disponível: %d", livro.quantidadeDisponivel);
    printf("\n----------------------------------------\n");
}

// Função para buscar livro:
void buscarLivro(int MAX, Biblioteca livro[MAX], int idTotal){
    char busca[81];
    int opcao;
    int buscarCodigo;
    int encontrado = 0;

    if (idTotal == 0){
        printf("\nVocê não tem nenhum livro cadastrado.\n");
        return;
    }

    do{
        printf("\nQuer buscar o livro de qual maneira?");
        printf("\n1 - Buscar por título");
        printf("\n2 - Buscar pelo código");
        printf("\nOpção: ");
        scanf("%d", &opcao);
        limparBuffer();
    }while(opcao < 1 || opcao > 2);

    if (opcao == 1){
        // BUSCA POR TÍTULO
        lerTexto(busca, sizeof(busca), "\nDigite o título do livro que quer buscar: ");

        for (int i = 0; i < idTotal; i++){
            if (!livro[i].excluido && strcmp(livro[i].titulo, busca) == 0){
                printf("\n===== LIVRO ENCONTRADO =====");
                mostrarLivro(livro[i]);
                encontrado = 1;
            }
        }
    }
    // BUSCA POR CÓDIGO
    else if (opcao == 2){
        listarCodigoLivro(MAX, idTotal, livro);
        printf("\nDigite o código do livro que você quer buscar: ");
        scanf("%d", &buscarCodigo);
        limparBuffer();

        for (int i = 0; i < idTotal; i++){
            if (!livro[i].excluido && livro[i].codigo == buscarCodigo){
                printf("\n===== LIVRO ENCONTRADO =====");
                mostrarLivro(livro[i]);
                encontrado = 1;
            }
        }
    }

    if (!encontrado){
        printf("\nLIVRO NÃO ENCONTRADO.\n");
    }
}

// Função para alterar os dados do livro:
void alteracaoLivro(int MAX, Biblioteca livro[MAX], int idTotal){
    int opcao;
    if (idTotal == 0){
        printf("\nVocê não tem nenhum livro cadastrado.\n");
        return;
    }

    do{
        printf("======= ALTERAÇÃO DE DADOS =======");
        printf("\n1 - Título");
        printf("\n2 - Autor");
        printf("\n3 - Categoria");
        printf("\n4 - Ano");
        printf("\n5 - Quantidade Total");
        printf("\n6 - Quantidade Disponível");
        printf("\n0 - Retornar ao menu inicial.");
        printf("\nOpcao: ");
        scanf("%d", &opcao);
        limparBuffer();
        switch (opcao){
            case 1:
                alterarTitulo(MAX, livro, idTotal);
                break;
            case 2:
                alterarAutor(MAX, livro, idTotal);
                break;
            case 3:
                alterarCategoria(MAX, livro, idTotal);
                break;
            case 4:
                alterarAno(MAX, livro, idTotal);
                break;
            case 5:
                alterarQuantidadeTotal(MAX, idTotal, livro);
                break;
            case 6:
                alterarQuantidadeDisponivel(MAX, idTotal, livro);
                break;
            case 0:
                break;
            default:
                printf("\nOpção inválida.\n");
                break;
        }
    }while(opcao != 0);
    printf("\nRetornando ao menu inicial.\n");
}

// Função para excluir um livro 
void excluirLivro(int MAX, Biblioteca livro[MAX], int idTotal){
    int codigo;
    int encontrado = 0;

    if (idTotal == 0){
        printf("\nVocê não tem nenhum livro cadastrado.\n");
        return;
    }

    listarCodigoLivro(MAX, idTotal, livro);

    printf("\nDigite o código do livro que deseja excluir: ");
    scanf("%d", &codigo);
    limparBuffer();

    for (int i = 0; i < idTotal; i++){
        if (!livro[i].excluido && livro[i].codigo == codigo){
            livro[i].excluido = 1;
            encontrado = 1;
            printf("\nLivro \"%s\" excluído com sucesso!\n", livro[i].titulo);
            break;
        }
    }

    if (!encontrado){
        printf("\nLivro não encontrado.\n");
    }
}

// Encontra o índice do livro pelo código 
int encontrarIndicePorCodigo(int MAX, Biblioteca livro[MAX], int idTotal, int codigo){
    for (int i = 0; i < idTotal; i++){
        if (!livro[i].excluido && livro[i].codigo == codigo){
            return i;
        }
    }
    return -1;
}

// Alterar título
void alterarTitulo(int MAX, Biblioteca livro[MAX], int idTotal){
    int codigo, pos;

    listarCodigoLivro(MAX, idTotal, livro);

    printf("\nDigite o código do livro que você deseja alterar o título: ");
    scanf("%d", &codigo);
    limparBuffer();

    pos = encontrarIndicePorCodigo(MAX, livro, idTotal, codigo);
    if (pos == -1){
        printf("\nLivro não encontrado.\n");
        return;
    }

    lerTexto(livro[pos].titulo, 81, "\nDigite o NOVO título do livro: ");
    printf("\nTítulo alterado com sucesso.\n");
}

// Alterar autor
void alterarAutor(int MAX, Biblioteca livro[MAX], int idTotal){
    int codigo, pos;

    listarCodigoLivro(MAX, idTotal, livro);

    printf("\nDigite o código do livro que você deseja alterar o autor: ");
    scanf("%d", &codigo);
    limparBuffer();

    pos = encontrarIndicePorCodigo(MAX, livro, idTotal, codigo);
    if (pos == -1){
        printf("\nLivro não encontrado.\n");
        return;
    }

    lerTexto(livro[pos].autor, 81, "\nDigite o NOVO nome do autor do livro: ");
    printf("\nAutor alterado com sucesso.\n");
}

// Alterar categoria
void alterarCategoria(int MAX, Biblioteca livro[MAX], int idTotal){
    int codigo, pos, valor;

    listarCodigoLivro(MAX, idTotal, livro);

    printf("\nDigite o código do livro que você deseja alterar a categoria: ");
    scanf("%d", &codigo);
    limparBuffer();

    pos = encontrarIndicePorCodigo(MAX, livro, idTotal, codigo);
    if (pos == -1){
        printf("\nLivro não encontrado.\n");
        return;
    }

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
        scanf("%d", &valor);
        limparBuffer();
        if (valor < 1 || valor > 10){
            printf("\nCategoria inválida!\n");
        }
    }while(valor < 1 || valor > 10);

    livro[pos].categoria = valor - 1;
    printf("\nCategoria alterada com sucesso.\n");
}

// Alterar Ano
void alterarAno(int MAX, Biblioteca livro[MAX], int idTotal){
    int codigo, pos;
    int valor_digitado;

    listarCodigoLivro(MAX, idTotal, livro);

    printf("\n==== Alterar ano do livro ====\n");
    printf("\nDigite o código do livro que queira alterar: ");
    scanf("%d", &codigo);
    limparBuffer();

    pos = encontrarIndicePorCodigo(MAX, livro, idTotal, codigo);
    if (pos == -1){
        printf("\nCódigo do livro não encontrado!\n");
        return;
    }

    printf("\nAno atual cadastrado do livro: %d\n", livro[pos].ano);
    do{
        printf("\nDigite o novo ano do livro: ");
        scanf("%d", &valor_digitado);
        limparBuffer();
        if (valor_digitado <= 0){
            printf("\nValor inválido, digite um valor acima de 0.\n");
        }
    }while(valor_digitado <= 0);

    livro[pos].ano = valor_digitado;
    printf("\nAno do livro alterado com sucesso!\n");
}

// Alterar Quantidade total
void alterarQuantidadeTotal(int MAX, int idTotal, Biblioteca livro[MAX]){
    int codigo, pos;
    int novo;

    listarCodigoLivro(MAX, idTotal, livro);

    printf("\nDigite o código do livro que gostaria de alterar a quantidade total: ");
    scanf("%d", &codigo);
    limparBuffer();

    pos = encontrarIndicePorCodigo(MAX, livro, idTotal, codigo);
    if (pos == -1){
        printf("\nCódigo inválido!\n");
        return;
    }

    do{
        printf("\nQual será a nova quantidade total desse livro? (Mínimo %d): ", livro[pos].emprestados);
        scanf("%d", &novo);
        limparBuffer();

        if (novo < livro[pos].emprestados){
            printf("\nNúmero inválido, não pode ser menor que a quantidade disponível.\n");
        }
        else if (novo == livro[pos].quantidadeTotal){
            printf("\nLivro já cadastrado com essa quantidade!\n");
        }
    }while(novo == livro[pos].quantidadeTotal || novo < livro[pos].emprestados);

    livro[pos].quantidadeTotal = novo;
    printf("\nQuantidade total alterada com sucesso do livro %s\n", livro[pos].titulo);
    livro[pos].quantidadeDisponivel = livro[pos].quantidadeTotal - livro[pos].emprestados;
    printf("\nQuantidade disponivel alterada para %d.",livro[pos].quantidadeDisponivel);
}

// Alterar Quantidade disponível
void alterarQuantidadeDisponivel(int MAX, int idTotal, Biblioteca livro[MAX]){
    int codigo, pos;
    int novo;

    listarCodigoLivro(MAX, idTotal, livro);

    printf("\nDigite o código do livro que gostaria de alterar a quantidade disponível: ");
    scanf("%d", &codigo);
    limparBuffer();

    pos = encontrarIndicePorCodigo(MAX, livro, idTotal, codigo);
    if (pos == -1){
        printf("\nCódigo inválido!\n");
        return;
    }

    do{
        printf("\nQual será a nova quantidade disponível desse livro? (máximo %d): ", livro[pos].quantidadeTotal);
        scanf("%d", &novo);
        limparBuffer();

        if (novo > livro[pos].quantidadeTotal || novo < 0){
            printf("\nNúmero inválido.\n");
        }
        else if (novo == livro[pos].quantidadeDisponivel){
            printf("\nLivro já cadastrado com essa quantidade!\n");
        }
    }while(novo == livro[pos].quantidadeDisponivel || novo < 0 || novo > livro[pos].quantidadeTotal);

    livro[pos].quantidadeDisponivel = novo;
    printf("\nQuantidade alterada com sucesso do livro %s\n", livro[pos].titulo);
}

// Lista os códigos existentes e o título dos livros
void listarCodigoLivro(int MAX, int idTotal, Biblioteca livro[MAX]){
    printf("\n|Lista de livros na biblíoteca:");
    for (int i = 0; i < idTotal; i++){
        if (!livro[i].excluido){
            printf("\n|Código %d : %s\n", livro[i].codigo, livro[i].titulo);
        }
    }
}

// =======================
//  FUNÇÕES DOS USUÁRIOS:
// =======================
void cadastroUsuarios(int *total, Usuario pessoa[UMAX]){

    int pos=*total,repetido=0,codigo;

    if(*total>=UMAX){
        printf("\n|Número máximo de usuários cadastrados!");
        return;
    }
  
    do{
        repetido=0;

        printf("\n|Digíte o código do usuário: ");
        scanf("%d", &codigo);

        if(codigo<=0){
            printf("\n|Código nao pode ser 0 ou menor que 0");            
        }

        for(int i=0;i<pos;i++){
            if(codigo==pessoa[i].codigo){
                printf("\n|Código já cadastrado anteriorimente");
                repetido++;
            }
        }
    } while(codigo<=0 || repetido!=0);

    pessoa[pos].codigo = codigo;
    cadastrarNome(pos,pessoa);
    cadastrarTelefone(pos,pessoa);
    cadastrarEmail(pos,pessoa);
    pessoa[pos].excluido =0;
    *total+= *total;
}

// CADASTRADO CIRAÇÃO DE FUNÇÕES

void cadastrarNome(int total,Usuario pessoa[UMAX]){

    char nome[81];
    limparBuffer();
    do{
        printf("\nDigíte seu nome (MAX 80 CARACTERES): ");
        fgets(nome,81,stdin);
        nome[strcspn(nome, "\n")] = 0;

        if(strlen(nome)==0){
            printf("\nNome não pode ser vazío!");
        }

        strcpy(pessoa[total].nome,nome);

    }while((strlen(nome)==0));
}

void cadastrarTelefone(int total,Usuario pessoa[UMAX]){

    char telefone[81];

    do{
        printf("\nDigite seu numero de telefone: ");
        fgets(telefone,81,stdin);
        telefone[strcspn(telefone,"\n")]=0;

        if(strlen(telefone)<=10){
            printf("\nNúmero inválido!!");
        }
        else{
            strcpy(pessoa[total].telefone,telefone);
            printf("\nNúmero cadastrado com sucesso!");
        }

        
    }while(strlen(telefone)<=10);    
}

void cadastrarEmail(int total,Usuario pessoa[UMAX]){

    char email[81];
    limparBuffer();
    do{
        printf("\nDigite seu Email (deve conter @.com ou @.br)");
        fgets(email,81,stdin);
        email[strcspn(email, "\n")] = 0;

        if(strlen (email)==0){
            printf("\nEmail não pode ser vazio!!");
        }

        else if(strchr(email,'@')==NULL || (strstr(email,".com")==NULL && strstr(email,".br")==NULL)){
        printf("\nSeu email precisa conter (@.com ou @.br)");

        }

        else{
            strcpy(pessoa[total].email,email);
        }

    }while(strchr(email,'@')==NULL || (strstr(email,".com")==NULL && strstr(email,".br")==NULL));

}

// Função para listar usuarios
void listagemUsuario(Usuario pessoa[UMAX], int total){
    int userAtivo = 0;

    printf("======= | LISTAGEM DE USUÁRIOS | ======");

    for (int i = 0; i < UMAX; i++){
        if (!pessoa[i].excluido){
            mostrarUsuario(pessoa[i]);
            userAtivo = 1;
        }
    }

    if (!userAtivo){
        printf("\nVocê não tem nenhum usuário cadastrado.\n");
    }
}

// Função mostrar usuario
void mostrarUsuario(Usuario pessoa){
    printf("\n----------------------------------------");
    printf("\n|Código: %d", pessoa.codigo);
    printf("\n|Nome: %s", pessoa.nome);
    printf("\n|Telefone: %s", pessoa.telefone);
    printf("\n|Email: %s", pessoa.email);
    printf("\n----------------------------------------\n");
}

// Buscar usuário 

//AQUI COMEÇA O MODULO 3-EMPRESTIMOS;;


//struct setada la em cima!!!--opatei por usar a mesma struct de livros porem adicionando a nova variavel int -emprestados e outra na struct de usuarios;

void emprestarLivros(Biblioteca livro[],Usuario pessoa[UMAX], int MAX){
    int id;
    int selecionado=-1;
    char nome[70];
    int emprestado;
    int encontrado=0;

   
        printf("Por favor informar ID: ");
        scanf("%d",&id);
        getchar();
        for(int i=0;i<UMAX;i++){
            if(id==pessoa[i].codigo){
                selecionado=i;
                printf("\nUsuário encontrado!!");
                break;
            }
            
        }

        if(selecionado==-1){
                printf("\nUsuário não encontrado");
                return;
        }

        printf("\nSeja Bem-vindo %s , informe o titulo do livro gostaria de pegar?",pessoa[selecionado].nome);
        fgets(nome,70,stdin);

        nome[strcspn(nome, "\n")] = 0;

        if(strlen(nome)==0){
            printf("\nNome nao pode ser vazio");
            return;
        }

        for(int i=0;i<MAX;i++){

            if(strcmp(livro[i].titulo, nome)==0){
                encontrado=1;
                if(livro[i].quantidadeDisponivel>0){
                    printf("\nLivro Encontrado!!, %s quantidade disponivel(%d), quantos você pegará emprestado? ",livro[i].titulo,livro[i].quantidadeDisponivel);
                    scanf("%d",&emprestado);

                    if(emprestado<=0 || emprestado>livro[i].quantidadeDisponivel){
                    printf("\nNumero invalido!");
                    return;
                    }

                    livro[i].quantidadeDisponivel=livro[i].quantidadeDisponivel-emprestado;
                    livro[i].emprestados+=emprestado;
                    pessoa[selecionado].emprestado+=emprestado;

                    printf("\nA quantidade disponível de %s atual é: %d , e %d estão emprestados",livro[i].titulo,livro[i].quantidadeDisponivel,livro[i].emprestados);
                    break;
                }
                else{
                    printf("\nLivro ja esgotado");
                    break;
                }
        }         
        } 

        if(encontrado==0){
        printf("\nLivro não encontrado");
        }
 

}

void devolverLivros(Biblioteca livro[],Usuario pessoa[UMAX], int MAX){
    int id;
    int selecionado=-1;
    char nome[70];
    int devolvidos;
    int encontrado=0;
    

    printf("Por favor informar ID: ");
    scanf("%d",&id);
    getchar();
    for(int i=0;i<UMAX;i++){
        if(id==pessoa[i].codigo){
            selecionado=i;
            printf("\nUsuário encontrado!!");
            break;
        }
    }
    if(selecionado==-1){
        printf("\nUsuário não encontrado!!");
        return;
    }

    if(pessoa[selecionado].emprestado>=1){
        printf("\nSeja Bem-vindo %s , informe o titulo do livro gostaria de devolver?",pessoa[selecionado].nome);
        fgets(nome,70,stdin);
        nome[strcspn(nome, "\n")] = 0;
        if(strlen(nome)==0){
            printf("\nNome nao pode ser vazio");
            return;
        }
        for(int i=0;i<MAX;i++){
            if(strcmp(livro[i].titulo, nome)==0){
                encontrado=1;
                if(livro[i].emprestados>0){
                    printf("\nLivro Encontrado!!, %s quantidade disponivel(%d), quantos você devolverá? ",livro[i].titulo,livro[i].quantidadeDisponivel);
                    scanf("%d",&devolvidos);
                    if(devolvidos<=0 || devolvidos>livro[i].emprestados){
                        printf("\nNúmero invalido!");
                        return;
                    }
                    if(devolvidos>pessoa[selecionado].emprestado){
                        printf("\nVocê não possui essa quantidade de livros emprestados!\n");
                        return;
                    }
                    livro[i].quantidadeDisponivel+=devolvidos;
                    livro[i].emprestados-=devolvidos;
                    pessoa[selecionado].emprestado-=devolvidos;
                    printf("\nA quantidade disponível de %s atual é: %d , e %d foram devolvidos",livro[i].titulo,livro[i].quantidadeDisponivel,devolvidos);
                    break;
                }
                else{
                    printf("\nLivro sem emprestimos");
                    break;
                }
            }       
        }
        if(encontrado==0){
            printf("\nLivro não encontrado");
        } 
        }
    else{
         printf("\nVocê não tem livros emprestados no momento!");
    }
}




