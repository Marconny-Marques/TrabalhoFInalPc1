#ifndef LIVRO_H
#define LIVRO_H

#define MAX_STR 100 // Tamanho máximo para strings de título, autor, categoria

// Estrutura do Livro
typedef struct {
    int id;
    char titulo[MAX_STR];
    char autor[MAX_STR];
    int ano;
    char categoria[MAX_STR];
} Livro;

// Funções

void imprimir_livro(const Livro *livro);
void ler_dados_livro(Livro *livro, int id);
int comparar_livros_titulo(const void *a, const void *b);
int comparar_livros_ano(const void *a, const void *b);

#endif