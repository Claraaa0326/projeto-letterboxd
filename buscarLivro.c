#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structinfo.h"

 int buscarlivro(int codigo_procurado, struct info *livro) { //funcao 

char linha[200];
FILE *arquivo_estante;

 arquivo_estante = fopen("estante.txt", "r"); //abrindo o arquivo

    if(arquivo_estante == NULL) { //verificando se o arquivo existe
     printf("erro\n");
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
           parte = strtok(NULL, "|");
           strcpy((*livro).genero, parte);
           

           fclose(arquivo_estante); //fecha o arquivo 
        
           
            return 1;
          }
     } 
           fclose(arquivo_estante); //fecha o arquivo
    
         return 0;
}
