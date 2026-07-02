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
#include <stdlib.h>
#include <string.h>
#include <windows.h>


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
    int excluido;
} Biblioteca;


// ========================
//  PROTÓTIPOS DAS FUNÇÕES
// ========================
void mostrarMenu();
void esperarEnter();
void limparBuffer();
void listagem(int MAX, Biblioteca livro[MAX], int idTotal);
void alteracao(int MAX, Biblioteca livro[MAX], int idTotal);
void buscarLivro(int MAX, Biblioteca livro[MAX], int idTotal);
void mostrarLivro(Biblioteca livro);
void limpar();
void cadastro(int MAX, Biblioteca livro[MAX], int *idTotal, int *idUltimo);
void excluirLivro(int MAX, Biblioteca livro[MAX], int idTotal);

void AlterarTitulo(int MAX, Biblioteca livro[MAX], int idTotal);
void AlterarAutor(int MAX, Biblioteca livro[MAX], int idTotal);
void AlterarCategoria(int MAX, Biblioteca livro[MAX], int idTotal);
void alterarAno(int MAX, Biblioteca livro[MAX], int idTotal);
void alterarQuantidadeTotal(int MAX, int idTotal, Biblioteca livro[MAX]);
void alterarQuantidadeDisponivel(int MAX, int idTotal, Biblioteca livro[MAX]);

// =============
//  FUNÇÃO MAIN
// =============
int main(){
    // Console em português
    SetConsoleOutputCP(65001);

    // Variáveis
    int MAX, opcao = -1, idTotal = 0, idUltimo = 0;

    // Inicializando struct biblioteca
    printf("\nQuantos livros existem na biblioteca: ");
    scanf("%d", &MAX);
    limparBuffer();
    Biblioteca livro[MAX];
    printf("\nSua biblioteca tem espaço para %d livros.\n", MAX);

    for (int i = 0; i < MAX; i++){
        livro[i].excluido = 1; // 1 = slot vazio/excluído, 0 = ocupado
    }

    // Menu
    do{
        limpar();
        mostrarMenu();
        scanf("%d", &opcao);
        limparBuffer();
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
            case 5: // Excluir livro
                limpar();
                excluirLivro(MAX, livro, idTotal);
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


// =======================
//  ESTRUTURA DAS FUNÇÕES
// =======================

// Função para mostrar a parte visual do menu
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

// Limpa o restante do buffer de entrada (o \n deixado pelo scanf, por exemplo)
void limparBuffer(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Função para esperar o enter
void esperarEnter(){
    printf("\nDigite enter para continuar: ");
    getchar();
}

// Lê uma linha de texto validando que não é vazia e não excede 'tamanho' caracteres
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
            printf("|Número de caracteres excedeu o número requisitado.\n");
            texto[0] = '\0';
        }
    }while(strlen(texto) == 0);
    strcpy(destino, texto);
}

// Cadastro do livro
void cadastro(int MAX, Biblioteca livro[MAX], int *idTotal, int *idUltimo){
    int valor;
    int pos = -1;

    // Procura um slot livre (excluído) reaproveitável
    for (int i = 0; i < *idTotal; i++){
        if (livro[i].excluido){
            pos = i;
            break;
        }
    }

    // Se não achou slot livre, usa uma posição nova (se houver espaço)
    if (pos == -1){
        if (*idTotal < MAX){
            pos = *idTotal;
            (*idTotal)++;
        }
        else{
            printf("Número máximo de livros diferentes alcançado, exclua um livro para adicionar um novo.\n");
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
        printf("|Digite o Ano de publicação do livro: ");
        scanf("%d", &valor);
        limparBuffer();
        if (valor <= 0){
            printf("|Valor inválido, digite um valor acima de 0.\n");
        }
    }while(valor <= 0);
    livro[pos].ano = valor;

    // Categoria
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
        scanf("%d", &valor);
        limparBuffer();
        if (valor < 1 || valor > 10){
            printf("|Opção inválida.\n");
        }
    }while(valor < 1 || valor > 10);
    livro[pos].categoria = valor - 1;

    // Quantidade total
    do{
        printf("|Digite a quantidade total desse livro na biblioteca: ");
        scanf("%d", &valor);
        limparBuffer();
        if (valor <= 0){
            printf("|Valor inválido, deve ser maior que 0.\n");
        }
    }while(valor <= 0);
    livro[pos].quantidadeTotal = valor;

    // Quantidade disponível
    do{
        printf("|Digite a quantidade disponível desse livro na biblioteca: ");
        scanf("%d", &valor);
        limparBuffer();
        if (valor < 0 || valor > livro[pos].quantidadeTotal){
            printf("|Valor inválido, deve ser entre 0 e a quantidade total.\n");
        }
    }while(valor < 0 || valor > livro[pos].quantidadeTotal);
    livro[pos].quantidadeDisponivel = valor;

    livro[pos].excluido = 0;

    printf("\nCadastro feito com sucesso!\n");
}

// Função para listar livros
void listagem(int MAX, Biblioteca livro[MAX], int idTotal){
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
        case 0: printf("Romance"); break;
        case 1: printf("Conto"); break;
        case 2: printf("Poesia / Poema"); break;
        case 3: printf("Crônica"); break;
        case 4: printf("Biografia e Autobiografia"); break;
        case 5: printf("Memórias e Diários"); break;
        case 6: printf("Jornalismo Literário"); break;
        case 7: printf("Ensaio e Filosofia"); break;
        case 8: printf("Teatro/Dramaturgia"); break;
        case 9: printf("História e Divulgação Científica"); break;
        default: printf("Desconhecida"); break;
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
        printf("Você não tem nenhum livro cadastrado.\n");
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
        printf("Digite o código do livro que você quer buscar: ");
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
void alteracao(int MAX, Biblioteca livro[MAX], int idTotal){
    int opcao;
    if (idTotal == 0){
        printf("Você não tem nenhum livro cadastrado.\n");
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
                AlterarTitulo(MAX, livro, idTotal);
                break;
            case 2:
                AlterarAutor(MAX, livro, idTotal);
                break;
            case 3:
                AlterarCategoria(MAX, livro, idTotal);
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
    printf("Retornando ao menu inicial.\n");
}

// Função para excluir um livro (exclusão lógica)
void excluirLivro(int MAX, Biblioteca livro[MAX], int idTotal){
    int codigo;
    int encontrado = 0;

    if (idTotal == 0){
        printf("Você não tem nenhum livro cadastrado.\n");
        return;
    }

    printf("Digite o código do livro que deseja excluir: ");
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

void limpar(){
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// =========================
//  FUNÇÕES ALTERAÇÃO LIVRO
// =========================

// Encontra o índice do livro (ativo) pelo código, ou -1 se não achar
int encontrarIndicePorCodigo(int MAX, Biblioteca livro[MAX], int idTotal, int codigo){
    for (int i = 0; i < idTotal; i++){
        if (!livro[i].excluido && livro[i].codigo == codigo){
            return i;
        }
    }
    return -1;
}

// Alterar título
void AlterarTitulo(int MAX, Biblioteca livro[MAX], int idTotal){
    int codigo, idx;

    printf("Digite o código do livro que você deseja alterar o título: ");
    scanf("%d", &codigo);
    limparBuffer();

    idx = encontrarIndicePorCodigo(MAX, livro, idTotal, codigo);
    if (idx == -1){
        printf("\nLivro não encontrado.\n");
        return;
    }

    lerTexto(livro[idx].titulo, 81, "Digite o NOVO título do livro: ");
    printf("Título alterado com sucesso.\n");
}

// Alterar autor
void AlterarAutor(int MAX, Biblioteca livro[MAX], int idTotal){
    int codigo, idx;

    printf("Digite o código do livro que você deseja alterar o autor: ");
    scanf("%d", &codigo);
    limparBuffer();

    idx = encontrarIndicePorCodigo(MAX, livro, idTotal, codigo);
    if (idx == -1){
        printf("\nLivro não encontrado.\n");
        return;
    }

    lerTexto(livro[idx].autor, 81, "Digite o NOVO nome do autor do livro: ");
    printf("Autor alterado com sucesso.\n");
}

// Alterar categoria
void AlterarCategoria(int MAX, Biblioteca livro[MAX], int idTotal){
    int codigo, idx, valor;

    printf("Digite o código do livro que você deseja alterar a categoria: ");
    scanf("%d", &codigo);
    limparBuffer();

    idx = encontrarIndicePorCodigo(MAX, livro, idTotal, codigo);
    if (idx == -1){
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
            printf("Categoria inválida!\n");
        }
    }while(valor < 1 || valor > 10);

    livro[idx].categoria = valor - 1;
    printf("Categoria alterada com sucesso.\n");
}

// Alterar Ano
void alterarAno(int MAX, Biblioteca livro[MAX], int idTotal){
    int codigo, idx;
    int valor_digitado;

    printf("\n==== Alterar ano do livro ====\n");
    printf("Digite o código do livro que queira alterar: ");
    scanf("%d", &codigo);
    limparBuffer();

    idx = encontrarIndicePorCodigo(MAX, livro, idTotal, codigo);
    if (idx == -1){
        printf("-- Código do livro não encontrado! --\n");
        return;
    }

    printf("\nAno atual cadastrado do livro: %d\n", livro[idx].ano);
    do{
        printf("Digite o novo ano do livro: ");
        scanf("%d", &valor_digitado);
        limparBuffer();
        if (valor_digitado <= 0){
            printf("Valor inválido, digite um valor acima de 0.\n");
        }
    }while(valor_digitado <= 0);

    livro[idx].ano = valor_digitado;
    printf("\n-- Ano do livro alterado com sucesso! --\n");
}

// Alterar Quantidade total
void alterarQuantidadeTotal(int MAX, int idTotal, Biblioteca livro[MAX]){
    int codigo, idx;
    int novo;

    for (int i = 0; i < idTotal; i++){
        if (!livro[i].excluido){
            printf("Código %d : %s\n", livro[i].codigo, livro[i].titulo);
        }
    }

    printf("\nDigite o código do livro que gostaria de alterar a quantidade total: ");
    scanf("%d", &codigo);
    limparBuffer();

    idx = encontrarIndicePorCodigo(MAX, livro, idTotal, codigo);
    if (idx == -1){
        printf("Código inválido!\n");
        return;
    }

    do{
        printf("Qual será a nova quantidade total desse livro? (mínimo %d, disponíveis atuais): ", livro[idx].quantidadeDisponivel);
        scanf("%d", &novo);
        limparBuffer();

        if (novo < livro[idx].quantidadeDisponivel){
            printf("Número inválido, não pode ser menor que a quantidade disponível.\n");
        }
        else if (novo == livro[idx].quantidadeTotal){
            printf("Livro já cadastrado com essa quantidade!\n");
        }
    }while(novo == livro[idx].quantidadeTotal || novo < livro[idx].quantidadeDisponivel);

    livro[idx].quantidadeTotal = novo;
    printf("Quantidade alterada com sucesso do livro %s\n", livro[idx].titulo);
}

// Alterar Quantidade disponível
void alterarQuantidadeDisponivel(int MAX, int idTotal, Biblioteca livro[MAX]){
    int codigo, idx;
    int novo;

    for (int i = 0; i < idTotal; i++){
        if (!livro[i].excluido){
            printf("Código %d : %s\n", livro[i].codigo, livro[i].titulo);
        }
    }

    printf("\nDigite o código do livro que gostaria de alterar a quantidade disponível: ");
    scanf("%d", &codigo);
    limparBuffer();

    idx = encontrarIndicePorCodigo(MAX, livro, idTotal, codigo);
    if (idx == -1){
        printf("Código inválido!\n");
        return;
    }

    do{
        printf("Qual será a nova quantidade disponível desse livro? (máximo %d): ", livro[idx].quantidadeTotal);
        scanf("%d", &novo);
        limparBuffer();

        if (novo > livro[idx].quantidadeTotal || novo < 0){
            printf("Número inválido.\n");
        }
        else if (novo == livro[idx].quantidadeDisponivel){
            printf("Livro já cadastrado com essa quantidade!\n");
        }
    }while(novo == livro[idx].quantidadeDisponivel || novo < 0 || novo > livro[idx].quantidadeTotal);

    livro[idx].quantidadeDisponivel = novo;
    printf("Quantidade alterada com sucesso do livro %s\n", livro[idx].titulo);
}