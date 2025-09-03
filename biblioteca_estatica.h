#ifndef BIBLIOTECA_ESTATICA_H
#define BIBLIOTECA_ESTATICA_H
#include <stdio.h>

#define MAX_LIVRO 5600//Define o maximo de livros
#define TAM_STRING 100 //tamanho string
#define TAM_ISBN 14

typedef enum {
    DISPONIVEL,
    EMPRESTADO
} StatusLivro;

//estrutura livro
typedef struct 
{
    char titulo [TAM_STRING];
    char autor [TAM_STRING];
    int ano;
    char isbn [TAM_ISBN];
    StatusLivro status;
    char NomeUser[TAM_STRING];
    char dataEmprestimo [11];
}Livro;
//estrutura lista estatica
typedef struct{
    Livro livros[MAX_LIVRO];
    int tamanho;
}Biblioteca;

//funçoes
void inicializaBiblioteca (Biblioteca *b);
int cadastrarLivro(Biblioteca *b, char *titulo, char *autor, int ano, char *isbn);
Livro* consultarLivro(Biblioteca *b, char *isbn);
int emprestarLivro(Biblioteca *b, char *isbn, char *usuario, char *data);
int devolverLivro(Biblioteca *b, char *isbn);
void mostraLista(Biblioteca *b);
#endif