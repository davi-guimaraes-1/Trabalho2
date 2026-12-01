/* TRABALHO DE ALGORITMOS E ESTRUTURAS DE DADOS
   NOME DO SISTEMA DESENVOLVIDO: Locadora de Carros
   COMPONENTES: Davi Guimarães, Gustavo Brzesky, Henrique Paiva
   DATA: (data da última alteração) */

#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include "util.h"
#include "categoria.h"
#include "veiculo.h"
#include "locacao.h"

int main(void) {
	int qtdVeic = 0, qtdCat = 0, qtdLoc = 0;//contadores de elementos cadastrados
	int select = -1, i = 0;//i conta as ações concluídas com sucesso pelo usuário, sem contar a saída
	int cod;
	
	//vetores principais declarados no main e passados por parametro para as funções
	veiculo veiculos[MAX_VEICULOS];       // vetor de veículos (máx. 100)
	categoria categorias[MAX_CATEGORIAS]; // vetor de categorias (máx. 10)
	locacao locacoes[MAX_LOCACOES];       // vetor de locações (máx. 1000)
	
	setlocale(LC_ALL, "Portuguese");
	
	do {
		printf(
		"======================================================\n"
		" >SELECIONE UMA DAS OPÇÕES ABAIXO PARA PROSSEGUIR<\n"
		"\n\n 0) SAIR DA APLICAÇÃO" 
		"\n 1) CADASTRAR CATEGORIA."
		"\n 2) EXIBIR CATEGORIAS."
		"\n 3) INSERIR VEÍCULO."
		"\n 4) EXIBIR RELAÇÃO DE VEÍCULOS."
		"\n 5) REALIZAR ALUGUEL."
		"\n 6) REALIZAR DEVOLUÇÃO"
		"\n 7) EXIBIR VEÍCULOS ALUGADOS DE UMA DETERMINADA CATEGORIA"
		"\n 8) EXIBIR VEÍCULOS ALUGADOS POR CATEGORIA."
		"\n 9) EXIBIR LOCAÇÕES ABERTAS."
		"\n 10) SOBRE.\n\n\n"
		"======================================================\n"
		);
		
		printf("Digite a opção desejada: ");
		if (scanf("%d", &select) != 1) {//se digitar letra, avisa e volta ao menu
			printf("\nEntrada inválida!\n\n");
			limpaBuffer();
			select = -1;
			continue;
		}
		limpaBuffer();
		
		//a ação só é contada (i++) dentro de cada case, quando a função retorna 1 (operação concluída com sucesso)
		switch (select) {
			case 0:
				break;
			case 1:
				if (cadastraCategoria(categorias, qtdCat)) {
					qtdCat++;//só aumenta se o cadastro deu certo
					i++;
				}
				continue;
			case 2:
				if (exibirCategoria(categorias, qtdCat)) {
					i++;
				}
				continue;
			case 3:
				if (cadastraVeiculo(veiculos, qtdVeic, categorias, qtdCat)) {
					qtdVeic++;//só aumenta se o cadastro deu certo
					i++;
				}
				continue;
			case 4:
				if (exibirRelacao(veiculos, qtdVeic, categorias, qtdCat)) {
					i++;
				}
				continue;
			case 5:
				if (realizarAluguel(locacoes, qtdLoc, veiculos, qtdVeic, categorias, qtdCat)) {
					qtdLoc++;
					i++;
				}
				continue;
			case 6:
				if (realizarDevolucao(locacoes, qtdLoc, veiculos, qtdVeic)) {
					i++;
				}
				continue;
			case 7:
				printf("\nInforme o código da categoria: ");
				if (scanf("%d", &cod) != 1) {
					printf("\nCódigo inválido!\n");
					limpaBuffer();
					continue;
				}
				limpaBuffer();
				if (exibirVeiculosAlugadosCategoria(veiculos, qtdVeic, categorias, qtdCat, cod)) {
					i++;
				}
				continue;
			case 8:
				if (exibirTodosVeiculoAlugadoPorCategoria(veiculos, qtdVeic, categorias, qtdCat)) {
					i++;
				}
				continue;
			case 9:
				if (exibirLocacoesAbertasGeral(locacoes, qtdLoc)) {
					i++;
				}
				continue;
			case 10:
				printf("\nTRABALHO DE ALGORITMOS E ESTRUTURAS DE DADOS");
   				printf("\nNOME DO SISTEMA DESENVOLVIDO: Locadora de Carros");
   				printf("\nCOMPONENTES: Davi Guimarães, Gustavo Brzesky, Henrique Paiva");
  				printf("\nDATA: 30/11/2026\n");
				i++;
				continue;
			default: 
				printf("\nOpção inválida!\n\n");
				continue;
		}
	} while(select != 0);
	
	printf("\nAções executadas: %d\n", i);
	return 0;
}
