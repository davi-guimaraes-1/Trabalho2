#include <stdio.h>
#include "data.h"
#include "util.h"

// Valida se a data existe no calendário (retorna 1 se for válida, 0 se for inválida)
int dataValida(data d) {
	int diasMes[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	
	if (d.ano < 2000 || d.mes < 1 || d.mes > 12 || d.dia < 1) {
		return 0;
	}
	// Se for ano bissexto, fevereiro passa a ter 29 dias
	if ((d.ano % 4 == 0 && d.ano % 100 != 0) || (d.ano % 400 == 0)) {
		diasMes[2] = 29;
	}
	if (d.dia > diasMes[d.mes]) {
		return 0;
	}
	return 1;
}

// Conta quantos dias existem entre duas datas (retorna -1 se fim for antes do inicio)
int calcularDias(data inicio, data fim) {
	int diasMes[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	int contDias = 0;

	// Garante que a data final não seja anterior à inicial
	if (fim.ano < inicio.ano || 
	   (fim.ano == inicio.ano && fim.mes < inicio.mes) || 
	   (fim.ano == inicio.ano && fim.mes == inicio.mes && fim.dia < inicio.dia)) {
		return -1;
	}

	// Avança dia a dia da data de início até alcançar a data de fim
	while (inicio.dia != fim.dia || inicio.mes != fim.mes || inicio.ano != fim.ano) {
		inicio.dia++;
		contDias++;

		// Ajusta fevereiro se o ano atual da contagem for bissexto
		if ((inicio.ano % 4 == 0 && inicio.ano % 100 != 0) || (inicio.ano % 400 == 0)) {
			diasMes[2] = 29;
		} else {
			diasMes[2] = 28;
		}

		// Se passou do último dia do mês, vira o mês
		if (inicio.dia > diasMes[inicio.mes]) {
			inicio.dia = 1;
			inicio.mes++;
		}
		// Se passou de dezembro, vira o ano
		if (inicio.mes > 12) {
			inicio.mes = 1;
			inicio.ano++;
		}
	}
	return contDias;
}

// Lê uma data no formato DD MM AAAA e valida; retorna 1 se a data é válida e 0 se houve erro
// rotulo é o texto que aparece na pergunta (ex.: "data de retirada")
int lerData(char rotulo[], data *d) {
	int lidos;

	printf("\nInforme a %s (DD MM AAAA): ", rotulo);
	lidos = scanf("%d %d %d", &d->dia, &d->mes, &d->ano);
	limpaBuffer(); // limpa o buffer tanto no sucesso quanto no erro, para previnir erros nas próximas leituras

	// o || evita validar a data caso o scanf não tenha lido os três números
	if (lidos != 3 || !dataValida(*d)) {
		printf("\nData inválida! Digite uma data existente no formato DD MM AAAA.\n");
		return 0;
	}
	return 1;
}
