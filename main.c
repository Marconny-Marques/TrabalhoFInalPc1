#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "livro.h"
#include "vetor.h"
#include "arquivo.h"
#include "utils.h"
#include "login.h"

// Protótipos das funções auxiliares de menu
void menu_listar(VetorLivros *v);
void menu_buscar(VetorLivros *v);
void menu_salvar(VetorLivros *v);
void menu_carregar(VetorLivros *v);
void menu_relatorios(const VetorLivros *v);

// Função principal de exibição do menu
void exibir_menu() {
    printf("\n--- Gerenciador de Livros ---\n");
    printf("1. Cadastrar livro\n");
    printf("2. Listar todos os livros (Ordenar)\n");
    printf("3. Buscar livros\n");
    printf("4. Remover livro por ID\n");
    printf("5. Gerar Relatórios\n");
    printf("6. Salvar Dados\n");
    printf("7. Carregar Dados\n");
    printf("9. Sair\n");
    printf("-------------------------------\n");
    printf("Escolha uma opcao: ");
}

int main() {
    // 1. Carregar dados de arquivo ao iniciar

    if (!realizar_login()) {
        return 0; // Encerra o programa se o login falhar
    }

    // 2. Inicialização do sistema (só ocorre após o login)
    VetorLivros *vetor = inicializar_vetor();
    if (vetor == NULL) {
        printf("ERRO: Falha ao inicializar o sistema. Encerrando.\n");
        return 1;
    }
    
    int opcao;
    // Tenta carregar dados binários ou de texto na inicialização
    if (carregar_binario(vetor, "livros.dat") == 0) {
         carregar_texto(vetor, "livros.txt");
    }

    do {
        exibir_menu();
        if (scanf("%d", &opcao) != 1) {
            opcao = -1; // Opção inválida
        }
        limpar_buffer();

        switch (opcao) {
            case 1: { // Cadastrar Livro
                Livro novo_livro;
                int id_gerado = proximo_id(vetor);
                
                printf("\n--- Novo Cadastro ---\n");
                ler_dados_livro(&novo_livro, id_gerado); 
                
                // Sugestão de Categoria (Funcionalidade Bônus)
                char *sugestao = encontrar_categoria_mais_comum(vetor);
                if (strcmp(sugestao, "N/D") != 0) {
                    printf("Categoria sugerida (mais comum): %s\n", sugestao);
                }

                if (adicionar_livro(vetor, &novo_livro)) {
                    printf("Livro cadastrado com sucesso! ID: %d\n", novo_livro.id);
                } else {
                    printf("ERRO: Falha ao cadastrar o livro (falha de memoria).\n");
                }
                break;
            }
            case 2: // Listar/Ordenar
                menu_listar(vetor);
                break;
            case 3: // Buscar
                menu_buscar(vetor);
                break;
            case 4: { // Remover
                int id_remover;
                printf("Digite o ID do livro a ser removido: ");
                scanf("%d", &id_remover);
                limpar_buffer();
                if (remover_livro(vetor, id_remover)) {
                    printf("Remoção concluída.\n");
                } else {
                    printf("ERRO: Livro com ID %d não encontrado.\n", id_remover);
                }
                break;
            }
            case 5: // Relatórios
                menu_relatorios(vetor);
                break;
            case 6: // Salvar
                menu_salvar(vetor);
                break;
            case 7: // Carregar
                menu_carregar(vetor);
                break;
            case 9: { // Sair
                char resp;
                printf("Deseja salvar os dados antes de encerrar? (S/N): ");
                scanf(" %c", &resp);
                limpar_buffer();
                
                if (resp == 'S' || resp == 's') {
                    if (salvar_binario(vetor, "livros.dat")) {
                        printf("Dados salvos em livros.dat.\n");
                    } else {
                        printf("ERRO: Falha ao salvar os dados.\n");
                    }
                }
                printf("Encerrando o sistema. Até logo!\n");
                break;
            }
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    } while (opcao != 9);

    destruir_vetor(vetor); // Libera toda a memória
    return 0;
}

// Implementações dos submenus (em main.c para simplificar a interacao)
void menu_listar(VetorLivros *v) {
    int sub_opcao;
    printf("\n--- Opções de Listagem ---\n");
    printf("1. Listar sem ordenacao (Ordem de Cadastro)\n");
    printf("2. Ordenar por Título\n");
    printf("3. Ordenar por Ano\n");
    printf("Escolha a opcao: ");
    if (scanf("%d", &sub_opcao) != 1) {
        sub_opcao = -1;
    }
    limpar_buffer();

    if (sub_opcao >= 1 && sub_opcao <= 3) {
        listar_livros(v, sub_opcao);
    } else {
        printf("Opcao invalida.\n");
    }
}

void menu_buscar(VetorLivros *v) {
    int sub_opcao;
    char termo[MAX_STR];

    printf("\n--- Opções de Busca ---\n");
    printf("1. Buscar por Título (substring)\n");
    printf("2. Buscar por Autor\n");
    printf("3. Buscar por Categoria\n");
    printf("Escolha a opcao: ");
    if (scanf("%d", &sub_opcao) != 1) {
        sub_opcao = -1;
    }
    limpar_buffer();

    if (sub_opcao >= 1 && sub_opcao <= 3) {
        printf("Digite o termo de busca: ");
        ler_string_segura(termo, MAX_STR);
        
        switch (sub_opcao) {
            case 1:
                buscar_por_titulo(v, termo);
                break;
            case 2:
                buscar_por_autor(v, termo);
                break;
            case 3:
                buscar_por_categoria(v, termo);
                break;
        }
    } else {
        printf("Opcao invalida.\n");
    }
}

void menu_salvar(VetorLivros *v) {
    int sub_opcao;
    printf("\n--- Opções de Salvamento ---\n");
    printf("1. Salvar em Texto (livros.txt)\n");
    printf("2. Salvar em Binário (livros.dat)\n");
    printf("Escolha a opcao: ");
    if (scanf("%d", &sub_opcao) != 1) {
        sub_opcao = -1;
    }
    limpar_buffer();

    if (sub_opcao == 1) {
        if (salvar_texto(v, "livros.txt")) {
            printf("Dados salvos em livros.txt com sucesso.\n");
        } else {
            printf("Falha ao salvar em livros.txt.\n");
        }
    } else if (sub_opcao == 2) {
        if (salvar_binario(v, "livros.dat")) {
            printf("Dados salvos em livros.dat com sucesso.\n");
        } else {
            printf("Falha ao salvar em livros.dat.\n");
        }
    } else {
        printf("Opcao invalida.\n");
    }
}

void menu_carregar(VetorLivros *v) {
    int sub_opcao;
    printf("\n--- Opções de Carregamento ---\n");
    printf("1. Carregar de Texto (livros.txt)\n");
    printf("2. Carregar de Binário (livros.dat)\n");
    printf("Escolha a opcao: ");
    if (scanf("%d", &sub_opcao) != 1) {
        sub_opcao = -1;
    }
    limpar_buffer();
    
    if (sub_opcao == 1) {
        carregar_texto(v, "livros.txt");
    } else if (sub_opcao == 2) {
        carregar_binario(v, "livros.dat");
    } else {
        printf("Opcao invalida.\n");
    }
}

// Funções de Relatórios (necessitam de implementação no módulo livro.c ou vetor.c)
void menu_relatorios(const VetorLivros *v) {
    if (v->contagem == 0) {
        printf("Não há livros para gerar relatórios.\n");
        return;
    }

    int total_livros = v->contagem;
    printf("\n--- RELATÓRIOS ---\n");
    printf("a) Quantidade total de livros: %d\n", total_livros);

    char categorias[total_livros][MAX_STR];
    int contagens[total_livros];
    int num_categorias = 0;

    for (int i = 0; i < total_livros; i++) {
        int found = 0;
        for (int j = 0; j < num_categorias; j++) {
            if (strcmp(v->dados[i].categoria, categorias[j]) == 0) {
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

    printf("b) Quantidade por categoria:\n");
    for (int i = 0; i < num_categorias; i++) {
        printf("   - %s: %d\n", categorias[i], contagens[i]);
    }
    
    const Livro *mais_antigo = &v->dados[0];
    const Livro *mais_recente = &v->dados[0];
    for (int i = 1; i < total_livros; i++) {
        if (v->dados[i].ano < mais_antigo->ano) {
            mais_antigo = &v->dados[i];
        }
        if (v->dados[i].ano > mais_recente->ano) {
            mais_recente = &v->dados[i];
        }
    }
    printf("c) Livro mais antigo:\n");
    imprimir_livro(mais_antigo);
    printf("c) Livro mais recente:\n");
    imprimir_livro(mais_recente);
    printf("--------------------\n");

    if (v->contagem == 0) {
        printf("Não há livros para gerar relatórios.\n");
        return;
    }

    int sub_opcao;
    printf("\n--- RELATÓRIOS E EXPORTAÇÃO ---\n");
    printf("1. Exibir Relatórios (Totais, Categorias, Antigo/Recente)\n");
    printf("2. Exportar todos os dados para CSV (livros_export.csv)\n");
    printf("Escolha a opcao: ");
    
    if (scanf("%d", &sub_opcao) != 1) {
        sub_opcao = -1;
    }
    limpar_buffer();

    if (sub_opcao == 1) {
        int total_livros = v->contagem;
        printf("\n--- RELATÓRIOS ---\n");
        printf("a) Quantidade total de livros: %d\n", total_livros);
        printf("c) Livro mais recente: ...\n"); 
        printf("--------------------\n");
        
    } else if (sub_opcao == 2) {
        exportar_relatorio_csv(v, "livros_export.csv");
    } else {
        printf("Opcao invalida.\n");
    }
}