#include <stdio.h>
#include <string.h>
#include "biblioteca_estatica.h"

int main (void){
Biblioteca b;
inicializaBiblioteca(&b);

int opcao;
char titulo [TAM_STRING];
char autor [TAM_STRING];
int ano;
char isbn [TAM_ISBN];
char NomeUser[TAM_STRING];
char dataEmprestimo [11];

    do {
        printf("\n==== SISTEMA DE BIBLIOTECA ====\n");
        printf("1 - Cadastrar livro\n");
        printf("2 - Consultar livro por ISBN\n");
        printf("3 - Emprestar livro\n");
        printf("4 - Devolver livro\n");
        printf("5 - Listar livros\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        getchar(); 

        switch (opcao)
        {
            case 1:

                printf("\nTitulo: ");
                fgets(titulo, TAM_STRING, stdin);
                titulo [strcspn(titulo, "\n")] = 0; // tira \n do fgets

                printf("\nAutor: ");
                fgets(autor, TAM_STRING, stdin);
                autor [strcspn(autor, "\n")] = 0;// tira \n do fgets

                printf("\nISBN: ");
                fgets(isbn, TAM_ISBN, stdin);
                isbn [strcspn(isbn, "\n")]= 0;// tira \n do fgets

                printf("\nAno: ");
                scanf("%d", &ano);
                

                if(cadastrarLivro(&b, titulo, autor, ano, isbn) == 0){
                    printf("Livro ja cadastrado ou biblioteca cheia");
                }
                else{
                    printf("Livro cadastrado!");
                }
                break;

            case 2:

                printf("\nDigite o ISBN do livro desejado: ");
                fgets(isbn, TAM_ISBN, stdin);
                isbn [strcspn(isbn, "\n")]= 0;// tira \n do fgets

                Livro *l;
                if(consultarLivro(&b, isbn) == NULL){
                    printf("Livro nao encontrado!\n");
                }
                else{
                    l=consultarLivro(&b, isbn);
                    printf("Titulo: %s\t  Autor: %s\t Ano:%d\t status:%s", l->titulo, l->autor, l->ano, l->status == DISPONIVEL ? "Disponivel" : "Emprestado");
                }
                break;

            case 3:

                printf("\nDigite o ISBN do livro desejado: ");
                fgets(isbn, TAM_ISBN, stdin);
                isbn [strcspn(isbn, "\n")]= 0; // tira \n do fgets

                printf("\nDigite seu nome completo: ");
                fgets(NomeUser, TAM_STRING, stdin);
                NomeUser [strcspn(NomeUser, "\n")]= 0; // tira \n do fgets

                printf("\nDigite a data de hoje: ");
                fgets(dataEmprestimo, 11, stdin);
                dataEmprestimo [strcspn(dataEmprestimo, "\n")]= 0;
                int resultado = emprestarLivro(&b, isbn, NomeUser, dataEmprestimo);

                if( resultado == -1){
                    printf("Livro nao existe na nossa biblioteca!");
                }
                else if(resultado == 0){
                    printf("Livro ja esta emprestado");
                }
                else{
                    printf("Livro liberado para o emprestimo para o usuario %s", NomeUser);
                }
                break;
                
            
            case 4:
                printf("\nDigite o ISBN do livro desejado: ");
                fgets(isbn, TAM_ISBN, stdin);
                isbn [strcspn(isbn, "\n")]= 0;// tira \n do fgets

                int resultado2 = devolverLivro(&b, isbn);
                if(resultado2== -1){
                    printf("Livro nao existe na nossa biblioteca!");
                }
                else if(resultado2 == 0){
                    printf("Livro ja devolvido!");
                }
                else{
                    printf("Livro devolvido com sucesso!");
                }

                break;

            case 5:
                mostraLista(&b);
                break;

            case 0:
                printf("Saindo...\n");
                break;

            default:
                printf("Opcao invalida");
                }
        
    }
    while(opcao != 0);
    return 0;
}
