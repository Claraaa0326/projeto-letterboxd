#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../headers/structinfo.h"
#include "../headers/funcoesArquivo.h"
#include "../headers/livros.h"
#include "../headers/review.h"

void lista_desejo () {
  
    char livro_desejado[60]; // o que o usuario vai digitar 
    struct  info livro;
    FILE *arquivo_lista;
    int escolha_lista;
    FILE *arquivo_estante;
    FILE *reviewusuario;
    FILE *temp;
    char linha[200];
    char copia[200];
    char *parte;
    int encontrou = 0;
    int valido = 0;
    char codigo_remove[7];
    int removido;

    printf("\nDeseja entrar na lista de desejos?\n");
    printf("(1)Sim (2)Não: ");

    int c;
    while (scanf("%d", &escolha_lista) != 1 || (escolha_lista != 1 && escolha_lista != 2 && escolha_lista != 3)) {
        while ((c = getchar()) != '\n' && c != EOF) {} // limpa o "q21" e o Enter do buffer
        printf("Escolha inválida! Digite novamente: ");
    }
    while ((c = getchar()) != '\n' && c != EOF) {} // limpa o Enter final quando digitar 1 ou 2
      
    if(escolha_lista == 2) {
        return;
    }
    
    if(escolha_lista == 1) {

    printf("\nEscolha uma opção:\n");
    printf("(1)Adicionar  (2)Visualizar (3)Remover livro: ");
    while (scanf("%d", &escolha_lista) != 1 || (escolha_lista != 1 && escolha_lista != 2 && escolha_lista != 3)) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
        printf("Escolha inválida! Digite novamente: ");
    }
    getchar();

    if(escolha_lista == 1) { //Adicionar livro a lista de desejos

      printf("\nDigite o nome do livro desejado: ");
      fgets(livro_desejado, 60, stdin);
      livro_desejado[strcspn(livro_desejado, "\n")] = '\0';

        arquivo_estante = fopen("../arquivos/estante.txt", "r");

      if(arquivo_estante == NULL) {
       printf("Não foi possivel abrir o arquivo\n");
        return;
      }

      while(fgets(linha, sizeof(linha),arquivo_estante)!= NULL) { 

          parte = strtok(linha, "|"); 
          (livro).codigo = atoi(parte); 
          parte = strtok(NULL, "|");
          strcpy((livro).nome, parte);

        if(strcmp(livro_desejado, parte)==0) {
                          
          parte = strtok(NULL, "|");
          strcpy((livro).autor, parte);
          parte = strtok(NULL, "|");
          (livro).ano = atoi(parte);
          parte = strtok(NULL, "|");
          strcpy((livro).genero, parte);
          livro.genero[strcspn(livro.genero, "\n")] = '\0';
          encontrou =1;
          break;
        }
      }

      fclose(arquivo_estante); 
                  
      if(encontrou == 1) {

        arquivo_lista = fopen("../arquivos/listadesejo.txt", "a");
                        
        if(arquivo_lista == NULL) {
          printf("Não foi possível abrir o arquivo\n");
          return;
       }

        fprintf(arquivo_lista, "%d|", livro.codigo);
        fprintf(arquivo_lista, "%s|", livro.nome);
        fprintf(arquivo_lista, "%s|", livro.autor);
        fprintf(arquivo_lista, "%s\n",livro.genero);

        fclose(arquivo_lista);

        printf("Livro adicionado a lista de desejos\n"); 
      }
                
      else {
        printf("Livro não encontrado. Deseja cadastra-lo?\n");
        printf("(1)Sim (2)Não: ");
        scanf("%d", &escolha_lista);
        getchar();

        if (escolha_lista == 1) {
          cadastrarLivro(0, livro_desejado);
        } else if (escolha_lista == 2) {
          return;
        }
      }
   }    

  if(escolha_lista == 2) { //Visualizar lista de desejos
  putchar('\n');
  printf("Lista de Desejos\n");

  arquivo_lista = fopen("../arquivos/listadesejo.txt", "r");

  if(arquivo_lista == NULL) {
    printf("Erro ao abrir o arquivo\n");
    return;
  }

  while (fgets(linha, sizeof(linha), arquivo_lista) != NULL) {
    if (linha[0] == '\n' || linha[0] == '\r' || linha[0] == '\0') {
      continue;
    }

    parte = strtok(linha, "|");
    if (parte == NULL) continue;
    livro.codigo = atoi(parte);

    parte = strtok(NULL, "|");
    if (parte == NULL) continue;
    strcpy(livro.nome, parte);

    parte = strtok(NULL, "|");
    if (parte == NULL) continue;
    strcpy(livro.autor, parte);

    parte = strtok(NULL, "|\r\n");
    if (parte == NULL) continue;
    strcpy(livro.genero, parte);

    printf("%d | %s | %s | %s\n", livro.codigo, livro.nome, livro.autor, livro.genero);
  }

  fclose(arquivo_lista);
}

  if(escolha_lista== 3) { //Remover livro da lista de desejos
         
    while (valido == 0) {
     printf("\nDigite o codigo do livro que deseja remover: ");
     scanf("%6s", codigo_remove);
     getchar();

      if (strlen(codigo_remove) == 6 && strspn(codigo_remove, "0123456789") == 6) {
        valido = 1;
      } else {
        printf("\nCódigo inválido! Digite exatamente 6 digitos numericos.\n");
      }
    }

    arquivo_lista = fopen("../arquivos/listadesejo.txt", "r");
    temp = fopen("../arquivos/temp.txt", "w");

    if (arquivo_lista == NULL || temp == NULL) {
     printf("erro ao abrir o arquivo\n");
      return;
    }

    while (fgets(linha, sizeof(linha), arquivo_lista) != NULL) {
      strcpy(copia, linha);
      parte = strtok(linha, "|");

      if (strcmp(codigo_remove, parte) == 0) {
        removido = 1;
      } else {
        fprintf(temp, "%s", copia);
        // Escreve a linha inteira(copia) no arquivo temporário(temp)
      }
    }

    fclose(arquivo_lista);
    fclose(temp);

    remove("../arquivos/listadesejo.txt");
    // Remove o arquivo original da lista de desejos

    rename("../arquivos/temp.txt", "../arquivos/listadesejo.txt");
    // Renomeia o arquivo temporário, temp que só tem os livros que não foram removidos para virar o novo listadesejo.txt

    if (removido == 1) {
      printf("Livro removido com sucesso!\n");
    } else {
      printf("Código não encontrado\n");
    }
    }
             
  }
}

  void minhas_reviews() {
   char linha_review[200];
   int esc_minhasreviews;
   FILE *arquivo_minhasreviews;
   FILE *temp;
   struct info livro;
   char *parte;
   int codigo, avaliacao;
   char review[200];
   int encontrou = 0;
   char statusTexto[10];
   char data[20];
   int capitulo;
   int valido = 0;
   char linha_original[200];
   char copia[200];
   char codigo_remove[7];
   int removido = 0;
   
   
    printf("Deseja acessar minhas Reviews?\n");
    printf("(1)Sim  (2)Não: ");
    scanf("%d", &esc_minhasreviews);
    fgetchar();

      while (esc_minhasreviews != 1 && esc_minhasreviews !=2){
        printf("Escolha invalida, digite novamente\n");
        printf("(1)Sim  (2)Nao\n");
        scanf("%d", &esc_minhasreviews);
        fgetchar();
      }

        if(esc_minhasreviews == 2) {
          return;
        }

        if(esc_minhasreviews == 1) {

          printf("Escolha a opção:\n");
          printf("(1)Ver reviews  (2)Remover review: ");
           scanf("%d", &esc_minhasreviews);

           if(esc_minhasreviews == 1) {

           arquivo_minhasreviews = fopen("../arquivos/reviewusuario.txt", "r");

           printf("Abrindo arquivo\n");

           if(arquivo_minhasreviews == NULL) {
             printf("Não foi possível abrir o arquivo.\n");
             return;
           }

            while(fgets(linha_review, sizeof(linha_review),arquivo_minhasreviews)!= NULL) { 

              linha_review[strcspn(linha_review, "\r\n")] = '\0';
                    if (linha_review[0] == '\0') { 
                     continue;
                    }

                    parte = strtok(linha_review, "|"); 
                    codigo = atoi(parte); 

                    parte = strtok(NULL, "|");
                    strcpy(statusTexto,parte);
                      if(strcmp(statusTexto, "Lido") == 0) {
                       parte = strtok(NULL, "|");
                       strcpy(data,parte);
                     }

                      if(strcmp(statusTexto, "Lendo") == 0) {
                        parte = strtok(NULL, "|");
                        capitulo = atoi(parte);
                      }
                     parte = strtok(NULL, "|");
                     avaliacao = atoi(parte);

                     parte = strtok(NULL, "|");
                     strcpy(review, parte);
                     review[strcspn(review, "\n")] = '\0';


                      encontrou = buscarLivro(codigo, &livro);

                        if(encontrou) {

                          if(strcmp(statusTexto,"Lido") == 0) {

                           printf("Codigo: %d\n", livro.codigo);
                           printf("Nome: %s\n", livro.nome);
                           printf("Status: %s\n", statusTexto);
                           printf("Data: %s\n", data);
                           printf("Nota: %d\n", avaliacao);
                           printf("Review: %s\n", review);
                           printf("____________________________________\n");
                          }

                          if(strcmp(statusTexto,"Lendo") == 0) {

                           printf("Codigo: %d\n", livro.codigo);
                           printf("Nome: %s\n", livro.nome);
                           printf("Status: %s\n", statusTexto);
                           printf("Capitulo: %d\n", capitulo);
                           printf("Nota: %d\n", avaliacao);
                           printf("Review: %s\n", review);
                           printf("____________________________________\n");
                          }
                        }
                          
                          else{
                            printf("Erro ao encontrar o livro\n");
                            
                          }
               
            }
               fclose(arquivo_minhasreviews);
          }
        }
          if(esc_minhasreviews == 2) {
         
         while (valido == 0) {
           printf("Digite o codigo da review que deseja remover: ");
           scanf("%6s", codigo_remove);
           getchar();

            if (strlen(codigo_remove) == 6 && strspn(codigo_remove, "0123456789") == 6) {
              livro.codigo = atoi(codigo_remove);
              valido = 1;
            }  else {
                printf("\nCódigo inválido! Digite exatamente 6 digitos numericos.\n");
               }
         }
 
           arquivo_minhasreviews = fopen("../arquivos/reviewusuario.txt", "r");

           temp = fopen("../arquivos/temp.txt", "w");

            if(arquivo_minhasreviews == NULL || temp == NULL) {
               printf("Erro ao abrir o arquivo\n");
               return;
            }

              while(fgets(linha_original, sizeof(linha_original),arquivo_minhasreviews)!= NULL){  

               strcpy(copia,linha_original);
              char *parte = strtok(linha_original, "|"); 
              livro.codigo = atoi(parte);

               if(strcmp(codigo_remove, parte) == 0) {
                removido = 1;
               }
                  else {
                   fprintf(temp,"%s", copia);
                  }
            }

             fclose(arquivo_minhasreviews);
             fclose(temp);

             remove("../arquivos/reviewusuario.txt");
             
             rename("../arquivos/temp.txt", "../arquivos/reviewusuario.txt");

              if(removido == 1) {
               printf("\nLivro removido com sucesso!\n");
             }
              else {
                printf("\nLivro não encontrado\n");
              }

      }
}