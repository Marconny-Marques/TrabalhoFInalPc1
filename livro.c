#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "livro.h"
#include "utils.h" 

// Imprime um único livro formatado
void imprimir_livro(const Livro *livro) {
    if (livro == NULL) return;
    printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n",
           livro->id, livro->titulo, livro->autor, livro->ano, livro->categoria);
}

// Lógica para ler dados de um novo livro do usuário
void ler_dados_livro(Livro *livro, int id) {
    livro->id = id;
    printf("Título: ");
    ler_string_segura(livro->titulo, MAX_STR);
    printf("Autor: ");
    ler_string_segura(livro->autor, MAX_STR);
    printf("Ano: ");
    scanf("%d", &livro->ano);
    limpar_buffer(); // Limpa buffer após scanf
    printf("Categoria: ");
    ler_string_segura(livro->categoria, MAX_STR);
}

// Função de comparação para qsort: Título (usada em vetor.c)
int comparar_livros_titulo(const void *a, const void *b) {
    const Livro *livroA = (const Livro *)a;
    const Livro *livroB = (const Livro *)b;
    return strcmp(livroA->titulo, livroB->titulo);
}

// Função de comparação para qsort: Ano (usada em vetor.c)
int comparar_livros_ano(const void *a, const void *b) {
    const Livro *livroA = (const Livro *)a;
    const Livro *livroB = (const Livro *)b;
    // Ordem crescente: livroA->ano - livroB->ano
    return livroA->ano - livroB->ano; 
}