#ifndef VEICULO_H
#define VEICULO_H
#define MAX_VEICULOS 100

#include "categoria.h"

// TAD Veiculo: cadastro, busca, controle da disponibilidade e relatórios dos veículos

typedef struct {
	char codigoVeiculo[30];
	char marca[20];
	char modelo[40];
	int categoria;
	int ano;
	float diaria;
	int qtdUnidades;
	int qtdAlugada;
} veiculo;

// Busca e controle da disponibilidade
int buscaVeiculo(veiculo veiculos[], int qtd, char codigo[]);
int unidadeDisponivel(veiculo *v);
void alugarUnidade(veiculo *v);
void devolverUnidade(veiculo *v);

// Operações do Menu
int cadastraVeiculo(veiculo veiculos[], int qtd, categoria categorias[], int qtdCat); // 3
int exibirRelacao(veiculo veiculos[], int qtdVeic, categoria categorias[], int qtdCat); // 4
int exibirVeiculosAlugadosCategoria(veiculo veiculos[], int qtdVeic, categoria categorias[], int qtdCat, int codigo); // 7
int exibirTodosVeiculoAlugadoPorCategoria(veiculo veiculos[], int qtdVeic, categoria categorias[], int qtdCat); // 8

#endif
