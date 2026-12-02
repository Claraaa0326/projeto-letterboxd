#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../headers/structinfo.h"
#include <ctype.h>
#include "../headers/review.h"

//funções que vamos usar dentro da review
int buscarLivro(int codigo_procurado, struct info *livro);
void cadastrarLivro(int codigoPreDefinido, const char *nomePreDefinido);

int mesmo_texto(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void review() {
    
    struct info livro;
    int codigo;
    char codigoTexto[7];
    int escolhareview;//verifica se o livro esta no arquivo ou nao
    int avaliacao;    
    char nomedigitado[60]; //nome que o usuario vai digitar
    char textoreview[500]; //string que guarda a review
    FILE *reviewusuario;  
    FILE *temp;
    int encontrou; //localiza se o livro foi encontrado
    int status;
    char data[20];
    int capitulo;
    char statusTexto[10];
    int valido = 0;
    char codigo_remove[7];
    char linha_original[500];
    char copia[500];

      printf("Deseja fazer review?\n");
      printf("(1)Sim  (2)Não: ");
      scanf("%d", &escolhareview);
      getchar();

      while(escolhareview != 1 && escolhareview !=2) {
         printf("escolha invalida, digite novamente\n");
         scanf("%d", &escolhareview);
      }

      if(escolhareview == 1) {

    
     printf("\nDigite o nome do livro: ");
     fgets(nomedigitado, sizeof(nomedigitado), stdin);
     nomedigitado[strcspn(nomedigitado, "\n")] = '\0';
     // Remove o "Enter" (\n) que o fgets salvou no final da string.

     while (valido == 0) {
      printf("Digite o codigo do livro (6 digitos): ");
      scanf("%6s", codigoTexto);

    // Limpa tudo que sobrou na linha (espaços, caracteres extras e o '\n')
      int c;
      while ((c = getchar()) != '\n' && c != EOF);

      if (strlen(codigoTexto) == 6 && strspn(codigoTexto, "0123456789") == 6) {
          livro.codigo = atoi(codigoTexto);
          valido = 1;
      } else {
          printf("\nCódigo inválido! Digite exatamente 6 digitos numericos.\n");
    }
}

    encontrou = buscarLivro(livro.codigo, &livro);

    if (encontrou) { // se encontrou o código, verifica se o nome digitado pertence a ele
      if (!mesmo_texto(nomedigitado, livro.nome)) {
        // Se o nome digitado não for igual ao nome do livro encontrado, exibe uma mensagem de erro e retorna
        printf("O nome informado não pertence ao código digitado!\n");
        return;
      }
       printf("\nLivro encontrado!\n");
       printf("Código: %d\n", livro.codigo);
      printf("Nome: %s\n", livro.nome);
       printf("Autor: %s\n", livro.autor);
        printf("Ano: %d\n", livro.ano);
       printf("Gênero: %s\n", livro.genero);
     } else {
    printf("Livro não encontrado. Deseja cadastra-lo?\n"); //da a opcao ao usuario
    printf("(1)-Sim  (2)-Não: ");
    scanf("%d%*c", &escolhareview);
    //%*c remove o "Enter" (\n) que o scanf salvou no final da string.

    int codigo_informado = atoi(codigoTexto);
    livro.codigo = codigo_informado; //converte o codigo digitado para inteiro e salva na struct

    if(escolhareview == 1) {
        cadastrarLivro(codigo_informado, nomedigitado);
    }else if(escolhareview == 2) { 
        return; // Sai da função review e volta para o menu da main normalmente
    }  
}

     printf("\nDigite o status do livro\n(1)Lido  (2)Lendo: ");
     scanf("%d", &status);

     while(status != 1 && status != 2) {
        printf("Status inválido! Digite novamente (1)Lido  (2)Lendo: ");
        scanf("%d", &status);
     }
         if(status == 1) {
            printf("\nDigite a data de conclusão - ex:(00/00/0000)\n"); 
            scanf("%s", data); 
            strcpy(statusTexto, "Lido");
            getchar();   
           }else if(status == 2) {
             printf("\nDigite o número do capítulo atual - ex:(00)\n");
             scanf("%d", &capitulo);
             strcpy(statusTexto, "Lendo");
             getchar();
        }
           printf("\nAvalie o livro (0-5): ");

           int c;
           
      while (scanf("%d", &avaliacao) != 1 || avaliacao < 0 || avaliacao > 5) {
        while ((c = getchar()) != '\n' && c != EOF) {}
        printf("Avaliação inválida! Digite novamente (0-5):\n");
      }

      while ((c = getchar()) != '\n' && c != EOF) {}
  

       printf("\nDigite sua review(sua opinião):"); 
       fgets(textoreview, 500, stdin); 
       textoreview[strcspn(textoreview, "\n")] = '\0'; //tira o /n do final

       reviewusuario = fopen("../arquivos/reviewusuario.txt", "a"); //abre o arquivo que vai guardar as reviews

       if(reviewusuario == NULL) {  //ver se o arquivo abre ou nao
           printf("Não foi possível abrir o arquivo\n");
           return ;     
       }

           if(status == 1) {
             fprintf(reviewusuario, "%d|", livro.codigo); 
             fprintf(reviewusuario, "%s|", statusTexto);
             fprintf(reviewusuario, "%s|", data);
             fprintf(reviewusuario, "%d|", avaliacao); 
             fprintf(reviewusuario,"%s\n", textoreview); 
           }

           if(status == 2) {
             fprintf(reviewusuario, "%d|", livro.codigo); 
             fprintf(reviewusuario, "%s|", statusTexto);
             fprintf(reviewusuario, "%d|", capitulo);
             fprintf(reviewusuario, "%d|", avaliacao); 
             fprintf(reviewusuario,"%s\n", textoreview); 
           }
          fclose(reviewusuario); 

          printf("\nReview adicionada com sucesso!\n");

          printf("Deseja voltar para o menu principal?\n");
          printf("(1)Sim  (2)Não: ");
          scanf("%d", &escolhareview);
          if(escolhareview == 2) {
            printf("Saindo do sistema...\n");
            exit(0);
          }else if(escolhareview == 1) {
            return; // Sai da função review e volta para o menu da main normalmente
          }
      }
} 
           
