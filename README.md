# Estruturas de Dados em C

Implementacoes didaticas das principais estruturas de dados em C puro, com foco em clareza, boas praticas e demonstracoes interativas.

## Estruturas implementadas

### Lista Duplamente Encadeada (`list/`)
Cada no guarda um ponteiro para o anterior e para o proximo, permitindo travessia nos dois sentidos e remocao em O(1) dado o no. A operacao `list_get` percorre pelo lado mais proximo para minimizar iteracoes.

```
NULL <-> [1] <-> [5] <-> [10] <-> [20] <-> NULL
```

| Operacao | Complexidade |
|---|---|
| push_front / push_back | O(1) |
| pop_front / pop_back | O(1) |
| get (por indice) | O(n/2) |
| remove_value / contains | O(n) |

---

### Pilha Encadeada (`stack/`)
Estrutura LIFO (Last In, First Out). O topo e sempre o no mais recentemente inserido. Todas as operacoes principais sao O(1).

```
topo ->  [ 50 ]
         [ 40 ]
         [ 30 ]
  base   [ 10 ]
```

| Operacao | Complexidade |
|---|---|
| push / pop / peek | O(1) |

---

### Fila Encadeada (`queue/`)
Estrutura FIFO (First In, First Out). Enfileira pelo `tail` e desenfileira pelo `head`, ambos O(1).

```
frente -> [1] -> [2] -> [3] -> [4] -> [5] <- fundo
```

| Operacao | Complexidade |
|---|---|
| enqueue / dequeue / peek | O(1) |

---

### Arvore Binaria de Busca (`tree/`)
Propriedade BST: `esquerda < raiz < direita` em cada subarvore. A remocao trata os tres casos classicos: folha, no com um filho e no com dois filhos (substituicao pelo sucessor em-ordem).

```
        50
       /  \
     30    70
    /  \   / \
  20   40 60  80
```

Traversals disponíveis:
- **Em-ordem** (esq → raiz → dir): produz os valores em ordem crescente
- **Pre-ordem** (raiz → esq → dir): util para serializar a arvore
- **Pos-ordem** (esq → dir → raiz): util para liberar nos

| Operacao | Complexidade |
|---|---|
| insert / search / remove | O(h) |
| min / max | O(h) |
| traversals | O(n) |

> `h` = altura da arvore. Em uma BST balanceada, `h = log n`.

---

### Grafo Dirigido com Lista de Adjacencia (`graph/`)
Representacao por array de listas encadeadas de vizinhos. Suporta adicao e remocao de arestas, verificacao de existencia e dois algoritmos de travessia.

```
[0] -> 1, 2
[1] -> 3
[2] -> 4
[4] -> 5
[5] -> 3
```

- **BFS** (Busca em Largura): visita os vertices por nivel, usando uma fila interna
- **DFS** (Busca em Profundidade): visita os vertices por ramo, usando uma pilha explicita com marcacao ao empilhar para evitar duplicatas

| Operacao | Complexidade |
|---|---|
| add_edge / remove_edge | O(grau) |
| has_edge | O(grau) |
| BFS / DFS | O(V + E) |

---

## Estrutura do projeto

```
.
├── main.c              # Menu interativo e demos de cada estrutura
├── Makefile
├── list/
│   ├── list.h
│   └── list.c
├── stack/
│   ├── stack.h
│   └── stack.c
├── queue/
│   ├── queue.h
│   └── queue.c
├── tree/
│   ├── tree.h
│   └── tree.c
└── graph/
    ├── graph.h
    └── graph.c
```

Cada estrutura e completamente independente — os headers podem ser incluidos individualmente em qualquer projeto.

---

## Como compilar e rodar

### Prerequisitos

**Linux / macOS**
```bash
# GCC ja vem instalado na maioria das distros
gcc --version
```

**Windows (MSYS2)**

Instale o [MSYS2](https://www.msys2.org) e rode no terminal MSYS2:
```bash
pacman -S gcc
```

### Compilar e rodar com Make

```bash
make run
```

### Compilar manualmente

```bash
gcc -Wall -Wextra -O2 -std=c11 \
    main.c list/list.c stack/stack.c queue/queue.c tree/tree.c graph/graph.c \
    -o data_structures

./data_structures        # Linux / macOS
data_structures.exe      # Windows
```

### Targets do Makefile

| Target | Descricao |
|---|---|
| `make` | Compila o projeto |
| `make run` | Compila e executa |
| `make clean` | Remove binarios e objetos |

---

## Convencoes de codigo

- Todas as funcoes publicas estao declaradas no `.h` com comentario descritivo
- Retorno `0` indica sucesso, `-1` indica erro (ex: estrutura vazia, indice invalido)
- Alocacoes falhas encerram o programa via `exit(EXIT_FAILURE)` com mensagem no `stderr`
- Duplicatas na BST sao silenciosamente ignoradas
- O grafo e dirigido e nao permite arestas paralelas
