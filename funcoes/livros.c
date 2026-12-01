#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "../headers/structinfo.h"
#include "../headers/livros.h"
#include <ctype.h>

// Cria uma função que recebe dois textos (a e b) e devolve um int: 1 se forem iguais (ignorando maiúsculas/minúsculas)
// ou 0 se forem diferentes. O const só promete que a função não vai alterar os textos originais que chegaram nela.
int mesmo_genero(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void cadastrarLivro() {

    struct info livro;
    char codigoStr[20];
    int valido = 0;

    printf("\n--- Cadastro de Livro ---\n");

    while (valido == 0) {
        printf("Digite o codigo do livro (6 digitos):\n");
        fgets(codigoStr, sizeof(codigoStr), stdin);
        codigoStr[strcspn(codigoStr, "\n")] = '\0';

        if (strlen(codigoStr) == 6 && strspn(codigoStr, "0123456789") == 6) {
            livro.codigo = atoi(codigoStr);
            valido = 1;
        } else {
            printf("Codigo invalido! Digite exatamente 6 digitos numericos.\n");
        }
    }

    // 1. Compara o código digitado com os códigos já salvos no estante.txt
    FILE *arquivoLeitura = fopen("../arquivos/estante.txt", "r");
    char linha[256];
    char *campoCodigo;
    int duplicado = 0;

    if (arquivoLeitura != NULL) {
        while (fgets(linha, sizeof(linha), arquivoLeitura) != NULL) {
            if (linha[0] == '\n' || linha[0] == '\r' || linha[0] == '\0') {
                continue;
            }

            campoCodigo = strtok(linha, "|");
            if (campoCodigo == NULL) {
                continue;
            }

            if (atoi(campoCodigo) == livro.codigo) {
                duplicado = 1;
                break;
            }
        }
        fclose(arquivoLeitura);
    }

    // 2. Se já existe, avisa e encerra antes de pedir o resto dos dados
    if (duplicado == 1) {
        printf("Esse livro ja esta cadastrado!\n");
        return;
    }

    // 3. Se não existe, segue para o cadastro normal
    printf("Digite o nome do livro:\n");
    fgets(livro.nome, sizeof(livro.nome), stdin);
    livro.nome[strcspn(livro.nome, "\n")] = '\0';

    printf("Digite o autor do livro:\n");
    fgets(livro.autor, sizeof(livro.autor), stdin);
    livro.autor[strcspn(livro.autor, "\n")] = '\0';

    printf("Digite o ano de publicacao:\n");
    scanf("%d%*c", &livro.ano);

    // printf("Digite o genero:\n");
    // fgets(livro.genero, sizeof(livro.genero), stdin);
    // livro.genero[strcspn(livro.genero, "\n")] = '\0';

    // 4. Valida se o gênero digitado pertence aos 13 gêneros permitidos
    const char *generos_validos[13] = {
        "Novela", "Romance", "Fábula", "Poema", "Aventura",
        "Tragédia", "Conto", "Ficção", "Comédia", "Auto teatral",
        "Ensaio", "Suspense", "Drama"
    };

    int generoValido = 0;

    while (generoValido == 0) {
        printf("Digite o genero:\n");
        fgets(livro.genero, sizeof(livro.genero), stdin);
        livro.genero[strcspn(livro.genero, "\n")] = '\0';

        for (int i = 0; i < 13; i++) {
            if (mesmo_genero(livro.genero, generos_validos[i])) {
                generoValido = 1;
                break;
            }
        }

        if (generoValido == 0) {
                 printf("Genero invalido! Digite um dos generos permitidos:\n"
                     "Novela, Romance, Fábula, Poema, Aventura, Tragédia, Conto, "
                     "Ficção, Comédia, Auto teatral, Ensaio, Suspense, Drama\n");
        }
    }

    FILE *arquivo = fopen("../arquivos/estante.txt", "a");

    if (arquivo == NULL) {
        printf("Erro ao abrir estante.txt!\n");
        return;
    }

    fprintf(arquivo, "%d|%s|%s|%d|%s\n",
            livro.codigo, livro.nome, livro.autor, livro.ano, livro.genero);
    fclose(arquivo);

    printf("Livro cadastrado com sucesso!\n");
}

int buscarLivro(int codigo_procurado, struct info *livro) { //funcao 

  char linha[200];
  FILE *arquivo_estante;

 arquivo_estante = fopen("../arquivos/estante.txt", "r"); //abrindo o arquivo

    if(arquivo_estante == NULL) { //verificando se o arquivo existe
     perror("estante.txt");
     return 0;
   }

     while(fgets(linha, sizeof(linha),arquivo_estante)!= NULL) { //while para ler o arquivo linha por linha

        char *parte = strtok(linha, "|"); //separa a linha em partes, "|" é o caractere
         (*livro).codigo = atoi(parte); //ponteiro que  acessa o codigo na struct e converte a parte para inteiro
     
          if((*livro).codigo == codigo_procurado) {  //verifica se o codigo do livro e igual o codigo que o usuario digitou
           parte = strtok(NULL, "|"); //começa a ler a proxima parte da linha, apos o "|""
           strcpy((*livro).nome, parte);
           parte = strtok(NULL, "|");
           strcpy((*livro).autor, parte);
           parte = strtok(NULL, "|");
           (*livro).ano = atoi(parte);
           parte = strtok(NULL, "|\r\n");
           strcpy((*livro).genero, parte);
           

           fclose(arquivo_estante); //fecha o arquivo 
        
           
            return 1;
          }
     } 
           fclose(arquivo_estante); //fecha o arquivo
    
         return 0;
}
