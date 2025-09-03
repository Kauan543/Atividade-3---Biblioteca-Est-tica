#include <stdio.h>
#include <string.h>
#include "biblioteca_estatica.h"

//inicializa biblioteca
void inicializaBiblioteca(Biblioteca *b){
    b->tamanho = 0;
}

//realiza o cadastro
int cadastrarLivro(Biblioteca *b, char *titulo, char *autor, int ano, char *isbn){
    //verifica se esta cheia a biblioteca
    if(b->tamanho >= MAX_LIVRO) return 0;

    //verifica se isbn
    for(int i=0; i<b->tamanho; i++){
        if(strcmp(b->livros[i].isbn, isbn)==0){
            return 0;
        }
    }
    
    Livro *l = &b->livros[b->tamanho];
    strcpy(l->titulo, titulo);
    strcpy(l->autor, autor);
    l->ano = ano;
    strcpy(l->isbn, isbn);
    l->status = DISPONIVEL;
    strcpy(l->NomeUser,"");
    strcpy(l->dataEmprestimo,"");

    b->tamanho++;
    return 1;
}
//consulta se tem o livro, se tiver retorna o endereço de memoria, senao retorna null
Livro* consultarLivro(Biblioteca *b, char *isbn){
    for(int i=0; i < b->tamanho;i++){
        if(strcmp(b->livros[i].isbn, isbn) == 0){
            return &b->livros[i];            
        }
    }
    return NULL;
}
//consulta livro, se nao existir retorna null, se ja tiver emprestado retorna 0 e se estiver disponivel retorna 1
int emprestarLivro(Biblioteca *b, char *isbn, char *usuario, char *data){
    Livro *l = consultarLivro(b, isbn);
    if(l == NULL) return -1;
    if(l->status == EMPRESTADO) return 0;

    l->status = EMPRESTADO;
    strcpy(l->NomeUser, usuario);
    strcpy(l->dataEmprestimo, data);
    return 1;
}
//consulta livro, se nao existir retorna null, se ja tiver disponivel retorna 0 e se estiver emprestado retorna 1
int devolverLivro(Biblioteca *b, char *isbn){
    Livro *l = consultarLivro(b, isbn);
    if(l == NULL) return -1;
    if(l->status == DISPONIVEL) return 0;

    l->status = DISPONIVEL;
    strcpy(l->NomeUser,"");
    strcpy(l->dataEmprestimo,"");
    return 1;
}
void mostraLista(Biblioteca *b){
    printf("\n=== LIVROS CADASTRADOS (%d) ===\n", b->tamanho);
    for (int i = 0; i < b->tamanho; i++) {
        Livro *l = &b->livros[i];
        printf("Titulo: %s\nAutor: %s\nAno: %d\nISBN: %s\nStatus: %s\n",
               l->titulo, l->autor, l->ano, l->isbn,
               l->status == DISPONIVEL ? "DISPONIVEL" : "EMPRESTADO");
        if (l->status == EMPRESTADO) {
            printf("Usuario: %s\nData: %s\n", l->NomeUser, l->dataEmprestimo);
        }
        printf("-----------------------------\n");
    }
}



