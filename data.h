#ifndef DATA_H
#define DATA_H

// TAD Data: representação de uma data e as operações sobre ela

typedef struct {
	int dia;
	int mes;
	int ano;
} data;

int dataValida(data d);
int calcularDias(data inicio, data fim);
int lerData(char rotulo[], data *d);

#endif
