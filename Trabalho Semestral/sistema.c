#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct aluno {
	int matricula;
	char *nome;
	long int telefone;
};
typedef struct aluno t_aluno;

struct disciplina {
	int codigo;
	char *nome;
	t_aluno *alunos;
	int qtd_alunos;
};
typedef struct disciplina t_disciplina;

struct turma {
	int numero;
	t_disciplina *disciplinas;
	int qtd_disciplinas;
};
typedef struct turma t_turma;

t_turma *turmas = NULL;
int qtd_turmas = 0;

void exibir_menu(void);
int obter_inteiro(int *valor);
int obter_longo(long int *valor);
int buscar_turma(int numero);
int buscar_disciplina(int idx_turma, int codigo);
int buscar_aluno(int idx_turma, int idx_disciplina, int matricula);
void inserir_turma(void);
void inserir_disciplina(void);
void inserir_aluno(void);
void remover_turma(void);
void remover_disciplina(void);
void remover_aluno(void);
void listar_turmas(void);
void listar_disciplinas(void);
void listar_alunos(void);
void salvar_dados(void);
void carregar_dados(void);
void liberar_memoria(void);
void limpar_banco_dados(void);

int main(int argc, char **argv) {
	int opcao;
	carregar_dados();
	do {
		exibir_menu();
		if (!obter_inteiro(&opcao))
			opcao = -1;
		switch (opcao) {
		case 1:
			inserir_turma();
			break;
		case 2:
			inserir_disciplina();
			break;
		case 3:
			inserir_aluno();
			break;
		case 4:
			remover_turma();
			break;
		case 5:
			remover_disciplina();
			break;
		case 6:
			remover_aluno();
			break;
		case 7:
			listar_turmas();
			break;
		case 8:
			listar_disciplinas();
			break;
		case 9:
			listar_alunos();
			break;
		case 10:
			limpar_banco_dados();
			break;
		case 0:
			liberar_memoria();
			printf("Saindo do sistema.\n");
			break;
		default:
			printf("Opcao invalida!\n");
			break;
		}
	} while (opcao != 0);
	return (0);
}

void exibir_menu(void) {
	printf("\n=== SISTEMA DE GESTAO ACADEMICA ===\n");
	printf("1. Inserir Turma\n");
	printf("2. Inserir Disciplina\n");
	printf("3. Inserir Aluno\n");
	printf("4. Remover Turma\n");
	printf("5. Remover Disciplina\n");
	printf("6. Remover Aluno\n");
	printf("7. Listar Turmas\n");
	printf("8. Listar Disciplinas\n");
	printf("9. Listar Alunos\n");
	printf("10. Limpar Banco de Dados\n");
	printf("0. Sair\n");
	printf("Escolha uma opcao: ");
}

int obter_inteiro(int *valor) {
	char buffer[100];
	char *ptr;
	int i;
	if (fgets(buffer, sizeof(buffer), stdin) == NULL)
		return (0);
	for (i = 0; buffer[i] != '\0' && buffer[i] != '\n'; ++i)
		if (buffer[i] < '0' || buffer[i] > '9') {
			printf("Erro: apenas numeros sao permitidos!\n");
			return (0);
		}
	*valor = (int) strtol(buffer, &ptr, 10);
	if (ptr == buffer) {
		printf("Erro: apenas numeros sao permitidos!\n");
		return (0);
	}
	return (1);
}

int obter_longo(long int *valor) {
	char buffer[100];
	char *ptr;
	int i;
	if (fgets(buffer, sizeof(buffer), stdin) == NULL)
		return (0);
	for (i = 0; buffer[i] != '\0' && buffer[i] != '\n'; ++i)
		if (buffer[i] < '0' || buffer[i] > '9') {
			printf("Erro: apenas numeros sao permitidos!\n");
			return (0);
		}
	*valor = strtol(buffer, &ptr, 10);
	if (ptr == buffer) {
		printf("Erro: apenas numeros sao permitidos!\n");
		return (0);
	}
	return (1);
}

int buscar_turma(int numero) {
	int i;
	for (i = 0; i < qtd_turmas; ++i)
		if (turmas[i].numero == numero)
			return (i);
	return (-1);
}

int buscar_disciplina(int idx_turma, int codigo) {
	int i;
	for (i = 0; i < turmas[idx_turma].qtd_disciplinas; ++i)
		if (turmas[idx_turma].disciplinas[i].codigo == codigo)
			return (i);
	return (-1);
}

int buscar_aluno(int idx_turma, int idx_disciplina, int matricula) {
	int i;
	t_disciplina *d;
	d = &turmas[idx_turma].disciplinas[idx_disciplina];
	for (i = 0; i < d->qtd_alunos; ++i)
		if (d->alunos[i].matricula == matricula)
			return (i);
	return (-1);
}

void inserir_turma(void) {
	int numero, idx;
	printf("Informe o numero da turma: ");
	if (!obter_inteiro(&numero))
		return;
	idx = buscar_turma(numero);
	if (idx != -1) {
		printf("Erro: Turma ja cadastrada!\n");
		return;
	}
	turmas = (t_turma *) realloc(turmas, (qtd_turmas + 1) * sizeof(t_turma));
	turmas[qtd_turmas].numero = numero;
	turmas[qtd_turmas].disciplinas = NULL;
	turmas[qtd_turmas].qtd_disciplinas = 0;
	++qtd_turmas;
	printf("Turma cadastrada com sucesso.\n");
	salvar_dados();
}

void inserir_disciplina(void) {
	int numero_turma, idx_turma, codigo, idx_disc;
	char buffer[100];
	t_turma *t;
	printf("Informe o numero da turma: ");
	if (!obter_inteiro(&numero_turma))
		return;
	idx_turma = buscar_turma(numero_turma);
	if (idx_turma == -1) {
		printf("Erro: Turma nao encontrada!\n");
		return;
	}
	printf("Informe o codigo da disciplina: ");
	if (!obter_inteiro(&codigo))
		return;
	idx_disc = buscar_disciplina(idx_turma, codigo);
	if (idx_disc != -1) {
		printf("Erro: Disciplina ja cadastrada nesta turma!\n");
		return;
	}
	printf("Informe o nome da disciplina: ");
	scanf("%s", buffer);
	getchar();
	t = &turmas[idx_turma];
	t->disciplinas = (t_disciplina *) realloc(t->disciplinas, (t->qtd_disciplinas + 1) * sizeof(t_disciplina));
	t->disciplinas[t->qtd_disciplinas].codigo = codigo;
	t->disciplinas[t->qtd_disciplinas].nome = (char *) malloc((strlen(buffer) + 1) * sizeof(char));
	strcpy(t->disciplinas[t->qtd_disciplinas].nome, buffer);
	t->disciplinas[t->qtd_disciplinas].alunos = NULL;
	t->disciplinas[t->qtd_disciplinas].qtd_alunos = 0;
	++t->qtd_disciplinas;
	printf("Disciplina cadastrada com sucesso.\n");
	salvar_dados();
}

void inserir_aluno(void) {
	int numero_turma, idx_turma, codigo_disc, idx_disc, matricula, idx_aluno;
	long int telefone;
	char buffer[100];
	t_disciplina *d;
	printf("Informe o numero da turma: ");
	if (!obter_inteiro(&numero_turma))
		return;
	idx_turma = buscar_turma(numero_turma);
	if (idx_turma == -1) {
		printf("Erro: Turma nao encontrada!\n");
		return;
	}
	printf("Informe o codigo da disciplina: ");
	if (!obter_inteiro(&codigo_disc))
		return;
	idx_disc = buscar_disciplina(idx_turma, codigo_disc);
	if (idx_disc == -1) {
		printf("Erro: Disciplina nao encontrada!\n");
		return;
	}
	printf("Informe a matricula do aluno: ");
	if (!obter_inteiro(&matricula))
		return;
	idx_aluno = buscar_aluno(idx_turma, idx_disc, matricula);
	if (idx_aluno != -1) {
		printf("Erro: Aluno ja matriculado nesta disciplina!\n");
		return;
	}
	printf("Informe o nome do aluno: ");
	scanf("%s", buffer);
	getchar();
	printf("Informe o telefone do aluno: ");
	if (!obter_longo(&telefone))
		return;
	d = &turmas[idx_turma].disciplinas[idx_disc];
	d->alunos = (t_aluno *) realloc(d->alunos, (d->qtd_alunos + 1) * sizeof(t_aluno));
	d->alunos[d->qtd_alunos].matricula = matricula;
	d->alunos[d->qtd_alunos].nome = (char *) malloc((strlen(buffer) + 1) * sizeof(char));
	strcpy(d->alunos[d->qtd_alunos].nome, buffer);
	d->alunos[d->qtd_alunos].telefone = telefone;
	++d->qtd_alunos;
	printf("Aluno matriculado com sucesso.\n");
	salvar_dados();
}

void remover_turma(void) {
	int numero, idx, i, j, k;
	t_disciplina *d;
	printf("Informe o numero da turma a ser removida: ");
	if (!obter_inteiro(&numero))
		return;
	idx = buscar_turma(numero);
	if (idx == -1) {
		printf("Erro: Turma nao encontrada!\n");
		return;
	}
	for (j = 0; j < turmas[idx].qtd_disciplinas; ++j) {
		d = &turmas[idx].disciplinas[j];
		for (k = 0; k < d->qtd_alunos; ++k)
			free(d->alunos[k].nome);
		free(d->alunos);
		free(d->nome);
	}
	free(turmas[idx].disciplinas);
	for (i = idx; i < qtd_turmas - 1; ++i)
		turmas[i] = turmas[i + 1];
	--qtd_turmas;
	if (qtd_turmas > 0)
		turmas = (t_turma *) realloc(turmas, qtd_turmas * sizeof(t_turma));
	else {
		free(turmas);
		turmas = NULL;
	}
	printf("Turma removida com sucesso.\n");
	salvar_dados();
}

void remover_disciplina(void) {
	int numero_turma, idx_turma, codigo, idx_disc, i, k;
	t_turma *t;
	t_disciplina *d;
	printf("Informe o numero da turma: ");
	if (!obter_inteiro(&numero_turma))
		return;
	idx_turma = buscar_turma(numero_turma);
	if (idx_turma == -1) {
		printf("Erro: Turma nao encontrada!\n");
		return;
	}
	printf("Informe o codigo da disciplina a ser removida: ");
	if (!obter_inteiro(&codigo))
		return;
	idx_disc = buscar_disciplina(idx_turma, codigo);
	if (idx_disc == -1) {
		printf("Erro: Disciplina nao encontrada!\n");
		return;
	}
	t = &turmas[idx_turma];
	d = &t->disciplinas[idx_disc];
	for (k = 0; k < d->qtd_alunos; ++k)
		free(d->alunos[k].nome);
	free(d->alunos);
	free(d->nome);
	for (i = idx_disc; i < t->qtd_disciplinas - 1; ++i)
		t->disciplinas[i] = t->disciplinas[i + 1];
	--t->qtd_disciplinas;
	if (t->qtd_disciplinas > 0)
		t->disciplinas = (t_disciplina *) realloc(t->disciplinas, t->qtd_disciplinas * sizeof(t_disciplina));
	else {
		free(t->disciplinas);
		t->disciplinas = NULL;
	}
	printf("Disciplina removida com sucesso.\n");
	salvar_dados();
}

void remover_aluno(void) {
	int numero_turma, idx_turma, codigo_disc, idx_disc, matricula, idx_aluno, i;
	t_disciplina *d;
	printf("Informe o numero da turma: ");
	if (!obter_inteiro(&numero_turma))
		return;
	idx_turma = buscar_turma(numero_turma);
	if (idx_turma == -1) {
		printf("Erro: Turma nao encontrada!\n");
		return;
	}
	printf("Informe o codigo da disciplina: ");
	if (!obter_inteiro(&codigo_disc))
		return;
	idx_disc = buscar_disciplina(idx_turma, codigo_disc);
	if (idx_disc == -1) {
		printf("Erro: Disciplina nao encontrada!\n");
		return;
	}
	printf("Informe a matricula do aluno a ser removido: ");
	if (!obter_inteiro(&matricula))
		return;
	idx_aluno = buscar_aluno(idx_turma, idx_disc, matricula);
	if (idx_aluno == -1) {
		printf("Erro: Aluno nao encontrado!\n");
		return;
	}
	d = &turmas[idx_turma].disciplinas[idx_disc];
	free(d->alunos[idx_aluno].nome);
	for (i = idx_aluno; i < d->qtd_alunos - 1; ++i)
		d->alunos[i] = d->alunos[i + 1];
	--d->qtd_alunos;
	if (d->qtd_alunos > 0)
		d->alunos = (t_aluno *) realloc(d->alunos, d->qtd_alunos * sizeof(t_aluno));
	else {
		free(d->alunos);
		d->alunos = NULL;
	}
	printf("Aluno removido com sucesso.\n");
	salvar_dados();
}

void listar_turmas(void) {
	int i;
	if (qtd_turmas == 0) {
		printf("Nenhuma turma cadastrada.\n");
		return;
	}
	printf("\n--- Lista de Turmas ---\n");
	for (i = 0; i < qtd_turmas; ++i)
		printf("Turma Numero: %d\n", turmas[i].numero);
}

void listar_disciplinas(void) {
	int numero_turma, idx_turma, i;
	t_turma *t;
	printf("Informe o numero da turma: ");
	if (!obter_inteiro(&numero_turma))
		return;
	idx_turma = buscar_turma(numero_turma);
	if (idx_turma == -1) {
		printf("Erro: Turma nao encontrada!\n");
		return;
	}
	t = &turmas[idx_turma];
	if (t->qtd_disciplinas == 0) {
		printf("Nenhuma disciplina cadastrada nesta turma.\n");
		return;
	}
	printf("\n--- Disciplinas da Turma %d ---\n", t->numero);
	for (i = 0; i < t->qtd_disciplinas; ++i)
		printf("Codigo: %d | Nome: %s\n", t->disciplinas[i].codigo, t->disciplinas[i].nome);
}

void listar_alunos(void) {
	int numero_turma, idx_turma, codigo_disc, idx_disc, i;
	t_disciplina *d;
	printf("Informe o numero da turma: ");
	if (!obter_inteiro(&numero_turma))
		return;
	idx_turma = buscar_turma(numero_turma);
	if (idx_turma == -1) {
		printf("Erro: Turma nao encontrada!\n");
		return;
	}
	printf("Informe o codigo da disciplina: ");
	if (!obter_inteiro(&codigo_disc))
		return;
	idx_disc = buscar_disciplina(idx_turma, codigo_disc);
	if (idx_disc == -1) {
		printf("Erro: Disciplina nao encontrada!\n");
		return;
	}
	d = &turmas[idx_turma].disciplinas[idx_disc];
	if (d->qtd_alunos == 0) {
		printf("Nenhum aluno matriculado nesta disciplina.\n");
		return;
	}
	printf("\n--- Alunos da Disciplina %s ---\n", d->nome);
	for (i = 0; i < d->qtd_alunos; ++i)
		printf("Matricula: %d | Nome: %s | Telefone: %ld\n", d->alunos[i].matricula, d->alunos[i].nome, d->alunos[i].telefone);
}

void salvar_dados(void) {
	FILE *arquivo;
	int i, j, k;
	t_disciplina *d;
	arquivo = fopen("banco_dados.txt", "w");
	if (arquivo == NULL) {
		printf("Erro ao abrir o arquivo para escrita!\n");
		return;
	}
	fprintf(arquivo, "%d\n", qtd_turmas);
	for (i = 0; i < qtd_turmas; ++i) {
		fprintf(arquivo, "%d %d\n", turmas[i].numero, turmas[i].qtd_disciplinas);
		for (j = 0; j < turmas[i].qtd_disciplinas; ++j) {
			d = &turmas[i].disciplinas[j];
			fprintf(arquivo, "%d %s %d\n", d->codigo, d->nome, d->qtd_alunos);
			for (k = 0; k < d->qtd_alunos; ++k)
				fprintf(arquivo, "%d %s %ld\n", d->alunos[k].matricula, d->alunos[k].nome, d->alunos[k].telefone);
		}
	}
	fclose(arquivo);
}

void carregar_dados(void) {
	FILE *arquivo;
	int i, j, k;
	char buffer[100];
	t_disciplina *d;
	arquivo = fopen("banco_dados.txt", "r");
	if (arquivo == NULL)
		return;
	if (fscanf(arquivo, "%d", &qtd_turmas) != 1) {
		fclose(arquivo);
		return;
	}
	if (qtd_turmas > 0) {
		turmas = (t_turma *) malloc(qtd_turmas * sizeof(t_turma));
		for (i = 0; i < qtd_turmas; ++i) {
			fscanf(arquivo, "%d %d", &turmas[i].numero, &turmas[i].qtd_disciplinas);
			if (turmas[i].qtd_disciplinas > 0) {
				turmas[i].disciplinas = (t_disciplina *) malloc(turmas[i].qtd_disciplinas * sizeof(t_disciplina));
				for (j = 0; j < turmas[i].qtd_disciplinas; ++j) {
					d = &turmas[i].disciplinas[j];
					fscanf(arquivo, "%d %s %d", &d->codigo, buffer, &d->qtd_alunos);
					d->nome = (char *) malloc((strlen(buffer) + 1) * sizeof(char));
					strcpy(d->nome, buffer);
					if (d->qtd_alunos > 0) {
						d->alunos = (t_aluno *) malloc(d->qtd_alunos * sizeof(t_aluno));
						for (k = 0; k < d->qtd_alunos; ++k) {
							fscanf(arquivo, "%d %s %ld", &d->alunos[k].matricula, buffer, &d->alunos[k].telefone);
							d->alunos[k].nome = (char *) malloc((strlen(buffer) + 1) * sizeof(char));
							strcpy(d->alunos[k].nome, buffer);
						}
					} else
						d->alunos = NULL;
				}
			} else
				turmas[i].disciplinas = NULL;
		}
	}
	fclose(arquivo);
}

void limpar_banco_dados(void) {
	char confirmacao;
	printf("Tem certeza que deseja limpar o banco de dados? (s/n): ");
	scanf("%c", &confirmacao);
	getchar();
	if (confirmacao != 's' && confirmacao != 'S') {
		printf("Operacao cancelada.\n");
		return;
	}
	liberar_memoria();
	salvar_dados();
	printf("Banco de dados limpo com sucesso.\n");
}

void liberar_memoria(void) {
	int i, j, k;
	t_disciplina *d;
	for (i = 0; i < qtd_turmas; ++i) {
		for (j = 0; j < turmas[i].qtd_disciplinas; ++j) {
			d = &turmas[i].disciplinas[j];
			for (k = 0; k < d->qtd_alunos; ++k)
				free(d->alunos[k].nome);
			free(d->alunos);
			free(d->nome);
		}
		free(turmas[i].disciplinas);
	}
	free(turmas);
	turmas = NULL;
	qtd_turmas = 0;
}