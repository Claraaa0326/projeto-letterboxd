#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../headers/structinfo.h"
#include "../headers/relatorio.h"

#define MAX_LIVROS 500
#define QTD_GENEROS 13

void relatorio() {  
    // Contar o número de livros cadastrados e carregar dados da estante
    int qlivros = 0;
    char linha[200];

    struct info estante[MAX_LIVROS];
    int total_estante = 0;

    FILE *arquivo_estante = fopen("../arquivos/estante.txt", "r");

    while (arquivo_estante != NULL && fgets(linha, sizeof(linha), arquivo_estante) != NULL) {
        linha[strcspn(linha, "\r\n")] = '\0';
        if (linha[0] == '\0') {
            continue;
        }
        qlivros++;

        if (total_estante < MAX_LIVROS) {
            char copia_estante[200];
            strcpy(copia_estante, linha);

            // Formato esperado na estante: codigo|nome|autor|ano|genero
            char *cod_estante = strtok(copia_estante, "|");
            char *nome_estante = strtok(NULL, "|");
            strtok(NULL, "|"); // autor
            strtok(NULL, "|"); // ano
            char *genero_estante = strtok(NULL, "|");

            if (cod_estante != NULL && genero_estante != NULL) {
                estante[total_estante].codigo = atoi(cod_estante);
                if (nome_estante != NULL) {
                    strcpy(estante[total_estante].nome, nome_estante);
                }
                strcpy(estante[total_estante].genero, genero_estante);
                total_estante++;
            }
        }
    }

    if (arquivo_estante != NULL) {
        fclose(arquivo_estante);
    }

    // 13 gêneros literários fixos e seus respectivos contadores de livros lidos
    const char *generos[QTD_GENEROS] = {
        "Novela", "Romance", "Fábula", "Poema", "Aventura",
        "Tragédia", "Conto", "Ficção", "Comédia", "Auto teatral",
        "Ensaio", "Suspense", "Drama"
    };
    int qtd_genero[QTD_GENEROS] = {0};

    // Contar o número de livros lidos, lendo e lidos por gênero
    char linha_review[600];
    int qtd_lido = 0;
    int qtd_lendo = 0;

    FILE *reviews = fopen("../arquivos/reviewusuario.txt", "r");

    while (reviews != NULL && fgets(linha_review, sizeof(linha_review), reviews) != NULL) {
        linha_review[strcspn(linha_review, "\r\n")] = '\0';
        char *codigo = strtok(linha_review, "|");
        if (codigo != NULL) {
            int codigo_num = atoi(codigo);
            char *status = strtok(NULL, "|");
            char *data_ou_cap = strtok(NULL, "|"); // data (se Lido) ou capitulo (se Lendo)
            (void)data_ou_cap;

            if (status != NULL) {
                if (strcmp(status, "Lido") == 0) {
                    qtd_lido++;

                    // Procura o livro pelo código na estante para descobrir o gênero
                    for (int i = 0; i < total_estante; i++) {
                        if (estante[i].codigo == codigo_num) {
                            for (int g = 0; g < QTD_GENEROS; g++) {
                                if (strcmp(estante[i].genero, generos[g]) == 0) {
                                    qtd_genero[g]++;
                                    break;
                                }
                            }
                            break;
                        }
                    }
                } else if (strcmp(status, "Lendo") == 0) {
                    qtd_lendo++;
                }
            }
        }
    }

    if (reviews != NULL) {
        fclose(reviews);
    }

    // Contar o número de livros na lista de desejos
    int qtd_desejos = 0;
    char linha_desejos[200];

    FILE *arquivo_desejos = fopen("../arquivos/listadesejo.txt", "r");

    while (arquivo_desejos != NULL && fgets(linha_desejos, sizeof(linha_desejos), arquivo_desejos) != NULL) {
        linha_desejos[strcspn(linha_desejos, "\r\n")] = '\0';
        if (linha_desejos[0] != '\0') {
            qtd_desejos++;
        }
    }

    if (arquivo_desejos != NULL) {
        fclose(arquivo_desejos);
    }

    // Encontrar o gênero literário mais lido
    int idx_mais_lido = 0;
    for (int g = 1; g < QTD_GENEROS; g++) {
        if (qtd_genero[g] > qtd_genero[idx_mais_lido]) {
            idx_mais_lido = g;
        }
    }

    // Salvar todas as informações do relatório em relatorio.txt
    FILE *arquivo_relatorio = fopen("../arquivos/relatorio.txt", "w");

    if (arquivo_relatorio != NULL) {
        fprintf(arquivo_relatorio, "================ RELATORIO DE LEITURA ================\n");
        fprintf(arquivo_relatorio, "Livros cadastrados: %d\n", qlivros);
        fprintf(arquivo_relatorio, "Livros na lista de desejos: %d\n", qtd_desejos);
        fprintf(arquivo_relatorio, "Livros lidos: %d\n", qtd_lido);
        fprintf(arquivo_relatorio, "Livros lendo: %d\n", qtd_lendo);

        fprintf(arquivo_relatorio, "\n--- Livros lidos por genero ---\n");
        for (int g = 0; g < QTD_GENEROS; g++) {
            fprintf(arquivo_relatorio, "%s: %d\n", generos[g], qtd_genero[g]);
        }

        fprintf(arquivo_relatorio, "\n--- Genero mais lido ---\n");
        if (qtd_genero[idx_mais_lido] > 0) {
            fprintf(arquivo_relatorio, "%s (%d)\n", generos[idx_mais_lido], qtd_genero[idx_mais_lido]);
        } else {
            fprintf(arquivo_relatorio, "Nenhum\n");
        }

        fprintf(arquivo_relatorio, "======================================================\n");

        fclose(arquivo_relatorio);
        printf("Relatorio gerado com sucesso em ../arquivos/relatorio.txt!\n");
    } else {
        printf("Erro ao criar o arquivo relatorio.txt!\n");
    }
}