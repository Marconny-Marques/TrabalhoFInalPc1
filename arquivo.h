#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "vetor.h"

// Funções de Arquivo
int salvar_texto(const VetorLivros *v, const char *nome_arquivo);
int carregar_texto(VetorLivros *v, const char *nome_arquivo);
int salvar_binario(const VetorLivros *v, const char *nome_arquivo);
int carregar_binario(VetorLivros *v, const char *nome_arquivo);
int exportar_relatorio_csv(const VetorLivros *v, const char *nome_arquivo); 

#endif