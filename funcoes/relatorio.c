#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../headers/structinfo.h"

void relatorio() {  
    // Contar o número de livros cadastrados
    int qlivros = 0;
    struct info livro;

    FILE *arquivo_estante = fopen("../arquivos/estante.txt", "r");

    while (arquivo_estante != NULL && fgets(livro.nome, sizeof(livro.nome), arquivo_estante) != NULL) {
        qlivros++;
    }
    if (arquivo_estante != NULL) {
        fclose(arquivo_estante);
    }
    // Contar o número de livros lidos e lendo
    char linha_review[200];
    int qtd_lido = 0;
    int qtd_lendo = 0;

    FILE *reviews = fopen("../arquivos/reviewusuario.txt", "r");

    while (reviews != NULL && fgets(linha_review, sizeof(linha_review), reviews) != NULL) {
        char *codigo = strtok(linha_review, "|");
            if (codigo != NULL) {
                int codigo_num = atoi(codigo);
                char *status = strtok(NULL, "|");
                // "continue da onde você parou nessa mesma linha, até o próximo |"

        if (status != NULL) {
            if (strcmp(status, "lido") == 0) {
                qtd_lido++;
            } else if (strcmp(status, "lendo") == 0) {
                qtd_lendo++;
            }
        }
    }
}
    if (reviews != NULL) {
        fclose(reviews);
    }

    // Novela
    // Romance
    // Fábula
    // Poema
    // Aventura
    // Tragédia
    // Conto
    // Ficção
    // Comédia
    // Auto teatral
    // Ensaio
    // Suspense
    // Drama
}