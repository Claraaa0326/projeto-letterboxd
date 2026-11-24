#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structinfo.h"


void review() {
    int buscarLivro(int codigo_procurado, struct info *livro);
    struct info livro;
    int codigo;
    int escolhareview;
    int avaliacao;
    char nomedigitado[60];
  

    
     printf("Digite o nome do livro\n");//digitar o nome do livro
     fgets(nomedigitado, sizeof(nomedigitado), stdin);
     // guarda na variavel livro.nome, o tamanho maximo é dado por sizeof e stdin é o tipo da entrada, nesse caso o teclado.
     nomedigitado[strcspn(nomedigitado, "\n")] = '\0';
     // Remove o "Enter" (\n) que o fgets salvou no final da string.
     printf("Nome digitado: %s\n", nomedigitado);

     printf("Digite o codigo do livro\n");//digitar o codigo
     scanf("%d", &codigo);
     printf("Codigo digitado: %d\n",codigo);

    

     int encontrou = buscarLivro(codigo, &livro);

 
     if(encontrou) {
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
         printf("Livro nao encontrado. Deseja cadastra-lo\n");
         printf("1- sim \n 2- nao");
         scanf("%d", &escolhareview);

           if(escolhareview == 1) {
                 cadastrarLivro(); // Chama o cadastro direto aqui!
            }   else if(escolhareview == 2) {
                 return; // Apenas sai da função review e volta para o menu da main normalmente
                }  
        }

    
     printf("Avalie o livro (0-5)\n");
     scanf("%d", &avaliacao);

    while(avaliacao < 0 || avaliacao > 5) {
        printf("Avaliacao invalida, digite novamente\n");
        printf("Avalie o livro (0-5)\n");
        scanf("%d", &avaliacao);
    }

    printf("Escreva sua review\n");
    // ler a review e salvar em um arquivo
    printf("Review salva\n");
}