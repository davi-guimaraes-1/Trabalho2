#ifndef CATEGORIA_H
#define CATEGORIA_H
#define MAX_CATEGORIAS 10

// TAD Categoria: cadastro, busca e consulta de categorias

typedef struct {
	int codigoCategoria;
	char nome[20];
} categoria;

int buscaCategoria(categoria categorias[], int qtd, int codigo);
int cadastraCategoria(categoria categorias[], int qtd); // 1
int exibirCategoria(categoria categorias[], int qtd); // 2

#endif
