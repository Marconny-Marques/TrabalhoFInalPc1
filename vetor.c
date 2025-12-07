#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vetor.h"
#include "utils.h"
#include "mergesort.h"

// Inicializa o vetor dinâmico
VetorLivros* inicializar_vetor() {
    VetorLivros *v = (VetorLivros *)malloc(sizeof(VetorLivros));
    if (v == NULL) return NULL; // Tratamento de erro (D. Alocação Dinâmica)

    v->dados = (Livro *)malloc(sizeof(Livro) * TAMANHO_INICIAL);
    if (v->dados == NULL) {
        free(v);
        return NULL; // Tratamento de erro
    }
    
    v->tamanho = TAMANHO_INICIAL;
    v->contagem = 0;
    return v;
}

// Libera a memória alocada (Uso correto de free)
void destruir_vetor(VetorLivros *v) {
    if (v != NULL) {
        free(v->dados); // Libera o array de structs
        free(v);        // Libera a struct de gerenciamento
    }
}

// Determina o próximo ID (simplesmente o número de elementos + 1, assumindo IDs sequenciais)
int proximo_id(const VetorLivros *v) {
    if (v == NULL) return 1;
    return v->contagem + 1; 
}

// Verifica se um ID já existe (F.O. Verificação de ID repetido)
int verificar_id_repetido(const VetorLivros *v, int id) {
    for (int i = 0; i < v->contagem; i++) {
        if (v->dados[i].id == id) {
            return 1; // Repetido
        }
    }
    return 0; // Não repetido
}

// Redimensiona o vetor (Uso adequado de realloc)
int redimensionar_vetor(VetorLivros *v) {
    int novo_tamanho = v->tamanho * 2;
    Livro *novo_dados = (Livro *)realloc(v->dados, sizeof(Livro) * novo_tamanho);
    
    if (novo_dados == NULL) {
        // Falha na realocação
        perror("Erro ao redimensionar o vetor");
        return 0; 
    }
    
    v->dados = novo_dados;
    v->tamanho = novo_tamanho;
    printf("Vetor redimensionado para %d posições.\n", v->tamanho);
    return 1; 
}

// Adiciona um livro ao vetor
int adicionar_livro(VetorLivros *v, const Livro *novo_livro) {
    if (v->contagem >= v->tamanho) {
        if (!redimensionar_vetor(v)) {
            return 0; // Falha ao redimensionar
        }
    }
    
    v->dados[v->contagem] = *novo_livro; // Copia a struct
    v->contagem++;
    return 1;
}

// Lista e ordena os livros
void listar_livros(const VetorLivros *v, int modo_ordenacao) {
    if (v->contagem == 0) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }
    
    // Cria uma cópia temporária do vetor para ordenação (para não alterar a ordem original)
    Livro *temp_dados = (Livro *)malloc(sizeof(Livro) * v->contagem);
    if (temp_dados == NULL) {
        perror("Erro de alocacao para ordenacao");
        return;
    }
    memcpy(temp_dados, v->dados, sizeof(Livro) * v->contagem);

    if (modo_ordenacao == 1) { // Ordenar por título
        printf("\n--- Livros Ordenados por TÍTULO (Merge Sort Recursivo) ---\n");
        // Chama o Merge Sort
        merge_sort(temp_dados, 0, v->contagem - 1, 1); 
        
    } else if (modo_ordenacao == 2) { // Ordenar por ano
        printf("\n--- Livros Ordenados por ANO (Merge Sort Recursivo) ---\n");
        merge_sort(temp_dados, 0, v->contagem - 1, 2);
        
    } else { // Listar sem ordenação
        printf("\n--- Todos os Livros (Ordem de Cadastro) ---\n");
    }
    
    // Imprime o vetor temporário (ordenado ou copiado)
    for (int i = 0; i < v->contagem; i++) {
        imprimir_livro(&temp_dados[i]);
    }

    free(temp_dados);
}

// Remove um livro por ID e reorganiza
int remover_livro(VetorLivros *v, int id) {
    int indice_remocao = -1;
    for (int i = 0; i < v->contagem; i++) {
        if (v->dados[i].id == id) {
            indice_remocao = i;
            break;
        }
    }

    if (indice_remocao == -1) {
        return 0; // Livro não encontrado
    }

    for (int i = indice_remocao; i < v->contagem - 1; i++) {
        v->dados[i] = v->dados[i+1];
    }
    
    v->contagem--;
    printf("Livro ID %d removido com sucesso e vetor reorganizado.\n", id);
    return 1;
}


void buscar_por_titulo(const VetorLivros *v, const char *termo) {
    int encontrados = 0;
    
    // 1. Prepara o termo de busca (converte para minúsculas)
    char termo_lower[MAX_STR];
    strncpy(termo_lower, termo, MAX_STR - 1);
    termo_lower[MAX_STR - 1] = '\0';
    string_para_minusculas(termo_lower); // Converte o termo de busca

    printf("\n--- Resultados da Busca por Título (Substring Insensível a Maiúsculas/Minúsculas, termo:'%s') ---\n", termo);
    
    for (int i = 0; i < v->contagem; i++) {
        // 2. Prepara a string do livro (cria cópia e converte para minúsculas)
        char titulo_lower[MAX_STR];
        strncpy(titulo_lower, v->dados[i].titulo, MAX_STR - 1);
        titulo_lower[MAX_STR - 1] = '\0';
        string_para_minusculas(titulo_lower); // Converte o título do livro

        // 3. Realiza a busca (strstr)
        if (strstr(titulo_lower, termo_lower) != NULL) {
            imprimir_livro(&v->dados[i]);
            encontrados++;
        }
    }
    
    if (encontrados == 0) {
        printf("Nenhum livro encontrado.\n");
    }
}

void buscar_por_autor(const VetorLivros *v, const char *termo) {
    int encontrados = 0;
    char termo_lower[MAX_STR];
    strncpy(termo_lower, termo, MAX_STR - 1);
    termo_lower[MAX_STR - 1] = '\0';
    string_para_minusculas(termo_lower);

    printf("\n--- Resultados da Busca por Autor (Substring Insensível a Maiúsculas/Minúsculas, termo:'%s') ---\n", termo);
    
    for (int i = 0; i < v->contagem; i++) {
        char autor_lower[MAX_STR];
        strncpy(autor_lower, v->dados[i].autor, MAX_STR - 1);
        autor_lower[MAX_STR - 1] = '\0';
        string_para_minusculas(autor_lower);

        if (strstr(autor_lower, termo_lower) != NULL) {
            imprimir_livro(&v->dados[i]);
            encontrados++;
        }
    }
    
    if (encontrados == 0) {
        printf("Nenhum livro encontrado.\n");
    }
}

// Implementação da busca por categoria
void buscar_por_categoria(const VetorLivros *v, const char *termo) {
    int encontrados = 0;

    printf("\n--- Resultados da Busca por Categoria ('%s') ---\n", termo);

    for (int i = 0; i < v->contagem; i++) {
        if (strstr(v->dados[i].categoria, termo) != NULL) {
            imprimir_livro(&v->dados[i]);
            encontrados++;
        }
    }
    
    if (encontrados == 0) {
        printf("Nenhum livro encontrado com o termo na categoria.\n");
    }
}

// Variável estática para armazenar a categoria comum 
static char categoria_comum[MAX_STR] = ""; 

// Encontra a categoria que aparece com mais frequência no vetor
char* encontrar_categoria_mais_comum(const VetorLivros *v) {
    if (v->contagem == 0) {
        strcpy(categoria_comum, "N/D");
        return categoria_comum;
    }

    char categorias[v->contagem][MAX_STR];
    int contagens[v->contagem];
    int num_categorias = 0;
    
    for (int i = 0; i < v->contagem; i++) {
        int found = 0;
        for (int j = 0; j < num_categorias; j++) {
            if (strcasecmp(v->dados[i].categoria, categorias[j]) == 0) { 
                contagens[j]++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(categorias[num_categorias], v->dados[i].categoria);
            contagens[num_categorias] = 1;
            num_categorias++;
        }
    }

    int max_contagem = 0;
    int indice_comum = -1;

    for (int i = 0; i < num_categorias; i++) {
        if (contagens[i] > max_contagem) {
            max_contagem = contagens[i];
            indice_comum = i;
        }
    }

    if (indice_comum != -1) {
        strcpy(categoria_comum, categorias[indice_comum]);
    } else {
        strcpy(categoria_comum, "N/D");
    }
    
    return categoria_comum;
}

