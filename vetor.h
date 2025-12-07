#ifndef VETOR_H
#define VETOR_H

#include "livro.h"

#define TAMANHO_INICIAL 10

// Estrutura para gerenciar o vetor dinâmico de Livros
typedef struct {
    Livro *dados; // Ponteiro para o vetor de livros
    int tamanho;  // Capacidade atual do vetor
    int contagem; // Número de livros armazenados (elementos usados)
} VetorLivros;

// Funções
VetorLivros* inicializar_vetor();
void destruir_vetor(VetorLivros *v);
int proximo_id(const VetorLivros *v);
int verificar_id_repetido(const VetorLivros *v, int id);
int redimensionar_vetor(VetorLivros *v);
int adicionar_livro(VetorLivros *v, const Livro *novo_livro);
void listar_livros(const VetorLivros *v, int modo_ordenacao);
int remover_livro(VetorLivros *v, int id);

// Funções de Busca
void buscar_por_titulo(const VetorLivros *v, const char *termo);
void buscar_por_autor(const VetorLivros *v, const char *termo);
void buscar_por_categoria(const VetorLivros *v, const char *termo);
char* encontrar_categoria_mais_comum(const VetorLivros *v);

#endif