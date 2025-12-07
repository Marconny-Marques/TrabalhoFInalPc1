#include <stdlib.h>
#include <string.h>
#include "mergesort.h"
#include "livro.h"

// Função auxiliar para combinar dois subarrays ordenados
void merge(Livro *arr, int inicio, int meio, int fim, int modo_ordenacao) {
    int i, j, k;
    int n1 = meio - inicio + 1;
    int n2 = fim - meio;

    // Cria arrays temporários
    Livro *L = (Livro *)malloc(sizeof(Livro) * n1);
    Livro *R = (Livro *)malloc(sizeof(Livro) * n2);

    if (L == NULL || R == NULL) {
        // Tratamento de erro básico
        free(L); free(R); 
        return;
    }

    // Copia os dados para os arrays temporários L[] e R[]
    for (i = 0; i < n1; i++)
        L[i] = arr[inicio + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[meio + 1 + j];

    // Intercala os arrays temporários de volta para arr[inicio..fim]
    i = 0; // Índice inicial do primeiro subarray
    j = 0; // Índice inicial do segundo subarray
    k = inicio; // Índice inicial do subarray mesclado

    while (i < n1 && j < n2) {
        int cmp = 0;
        // Determina a função de comparação com base no modo
        if (modo_ordenacao == 1) { // Título
            cmp = comparar_livros_titulo(&L[i], &R[j]);
        } else if (modo_ordenacao == 2) { // Ano
            cmp = comparar_livros_ano(&L[i], &R[j]);
        }
        
        // Se L[i] for menor ou igual a R[j] (ou já estiver na ordem), use L[i]
        if (cmp <= 0) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Copia os elementos restantes de L[], se houver
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copia os elementos restantes de R[], se houver
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
    
    // Libera a memória temporária
    free(L);
    free(R);
}

// Função principal de ordenação recursiva
void merge_sort(Livro *arr, int inicio, int fim, int modo_ordenacao) {
    if (inicio < fim) {
        // Encontra o ponto médio
        int meio = inicio + (fim - inicio) / 2;

        // Chama recursivamente para a primeira e segunda metade
        merge_sort(arr, inicio, meio, modo_ordenacao);
        merge_sort(arr, meio + 1, fim, modo_ordenacao);

        // Combina as duas metades ordenadas
        merge(arr, inicio, meio, fim, modo_ordenacao);
    }
}