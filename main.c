#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "structinfo.h"


void cadastrarLivro();
void listaDesejos();
void relatorio();
void review();
int buscarLivro(int codigo_procurado, struct info *livro);

int main() {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int escolha = 0;

struct info livro;
int codigo;


    
    while(escolha != 6){
        printf("_______ESTANTE COMPARTILHADA______\n\n");
        printf("_______MENU______\n");
        printf("1- Fazer review 📝\n");
        printf("2- Cadastrar novo livro 📖\n");
        printf("3- Listas de desejos ✨\n");
        printf("4- Minhas reviews 📚\n");
        printf("5- Relatório 📊\n");
        printf("6- Sair 🚪\n\n");
        
        printf("Escolha uma opção: ");
        scanf("%d", &escolha);
        getchar();

        switch (escolha) {
            case 1:
                review();
                break;
            case 2:
                cadastrarLivro();
                break;
            case 3:
                listaDesejos();
                break;
            case 4:
                // Minhas reviews
                break;
            case 5:
                relatorio();
                break;
            case 6:
                printf("Saindo do sistema...\n");
                break;
            default:
                printf("Opção inválida, digite um número entre 1 e 6.\n\n");
        }
    }
    return 0;
}