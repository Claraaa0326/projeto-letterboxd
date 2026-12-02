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

    

    printf("Deseja entrar na lista de desejos?\n");
    printf("(1)Sim (2)Nao\n");
    scanf("%d", &escolha_lista);
    getchar();

        while(escolha_lista != 1 && escolha_lista !=2) {
         printf("escolha invalida, digite novamente");
         scanf("%d", &escolha_lista);
         getchar();
        }
      
        if(escolha_lista == 2) {
            return;
        }
    
  if(escolha_lista == 1) {

    printf("Escolha uma opção:\n");
    printf("(1)Adicionar  (2)Visualizar (3)Remover livro\n");
    scanf("%d", &escolha_lista);
    getchar();

    if(escolha_lista == 1) { //visualizar

      printf("Digite o nome do livro desejado\n");
      fgets(livro_desejado, 60, stdin);
      livro_desejado[strcspn(livro_desejado, "\n")] = '\0';

        arquivo_estante = fopen("../arquivos/estante.txt", "r");

      if(arquivo_estante == NULL) {
       printf("nao foi possivel abrir o arquivo\n");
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
          printf("nao foi possivel abrir o arquivo\n");
          return;
       }

        fprintf(arquivo_lista, "%d|", livro.codigo);
        fprintf(arquivo_lista, "%s|", livro.nome);
        fprintf(arquivo_lista, "%s|", livro.autor);
        fprintf(arquivo_lista, "%s\n",livro.genero);

        fclose(arquivo_lista);

        printf("livro adicionado a lista de desejos\n"); 
      }
                
      else {
        printf("Livro nao encontrado. Deseja cadastra-lo\n"); 
        printf("1- sim \n 2- nao");
        scanf("%d", &escolha_lista);
                    
        if(escolha_lista == 1) { 
          cadastrarLivro(); 
        }          
          else if(escolha_lista == 2) { 
            return; 
          }  
      }               
   }    

  if(escolha_lista == 2) {
            
   printf("Lista de Desejos\n");

   arquivo_lista = fopen("../arquivos/listadesejo.txt", "r");

    if(arquivo_lista == NULL) {
      printf("Erro ao abrir o arquivo\n");
      return;
    }

    while (fgets(linha, sizeof(linha),arquivo_lista)!= NULL){
      parte = strtok(linha, "|"); 
     (livro).codigo = atoi(parte); 
                    
     parte = strtok(NULL, "|");
     strcpy((livro).nome, parte);
  
      parte = strtok(NULL, "|");
      strcpy((livro).autor, parte);
                         
                         
      parte = strtok(NULL, "|");
      strcpy((livro).genero, parte);
      livro.genero[strcspn(livro.genero, "\n")] = '\0';

      printf("%d|",livro.codigo);
      printf("%s|",livro.nome);
      printf("%s|", livro.autor);
      printf("%s\n", livro.genero);

    }
    fclose(arquivo_lista);
  }
              

  if(escolha_lista== 3) { //remover
         
    while (valido == 0) {
     printf("Digite o codigo do livro que deseja remover\n");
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
      }
    }

    fclose(arquivo_lista);
    fclose(temp);

    remove("../arquivos/listadesejo.txt");
    rename("../arquivos/temp.txt", "../arquivos/listadesejo.txt");

    if (removido == 1) {
      printf("livro removido com sucesso\n");
    } else {
      printf("codigo nao encontrado\n");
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
   
   
    printf("Deseja acessar Minhas Reviews?\n");
    printf("(1)Sim  (2)Nao\n");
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
          printf("(1)Ver reviews  (2)Remover review\n");
           scanf("%d", &esc_minhasreviews);

           if(esc_minhasreviews == 1) {

           arquivo_minhasreviews = fopen("../arquivos/reviewusuario.txt", "r");

           printf("abrindo arquivo\n");

           if(arquivo_minhasreviews == NULL) {
             printf("Nao foi possivel abrir o arquivo.\n");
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
                            printf("erro ao encontrar o livro\n");
                            
                          }
               
            }
               fclose(arquivo_minhasreviews);
          }
        }
          if(esc_minhasreviews == 2) {
         
         while (valido == 0) {
           printf("Digite o codigo da review que deseja remover\n");
           scanf("%6s", codigo_remove);
           getchar();

            if (strlen(codigo_remove) == 6 && strspn(codigo_remove, "0123456789") == 6) {
              livro.codigo = atoi(codigo_remove);
              valido = 1;
            }  else {
                printf("\nCódigo inválido! Digite exatamente 6 digitos numericos.\n");
               }
         }
 
            arquivo_minhasreviews = fopen("reviewusuario.txt", "r");
            temp = fopen("temp.txt", "w");

            if(arquivo_minhasreviews == NULL || temp == NULL) {
               printf("erro ao abrir o arquivo\n");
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

             remove("reviewusuario.txt");
             rename("temp.txt", "reviewusuario.txt");

              if(removido = 1) {
               printf("livro removido com sucesso\n");
             }
              else {
                printf("livro nao encontrado\n");
              }

      }
}