#ifndef LIVROS_H
#define LIVROS_H
#include "structinfo.h"

void cadastrarLivro();

int buscarLivro(int codigo_procurado, struct info *livro);

#endif