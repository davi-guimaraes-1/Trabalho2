#ifndef LOCACAO_H
#define LOCACAO_H
#define MAX_LOCACOES 1000

#include "data.h"
#include "categoria.h"
#include "veiculo.h"

// TAD Locacao: abertura, fechamento e consulta de locações

typedef struct {
	int numero;
	char codigoVeiculo[30];
	data dataRetirada;
	data dataPrevistaDevolucao;
	data dataDevolucao;
	int status;
	float diariaAtrasoContrato;
	float valorPrevisto;
	float valorPago;
} locacao;

int buscaLocacao(locacao locacoes[], int qtd, int numero);

// Operações do Menu
int realizarAluguel(locacao locacoes[], int qtdLoc, veiculo veiculos[], int qtdVeic, categoria categorias[], int qtdCat); // 5
int realizarDevolucao(locacao locacoes[], int qtdLoc, veiculo veiculos[], int qtdVeic); // 6
int exibirLocacoesAbertasGeral(locacao locacoes[], int qtdLoc); // 9

#endif
