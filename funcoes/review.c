#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../headers/structinfo.h"

int buscarLivro(int codigo_procurado, struct info *livro); //funções que vamos usar dentro da review
void cadastrarLivro();

void review() {
    
    struct info livro;
    int codigo; 
    int escolhareview;//verifica se o livro esta no arquivo ou nao
    int avaliacao;    
    char nomedigitado[60]; //nome que o usuario vai digitar
    char textoreview[500]; //string que guarda a review
    FILE *reviewusuario;  
    int encontrou; //localiza se o livro foi encontrado
    int status;
    char data[20];
    int capitulo;
    char statusTexto[10];

    
  
     printf("Digite o nome do livro\n");//digitar o nome do livro
     fgets(nomedigitado, sizeof(nomedigitado), stdin);
     // guarda na variavel livro.nome, o tamanho maximo é dado por sizeof e stdin é o tipo da entrada, nesse caso o teclado.
     nomedigitado[strcspn(nomedigitado, "\n")] = '\0';
     // Remove o "Enter" (\n) que o fgets salvou no final da string.
     printf("Nome digitado: %s\n", nomedigitado);

     printf("Digite o codigo do livro\n");//digitar o codigo
     scanf("%d", &codigo);
     printf("Codigo digitado: %d\n",codigo);
     

      encontrou = buscarLivro(codigo, &livro); // chama a funcao que abre e le o arquivo estante

      if(encontrou) { //se encontrou verifica se o nome digitado pertence ao codigo
         if(strcmp(nomedigitado, livro.nome) !=0) {
            printf("o nome informado nao pertence ao codigo digitado\n");
            return;
        }
        printf("Livro encontrado!\n");
        printf("Codigo: %d\n", livro.codigo);
        printf("Nome: %s\n", livro.nome);
        printf("Autor: %s\n", livro.autor);
        printf("Ano: %d\n", livro.ano);
        printf("Genero: %s\n", livro.genero);
     }
         else {
           printf("Livro nao encontrado. Deseja cadastra-lo\n"); //da a opcao ao usuario
           printf("1- sim \n 2- nao");
           scanf("%d%*c", &escolhareview);

           if(escolhareview == 1) { //se escolheu 1 vai chamar a funcao que cadastra um novo livro
                 cadastrarLivro(); // Chama o cadastro direto aqui!
            }     else if(escolhareview == 2) { 
                   return; // Apenas sai da função review e volta para o menu da main normalmente
                  }  
        }

     printf("Digite o status do livro\n");
     printf("(1)Lido  (2)Lendo\n");
      scanf("%d", &status);

         if(status == 1) {
            printf("digite a data de conclusao:\n Ex:(00/00/0000)\n"); 
            scanf("%s", data); 
            strcpy(statusTexto, "Lido");
            getchar();
            
        }

            if(status == 2) {
             printf("digite o numero do capitulo atual:\n");
             scanf("%d", &capitulo);
             strcpy(statusTexto, "Lendo");
             getchar();
           }

           printf("Avalie o livro (0-5)\n"); 
           scanf("%d", &avaliacao); 
           getchar();

      
         while(avaliacao < 0 || avaliacao > 5) { //condicao para que o usuario digite ate o numero ficar certo
           printf("avaliacao invalida, digite novamente");
           scanf("%d", &avaliacao);
         }
        getchar(); 

       printf("digite sua review\n"); 
       fgets(textoreview, 500, stdin); 
       textoreview[strcspn(textoreview, "\n")] = '\0'; //tira o /n do final

       reviewusuario = fopen("../arquivos/reviewusuario.txt", "a"); //abre o arquivo que vai guardar as reviews

       if(reviewusuario == NULL) {  //ver se o arquivo abre ou nao
           printf("não foi possivel abrir o arquivo\n");
           return ;     
       }

           if(status == 1) {
             fprintf(reviewusuario, "%d|", codigo); 
             fprintf(reviewusuario, "%s|", statusTexto);
             fprintf(reviewusuario, "%s|",data);
             fprintf(reviewusuario, "%d|", avaliacao); 
             fprintf(reviewusuario,"%s\n", textoreview); 
           }

           if(status == 2) {
             fprintf(reviewusuario, "%d|", codigo); 
             fprintf(reviewusuario, "%s|", statusTexto);
             fprintf(reviewusuario, "%d|",capitulo);
             fprintf(reviewusuario, "%d|", avaliacao); 
             fprintf(reviewusuario,"%s\n", textoreview); 
           }
          fclose(reviewusuario); 

           printf("review adicionada com sucesso!\n");

    }

