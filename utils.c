#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

// Limpa o buffer de entrada 
void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void string_para_minusculas(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}


void limpar_espacos(char *str) {
    if (str == NULL) return;

    int i, j;
    size_t len = strlen(str);
    
    // 1. Remove espaços iniciais 
    for (i = 0; i < len && isspace((unsigned char)str[i]); i++);
    
    if (i > 0) {
        // Shift da string para a esquerda
        for (j = 0; (str[j] = str[i + j]) != '\0'; j++);
        len -= i;
    }
    
    // 2. Remove espaços finais (trailing spaces)
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[--len] = '\0';
    }
}

// Modificar ler_string_segura para usar limpar_espacos
void ler_string_segura(char *str, int max_len) {
    if (fgets(str, max_len, stdin) != NULL) {
        // Remove o newline no final
        size_t len = strlen(str);
        if (len > 0 && str[len - 1] == '\n') {
            str[len - 1] = '\0';
        } else {
            limpar_buffer();
        }
        
        // Aplica a limpeza de espaços após a leitura
        limpar_espacos(str);
    } else {
        str[0] = '\0';
    }
}