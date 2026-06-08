# Gerenciador de Tarefas CLI (C11)

## 1. Descrição do Problema

Este é um sistema de linha de comando (CLI) desenvolvido em linguagem C pura para gerenciar o fluxo de tarefas diárias. O sistema resolve o problema de organização de prioridades, garantindo que as tarefas sejam processadas na ordem em que chegam. Além disso, ele implementa um mecanismo de segurança essencial em sistemas reais: a capacidade de "desfazer" ações. Caso o usuário conclua uma tarefa por engano, ele pode reverter a ação, e o sistema é inteligente o suficiente para devolver essa tarefa para o **início** da lista de prioridades, permitindo que ela seja retomada imediatamente.

## 2. Estruturas de Dados Utilizadas

Para resolver o problema, foram implementadas estruturas de dados próprias e dinâmicas (baseadas em nós e alocação de memória com `malloc`), utilizando apenas a biblioteca padrão do C.

- **Fila Dinâmica (Adaptada para Deque):** Utilizada para armazenar as **Tarefas Pendentes**. Naturalmente, tarefas seguem um fluxo contínuo de "primeiro a chegar, primeiro a ser servido" (FIFO - _First-In, First-Out_), justificando o uso da fila. No entanto, para atender à regra de negócio do "Desfazer", a fila foi aprimorada com a função `enfileirarNoInicio`, permitindo inserções também pela frente (comportamento de Fila Duplamente Terminada / Deque). Isso garante que uma tarefa desfeita retome a prioridade máxima.
- **Pilha Dinâmica (Stack):** Utilizada para o **Histórico de Operações**. A pilha é a estrutura perfeita (e canônica) para operações de "Desfazer", pois obedece ao princípio LIFO (_Last-In, First-Out_): a última tarefa que foi concluída é, obrigatoriamente, a primeira que deve ser restaurada caso o usuário solicite um cancelamento.

## 3. Formato do Arquivo de Persistência

A persistência de dados é feita em disco utilizando um arquivo de texto customizado (`dados_tarefas.txt`), que simula um formato de dados delimitados (semelhante ao CSV).

Cada linha do arquivo representa um nó que estava na memória RAM, seguindo a máscara de formatação: `TIPO|ID|DESCRICAO`.

- `F` na primeira coluna indica que a tarefa pertence à estrutura da **Fila** (Pendente).
- `P` na primeira coluna indica que a tarefa pertence à estrutura da **Pilha** (Concluída/Histórico).

Exemplo de conteúdo do arquivo gerado:

```text
F|1|Revisar relatorio mensal
F|3|Enviar email para o cliente
P|2|Comprar suprimentos
```
