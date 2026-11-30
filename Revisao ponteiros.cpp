#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void ordena_dois(int *p1, int *p2);
int calcula_operacoes(float *a,float *b, float *soma, float *sub, float *mult, float *div);
void le_vetor(int *v, int n, int *maior, int *menor, float *media);
void altera_valor(int **pt);
void cria_vetor(int **pont, int n);

typedef struct{
	int codigo;
	char descricao[50];
	float preco;
	int quantidade;
}Produto;

void le_produto(Produto *p);
void imprime_produto(Produto *p);
float calcula_estoque(Produto *v, int n);
Produto* busca_produto(Produto *v, int n, int codigo_busca);

typedef struct{
	char rua[50];
	int numero;
	char cidade[50];
}Endereco;

typedef struct{
	char nome[50];
	int idade;
	Endereco endereco;
}Pessoa;

void le_pessoas(Pessoa *p);
void imprimi_pessoa(Pessoa *p);
Pessoa* velho(Pessoa *p,int n);
void cidade(Pessoa *p);

typedef struct {
	int matricula;
	char nome[50];
	float salario;
} Funcionario;

void aloca_funcionarios(Funcionario **v, int qtd);
void insere_funcionario(Funcionario **v, int *qtd);
void imprime_funcionarios(Funcionario *v, int qtd);
Funcionario* busca_funcionario(Funcionario *v, int qtd, int matricula_busca);
float calcula_folha(Funcionario *v, int qtd);
void libera_memoria(Funcionario **v); 	

int main (){
	
	int n1, n2;
	float n3, n4;
	float soma, sub, mult, div, media = 0;
	int vetor[5] = {12, 45, 7, 89, 23}, qtd = 5, maior = 0,menor = 0;
	
	int x = 10;
	int *p;
	int **pp;	
	
	// Como faezer p apontar para x?
	p = &x;
	// Como fazer pp apontar para p?
	pp = &p;
	// Qual sera o resultado de *p?  -> Resposta: *p = 10
	// Qual sera o resultado de **pp? -> Resposta **pp = 10
	// Qual sera o resultado da instrucao **pp = 25 sobre a variavel x? -> Resposta: X sera igual a 25
	
	printf("Exercicio 1\n");
	printf("Insira dois numeros inteiros: \n");
	printf("Primeiro numero: ");
	scanf("%i", &n1);
	printf("Segundo numero: ");
	scanf("%i", &n2);
	
	ordena_dois(&n1, &n2);
	
	printf("\nValores ordenados:\n");
	printf("Menor valor(primeiro): %i\n", n1);
	printf("Maior valor(segundo): %i", n2);
	
	printf("\n\n----------------------------------------------------\n\n");
	printf("Exercicio 2:\n");
	printf("Insira dois numeros: \n");
	printf("Primeiro numero: ");
	scanf("%f", &n3);
	printf("Segundo numero: ");
	scanf("%f", &n4);
	
	int status_divisao = calcula_operacoes(&n3, &n4, &soma, &sub, &mult, &div);
	
	printf("\n --- RESULTADOS ---\n");
	printf("Soma: %.2f\n", soma);
	printf("Subtracao: %.2f\n", sub);
	printf("Multiplicacao: %.2f\n", mult);
	
	if(status_divisao == 1){
		printf("Divisao: %.2f", div);
	}else{
		printf("Divisao: 0");
	}
	
	printf("\n\n----------------------------------------------------\n\n");
	printf("Exercicio 3:\n");
	printf("Vetor a ser lido: ");
	for(int i = 0; i < qtd; i++){
		printf("| %i |", *(vetor + i));
	}
	
	le_vetor(vetor, qtd, &maior, &menor, &media);
	
	printf("\n--- RESULTADOS ---\n");
	printf("Maior numero: %i\n", maior);
	printf("Menor numero: %i\n", menor);
	printf("Media do vetor: %.2f", media);
	
	printf("\n\n----------------------------------------------------\n\n");
	int *c, y = 0;
	c = &y;
	printf("Exercicio 4:\n");
	printf("Digite um valor: ");
	scanf("%i", &y);
	
	altera_valor(&c);
	
	printf("Apos alteracao: %i", y);
	
	printf("\n\n----------------------------------------------------\n\n");
	int *vetor1 = NULL;
	printf("Exercicio 5:\n");
	printf("Funcao recebendo ponteiro de ponteiro, para alocar um vetor:\n");
	
	cria_vetor(&vetor1, qtd);
	
	if(vetor1 != NULL){
		printf("--- VALORES ARMAZENADOS ---\n");
		printf("Vetor: ");
		for(int i = 0; i < qtd; i++){
			printf("| %i |", *(vetor1 + i));
		}
	}
	free(vetor1);
	
	printf("\n\n----------------------------------------------------\n\n");
	Produto lista[5];
	printf("Exercicio 6:\n");
	printf("=== Cadastro de Produtos ===\n");
	for(int i = 0; i < qtd; i++){
		printf("Produto %i: ", i+1);
		le_produto(lista + i);
	}
	
	printf("\n\n===Produtos Cadastrados ===");
	for(int i = 0; i < qtd; i++){
		printf("\n--- Produto %i ---\n", i + 1);
		imprime_produto(lista + i);
	}
	
	float total_estoque = calcula_estoque(lista, qtd);
	printf("\n==============================\n");
    printf("Valor total em estoque: R$ %.2f\n", total_estoque);
    printf("==============================\n");
    
    int cod_procurado;
    printf("\nDigite o codigo do produto que deseja buscar: ");
    scanf("%d", &cod_procurado);
    
    Produto *encontrado = busca_produto(lista, qtd, cod_procurado);
    
    if (encontrado != NULL) {
        printf("\nProduto encontrado!\n");
        imprime_produto(encontrado); 
    } else {
        printf("\nProduto com codigo %d nao encontrado.\n", cod_procurado);
    }
    
    printf("\n\n----------------------------------------------------\n\n");
	printf("Exercicio 7:\n");
	printf("=== Cadastro de Informacoes ===\n");
	Pessoa grupo[3];
	int qt = 3;
	for(int i = 0; i < qt; i++){
		printf("\nPessoa %i: ", i + 1);
		le_pessoas(grupo + i);
	}
    
    printf("\n\n=== PESSOAS CADASTRADAS ===");
    for(int i = 0; i < qt; i++){
    	imprimi_pessoa(grupo + i);
	}
	
	Pessoa *mais_velho = velho(grupo, qt);
	printf("\n==============================\n");
    printf("Pessoa mais velha: %s (%d anos)\n", mais_velho->nome, mais_velho->idade);
    printf("==============================\n");
    
    printf("\n\n=== ALTERAR CIDADE ===");
    cidade(mais_velho);
	
	printf("\n\n --- DADOS ATUALIZADOS ---\n\n");
	imprimi_pessoa(mais_velho);
	
	printf("\n\n----------------------------------------------------\n\n");
	printf("Exercicio 8:\n");
	Funcionario *lista_func = NULL;
	int qu = 0;
	
	printf("=== REGISTRO DE FUNCIONARIO ===\n");
	insere_funcionario(&lista_func, &qu);
	insere_funcionario(&lista_func, &qu);

	
	int mat_busca;
	printf("\nDigite a matricula para busca do funcionario: ");
	scanf("%i", &mat_busca);
	
	Funcionario *func_encontrado = busca_funcionario(lista_func, qu, mat_busca);
	
	if (func_encontrado != NULL) {
        printf("\nFuncionario encontrado:\n");
        printf("Matricula: %i | Nome: %s | Salario: R$ %.2f\n",
               func_encontrado->matricula, func_encontrado->nome, func_encontrado->salario);
    } else {
        printf("\nMatricula %i nao encontrada.\n", mat_busca);
    }
	
	float salario_total = calcula_folha(lista_func, qu);
	printf("\n==============================\n");
    printf("Salario total dos funcionarios: %.2f \n", salario_total);
    printf("==============================\n");
	
	libera_memoria(&lista_func);
	
	return 0;
}

void ordena_dois(int *p1, int *p2){

	if(*p1 > *p2){
		int temp = *p1;   
		*p1 = *p2;
		*p2 = temp;
	}

}

int calcula_operacoes(float *a,float *b, float *soma, float *sub, float *mult, float *div){
	*soma = *a + *b;
	*sub = *a - *b;
	*mult = *a * *b;
	
	if(*a && *b != 0){
		*div = *a / *b;
		return 1;
	}else{
		*div = 0;
		return 0;
	}
}

void le_vetor(int *v, int n, int *maior, int *menor, float *media){
	
	*maior = *v;
	*menor = *v;
	int soma = 0;
	
	for(int i = 0; i < n; i++){
		int valor_atual = *(v + i);
		
		if(valor_atual < *menor){
			*menor = valor_atual;
		}
		
		if(valor_atual > *maior){
			*maior = valor_atual;
		}
		
		soma += *(v + i);
	}
	*media = (float)soma / n;
}

void altera_valor(int **pt){
	**pt = 100;
}

void cria_vetor(int **pont,int n){
	
	*pont = (int *) malloc(n * sizeof(int));
	
	if(*pont == NULL){
		printf("Erro ao alocar memoria !");
		return;
	}
	
	for(int i = 0; i < n; i++){
		printf("Digite o valor para a posicao %i: ", i);
		scanf("%i", (*pont + i));
	}
	
}

// ---------------------------------------------------------------------------------------------------------------------------------------------- //

void le_produto(Produto *p){
	
	printf("Digite o codigo do produto: ");
	scanf("%i", &p->codigo);
	getchar();
	
	printf("Descricao do produto: ");
	fgets(p->descricao, sizeof(p->descricao), stdin);
	p->descricao[strcspn(p->descricao, "\n")] = '\0';
	
	printf("Digite o preco do produto: ");
	scanf("%f", &p->preco);
	
	printf("Digite a quantidade do produto no estoque: ");
	scanf("%i", &p->quantidade);
	printf("\n");
}

void imprime_produto(Produto *p){
	printf("Codigo: %d\n", p->codigo);
    printf("Descricao: %s\n", p->descricao);
    printf("Preco: R$ %.2f\n", p->preco);
    printf("Quantidade: %d\n\n", p->quantidade);
}

float calcula_estoque(Produto *v, int n){
	float total = 0;
	
	for(int i = 0; i < n; i++){
		total += (v + i)->preco * (v + i)->quantidade;
	}
	return total;
}

Produto* busca_produto(Produto *v, int n, int codigo_busca){
	
	for(int i = 0; i < n; i++){
		if((v + i)->codigo == codigo_busca){
			return (v + i);
		}
	}
	return NULL;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------- //

void le_pessoas(Pessoa *p){
	printf("\nNome: ");
	scanf(" %49[^\n]", p->nome);
	getchar();
	
	printf("Idade: ");
	scanf("%i", &p->idade);
	
	printf("Rua: ");
	scanf(" %49[^\n]", p->endereco.rua);
	
	printf("Numero: ");
	scanf("%i", &p->endereco.numero);
	
	printf("Cidade: ");
	scanf("%s", p->endereco.cidade);
}

void imprimi_pessoa(Pessoa *p){
	printf("\nNome: %s", p->nome);
	printf("\nIdade: %i", p->idade);
	printf("\nCidade: %s,Rua: %s,Numero: %i", p->endereco.cidade, p->endereco.rua, p->endereco.numero);
	printf("\n");
}

Pessoa* velho(Pessoa *p,int n){
	Pessoa *velho = p;
	for(int i = 0; i < n; i++){
		if((p + i)->idade > velho->idade){
			velho = (p + i);
		}
	}
	return velho;
}

void cidade(Pessoa *p){
	printf("\nDigite a nova cidade: ");
	scanf(" %49[^\n]", p->endereco.cidade);
}

// ---------------------------------------------------------------------------------------------------------------------------------------------- //

void aloca_funcionarios(Funcionario **v, int qtd){
	Funcionario *temp = (Funcionario *) realloc(*v, qtd * sizeof(Funcionario));
	
	if(temp == NULL){
		printf("Erro ao alocar memoria !");
		return;
	}
	*v = temp;
}

void insere_funcionario(Funcionario **v, int *qtd){
	aloca_funcionarios(v, *qtd + 1);
	
	Funcionario *novo = *v + *qtd;
	
	printf("\n--- Novo Funcionario ---\n");
    printf("Matricula: ");
    scanf("%d", &novo->matricula);

    printf("Nome: ");
    scanf(" %49[^\n]", novo->nome);

    printf("Salario: ");
    scanf("%f", &novo->salario);
    
    (*qtd)++;
}

void imprime_funcionarios(Funcionario *v, int qtd){
	
	if(qtd == 0){
		printf("\nSem funcionarios !");
		return;
	}
	
	printf("\n=== LISTA DE FUNCIONARIOS ===\n");
	for(int i = 0; i < qtd; i++){
	printf("\n--- Funcionario %i ---\n", i + 1);
        printf("Matricula: %d\n", (v + i)->matricula);
        printf("Nome: %s\n", (v + i)->nome);
        printf("Salario: R$ %.2f\n", (v + i)->salario);
    }
}

Funcionario* busca_funcionario(Funcionario *v, int qtd, int matricula_busca){
	
	for(int i = 0; i < qtd; i++){
		if(matricula_busca == (v + i)->matricula){
			return (v + i);
		}
	}
	return NULL;
}

float calcula_folha(Funcionario *v, int qtd){
	float folha = 0;
	for(int i = 0; i < qtd; i ++){
		folha += (v + i)->salario;
	}
	return folha;
}

void libera_memoria(Funcionario **v){
	if(*v != NULL){
		free(*v);
		*v = NULL;
	}
}