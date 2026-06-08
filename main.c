#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int id;
    char descricao[256];
} Tarefa;

typedef struct No
{
    Tarefa tarefa;
    struct No *proximo;
} No;

typedef struct
{
    No *frente;
    No *tras;
} Fila;

typedef struct
{
    No *topo;
} Pilha;

void inicializarFila(Fila *f)
{
    f->frente = NULL;
    f->tras = NULL;
}

int filaVazia(Fila *f)
{
    return (f->frente == NULL);
}

void enfileirar(Fila *f, Tarefa t)
{
    No *novoNo = (No *)malloc(sizeof(No));
    novoNo->tarefa = t;
    novoNo->proximo = NULL;

    if (filaVazia(f))
    {
        f->frente = novoNo;
    }
    else
    {
        f->tras->proximo = novoNo;
    }
    f->tras = novoNo;
}

void enfileirarNoInicio(Fila *f, Tarefa t)
{
    No *novoNo = (No *)malloc(sizeof(No));
    novoNo->tarefa = t;

    novoNo->proximo = f->frente;

    f->frente = novoNo;

    if (f->tras == NULL)
    {
        f->tras = novoNo;
    }
}

int desenfileirar(Fila *f, Tarefa *t)
{
    if (filaVazia(f))
        return 0;

    No *temp = f->frente;
    *t = temp->tarefa;
    f->frente = f->frente->proximo;

    if (f->frente == NULL)
    {
        f->tras = NULL;
    }

    free(temp);
    return 1;
}

void imprimirFila(Fila *f)
{
    if (filaVazia(f))
    {
        printf("Nenhuma tarefa pendente.\n");
        return;
    }
    No *atual = f->frente;
    while (atual != NULL)
    {
        printf("[%d] %s\n", atual->tarefa.id, atual->tarefa.descricao);
        atual = atual->proximo;
    }
}

void inicializarPilha(Pilha *p)
{
    p->topo = NULL;
}

int pilhaVazia(Pilha *p)
{
    return (p->topo == NULL);
}

void empilhar(Pilha *p, Tarefa t)
{
    No *novoNo = (No *)malloc(sizeof(No));
    novoNo->tarefa = t;
    novoNo->proximo = p->topo;
    p->topo = novoNo;
}

int desempilhar(Pilha *p, Tarefa *t)
{
    if (pilhaVazia(p))
        return 0;

    No *temp = p->topo;
    *t = temp->tarefa;
    p->topo = p->topo->proximo;

    free(temp);
    return 1;
}

const char *ARQUIVO_DADOS = "dados_tarefas.txt";

void salvarDados(Fila *f, Pilha *p)
{
    FILE *arquivo = fopen(ARQUIVO_DADOS, "w");
    if (!arquivo)
    {
        printf("Erro ao salvar os dados.\n");
        return;
    }

    No *atual = f->frente;
    while (atual != NULL)
    {
        fprintf(arquivo, "F|%d|%s\n", atual->tarefa.id, atual->tarefa.descricao);
        atual = atual->proximo;
    }

    atual = p->topo;
    while (atual != NULL)
    {
        fprintf(arquivo, "P|%d|%s\n", atual->tarefa.id, atual->tarefa.descricao);
        atual = atual->proximo;
    }

    fclose(arquivo);
}

void carregarDados(Fila *f, Pilha *p, int *proximoId)
{
    FILE *arquivo = fopen(ARQUIVO_DADOS, "r");
    if (!arquivo)
        return;

    char linha[300];
    Pilha pilhaTemp;
    inicializarPilha(&pilhaTemp);

    while (fgets(linha, sizeof(linha), arquivo))
    {
        linha[strcspn(linha, "\n")] = 0;

        char tipo;
        Tarefa t;

        if (sscanf(linha, "%c|%d|%255[^\n]", &tipo, &t.id, t.descricao) == 3)
        {
            if (t.id >= *proximoId)
            {
                *proximoId = t.id + 1;
            }

            if (tipo == 'F')
            {
                enfileirar(f, t);
            }
            else if (tipo == 'P')
            {
                empilhar(&pilhaTemp, t);
            }
        }
    }

    Tarefa tempTarefa;
    while (desempilhar(&pilhaTemp, &tempTarefa))
    {
        empilhar(p, tempTarefa);
    }

    fclose(arquivo);
}

void limparBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

int main()
{
    Fila filaTarefas;
    Pilha pilhaHistorico;

    inicializarFila(&filaTarefas);
    inicializarPilha(&pilhaHistorico);

    int proximoId = 1;
    carregarDados(&filaTarefas, &pilhaHistorico, &proximoId);

    int opcao = 0;
    do
    {
        printf("\n=== Sistema de Gerenciamento de Tarefas ===\n");
        printf("1 - Adicionar tarefa\n");
        printf("2 - Listar tarefas pendentes\n");
        printf("3 - Concluir proxima tarefa\n");
        printf("4 - Desfazer ultima conclusao\n");
        printf("5 - Sair\n");
        printf("Escolha: ");

        if (scanf("%d", &opcao) != 1)
        {
            limparBuffer();
            opcao = 0;
        }

        Tarefa t;
        switch (opcao)
        {
        case 1:
            t.id = proximoId++;
            printf("Digite a descricao da tarefa: ");
            limparBuffer();
            fgets(t.descricao, sizeof(t.descricao), stdin);
            t.descricao[strcspn(t.descricao, "\n")] = 0;
            enfileirar(&filaTarefas, t);
            printf("Tarefa adicionada com sucesso!\n");
            break;
        case 2:
            printf("\n--- Tarefas Pendentes ---\n");
            imprimirFila(&filaTarefas);
            printf("-------------------------\n");
            break;
        case 3:
            if (desenfileirar(&filaTarefas, &t))
            {
                empilhar(&pilhaHistorico, t);
                printf("Tarefa [%d] '%s' concluida e enviada ao historico!\n", t.id, t.descricao);
            }
            else
            {
                printf("Nenhuma tarefa para concluir!\n");
            }
            break;
        case 4:
            if (desempilhar(&pilhaHistorico, &t))
            {
                enfileirarNoInicio(&filaTarefas, t);
                printf("Conclusao da tarefa [%d] desfeita. Ela voltou para o INICIO da fila.\n", t.id);
            }
            else
            {
                printf("Nenhum historico de conclusao para desfazer!\n");
            }
            break;
        case 5:
            salvarDados(&filaTarefas, &pilhaHistorico);
            printf("Dados salvos. Saindo do sistema...\n");
            break;
        default:
            printf("Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 5);

    return 0;
}