#include <stdio.h>
#include <stdlib.h>
#include "arquivo.h"

int salvar_texto(const VetorLivros *v, const char *nome_arquivo) {
    FILE *fp = fopen(nome_arquivo, "w");
    if (fp == NULL) {
        perror("Erro ao abrir arquivo para escrita de texto");
        return 0;
    }

    for (int i = 0; i < v->contagem; i++) {
        fprintf(fp, "%d;%s;%s;%d;%s\n",
                v->dados[i].id, v->dados[i].titulo, v->dados[i].autor, 
                v->dados[i].ano, v->dados[i].categoria);
    }

    fclose(fp);
    return 1;
}

int carregar_texto(VetorLivros *v, const char *nome_arquivo) {
    FILE *fp = fopen(nome_arquivo, "r");
    if (fp == NULL) {
        return 0; 
    }

    Livro livro;
    int livros_carregados = 0;
    
    while (fscanf(fp, "%d;%99[^;];%99[^;];%d;%99[^\n]\n", 
                  &livro.id, livro.titulo, livro.autor, &livro.ano, livro.categoria) == 5) {
        
        if (adicionar_livro(v, &livro)) {
            livros_carregados++;
        } else {
            break; 
        }
    }

    fclose(fp);
    printf("%d livros carregados de %s.\n", livros_carregados, nome_arquivo);
    return livros_carregados;
}

int salvar_binario(const VetorLivros *v, const char *nome_arquivo) {
    FILE *fp = fopen(nome_arquivo, "wb");
    if (fp == NULL) {
        perror("Erro ao abrir arquivo para escrita binaria");
        return 0;
    }

    fwrite(&v->contagem, sizeof(int), 1, fp);
    
    if (v->contagem > 0) {
        fwrite(v->dados, sizeof(Livro), v->contagem, fp);
    }

    fclose(fp);
    return 1;
}

int carregar_binario(VetorLivros *v, const char *nome_arquivo) {
    FILE *fp = fopen(nome_arquivo, "rb");
    if (fp == NULL) {
        return 0; // Arquivo não existe
    }

    int contagem_salva = 0;
    
    // 1. Lê a contagem de livros
    if (fread(&contagem_salva, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    if (contagem_salva > 0) {
        // Redimensiona/aloca o vetor para o tamanho exato necessário
        v->dados = (Livro *)realloc(v->dados, sizeof(Livro) * contagem_salva);
        if (v->dados == NULL) {
            perror("Erro ao alocar memoria para carregar binario");
            fclose(fp);
            return 0;
        }
        v->tamanho = contagem_salva;

        // 2. Lê todos os structs de Livro
        size_t lidos = fread(v->dados, sizeof(Livro), contagem_salva, fp);
        if (lidos != contagem_salva) {
            // Ocorreu um erro na leitura do número esperado de structs
            fclose(fp);
            return 0;
        }
        v->contagem = contagem_salva;
    }

    fclose(fp);
    printf("%d livros carregados de %s.\n", v->contagem, nome_arquivo);
    return v->contagem;
}


int exportar_relatorio_csv(const VetorLivros *v, const char *nome_arquivo) {
    FILE *fp = fopen(nome_arquivo, "w");
    if (fp == NULL) {
        perror("Erro ao abrir arquivo para exportacao CSV");
        return 0;
    }

    fprintf(fp, "ID;Título;Autor;Ano;Categoria\n"); 

    for (int i = 0; i < v->contagem; i++) {
        fprintf(fp, "%d;%s;%s;%d;%s\n",
                v->dados[i].id, v->dados[i].titulo, v->dados[i].autor, 
                v->dados[i].ano, v->dados[i].categoria);
    }

    fclose(fp);
    printf("Relatório exportado para '%s' com sucesso.\n", nome_arquivo);
    return 1;
}