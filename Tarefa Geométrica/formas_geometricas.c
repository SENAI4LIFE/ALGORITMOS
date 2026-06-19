#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "pontos2d_visualizacao.h"

#define ARQUIVO_DADOS "pontos.dat"

void inicializar(t_figura_geometrica*);
void finalizar(t_figura_geometrica*);
void carregar_pontos(t_figura_geometrica*);
void salvar_pontos(t_figura_geometrica);

void exibir_menu(void);
void obter_opcao(int*);
void processar_opcao(t_figura_geometrica*, int);

void preencher_ponto(t_ponto2d*);
int indice_do_ponto(t_figura_geometrica, t_ponto2d);

void cadastrar_ponto(t_figura_geometrica*);
void excluir_ponto(t_figura_geometrica*);
void atualizar_ponto(t_figura_geometrica*);
void listar_pontos(t_figura_geometrica);

float calcular_distancia(t_ponto2d, t_ponto2d);
float calcular_menor_distancia(t_figura_geometrica, t_ponto2d*, t_ponto2d*);

void ordenar_pontos_por_angulo(t_figura_geometrica*);

int main(void) {
	t_figura_geometrica fig;
	int opcao;

	inicializar(&fig);
	carregar_pontos(&fig);

	do {
		exibir_menu();
		obter_opcao(&opcao);
		processar_opcao(&fig, opcao);
	} while (opcao != 0);

	finalizar(&fig);
	return (0);
}

void inicializar(t_figura_geometrica* f) {
	f->pontos = NULL;
	f->quantidade = 0;
}

void finalizar(t_figura_geometrica* f) {
	free(f->pontos);
	f->pontos = NULL;
	f->quantidade = 0;
}

void carregar_pontos(t_figura_geometrica* f) {
	FILE* arq = fopen(ARQUIVO_DADOS, "rb");
	int qtd = 0;

	if (arq == NULL) return;

	if (fread(&qtd, sizeof(int), 1, arq) != 1 || qtd <= 0) {
		fclose(arq);
		return;
	}

	f->pontos = malloc(qtd * sizeof(t_ponto2d));
	if (f->pontos == NULL) {
		printf("Erro ao alocar memoria.\n");
		fclose(arq);
		return;
	}

	if (fread(f->pontos, sizeof(t_ponto2d), qtd, arq) != (size_t) qtd) {
		printf("Erro ao ler arquivo. Iniciando com lista vazia.\n");
		free(f->pontos);
		f->pontos = NULL;
		qtd = 0;
	}

	f->quantidade = qtd;
	fclose(arq);
}

void salvar_pontos(t_figura_geometrica f) {
	FILE* arq = fopen(ARQUIVO_DADOS, "wb");

	if (arq == NULL) {
		printf("Erro ao salvar dados em '%s'.\n", ARQUIVO_DADOS);
		return;
	}

	fwrite(&f.quantidade, sizeof(int), 1, arq);
	if (f.quantidade > 0)
		fwrite(f.pontos, sizeof(t_ponto2d), f.quantidade, arq);

	fclose(arq);
}

void exibir_menu(void) {
	printf("\n1- Cadastrar ponto\n2- Excluir ponto\n3- Atualizar ponto\n4- Listar pontos\n");
	printf("5- Calcular a menor distancia entre todos os pontos e exibir quais sao esses pontos\n");
	printf("6- Visualizar forma geometrica\n0- Sair\n");
}

void obter_opcao(int* opcao) {
	printf("Informe a opcao desejada: ");
	if (scanf("%d", opcao) != 1) {
		int c;
		while ((c = getchar()) != '\n' && c != EOF);
		*opcao = -1;
	}
}

void processar_opcao(t_figura_geometrica* f, int opcao) {
	switch (opcao) {
	case 1:
		cadastrar_ponto(f);
		break;
	case 2:
		excluir_ponto(f);
		break;
	case 3:
		atualizar_ponto(f);
		break;
	case 4:
		listar_pontos(*f);
		break;
	case 5:
		if (f->quantidade < 2) {
			printf("Sao necessarios pelo menos 2 pontos.\n");
			break;
		}
		{
			t_ponto2d p1, p2;
			float d = calcular_menor_distancia(*f, &p1, &p2);
			printf("Menor distancia: %.2f\n", d);
			printf("Pontos: (%d, %d) e (%d, %d)\n", p1.x, p1.y, p2.x, p2.y);
		}
		break;
	case 6:
		if (f->quantidade == 0) {
			printf("Nao ha pontos cadastrados.\n");
		} else {
			ordenar_pontos_por_angulo(f);
			visualizar(*f);
		}
		break;
	case 0:
		printf("Finalizando...\n");
		break;
	default:
		printf("Opcao invalida.\n");
		break;
	}
}

void preencher_ponto(t_ponto2d* p) {
	int x, y;

	do {
		printf("Informe o valor de x (-100 a 100): ");
		scanf("%d", &x);
	} while (x < -100 || x > 100);

	do {
		printf("Informe o valor de y (-100 a 100): ");
		scanf("%d", &y);
	} while (y < -100 || y > 100);

	p->x = x;
	p->y = y;
}

int indice_do_ponto(t_figura_geometrica f, t_ponto2d p) {
	int i;

	for (i = 0; i < f.quantidade; ++i)
		if (f.pontos[i].x == p.x && f.pontos[i].y == p.y)
			return (i);

	return (-1);
}

void cadastrar_ponto(t_figura_geometrica* f) {
	t_ponto2d p;
	t_ponto2d* novo;

	preencher_ponto(&p);

	if (indice_do_ponto(*f, p) != -1) {
		printf("Ja existe um ponto nessa posicao.\n");
		return;
	}

	novo = (t_ponto2d*) realloc(f->pontos, (f->quantidade + 1) * sizeof(t_ponto2d));
	if (novo == NULL) {
		printf("Erro ao alocar memoria.\n");
		return;
	}

	f->pontos = novo;
	f->pontos[f->quantidade++] = p;

	salvar_pontos(*f);
	printf("Ponto cadastrado com sucesso.\n");
}

void excluir_ponto(t_figura_geometrica* f) {
	t_ponto2d p;
	t_ponto2d* novo;
	int i, idx;

	preencher_ponto(&p);

	idx = indice_do_ponto(*f, p);
	if (idx == -1) {
		printf("O ponto nao existe.\n");
		return;
	}

	for (i = idx; i < f->quantidade - 1; ++i)
		f->pontos[i] = f->pontos[i + 1];
	f->quantidade--;

	if (f->quantidade == 0) {
		free(f->pontos);
		f->pontos = NULL;
	} else {
		novo = (t_ponto2d*) realloc(f->pontos, f->quantidade * sizeof(t_ponto2d));
		if (novo != NULL)
			f->pontos = novo;
	}

	salvar_pontos(*f);
	printf("Ponto excluido com sucesso.\n");
}

void atualizar_ponto(t_figura_geometrica* f) {
	t_ponto2d p_antigo, p_novo;
	int idx, idx_novo;

	printf("Informe as coordenadas do ponto que deseja atualizar:\n");
	preencher_ponto(&p_antigo);

	idx = indice_do_ponto(*f, p_antigo);
	if (idx == -1) {
		printf("O ponto nao existe.\n");
		return;
	}

	printf("Informe as novas coordenadas:\n");
	preencher_ponto(&p_novo);

	idx_novo = indice_do_ponto(*f, p_novo);
	if (idx_novo != -1 && idx_novo != idx) {
		printf("Ja existe um ponto nessa posicao.\n");
		return;
	}

	f->pontos[idx] = p_novo;

	salvar_pontos(*f);
	printf("Ponto atualizado com sucesso.\n");
}

void listar_pontos(t_figura_geometrica f) {
	int i;

	if (f.quantidade == 0) {
		printf("Nao ha pontos cadastrados.\n");
		return;
	}

	for (i = 0; i < f.quantidade; ++i)
		printf("(%d, %d)\n", f.pontos[i].x, f.pontos[i].y);
}

float calcular_distancia(t_ponto2d a, t_ponto2d b) {
	int dx = a.x - b.x;
	int dy = a.y - b.y;

	return (float) sqrt((double)(dx * dx + dy * dy));
}

float calcular_menor_distancia(t_figura_geometrica f, t_ponto2d* p1, t_ponto2d* p2) {
	int i, j;
	float menor, atual;

	*p1 = f.pontos[0];
	*p2 = f.pontos[1];
	menor = calcular_distancia(f.pontos[0], f.pontos[1]);

	for (i = 0; i < f.quantidade - 1; ++i)
		for (j = i + 1; j < f.quantidade; ++j) {
			atual = calcular_distancia(f.pontos[i], f.pontos[j]);
			if (atual < menor) {
				menor = atual;
				*p1 = f.pontos[i];
				*p2 = f.pontos[j];
			}
		}

	return (menor);
}

void ordenar_pontos_por_angulo(t_figura_geometrica* f) {
	int i, j, n = f->quantidade;
	double cx = 0, cy = 0, *ang;
	t_ponto2d tmp;

	if (n < 2) return;

	for (i = 0; i < n; ++i) {
		cx += f->pontos[i].x;
		cy += f->pontos[i].y;
	}
	cx /= n;
	cy /= n;

	ang = malloc(n * sizeof(double));
	if (ang == NULL) return;

	for (i = 0; i < n; ++i)
		ang[i] = atan2(f->pontos[i].y - cy, f->pontos[i].x - cx);

	for (i = 0; i < n - 1; ++i)
		for (j = 0; j < n - 1 - i; ++j)
			if (ang[j] > ang[j + 1]) {
				double t = ang[j]; ang[j] = ang[j + 1]; ang[j + 1] = t;
				tmp = f->pontos[j]; f->pontos[j] = f->pontos[j + 1]; f->pontos[j + 1] = tmp;
			}

	free(ang);
}
