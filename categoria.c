#include <stdio.h>
#include <string.h>
#include "categoria.h"
#include "util.h"

// Busca a categoria do código informado, retorna -1 se não encontrar
int buscaCategoria(categoria categorias[], int qtd, int codigo) {
	int i;
	for (i = 0; i < qtd; i++) {
		if (categorias[i].codigoCategoria == codigo) {
			return i;
		}
	}
	return -1;
}

int cadastraCategoria(categoria categorias[], int qtd) { // 1 - Cadastra Categoria
	int codigo, i;
	char nome[20];//vetor auxiliar para caso haja erro não passe valores errados ao struct
	
	if (qtd >= MAX_CATEGORIAS) {
		printf("Número máximo de categorias atingido!\n");
		return 0;
		//verifica se o vetor está preenchido com a qtd que é contada no main e passada por parametro
	}

	printf("Informe o codigo da categoria que deseja cadastrar: ");
	
	if (scanf("%d", &codigo) != 1) {
		printf("\nFalha ao ler o número!\n");
		limpaBuffer();
		return 0;
		//verifica se houve exito no scanf, caso haja ele continua, caso haja algum erro ele retorna 0 voltando para o main
	}

	if (codigo < 1 || codigo > MAX_CATEGORIAS) {
		printf("\nCódigo inválido! Use um valor de 1 a %d.\n", MAX_CATEGORIAS);
		limpaBuffer();
		return 0;
		//verifica se o codigo da categoria está dentro dos parametros pré estabelecidos
	}

	for (i = 0 ; i < qtd; i++) {
		if (categorias[i].codigoCategoria == codigo) {
			printf("\nJá existe uma categoria com esse código!\n");
			limpaBuffer();
			return 0;
		//verifica se o usuario colocou um codigo repetido
		}
	}
	
	printf("\n\nInforme o nome da categoria que deseja cadastrar: ");
	if (scanf(" %19[^\n]", nome) != 1){//verifica se houve erro ao digitar a string, caso haja retorna 0 e volta para o main
		printf("\nErro ao digitar o nome!\n");
		limpaBuffer();
		//limpa buffer para caso haja erro ao digitar a string, 
		return 0;
	}
	limpaBuffer();//limpa o buffer para previnir possiveis erros no programa
	
	//atribui o codigo e o nome informados pelo usuario ao struct, só depois de os dois terem sido lidos com sucesso
	//as variaveis codigo e nome foram usadas por segurança, pois caso haja algum erro o programa não armazena diretamente no struct
	categorias[qtd].codigoCategoria = codigo;
	strcpy(categorias[qtd].nome, nome);
	
	printf("\nCategoria cadastrada com sucesso!\n");
	return 1;

}

int exibirCategoria(categoria categorias[], int qtd) { // 2 - Exibe Categorias
	int i;
	if(qtd == 0) {
		printf("Não há nenhum registro\n");
		return 0;
	}
	for (i = 0; i < qtd; i++){//simplesmente o qtd que é passado com a quantidade qtdCat no main, conta quanto numero de categorias foi inserido o codigo e exibe cada dado em relação a cada posição
		printf("======================================================\n");
		printf("\nCodigo da categoria: %d\n", categorias[i].codigoCategoria);
		printf("\nNome da categoria: %s\n", categorias[i].nome);
		printf("======================================================\n");
	}
	return 1;
}
