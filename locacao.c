#include <stdio.h>
#include <string.h>
#include "locacao.h"
#include "util.h"

// Busca o índice de uma locação pelo número do contrato; retorna -1 se não encontrar
int buscaLocacao(locacao locacoes[], int qtd, int numero) {
	int i;
	for (i = 0; i < qtd; i++) {
		if (locacoes[i].numero == numero) {
			return i;
		}
	}
	return -1;
}

int realizarAluguel(locacao locacoes[], int qtdLoc, veiculo veiculos[], int qtdVeic, categoria categorias[], int qtdCat) { // 5 - Abrir locação
	char codigo[30], resp;
	int posVeic, posCat, diasContratados;
	data retirada, prevista;
	float diariaAtraso, valorPrevisto;

	if (qtdLoc >= MAX_LOCACOES) {
		printf("\nNúmero máximo de locações atingido!\n");
		return 0;
	}

	if (qtdVeic == 0) {
		printf("\nNão há veículos cadastrados na frota!\n");
		return 0;
	}

	printf("Informe o código do veículo: ");
	if (scanf(" %29[^\n]", codigo) != 1) {
		printf("\nErro ao ler o código do veículo!\n");
		limpaBuffer();
		return 0;
	}
	limpaBuffer();

	// Localiza o veículo na frota
	posVeic = buscaVeiculo(veiculos, qtdVeic, codigo);
	if (posVeic == -1) {
		printf("\nVeículo não encontrado!\n");
		return 0;
	}

	// Exibe os dados do veículo para confirmação do usuário
	posCat = buscaCategoria(categorias, qtdCat, veiculos[posVeic].categoria);
	printf("\n--- DADOS DO VEÍCULO ---\n");
	printf("Marca/Modelo: %s %s (%d)\n", veiculos[posVeic].marca, veiculos[posVeic].modelo, veiculos[posVeic].ano);
	if (posCat != -1) {
		printf("Categoria: %s\n", categorias[posCat].nome);
	}
	printf("Diária padrão: R$ %.2f\n", veiculos[posVeic].diaria);
	printf("Disponíveis: %d de %d\n", veiculos[posVeic].qtdUnidades - veiculos[posVeic].qtdAlugada, veiculos[posVeic].qtdUnidades);

	printf("\nConfirma o veículo para locação? (S/N): ");
	if (scanf(" %c", &resp) != 1) {
		limpaBuffer();
		return 0;
	}
	limpaBuffer();
	if (resp != 'S' && resp != 's') {
		printf("\nLocação cancelada.\n");
		return 0;
	}

	// Só permite alugar se houver unidade disponível (qtdAlugada < qtdUnidades)
	if (!unidadeDisponivel(&veiculos[posVeic])) {
		printf("\nIndisponível! Todas as unidades deste veículo já estão alugadas.\n");
		return 0;
	}

	// Leitura e validação das datas (a função lerData já confere se a data existe no calendário)
	if (!lerData("data de retirada", &retirada)) {
		return 0;
	}
	if (!lerData("data prevista de devolução", &prevista)) {
		return 0;
	}

	// Calcula a diferença em dias e valida o mínimo de 1 diária
	diasContratados = calcularDias(retirada, prevista);

	if (diasContratados < 1) {
		printf("\nErro: A data prevista de devolução deve ser posterior à retirada (mínimo de 1 diária)!\n");
		return 0;
	}

	// Leitura e validação da diária de atraso do contrato
	printf("Informe o valor da diária de atraso do contrato (R$): ");
	if (scanf("%f", &diariaAtraso) != 1 || diariaAtraso <= 0) {
		printf("\nValor inválido! A diária de atraso deve ser maior que zero.\n");
		limpaBuffer();
		return 0;
	}
	limpaBuffer();

	// Cálculos e gravação do contrato
	valorPrevisto = diasContratados * veiculos[posVeic].diaria;

	locacoes[qtdLoc].numero = qtdLoc + 1;
	strcpy(locacoes[qtdLoc].codigoVeiculo, veiculos[posVeic].codigoVeiculo);
	locacoes[qtdLoc].dataRetirada = retirada;
	locacoes[qtdLoc].dataPrevistaDevolucao = prevista;
	locacoes[qtdLoc].dataDevolucao.dia = 0;
	locacoes[qtdLoc].dataDevolucao.mes = 0;
	locacoes[qtdLoc].dataDevolucao.ano = 0;
	locacoes[qtdLoc].status = 0;
	locacoes[qtdLoc].diariaAtrasoContrato = diariaAtraso;
	locacoes[qtdLoc].valorPrevisto = valorPrevisto;
	locacoes[qtdLoc].valorPago = 0.0;

	// Incrementa a quantidade alugada do veículo
	alugarUnidade(&veiculos[posVeic]);

	// Exibe o resumo da locação
	printf("\n======================================================\n");
	printf("LOCAÇÃO REALIZADA COM SUCESSO!\n");
	printf("Número do contrato: %d\n", locacoes[qtdLoc].numero);
	printf("Veículo: %s - %s %s\n", veiculos[posVeic].codigoVeiculo, veiculos[posVeic].marca, veiculos[posVeic].modelo);
	printf("Retirada: %02d/%02d/%04d\n", retirada.dia, retirada.mes, retirada.ano);
	printf("Devolução prevista: %02d/%02d/%04d (%d diária(s))\n", prevista.dia, prevista.mes, prevista.ano, diasContratados);
	printf("Valor previsto: R$ %.2f\n", valorPrevisto);
	printf("======================================================\n");

	return 1; 
	
}

int realizarDevolucao(locacao locacoes[], int qtdLoc, veiculo veiculos[], int qtdVeic) { // 6 - Fechar locação
	int num, pos, atraso, posVeic;
	float valor;
	data devolucao;
	
	printf("\nInforme o número da locação: ");
	if (scanf("%d", &num) != 1) {
		printf("\nFalha ao ler o número da locação!\n");
		limpaBuffer();
		return 0;
		//verifica se houve exito no scanf, caso haja ele continua, caso haja algum erro ele retorna 0 voltando para o main
	}
	limpaBuffer();

	pos = buscaLocacao(locacoes, qtdLoc, num); // procura o contrato pelo número, retorna -1 se não existir
	if (pos == -1) {
		printf("\nEssa locação não existe.\n");
		return 0;
	}
	
	if(locacoes[pos].status != 0) {	// Verifica se a locação está aberta
		printf("\nEssa locação não está aberta.\n");
		return 0;
	}
	
	// Registra a data da devolução (a função lerData já confere se a data existe no calendário)
	if (!lerData("data efetiva da devolução", &devolucao)) {
		return 0;
	}
	
	// Confere se a devolução não é anterior à retirada e em seguida calcula os dias de atraso;
	if (calcularDias(locacoes[pos].dataRetirada, devolucao) == -1) {
		printf("\nA data de devolução não pode ser anterior à data de retirada!\n");
		return 0;
	}
	atraso = calcularDias(locacoes[pos].dataPrevistaDevolucao, devolucao);
	
	atraso = atraso == -1 ? 0 : atraso; // Se estiver antes do prazo, vai receber -1, que não pode ser considerado no calculo
	
	// Calcula o valor que será pago
	valor = locacoes[pos].valorPrevisto + (atraso * locacoes[pos].diariaAtrasoContrato);
	
	posVeic = buscaVeiculo(veiculos, qtdVeic, locacoes[pos].codigoVeiculo);
	
	if (posVeic == -1) {
		printf("\nVeículo não encontrado.\n");
		return 0;
	}
	
	if(atraso > 0) {
		locacoes[pos].status = 2;
	} else {
		locacoes[pos].status = 1;
	}
	
	// Libera a unidade do veículo (devolverUnidade não deixa qtdAlugada ficar negativa)
	devolverUnidade(&veiculos[posVeic]);
	
	locacoes[pos].valorPago = valor;
	locacoes[pos].dataDevolucao = devolucao;
	
	// Exibe o recibo da devolução
	printf("\n======================================================\n");
	printf("DEVOLUÇÃO REALIZADA COM SUCESSO!\n");
	printf("Número do contrato: %d\n", locacoes[pos].numero);
	printf("Veículo: %s - %s %s\n", veiculos[posVeic].codigoVeiculo, veiculos[posVeic].marca, veiculos[posVeic].modelo);
	printf("Retirada: %02d/%02d/%04d\n", locacoes[pos].dataRetirada.dia, locacoes[pos].dataRetirada.mes, locacoes[pos].dataRetirada.ano);
	printf("Devolução prevista: %02d/%02d/%04d\n", locacoes[pos].dataPrevistaDevolucao.dia, locacoes[pos].dataPrevistaDevolucao.mes, locacoes[pos].dataPrevistaDevolucao.ano);
	printf("Devolução: %02d/%02d/%04d\n", devolucao.dia, devolucao.mes, devolucao.ano);
	printf("Dias de atraso: %d\n", atraso);
	printf("Diária padrão: R$ %.2f\n", veiculos[posVeic].diaria);
	printf("Diária de atraso: R$ %.2f\n", locacoes[pos].diariaAtrasoContrato);
	printf("Valor previsto: R$ %.2f\n", locacoes[pos].valorPrevisto);
	printf("Valor pago: R$ %.2f\n", valor);
	if (locacoes[pos].status == 1) {
		printf("Situação: Devolvido no prazo.\n");
	} else {
		printf("Situação: Devolvido com atraso.\n");
	}
	printf("======================================================\n");
	return 1;
}

int exibirLocacoesAbertasGeral(locacao locacoes[], int qtdLoc) { // 9 - Exibir locações abertas
	int i, abertas = 0; // abertas conta quantas locações estão com status 0
	
	for(i = 0; i < qtdLoc; i++) {
		
		if(locacoes[i].status == 0) {
			abertas++;
			printf("\n Número: %d", locacoes[i].numero);
			printf("\n Código do veículo: %s", locacoes[i].codigoVeiculo);
			printf("\n Data de retirada: %d/%d/%d", locacoes[i].dataRetirada.dia, locacoes[i].dataRetirada.mes, locacoes[i].dataRetirada.ano);
			printf("\n Data prevista de devolução: %d/%d/%d", locacoes[i].dataPrevistaDevolucao.dia, locacoes[i].dataPrevistaDevolucao.mes, locacoes[i].dataPrevistaDevolucao.ano);
			printf("\n Diária de atraso: R$ %.2f", locacoes[i].diariaAtrasoContrato);
			printf("\n Valor previsto: R$ %.2f\n\n", locacoes[i].valorPrevisto);
		}
	}
	
	// Caso não tenha nenhuma locação cadastrada, ou todas já tenham sido devolvidas
	if (abertas == 0) {
		printf("\nNão há locações abertas!\n");
		return 0;
	}
	return 1;
}
