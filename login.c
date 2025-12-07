#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "login.h"
#include "utils.h" 

// Função para verificar as credenciais no arquivo
int verificar_credenciais(const char *usuario, const char *senha) {
    FILE *fp = fopen(ARQUIVO_USUARIOS, "r");
    if (fp == NULL) {
        // Se o arquivo não existir, cria um usuário padrão (admin:123)
        fp = fopen(ARQUIVO_USUARIOS, "w");
        if (fp != NULL) {
            fprintf(fp, "admin;123\n");
            fclose(fp);
            fp = fopen(ARQUIVO_USUARIOS, "r"); // Reabre para leitura
        }
        if (fp == NULL) {
            printf("ERRO: Nao foi possivel criar ou abrir o arquivo de usuarios.\n");
            return 0;
        }
    }

    char linha[MAX_USERNAME + MAX_PASSWORD + 2];
    char usuario_arquivo[MAX_USERNAME];
    char senha_arquivo[MAX_PASSWORD];
    
    int login_sucesso = 0;

    // Converte o input para minúsculas (para busca insensível, bônus!)
    char user_lower[MAX_USERNAME];
    char pass_lower[MAX_PASSWORD];
    strcpy(user_lower, usuario);
    strcpy(pass_lower, senha);
    string_para_minusculas(user_lower);
    string_para_minusculas(pass_lower);


    while (fgets(linha, sizeof(linha), fp) != NULL) {
        // Remove o newline
        linha[strcspn(linha, "\n")] = 0; 
        
        // Formato esperado: usuario;senha
        if (sscanf(linha, "%[^;];%s", usuario_arquivo, senha_arquivo) == 2) {
            
            // Converte as credenciais do arquivo para minúsculas para comparação
            char arquivo_user_lower[MAX_USERNAME];
            char arquivo_pass_lower[MAX_PASSWORD];
            strcpy(arquivo_user_lower, usuario_arquivo);
            strcpy(arquivo_pass_lower, senha_arquivo);
            string_para_minusculas(arquivo_user_lower);
            string_para_minusculas(arquivo_pass_lower);
            
            // Compara os inputs do usuário com as credenciais armazenadas
            if (strcmp(user_lower, arquivo_user_lower) == 0 && strcmp(pass_lower, arquivo_pass_lower) == 0) {
                login_sucesso = 1;
                break;
            }
        }
    }

    fclose(fp);
    return login_sucesso;
}

// Interage com o usuário para obter as credenciais
int realizar_login() {
    char usuario[MAX_USERNAME];
    char senha[MAX_PASSWORD];
    int tentativas = 0;
    const int MAX_TENTATIVAS = 3;

    printf("\n====================================\n");
    printf("        SISTEMA DE LOGIN\n");
    printf("====================================\n");

    while (tentativas < MAX_TENTATIVAS) {
        printf("Usuario: ");
        ler_string_segura(usuario, MAX_USERNAME);
        printf("Senha: ");
        ler_string_segura(senha, MAX_PASSWORD);

        if (verificar_credenciais(usuario, senha)) {
            printf("\nLogin realizado com sucesso! Bem-vindo.\n");
            return 1; // Sucesso
        } else {
            tentativas++;
            printf("Credenciais invalidas. Tentativa %d de %d.\n", tentativas, MAX_TENTATIVAS);
        }
    }

    printf("\nExcesso de tentativas de login. Encerrando o programa.\n");
    return 0; // Falha
}