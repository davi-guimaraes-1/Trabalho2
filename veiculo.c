#include <stdio.h>
#include <string.h>
#include "veiculo.h"
#include "util.h"

// Busca o índice de um veículo pelo código; retorna -1 se não encontrar
int buscaVeiculo(veiculo veiculos[], int qtd, char codigo[]) {
	int i;
	for (i = 0; i < qtd; i++) {
		if (strcmp(veiculos[i].codigoVeiculo, codigo) == 0) {
			return i;
		}
	}
	return -1;
}

// Retorna 1 se o veículo ainda tem unidade livre (qtdAlugada < qtdUnidades), 0 caso contrário
int unidadeDisponivel(veiculo *v) {
	return v->qtdAlugada < v->qtdUnidades;
}

// Marca uma unidade como alugada; só incrementa se houver unidade disponível
void alugarUnidade(veiculo *v) {
	if (unidadeDisponivel(v)) {
		v->qtdAlugada++;
	}
}

// Libera uma unidade alugada, sem permitir que qtdAlugada fique negativa
void devolverUnidade(veiculo *v) {
	if (v->qtdAlugada > 0) {
		v->qtdAlugada--;
	}
}

int cadastraVeiculo(veiculo veiculos[], int qtd, categoria categorias[], int qtdCat) { // 3 - Inserir veículo
	//vetores auxiliares para caso haja erro não passe valores errados ao struct
	char codigo[30];
	char marca[20];
	char modelo[40];
	int codCategoria, ano, qtdUnidades;
	int i;
	float diaria;
	int pos;
	char resp;

	if (qtd >= MAX_VEICULOS) {
		printf("Número máximo de veiculos atingido!\n");
		return 0;
	//caso o vetor tenha atingido o numero maximo de elementos
	}
	
	if (qtdCat == 0) {
		printf("Não há categorias cadastradas! Cadastre uma categoria antes de inserir um veículo.\n");
		return 0;
	//todo veiculo precisa de uma categoria existente, então avisa antes de pedir os dados
	}

	printf("Informe o codigo do veiculo: ");
	if (scanf(" %29[^\n]", codigo) != 1) {//verifica se não houve erro no scanf e caso haja erro ele retorna 0, finalizando essa função voltando para o main
		printf("Erro ao digitar o codigo!\n");
		limpaBuffer();
		return 0;
	}
	limpaBuffer();

	for (i = 0; i < qtd; i++) {
		if (strcmp(veiculos[i].codigoVeiculo, codigo) == 0) {//verifica se o codigo informado pelo usuario não está repetido 
			printf("\nO codigo do veiculo está repetido!\n");
			return 0;
		}
	}
	
	printf("Informe a marca do veiculo: ");
	if(scanf(" %19[^\n]", marca) != 1){ // verifica se houve erro no scanf
		printf("\nErro ao digitar a marca!\n");
		limpaBuffer(); // limpabuffer caso ocorra um erro
		return 0; 
	}
	limpaBuffer(); // limpa buffer para previnir erros

	
	printf("Digite o modelo do veiculo: ");
	if(scanf(" %39[^\n]", modelo) != 1){
		printf("\nErro ao cadastrar o modelo!\n");
		limpaBuffer();
		return 0;
	}
	limpaBuffer();
	
	printf("\nCategorias disponíveis:\n");
	exibirCategoria(categorias, qtdCat); // mostra o código e o nome das categorias cadastradas para o usuário escolher
	printf("\nDigite o código da categoria do veículo: ");
	if(scanf("%d", &codCategoria) != 1){
		printf("Erro ao cadastrar categoria!\n");
		limpaBuffer();		
		return 0;
	}
	limpaBuffer();
	pos = buscaCategoria(categorias, qtdCat, codCategoria);
	if(pos ==  -1){
		printf("Categoria não cadastrada!\n");
		return 0;
	}
	printf("\nCategoria encontrada: %s\n", categorias[pos].nome); // pos é a posição, por isso dá pra pegar o nome
	printf("Confirma? (S/N): ");
	if (scanf(" %c", &resp) != 1) {
		limpaBuffer();
		return 0;
	}
	limpaBuffer();
	if (resp != 'S' && resp != 's') {
		printf("\nCadastro cancelado.\n");
		return 0;
	}
	
	printf("Digite o ano do veiculo: ");
	if(scanf("%d", &ano) != 1){
		printf("\nErro ao cadastrar ano do veiculo!\n");
		limpaBuffer();
		return 0;
	} 
	limpaBuffer();
	if(ano < 1980 || ano > 2027){
		printf("\nAno invalido!\n");
		return 0;
	}
	
	printf("\nInforme a diaria do veiculo: \n");
	if(scanf("%f", &diaria) != 1){
		printf("\nErro ao cadastrar a diaria!\n");
		limpaBuffer();
		return 0;
	}
	limpaBuffer();

	if (diaria <= 0) {
		printf("\nA diaria deve ser maior que zero!\n");
		return 0;
	}
	
	printf("\nInforme o número de unidades do veiculo: \n");
	if(scanf("%d", &qtdUnidades) != 1){
		printf("\nErro ao cadastrar o número de unidades do veiculo\n");
		limpaBuffer();
		return 0;
	}		
	limpaBuffer();
	
	if(qtdUnidades <= 0){
		printf("\nInsira um valor válido! \n");
		return 0;
	}
	
	strcpy(veiculos[qtd].codigoVeiculo, codigo); // função da biblioteca string que nos possiblita atribuir o valor de codigo para veiculos[qtd].codigoVeiculo
	strcpy(veiculos[qtd].marca, marca); // função da biblioteca string que nos possiblita atribuir o valor de marca para veiculos[qtd].marca	
	strcpy(veiculos[qtd].modelo, modelo);
	veiculos[qtd].categoria = codCategoria;
	veiculos[qtd].ano = ano;
	veiculos[qtd].diaria = diaria;
	veiculos[qtd].qtdUnidades = qtdUnidades;
	veiculos[qtd].qtdAlugada = 0;
	
	printf("\nVeiculo cadastrado com sucesso!\n");
	return 1;
}

	
int exibirRelacao(veiculo veiculos[], int qtdVeic, categoria categorias[], int qtdCat){ // 4 - Exibir relação de veículos
	int i, posCat;

	if (qtdVeic == 0) {
		printf("\nNão há veículos cadastrados!\n");
		return 0;
	}
	
	for (i = 0; i < qtdVeic; i++) {
		posCat = buscaCategoria(categorias, qtdCat, veiculos[i].categoria);
		
		if (posCat != -1) {
			printf("Nome da categoria: %s\n", categorias[posCat].nome);
		} else {
			printf("Nome da categoria: Não encontrada\n");
		}
		
		printf("======================================================\n");
		printf("Código do veículo: %s\n", veiculos[i].codigoVeiculo);
		printf("Marca: %s\n", veiculos[i].marca);
		printf("Modelo: %s\n", veiculos[i].modelo);
		printf("Ano: %d\n", veiculos[i].ano);
		printf("Valor da diária: R$ %.2f\n", veiculos[i].diaria);
		printf("Quantidade total de unidades: %d\n", veiculos[i].qtdUnidades);
		printf("Quantidade atualmente alugada: %d\n", veiculos[i].qtdAlugada);
		printf("======================================================\n");
	}
	return 1;
}

int exibirVeiculosAlugadosCategoria(veiculo veiculos[], int qtdVeic, categoria categorias[], int qtdCat, int codigo) { // 7 - Exibir veículos alugados por categoria
	int i, total = 0;
	
	// Confere qual é a categoria com o código recebido
	int pos = buscaCategoria(categorias, qtdCat, codigo); 
	
	if (pos == -1) {
		// Caso o código não tenha sido cadastrado ainda
		printf("Código de categoria não encontrado.\n"); 
		return 0;
	}
	
	printf("\nCategoria: %d - %s", categorias[pos].codigoCategoria, categorias[pos].nome); 
	
	for(i = 0; i < qtdVeic; i++) {
		
		if (veiculos[i].categoria == categorias[pos].codigoCategoria) {
			// Percorre os qtdVeic veículos cadastrados e imprime os dados de cada veículo dessa categoria que está alugado
			if(veiculos[i].qtdAlugada > 0) { 
				printf("\n Código: %s", veiculos[i].codigoVeiculo);
				printf("\n Marca: %s", veiculos[i].marca);
				printf("\n Modelo: %s", veiculos[i].modelo);
				printf("\n Quantidade alugada: %d\n", veiculos[i].qtdAlugada);
				total += veiculos[i].qtdAlugada;
			}
		}
	}
	printf("\n Quantidade total alugada nessa categoria: %d\n", total);
	return 1;
}

int exibirTodosVeiculoAlugadoPorCategoria(veiculo veiculos[], int qtdVeic, categoria categorias[], int qtdCat) { // 8 - Exibir todos os veículos alugados
	int i;
	
	if (qtdCat == 0) {
		printf("\nNão há categorias cadastradas!\n");
		return 0;
	}
	
	for(i = 0; i < qtdCat; i++) { 
	
		// Para toda categoria já registrada será chamada a função para exibir os veículos por categoria
		exibirVeiculosAlugadosCategoria(veiculos, qtdVeic, categorias, qtdCat, categorias[i].codigoCategoria); 
	}
	return 1;
}
