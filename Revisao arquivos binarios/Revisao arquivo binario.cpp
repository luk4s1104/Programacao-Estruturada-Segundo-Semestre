#include<stdio.h>
#include<stdlib.h>

typedef struct {
	int codigo;
	char descricao[50];
	float preco;
	int quantidade;
} Produto;

void grava_produto(Produto *p);
void lista_produtos();
int busca_produto(int procura);
void atualiza_preco(int codigo, float novo_preco);
int total_produtos();

int main(){
	
    int opcao, codigo, pos;
    float novo_preco;
    Produto p;

    do {
        printf("\n=== MENU DE PRODUTOS ===\n");
        printf("1. Inserir produto\n");
        printf("2. Listar produtos\n");
        printf("3. Buscar produto por codigo\n");
        printf("4. Atualizar preco\n");
        printf("5. Consultar quantidade de produtos\n");
        printf("0. Sair\n");
        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao){
            case 1:
                printf("Codigo: ");
                scanf("%d", &p.codigo);
                printf("Descricao: ");
                scanf(" %[^\n]", p.descricao);
                printf("Preco: ");
                scanf("%f", &p.preco);
                printf("Quantidade: ");
                scanf("%d", &p.quantidade);

                grava_produto(&p);
                break;

            case 2:
                lista_produtos();
                break;

            case 3:
                printf("Digite o codigo do produto: ");
                scanf("%d", &codigo);
                pos = busca_produto(codigo);
                if(pos != -1){
                    printf("Produto encontrado na posicao (indice): %d\n", pos);
                } else {
                    printf("Produto nao encontrado (retorno: -1).\n");
                }
                break;

            case 4:
                printf("Digite o codigo do produto: ");
                scanf("%d", &codigo);
                printf("Digite o novo preco: ");
                scanf("%f", &novo_preco);
                atualiza_preco(codigo, novo_preco);
                break;

            case 5:
                printf("Total de produtos cadastrados: %d\n", total_produtos());
                break;

            case 0:
                printf("Encerrando programa...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }
    } while(opcao != 0);

	return 0;
}

void grava_produto(Produto *p){
	FILE *arq = fopen("produtos.bin", "ab");
	if(arq == NULL){
		printf("Erro ao abrir o arquivo !");
		exit(1);
	}
	
	fwrite(p, sizeof(Produto), 1,arq);
	fclose(arq);
	printf("Registro salvo no arquivo com sucesso !\n");
}

void lista_produtos(){
	FILE *arq = fopen("produtos.bin", "rb");
	if(arq == NULL){
		printf("Erro ao abrir arquivo binario !");
		exit(1);
	}
	
	Produto p;
	printf("\n--- LISTA DE PRODUTOS ---\n");
	while(fread(&p, sizeof(Produto), 1, arq) == 1){
		printf("Codigo: %d | Descricao: %s | Preco: R$ %.2f | Qtd: %d\n", p.codigo, p.descricao, p.preco, p.quantidade);
    printf("-------------------------\n");
	}
	fclose(arq);
}

int busca_produto(int procura){
		
	FILE *arq = fopen("produtos.bin", "rb");
	if(arq == NULL){
		return -1;
	}
	
	Produto p;
	int pos = 0;

	while(fread(&p, sizeof(Produto), 1, arq) == 1){
		if(p.codigo == procura){
			fclose(arq);
			return pos;
		}
		pos++;
	}
	fclose(arq);
	return -1;
}

void atualiza_preco(int codigo, float novo_preco){
	
	int pos = busca_produto(codigo);
	if(pos == -1){
		printf("Produto nao encontrado !");
		return;
	}
	
	FILE *arq = fopen("produtos.bin", "r+b");
		if(arq == NULL){
			exit(1);
		}
	
	Produto p;
	
	fseek(arq, pos * sizeof(Produto), SEEK_SET);
	fread(&p, sizeof(Produto), 1, arq);
	p.preco = novo_preco;
	
	fseek(arq, pos * sizeof(Produto), SEEK_SET); 
    fwrite(&p, sizeof(Produto), 1, arq);   
	
	fclose(arq);
    printf("\nPreco atualizado com sucesso!\n");
}

int total_produtos(){
	
	FILE *arq = fopen("produtos.bin", "rb");
	if(arq == NULL){
		return 0;
	}
	
	fseek(arq, 0, SEEK_END);
	long tamanho = ftell(arq);
	fclose(arq);
	
	return tamanho / sizeof(Produto);
}