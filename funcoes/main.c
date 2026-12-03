#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "../headers/livros.h"
#include "../headers/structinfo.h"
#include "../headers/funcoesArquivo.h"
#include "../headers/relatorio.h"
#include "../headers/review.h"

int main() {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    // comandos para debugar o teclado windows

    int escolha = 0;

    while(escolha != 6){

        while(escolha != 6){
        printf("\n\n========================================================\n");
        printf("         Bem-vindos à nossa biblioteca virtual         \n");
        printf("                  Ela Lia, Clara Lia                     \n");
        printf("========================================================\n");
        printf("                       ~ MENU ~                         \n\n");
        printf("   1- Fazer review📝\n");
        printf("   2- Cadastrar novo livro📖\n");
        printf("   3- Listas de desejos✨\n");
        printf("   4- Minhas reviews📚\n");
        printf("   5- Relatório🎀\n");
        printf("   6- Sair🤎\n");
        printf("\n========================================================\n");
        
        printf("Escolha uma opção: ");
        scanf("%d", &escolha);
        getchar();

        switch (escolha) {
            case 1:
                review();
                break;
            case 2:
                cadastrarLivro(0, "");
                break;
            case 3:
                 lista_desejo();
                break;
            case 4:
                minhas_reviews();
                break;
            case 5:
                relatorio();
                break;
            case 6:
                printf("Saindo do sistema...\n");
                break;
            default:
                printf("Opção inválida!\n Digite um número entre 1 e 6\n");
        }
    }
    return 0;
}
}