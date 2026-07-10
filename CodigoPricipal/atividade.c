/*
## Atividade em Grupo      
Inicio:29/06
Grupo: 
- Arthur Henrique
- Arthur Ferreira
- Arthur Deivid
- Lucas Goulart

FAZER ALTERAR DADOS USUARIO
FAZER BUSCAR USUARIO
*/

// ============================
//  IMPORTAÇÃO DAS BIBLIOTECAS
// ============================
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#define UMAX 50

// CONSTANTES
const char *categorias[] = {
    "Romance",
    "Conto",
    "Poesia / Poema",
    "Crônica",
    "Biografia e Autobiografia",
    "Memórias e Diários",
    "Jornalismo Literário",
    "Ensaio e Filosofia",
    "Teatro/Dramaturgia",
    "História e Divulgação Científica"
};

// =====================
//  CRIAÇÃO DAS STRUCTS
// =====================
//LIVRO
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

//USUARIO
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
//FUNC LIVRO
void menuLivros(int MAX,Biblioteca livro[MAX],int *livroTotal, int *livroUltimo );
void listagemLivro(int MAX, Biblioteca livro[MAX], int *idTotal);
void buscarLivro(int MAX, Biblioteca livro[MAX], int *idTotal);
void mostrarLivro(Biblioteca livro);
void cadastroLivro(int MAX, Biblioteca livro[MAX], int *idTotal, int *idUltimo);
void excluirLivro(int MAX, Biblioteca livro[MAX], int *idTotal);
void listarCodigoLivro(int MAX, Biblioteca livro[MAX]);
int encontrarCodigoLivro(int MAX, Biblioteca livro[MAX], int codigo);
//ALTERAR LIVRO
void alteracaoLivro(int MAX, Biblioteca livro[MAX], int *idTotal);
void alterarTitulo(int MAX, Biblioteca livro[MAX]);
void alterarAutor(int MAX, Biblioteca livro[MAX]);
void alterarCategoria(int MAX, Biblioteca livro[MAX]);
void alterarAno(int MAX, Biblioteca livro[MAX]);
void alterarQuantidadeTotal(int MAX, Biblioteca livro[MAX]);
void alterarQuantidadeDisponivel(int MAX, Biblioteca livro[MAX]);
//FUNC USER
void menuUsuario(Usuario pessoa[UMAX], int *total);
void cadastroUsuarios(int *total,Usuario pessoa[UMAX]);
void cadastrarNome(Usuario *pessoa);
void cadastrarTelefone(Usuario *pessoa);
void cadastrarEmail(Usuario *pessoa);
void listagemUsuario(Usuario pessoa[UMAX]);
void mostrarUsuario(Usuario pessoa);
void excluirUsuario(int *total, Usuario pessoa[UMAX]);
int encontrarCodigoUsuario(Usuario pessoa[UMAX], int codigo);
void listarCodigoUsuario(Usuario pessoa[UMAX]);
void buscarUsuario(Usuario pessoa[UMAX], int *total);
//ALTERAR USER
void alteracaoUsuario(Usuario pessoa[UMAX], int *total);
void alterarNomeUser(Usuario pessoa[UMAX]);
void alterarTelefoneUser(Usuario pessoa[UMAX]);
void alterarEmailUser(Usuario pessoa[UMAX]);
//MENUS
void menuEmprestimo(int MAX, Biblioteca livro[MAX],Usuario pessoa[UMAX], int *userTotal);
void emprestarLivros(Biblioteca livro[],Usuario pessoa[UMAX], int MAX,int *userTotal);
void devolverLivros(Biblioteca livro[],Usuario pessoa[UMAX], int MAX, int *userTotal);
//RELATORIO
void menuRelatorio(int MAX, Usuario pessoa[UMAX], Biblioteca livro[MAX], int livroTotal);
void RelatorioDisponiveis(int MAX, Biblioteca livro[MAX]);
void RelatorioEmprestados(int MAX, Biblioteca livro[MAX]);
void RelatorioEprestadosUser(Usuario pessoa[UMAX]);
void RelatorioQuantidadeTotal(int MAX, Biblioteca livro[MAX]);
void RelatorioMaisEmprestado(int MAX, Biblioteca livro[MAX]);
// =============
//  FUNÇÃO MAIN
// =============
int main(){
    SetConsoleOutputCP(65001);
    // Variáveis
    int MAX, opcao = -1, livroTotal = 0, livroUltimo = 0, usuarioTotal=0;
    // Inicializando structs
    printf("\n|Quantos livros existem na biblioteca: ");
    scanf("%d", &MAX);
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
        printf("\n|1 - Gerenciar Livros");
        printf("\n|2 - Gerenciar Usuários");
        printf("\n|3 - Emprestimos");
        printf("\n|4 - Relatórios");
        printf("\n|0 - Sair do sistema");
        printf("\n|Digite a opção: ");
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
                menuEmprestimo(MAX, livro,pessoa, &usuarioTotal);
                esperarEnter();
                break;
            case 4: // MENU RELATORIOS
                limpar();
                menuRelatorio(MAX, pessoa, livro, livroTotal);
                esperarEnter();
                break;
            case 0: // Sair do sistema
                break;
            default:
                printf("\n|Opção inválida.\n");
                esperarEnter();
                break;
        }
    }while(opcao != 0);
    printf("\n|Saindo do sistema...");
    esperarEnter();
}
// MENUS
void menuLivros(int MAX,Biblioteca livro[MAX],int *livroTotal, int *livroUltimo ){
    int opcao=-1;
    do{
        limpar();
        printf("\n============== | GESTÃO DE LIVROS | ==========");
        printf("\n|1 - Cadastrar livro");
        printf("\n|2 - Listagem dos livros");
        printf("\n|3 - Buscar livro");
        printf("\n|4 - Alterar dados do livro");
        printf("\n|5 - Excluir livro");
        printf("\n|0 - Voltar ao menu");
        printf("\n|Digite a opção: ");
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
                listagemLivro(MAX, livro, livroTotal);
                esperarEnter();
                break;
            case 3: // Buscar livro
                limpar();
                buscarLivro(MAX, livro, livroTotal);
                esperarEnter();
                break;
            case 4: // Alterar dados do livro
                limpar();
                alteracaoLivro(MAX, livro, livroTotal);
                esperarEnter();
                break;
            case 5: // Excluir livro
                limpar();
                excluirLivro(MAX, livro, livroTotal);
                esperarEnter();
                break;
            case 0: // Sair do menu livros
                break;
            default:
                printf("\n|Opção inválida.\n");
                esperarEnter();
                break;
        }
    }while(opcao != 0);
    printf("\n|Retornando ao menu inicial...\n");
}
void menuUsuario(Usuario pessoa[UMAX], int *total){
    int opcao=-1;
    do{
        limpar();
        printf("\n============== | GESTÃO DE USUÁRIOS | ==========");
        printf("\n|1 - Cadastrar Usuário");
        printf("\n|2 - Listagem de usuários");
        printf("\n|3 - Buscar usuário");
        printf("\n|4 - Alterar de usuário");
        printf("\n|5 - Excluir usuário");
        printf("\n|0 - Voltar ao menu");
        printf("\n|Digite a opção: ");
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
                listagemUsuario(pessoa);
                esperarEnter();
                break;
            case 3: // Buscar usuario
                limpar();
                buscarUsuario(pessoa, total);
                esperarEnter();
                break;
            case 4: // Alterar dados do usuario
                limpar();
                alteracaoUsuario(pessoa, total);
                esperarEnter();
                break;
            case 5: // Excluir usuario
                limpar();
                excluirUsuario(total, pessoa);
                esperarEnter();
                break;
            case 0: // Sair do menu de usuário
                break;
            default:
                printf("\n|Opção inválida.\n");
                esperarEnter();
                break;
        }
    }while(opcao != 0);
    printf("\n|Retornando ao menu inicial...\n");
}
void menuEmprestimo(int MAX, Biblioteca livro[MAX],Usuario pessoa[UMAX], int *userTotal){
    int opcao=-1;
    do{
        limpar();
        printf("\n============== | EMPRESTIMO DE LIVROS | ==========");
        printf("\n|1 - Fazer emprestimo");
        printf("\n|2 - Devolver livro");
        printf("\n|0 - Voltar");
        printf("\n|Digite a opção: ");
        scanf("%d", &opcao);
        limparBuffer();
        switch(opcao){
            case 1: // Emprestimo
                limpar();
                emprestarLivros(livro,pessoa,MAX, userTotal);
                esperarEnter();
                break;
            case 2: // Devolução
                limpar();
                devolverLivros(livro,pessoa,MAX, userTotal);
                esperarEnter();
                break;
            case 0: // Sair do menu de emprestimos
                break;
            default:
                printf("\n|Opção inválida.\n");
                esperarEnter();
                break;
        }
    }while(opcao != 0);
    printf("\n|Retornando ao menu inicial...\n");
}
void menuRelatorio(int MAX, Usuario pessoa[UMAX], Biblioteca livro[MAX], int livroTotal){
    int opcao=-1;
    do{
        limpar();
        printf("\n============== | RELATÓRIOS | ==========");
        printf("\n|1 - Todos os livros ");
        printf("\n|2 - Livros disponíveis");
        printf("\n|3 - Livros emprestados");
        printf("\n|4 - Usuários cadastrados");
        printf("\n|5 - Usuários com empréstimos");
        printf("\n|6 - Quantidade total de livros");
        printf("\n|7 - Livro mais emprestado");
        printf("\n|0 - Voltar ao menu");
        printf("\n|Digite a opção: ");
        scanf("%d", &opcao);
        limparBuffer();
        switch(opcao){
            case 1: 
                limpar();
                printf("\n=== RELATÓRIO DE TODOS OS LIVROS ===\n");
                listagemLivro(MAX,livro,&livroTotal);
                esperarEnter();
                break;
            case 2: 
                limpar();
                RelatorioDisponiveis(MAX,livro);
                esperarEnter();
                break;
            case 3: 
                limpar();
                RelatorioEmprestados(MAX,livro);
                esperarEnter();
                break;
            case 4: 
                limpar();
                printf("\n=== RELATÓRIO DE TODOS OS USUÁRIOS ===\n");
                listagemUsuario(pessoa);
                esperarEnter();
                break;
            case 5: 
                limpar();
                RelatorioEprestadosUser(pessoa);
                esperarEnter();
                break;

            case 6:
                limpar();
                RelatorioQuantidadeTotal(MAX,livro);
                esperarEnter();
                break;

            case 7:
                limpar();
                RelatorioMaisEmprestado(MAX,livro);
                esperarEnter();
                break;

            case 0: // Sair do sistema
                printf("\nRetornando ao menu...");    
                break;
            default:
                printf("\n|Opção inválida.\n");
                esperarEnter();
                break;
        }
    }while(opcao != 0);
} 
// =======================
//  FUNÇÕES GERAIS:
// =======================
void mostrarMenu(){
    printf("\n============== | GESTÃO DE LIVROS | ==========");
    printf("\n|1 - Cadastrar livro");
    printf("\n|2 - Listagem dos livros");
    printf("\n|3 - Buscar livro");
    printf("\n|4 - Alterar dados do livro");
    printf("\n|5 - Excluir livro");
    printf("\n|0 - Sair do sistema");
    printf("\n|Digite a opção: ");
}
void limparBuffer(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
void esperarEnter(){
    printf("\n|Digite enter para continuar: ");
    getchar();
}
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
            printf("|Número de caractéres excedeu o número máximo.\n");
            texto[0] = '\0';
        }
    }while(strlen(texto) == 0);
    strcpy(destino, texto);
}
void limpar(){
    system("cls");
}
// =======================
//  FUNÇÕES DOS LIVROS:
// =======================
void cadastroLivro(int MAX, Biblioteca livro[MAX], int *idTotal, int *idUltimo){
    int valor;
    int pos = -1;

    // Procura qualquer espaço livre no vetor inteiro
    for (int i = 0; i < MAX; i++){
        if (livro[i].excluido){
            pos = i;
            break;
        }
    }

    if (pos == -1){
        printf("\n|Número máximo de livros diferentes alcançado, exclua um livro para adicionar um novo.\n");
        return;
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
        for (int i = 0; i < 10; i++){
            printf("\n|%d - %s", i + 1, categorias[i]);
        }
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
    livro[pos].emprestados = 0;
    (*idTotal)++;
    printf("\n|Cadastro feito com sucesso!\n");
    printf("\n|Sua biblioteca tem espaço para mais %d livros.",MAX-*idTotal);
}
void listagemLivro(int MAX, Biblioteca livro[MAX], int *idTotal){
    if (*idTotal == 0){
        printf("\n|Você não tem nenhum livro cadastrado.\n");
        return;
    }
    printf("======= | LISTAGEM DE LIVROS | ======");
    for (int i = 0; i < MAX; i++){
        if (!livro[i].excluido){
            mostrarLivro(livro[i]);
        }
    }
}
void mostrarLivro(Biblioteca livro){
    printf("\n----------------------------------------");
    printf("\n|Código: %d", livro.codigo);
    printf("\n|Título: %s", livro.titulo);
    printf("\n|Autor: %s", livro.autor);
    printf("\n|Categoria: %s", categorias[livro.categoria]);
    printf("\n|Ano do Livro: %d", livro.ano);
    printf("\n|Quantidade total: %d", livro.quantidadeTotal);
    printf("\n|Quantidade disponível: %d", livro.quantidadeDisponivel);
    printf("\n|Quantidade de Empréstimos: %d",livro.emprestados);
    printf("\n----------------------------------------\n");
}
void buscarLivro(int MAX, Biblioteca livro[MAX], int *idTotal){
    char busca[81];
    int opcao, codigo, encontrado=0, pos;
    if (*idTotal == 0){
        printf("\n|Você não tem nenhum livro cadastrado.\n");
        return;
    }
    do{
        printf("\n|Quer buscar o livro de qual maneira?");
        printf("\n|1 - Buscar por título");
        printf("\n|2 - Buscar pelo código");
        printf("\n|Opção: ");
        scanf("%d", &opcao);
        switch (opcao){
        case 1:{
            limparBuffer();
            lerTexto(busca, sizeof(busca), "\n|Digite o título do livro que quer buscar: ");
            for (int i = 0; i < MAX; i++){
                if (!livro[i].excluido && strcmp(livro[i].titulo, busca) == 0){encontrado = 1;pos = i;}
            }
            break;
        }
        case 2:{
            listarCodigoLivro(MAX,livro);
            printf("\n|Digite o código do livro que você quer buscar: ");
            scanf("%d", &codigo);
            pos = encontrarCodigoLivro(MAX, livro,codigo);
            if (pos >= 0){encontrado = 1;}
            getchar();
            break;
        }
        default:
            printf("|Valor inválido.");
    }
    }while(opcao < 1 || opcao > 2);
    if (encontrado){
        printf("======= | LIVRO ENCONTRADO | =======");
        mostrarLivro(livro[pos]);
    }
    else{
        printf("\n|Livro não encontrado.\n");
    }
}
void alteracaoLivro(int MAX, Biblioteca livro[MAX], int *idTotal){
    int opcao;
    if (*idTotal == 0){
        printf("\n|Você não tem nenhum livro cadastrado.\n");
        return;
    }
    do{
        printf("======= ALTERAÇÃO DE DADOS =======");
        printf("\n|1 - Título");
        printf("\n|2 - Autor");
        printf("\n|3 - Categoria");
        printf("\n|4 - Ano");
        printf("\n|5 - Quantidade Total");
        printf("\n|6 - Quantidade Disponível");
        printf("\n|0 - Retornar ao menu inicial.");
        printf("\n|Opcao: ");
        scanf("%d", &opcao);
        limparBuffer();
        switch (opcao){
            case 1: limpar(); alterarTitulo(MAX, livro); esperarEnter(); break;
            case 2: limpar(); alterarAutor(MAX, livro); esperarEnter(); break;
            case 3: limpar(); alterarCategoria(MAX, livro); esperarEnter(); break;
            case 4: limpar(); alterarAno(MAX, livro); esperarEnter(); break;
            case 5: limpar(); alterarQuantidadeTotal(MAX, livro); esperarEnter(); break;
            case 6: limpar(); alterarQuantidadeDisponivel(MAX, livro); esperarEnter(); break;
            case 0: break;
            default: printf("\n|Opção inválida.\n"); break;
        }
    }while(opcao != 0);
    printf("\n|Retornando ao menu inicial...\n");
}
void excluirLivro(int MAX, Biblioteca livro[MAX], int *idTotal){
    int codigo;
    if (*idTotal == 0){
        printf("\n|Você não tem nenhum livro cadastrado.\n");
        return;
    }
    listarCodigoLivro(MAX, livro);
    printf("\n|Digite o código do livro que deseja excluir: ");
    scanf("%d", &codigo);
    limparBuffer();
    int pos = encontrarCodigoLivro(MAX, livro, codigo);
    if (pos != -1){
        if (livro[pos].emprestados > 0){
            printf("\n|Não é possível excluir este livro, pois ele possui empréstimos ativos.\n");
            printf("|Quantidade emprestada: %d\n", livro[pos].emprestados);
            return;
        }
        livro[pos].excluido = 1;
        printf("\n|Livro \"%s\" excluído com sucesso!\n", livro[pos].titulo);
        (*idTotal)--;
    }   
    else{
        printf("\n|Livro não encontrado.\n");
    }
}
int encontrarCodigoLivro(int MAX, Biblioteca livro[MAX], int codigo){
    for (int i = 0; i < MAX; i++){
        if (!livro[i].excluido && livro[i].codigo == codigo){
            return i;
        }
    }
    return -1;
}
void alterarTitulo(int MAX, Biblioteca livro[MAX]){
    int codigo, pos;
    listarCodigoLivro(MAX,livro);
    printf("\n|Digite o código do livro que você deseja alterar o título: ");
    scanf("%d", &codigo);
    limparBuffer();
    pos = encontrarCodigoLivro(MAX, livro,codigo);
    if (pos == -1){
        printf("\n|Livro não encontrado.\n");
        return;
    }
    lerTexto(livro[pos].titulo, 81, "\nDigite o NOVO título do livro: ");
    printf("\n|Título alterado com sucesso.\n");
}
void alterarAutor(int MAX, Biblioteca livro[MAX]){
    int codigo, pos;
    listarCodigoLivro(MAX,livro);
    printf("\n|Digite o código do livro que você deseja alterar o autor: ");
    scanf("%d", &codigo);
    limparBuffer();
    pos = encontrarCodigoLivro(MAX, livro,codigo);
    if (pos == -1){
        printf("\n|Livro não encontrado.\n");
        return;
    }
    lerTexto(livro[pos].autor, 81, "\n|Digite o NOVO nome do autor do livro: ");
    printf("\n|Autor alterado com sucesso.\n");
}
void alterarCategoria(int MAX, Biblioteca livro[MAX]){
    int codigo, pos, valor;
    listarCodigoLivro(MAX,livro);
    printf("\n|Digite o código do livro que você deseja alterar a categoria: ");
    scanf("%d", &codigo);
    limparBuffer();
    pos = encontrarCodigoLivro(MAX, livro,codigo);
    if (pos == -1){
        printf("\n|Livro não encontrado.\n");
        return;
    }
    printf("\n===== CATEGORIAS =====");
    for (int i = 0; i < 10; i++){
        printf("\n|%d - %s", i + 1, categorias[i]);
    }
    do{
        printf("\n|Digite o número que será a nova categoria do livro: ");
        scanf("%d", &valor);
        limparBuffer();
        if (valor < 1 || valor > 10){
            printf("\n|Categoria inválida!\n");
        }
    }while(valor < 1 || valor > 10);
    livro[pos].categoria = valor - 1;
    printf("\n|Categoria alterada com sucesso.\n");
}
void alterarAno(int MAX, Biblioteca livro[MAX]){
    int codigo, pos;
    int valor_digitado;
    listarCodigoLivro(MAX,livro);
    printf("\n==== Alterar ano do livro ====\n");
    printf("\n|Digite o código do livro que queira alterar: ");
    scanf("%d", &codigo);
    limparBuffer();
    pos = encontrarCodigoLivro(MAX, livro,codigo);
    if (pos == -1){
        printf("\n|Código do livro não encontrado!\n");
        return;
    }
    printf("\n|Ano atual cadastrado do livro: %d\n", livro[pos].ano);
    do{
        printf("\n|Digite o novo ano do livro: ");
        scanf("%d", &valor_digitado);
        limparBuffer();
        if (valor_digitado <= 0){
            printf("\n|Valor inválido, digite um valor acima de 0.\n");
        }
    }while(valor_digitado <= 0);
    livro[pos].ano = valor_digitado;
    printf("\n|Ano do livro alterado com sucesso!\n");
}
void alterarQuantidadeTotal(int MAX, Biblioteca livro[MAX]){
    int codigo, pos;
    int novo;
    listarCodigoLivro(MAX,livro);
    printf("\n|Digite o código do livro que gostaria de alterar a quantidade total: ");
    scanf("%d", &codigo);
    limparBuffer();
    pos = encontrarCodigoLivro(MAX, livro,codigo);
    if (pos == -1){
        printf("\n|Código inválido!\n");
        return;
    }
    do{
        printf("\n|Qual será a nova quantidade total desse livro? (Mínimo %d): ", livro[pos].emprestados);
        scanf("%d", &novo);
        limparBuffer();
        if (novo < livro[pos].emprestados){
            printf("\n|Número inválido, não pode ser menor que a quantidade disponível.\n");
        }
        else if (novo == livro[pos].quantidadeTotal){
            printf("\n|Livro já cadastrado com essa quantidade!\n");
        }
    }while(novo == livro[pos].quantidadeTotal || novo < livro[pos].emprestados);
    livro[pos].quantidadeTotal = novo;
    printf("\n|Quantidade total alterada com sucesso do livro %s\n", livro[pos].titulo);
    livro[pos].quantidadeDisponivel = livro[pos].quantidadeTotal - livro[pos].emprestados;
    printf("\n|Quantidade disponivel alterada para %d.",livro[pos].quantidadeDisponivel);
}
void alterarQuantidadeDisponivel(int MAX, Biblioteca livro[MAX]){
    int codigo, pos;
    int novo;
    listarCodigoLivro(MAX,livro);
    printf("\n|Digite o código do livro que gostaria de alterar a quantidade disponível: ");
    scanf("%d", &codigo);
    limparBuffer();
    pos = encontrarCodigoLivro(MAX, livro,codigo);
    if (pos == -1){
        printf("\n|Código inválido!\n");
        return;
    }

    do{
        printf("\n|Qual será a nova quantidade disponível desse livro? (máximo %d): ", livro[pos].quantidadeTotal);
        scanf("%d", &novo);
        limparBuffer();

        if (novo > livro[pos].quantidadeTotal || novo < 0){
            printf("\n|Número inválido.\n");
        }
        else if (novo == livro[pos].quantidadeDisponivel){
            printf("\n|Livro já cadastrado com essa quantidade!\n");
        }
    }while(novo == livro[pos].quantidadeDisponivel || novo < 0 || novo > livro[pos].quantidadeTotal);
    livro[pos].quantidadeDisponivel = novo;
    printf("\n|Quantidade alterada com sucesso do livro %s\n", livro[pos].titulo);
}
void listarCodigoLivro(int MAX, Biblioteca livro[MAX]){
    printf("\n|Lista de livros na biblíoteca:\n");
    for (int i = 0; i < MAX; i++){
        if (!livro[i].excluido){
            printf("|Código %d : %s\n", livro[i].codigo, livro[i].titulo);
        }
    }
}
// =======================
//  FUNÇÕES DOS USUÁRIOS:
// =======================
void cadastroUsuarios(int *total, Usuario pessoa[UMAX]){
    int pos = -1, repetido = 0, codigo;
    if (*total >= UMAX){
        printf("\n|Número máximo de usuários cadastrados!");
        return;
    }
    for (int i = 0; i < UMAX; i++){
        if (pessoa[i].excluido){
            pos = i;
            break;
        }
    }
    if (pos == -1){
        printf("\n|Não há espaço livre para cadastrar usuário.");
        return;
    }
    do{
        repetido = 0;
        printf("\n|Digite o código do usuário: ");
        scanf("%d", &codigo);
        if (codigo <= 0){
            printf("\n|Código não pode ser 0 ou menor que 0");            
        }
        for (int i = 0; i < UMAX; i++){
            if (!pessoa[i].excluido && codigo == pessoa[i].codigo){
                printf("\n|Código já cadastrado anteriormente");
                repetido = 1;
            }
        }
    } while(codigo <= 0 || repetido != 0);
    pessoa[pos].codigo = codigo;
    cadastrarNome(&pessoa[pos]);
    cadastrarTelefone(&pessoa[pos]);
    cadastrarEmail(&pessoa[pos]);
    pessoa[pos].emprestado = 0;
    pessoa[pos].excluido = 0;
    (*total)++;
}
void cadastrarNome(Usuario *pessoa){
    limparBuffer();
    lerTexto(pessoa->nome, 81, "\n|Digite o Nome do Usuário (MAX 80 CARÁCTERES): ");
}
void cadastrarTelefone(Usuario *pessoa){
    char telefone[15];
    do{
        lerTexto(telefone, 15, "\n|Digite seu número no formato DDD XXXXXXXXX: ");
        if(strlen(telefone)<=10){
            printf("\n|Número inválido!!");
            printf("\n|Use um telefone válido.");
        }
        else{
            strcpy(pessoa->telefone,telefone);
            printf("\n|Número cadastrado com sucesso!");
        }
    }while(strlen(telefone)<=10);    
}
void cadastrarEmail(Usuario *pessoa){
    char email[81];
    limparBuffer();
    do{
        lerTexto(email, 81, "\n|Digite seu Email, deve conter @.com ou @.br(MAX 80 CARÁCTERES): ");
        if(strchr(email,'@')==NULL || (strstr(email,".com")==NULL && strstr(email,".br")==NULL)){
        printf("\n|Seu email precisa conter (@.com ou @.br): ");
        }
        else{
            strcpy(pessoa->email,email);
        }
    }while(strchr(email,'@')==NULL || (strstr(email,".com")==NULL && strstr(email,".br")==NULL));
}
void listagemUsuario(Usuario pessoa[UMAX]){
    int userAtivo = 0;
    printf("======= | LISTAGEM DE USUÁRIOS | ======");
    for (int i = 0; i < UMAX; i++){
        if (!pessoa[i].excluido){
            mostrarUsuario(pessoa[i]);
            userAtivo = 1;
        }
    }
    if (!userAtivo){
        printf("\n|Você não tem nenhum usuário cadastrado.\n");
    }
}
void mostrarUsuario(Usuario pessoa){
    printf("\n----------------------------------------");
    printf("\n|Código: %d", pessoa.codigo);
    printf("\n|Nome: %s", pessoa.nome);
    printf("\n|Telefone: %s", pessoa.telefone);
    printf("\n|Email: %s", pessoa.email);
    printf("\n|Empréstimos: %d",pessoa.emprestado);
    printf("\n----------------------------------------\n");
}
void excluirUsuario(int *total, Usuario pessoa[UMAX]){
    int codigo;
    if (*total == 0){
        printf("\n|Você não tem nenhum usuário cadastrado.\n");
        return;
    }
    listarCodigoUsuario(pessoa);
    printf("\n|Digite o código do usuário que deseja excluir: ");
    scanf("%d", &codigo);
    limparBuffer();
    int pos = encontrarCodigoUsuario(pessoa, codigo);
    if (pos != -1){

        if (pessoa[pos].emprestado > 0){
            printf("\n|Não é possível excluir este usuário, pois ele possui empréstimos ativos.\n");
            printf("|Quantidade de empréstimos ativos: %d\n", pessoa[pos].emprestado);
            return;
        }

        pessoa[pos].excluido = 1;
        printf("\n|Usuário \"%s\" excluído com sucesso!\n", pessoa[pos].nome);
        (*total)--;
    }   
    else{
        printf("\n|Usuário não encontrado.\n");
    }
}
void listarCodigoUsuario(Usuario pessoa[UMAX]){
    printf("\n|Lista de usuários no sistema:\n");
    for (int i = 0; i < UMAX; i++){
        if (!pessoa[i].excluido){
            printf("|Código %d : %s\n", pessoa[i].codigo, pessoa[i].nome);
        }
    }
}
int encontrarCodigoUsuario(Usuario pessoa[UMAX], int codigo){
    for (int i = 0; i < UMAX; i++){
        if (!pessoa[i].excluido && pessoa[i].codigo == codigo){
            return i;
        }
    }
    return -1;
}
void buscarUsuario(Usuario pessoa[UMAX], int *total){
    int opcao, codigo, encontrado=0, pos;
    if (*total == 0){
        printf("\n|Você não tem nenhum usuário cadastrado.\n");
        return;
    }
    do{
            listarCodigoUsuario(pessoa);
            printf("\n|Digite o código do usuário que você quer buscar: ");
            scanf("%d", &codigo);
            pos = encontrarCodigoUsuario(pessoa,codigo);
            if (pos >= 0){encontrado = 1;}
            getchar();
            break;
    }while(opcao < 1 || opcao > 2);
    if (encontrado){
        printf("======= | USUÁRIO ENCONTRADO | =======");
        mostrarUsuario(pessoa[pos]);
    }
    else{
        printf("\n|Usuário não encontrado.\n");
    }
}
void alteracaoUsuario(Usuario pessoa[UMAX], int *total){
    int opcao;
    if (*total == 0){
        printf("\n|Você não tem nenhum usuário cadastrado.\n");
        return;
    }
    do{
        printf("======= ALTERAÇÃO DE DADOS =======");
        printf("\n|1 - Nome");
        printf("\n|2 - Telefone");
        printf("\n|3 - Email");
        printf("\n|0 - Retornar ao menu inicial.");
        printf("\n|Opcao: ");
        scanf("%d", &opcao);
        limparBuffer();
        switch (opcao){
            case 1: limpar(); //alterarEmail
            alterarNomeUser(pessoa);
            esperarEnter(); break;
            case 2: limpar(); //alterarTelefone
            alterarTelefoneUser(pessoa);
            esperarEnter(); break;
            case 3: limpar(); //alterarEmail; 
            alterarEmailUser(pessoa);
            esperarEnter(); break;
            case 0: break;
            default: printf("\n|Opção inválida.\n"); break;
        }
    }while(opcao != 0);
    printf("\n|Retornando ao menu inicial...\n");
}
void alterarNomeUser(Usuario pessoa[UMAX]){
    int codigo, pos;
    listarCodigoUsuario(pessoa);
    printf("\n|Digite o código do usuário que você deseja alterar o nome: ");
    scanf("%d", &codigo);
    limparBuffer();
    pos = encontrarCodigoUsuario(pessoa,codigo);
    if (pos == -1){
        printf("\n|Usuário não encontrado.\n");
        return;
    }
    lerTexto(pessoa[pos].nome, 81, "\n|Digite o NOVO nome do usuário(MAX 80 CARACTERES): ");
    printf("\n|Nome alterado com sucesso.\n");
}
void alterarTelefoneUser(Usuario pessoa[UMAX]){
    char telefone[15];
    int codigo, pos;

    listarCodigoUsuario(pessoa);
    printf("\n|Digite o código do usuário que você deseja alterar o telefone: ");
    scanf("%d", &codigo);
    limparBuffer();
    pos = encontrarCodigoUsuario(pessoa,codigo);
    if (pos == -1){
        printf("\n|Usuário não encontrado.\n");
        return;
    }
    do{
        lerTexto(telefone, 15, "\n|Digite seu NOVO número no formato DDD XXXXXXXXX: ");
        if(strlen(telefone)<=10){
            printf("\n|Número inválido!!");
            printf("\n|Use um telefone válido.");
        }
        else{
            strcpy(pessoa[pos].telefone,telefone);
            printf("\n|Número cadastrado com sucesso!");
        }
    }while(strlen(telefone)<=10); 
}
void alterarEmailUser(Usuario pessoa[UMAX]){
    char email[81];
    int codigo, pos;

    listarCodigoUsuario(pessoa);
    printf("\n|Digite o código do usuário que você deseja alterar o telefone: ");
    scanf("%d", &codigo);
    limparBuffer();
    pos = encontrarCodigoUsuario(pessoa, codigo);
    if (pos == -1){
        printf("\n|Usuário não encontrado.\n");
        return;
    }
    do{
        lerTexto(email, 81, "\n|Digite seu NOVO Email, deve conter @.com ou @.br(MAX 80 CARÁCTERES): ");
        if(strchr(email,'@')==NULL || (strstr(email,".com")==NULL && strstr(email,".br")==NULL)){
        printf("\n|Seu email precisa conter (@.com ou @.br): ");
        }
        else{
            strcpy(pessoa[pos].email,email);
        }
    }while(strchr(email,'@')==NULL || (strstr(email,".com")==NULL && strstr(email,".br")==NULL));
}
// ==============
//  EMPRESTIMOS:
// ==============
void emprestarLivros(Biblioteca livro[],Usuario pessoa[UMAX], int MAX, int *userTotal){
    int codigo, encontrado=0;
    char nome[70];
    if (*userTotal == 0){
        printf("|Nenhum usuário cadastrado");
        return;
    }
    listarCodigoUsuario(pessoa);
    printf("\n|Digite o código do usuário que você deseja alterar o nome: ");
    scanf("%d", &codigo);
    limparBuffer();
    int pos = encontrarCodigoUsuario(pessoa,codigo);
    if (pos == -1){
        printf("\n|Usuário não encontrado.\n");
        return;
    }
    do{
        printf("\n|Seja Bem-vindo %s, informe o título do livro que gostaria de pegar:",pessoa[pos].nome);
        fgets(nome,70,stdin);
        nome[strcspn(nome, "\n")] = 0;
        if(strlen(nome)==0){
            printf("\n|Nome não pode ser vazío");
            return;
        }
    }while(strlen(nome)==0);
    for(int i=0;i<MAX;i++){
        if(!livro[i].excluido && strcmp(livro[i].titulo, nome)==0){
            encontrado=1;
            if(livro[i].quantidadeDisponivel>0){
                printf("\n|Livro Encontrado:%s  ",livro[i].titulo);
                livro[i].quantidadeDisponivel=livro[i].quantidadeDisponivel-1;
                livro[i].emprestados+=1;
                pessoa[pos].emprestado+=1;
                printf("\n|Você pegou um livro emprestado.");
                printf("\n|A quantidade disponível atual do livro %s agora é %d.",livro[i].titulo,livro[i].quantidadeDisponivel);
                break;
            }
            else{
                printf("\n|Livro já esgotado");
                break;
            }
        }         
    } 
    if(encontrado==0){
        printf("\n|Livro não encontrado");
    }
}
void devolverLivros(Biblioteca livro[],Usuario pessoa[UMAX], int MAX, int *userTotal){
    int codigo, devolvidos, encontrado=0;
    char nome[70];
    if (*userTotal == 0){
        printf("|Nenhum usuário cadastrado");
        return;
    }
    listarCodigoUsuario(pessoa);
    printf("\n|Digite o código do usuário que você deseja alterar o nome: ");
    scanf("%d", &codigo);
    limparBuffer();
    int pos = encontrarCodigoUsuario(pessoa,codigo);
    if (pos == -1){
        printf("\n|Usuário não encontrado.\n");
        return;
    }
    encontrado=0;
    if(pessoa[pos].emprestado>=1){
        do{
            printf("\n|Seja Bem-vindo %s, informe o título do livro que deseja devolver:",pessoa[pos].nome);
            fgets(nome,70,stdin);
            nome[strcspn(nome, "\n")] = 0;
            if(strlen(nome)==0){
                printf("\n|Nome não pode ser vazio");
            }
        }while(strlen(nome)==0);
        for(int i=0;i<MAX;i++){
            if(strcmp(livro[i].titulo, nome)==0){
                encontrado=1;
                if(livro[i].emprestados>0){
                    printf("\n|Livro Encontrado: %s  Quantidade emprestada total desse livro é %d, quantos você devolverá? ",livro[i].titulo,livro[i].emprestados);
                    scanf("%d",&devolvidos);
                    if(devolvidos<=0 || devolvidos>livro[i].emprestados){
                        printf("\n|Número invalido!");
                        limparBuffer();
                        return;
                    }
                    if(devolvidos>pessoa[pos].emprestado){
                        printf("\n|Você não possui essa quantidade de livros emprestados!\n");
                        limparBuffer();
                        return;
                    }
                    livro[i].quantidadeDisponivel+=devolvidos;
                    livro[i].emprestados-=devolvidos;
                    pessoa[pos].emprestado-=devolvidos;
                    printf("\n|A quantidade disponível do livro \"%s\" atual é: %d",livro[i].titulo,livro[i].quantidadeDisponivel);
                    limparBuffer();
                    break;
                }
                else{
                    printf("\n|Livro sem emprestimos");
                    break;
                }
            }       
        }
        if(encontrado==0){
            printf("\n|Livro não encontrado");
        } 
        }
    else{
         printf("\n|Você não tem livros emprestados no momento!");
    }
}
// =============
//  RELATÓRIOS
// ============
void RelatorioDisponiveis(int MAX, Biblioteca livro[MAX]){

    int encontrou=0;

    printf("\n=== RELATÓRIO DOS LIVROS DISPONÍVEIS ===\n");
    for(int i=0; i<MAX;i++){
        if(!livro[i].excluido && livro[i].quantidadeDisponivel>0){
            mostrarLivro(livro[i]);
            encontrou = 1;
        }
    }
    if(!encontrou){
        printf("\n|Nenhum livro disponível.\n");
    }
}
void RelatorioEmprestados(int MAX, Biblioteca livro[MAX]){

    int encontrou=0;

    printf("\n=== RELATÓRIO DOS LIVROS EMPRESTADOS ===\n");
    for(int i=0; i<MAX;i++){
        if(!livro[i].excluido && livro[i].emprestados>0){
            mostrarLivro(livro[i]);
            encontrou = 1;
        }
    }
    if(!encontrou){
        printf("\n|Nenhum livro disponível.\n");
    }
}
void RelatorioEprestadosUser(Usuario pessoa[UMAX]){

    int encontrou=0;

    printf("\n=== RELATÓRIO DOS EMPRÉSTIMOS DE USUÁRIOS ===\n");
    for(int i=0; i<UMAX;i++){
        if(!pessoa[i].excluido && pessoa[i].emprestado>0){
            mostrarUsuario(pessoa[i]);
            encontrou = 1;
        }
    }
    if(!encontrou){
        printf("\n|Nenhum usuário disponível.\n");
    }
}
void RelatorioQuantidadeTotal(int MAX, Biblioteca livro[MAX]){
    int contador=0;

    for(int i=0;i<MAX;i++){
        if(!livro[i].excluido){
             contador+=livro[i].quantidadeTotal;
        }    
    }
    printf("\n=== RELATÓRIO DA QUANTIDADE TOTAL DE LIVROS ===\n");
    printf("\n|Quantidade total de livros:  %d",contador);
}
void RelatorioMaisEmprestado(int MAX, Biblioteca livro[MAX]){
    int maior=0;
    int maiorIndice=-1;

    for(int i=0;i<MAX;i++){
        if(!livro[i].excluido && livro[i].emprestados>maior){
             maior=livro[i].emprestados;
             maiorIndice=i;
        }    
    }
    printf("\n=== RELATÓRIO DO LIVRO MAIS EMPRESTADO ===\n");

    if(maiorIndice==-1){
        printf("\n|Nenhum livro foi emprestado ainda");
        return;
    }
    printf("\n|Livro com maior quantidade de emprestimos ativos:");
    mostrarLivro(livro[maiorIndice]);
    
}







        
            
     
