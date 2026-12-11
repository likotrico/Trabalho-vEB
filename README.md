# Estrutura de Dados Avançadas - Trabalho 02

Igor Torquato Maia Sales - 603155

Murillo Inácio da Costa Silva - 603284

# Trabalho-vEB — Van Emde Boas de 32 bits com espaço reduzido

Implementação em C++ de uma árvore de **van Emde Boas (vEB)** para chaves de **32 bits** (universo de tamanho 2³²), com duas características que a diferenciam da vEB clássica:

1. **Espaço reduzido:** os *clusters* não ficam em um vetor de tamanho √u. Eles são criados somente quando necessários e guardados em uma **tabela hash dinâmica** (`HashTable`). Assim, o gasto de memória depende do número de elementos inseridos e não do tamanho do universo.
2. **Elementos repetidos:** cada elemento guarda um **contador** (`Element`), então o mesmo valor pode ser inserido várias vezes.

A função hash usada na tabela é a **tabulação** (*tabulation hashing*), calculada com tabelas de consulta (`LookupTables`).

Este README.md, assim como o makefile, foi feito utilizando a inteligência artifical ClaudeAI. Todos os comentários presentes no código foram feitos manualmente pelos membros da equipe do trabalho. A inteligência artificial foi utilizada para organizar os comentários das funções presentes no código no README.md, exceto o makefile que foi completamente gerado por IA e o uso em testes de espaço, complexidade e corretude.

---

## Sumário

- [Estrutura de arquivos](#estrutura-de-arquivos)
- [Visão geral da estrutura de dados](#visão-geral-da-estrutura-de-dados)
- [Classes e funções](#classes-e-funções)
  - [`Element`](#element)
  - [`LookupTables`](#lookuptables)
  - [`HashTable`](#hashtable)
  - [`VEB`](#veb)
- [Programa principal (`main.cpp`)](#programa-principal-maincpp)
- [Compilação e testes (como usar o `makefile`)](#compilação-e-testes-como-usar-o-makefile)

---

## Estrutura de arquivos

```
.
├── main.cpp                 # Programa que lê comandos da entrada padrão
├── makefile                 # build, run, test e clean
├── headers/
│   ├── Element.h            # Declaração de Element
│   ├── hashTable.h          # Declaração de HashTable
│   └── vEB.h                # Declaração de VEB
├── functions/
│   ├── Element.cpp          # Implementação de Element
│   ├── LookupTables.cpp     # Tabelas de consulta e função hash (tabulação)
│   ├── hashTable.cpp        # Implementação de HashTable
│   └── vEB.cpp              # Implementação de VEB
└── teste/
    ├── entrada/             # Arquivos .in
    └── saida_esperada/      # Arquivos .out
```

As implementações são incluídas umas nas outras (`main.cpp` → `vEB.cpp` → `hashTable.cpp` → `LookupTables.cpp`), por isso basta compilar `main.cpp`.

---

## Visão geral da estrutura de dados

Cada nó `VEB` representa um universo de tamanho `size` e guarda:

| Campo | Descrição |
|---|---|
| `size` | Tamanho do universo do nó. A raiz tem `2^32`. Cada nível filho tem `√size`, até chegar a `2`. |
| `c_value` | Índice `c` do cluster que este nó representa dentro do pai. |
| `min` | Menor elemento (`Element` com valor e contador). **Não é armazenado nos clusters**, como na vEB clássica. |
| `max` | Maior elemento (`Element` com valor e contador). Também fica nos clusters. |
| `summary` | Um `VEB` de tamanho `√size` que guarda quais clusters não estão vazios. |
| `clusters` | Uma `HashTable` com os clusters existentes (cada cluster é um `VEB` de tamanho `√size`). |

Um valor `x` em um nó de tamanho `size` é dividido em duas partes. Com `w = log2(size)`:

- `c = x >> (w/2)`: índice do cluster (parte alta).
- `i = x & ((1 << w/2) - 1)`: posição dentro do cluster (parte baixa).

O caso base é `size == 2`, que guarda só `min` e `max` (valores 0 e 1) e não tem `summary` nem `clusters`.

O resumo e os clusters só são criados na primeira inserção que precisa deles.

### Tabela hash dos clusters

A `HashTable` usa **endereçamento aberto com sondagem linear**. O vetor começa com tamanho 1 e é ajustado dinamicamente:

- **Dobra** (`tableDoubling`) quando `num_elements >= 0.75 * size`.
- **Reduz à metade** (`tableHalving`) quando `num_elements <= 0.25 * size`.

A posição inicial de um cluster `c` é `lt.hash(c, size)`, em que `lt` é a instância global de `LookupTables`.

---

## Classes e funções

### `Element`

Representa um valor presente na estrutura junto com o número de vezes que ele foi inserido (`value`, `count`).

| Função | O que faz |
|---|---|
| `increment()` | Soma 1 ao contador. |
| `decrement()` | Subtrai 1 do contador. |
| `decrement(int x)` | Subtrai `x` do contador. |

### `LookupTables`

> Classe que cria as lookup tables para calcular a hash.

Possui 4 tabelas com 256 inteiros cada, preenchidas com `rand()` no construtor. Existe uma instância global `lt`, usada por todas as `HashTable` dos van Emde Boas.

| Função | O que faz |
|---|---|
| `hash(unsigned int x, int m)` | Calcula a hash de `x` (`x` e `m` são o valor e o tamanho da tabela). Divide `x` em 4 bytes, consulta cada byte na tabela correspondente, combina os resultados com XOR e retorna o resultado módulo `m`. |

### `HashTable`

Tabela hash dinâmica que guarda os clusters (`VEB*`) de um nó vEB. O parâmetro do construtor (`veb_size`) é o tamanho do universo do nó dono da tabela.

| Função | O que faz |
|---|---|
| `tableDoubling()` | Faz o *table doubling*: cria um vetor com o dobro do tamanho e reinsere todos os clusters usando a nova hash. |
| `tableHalving()` | Faz o *table halving*: cria um vetor com metade do tamanho e reinsere todos os clusters usando a nova hash. |
| `find_slot(unsigned int c)` | Trata a linearidade da hash table. Começa na posição `hash(c)` e avança linearmente (com volta ao início do vetor) até achar o cluster `c`. Retorna a posição ou `-1` se não achar. |
| `get_cluster(int c)` | Retorna o van Emde Boas que possui `c` (ou `NULL` se não existir). |
| `search(int c, int i)` | Procura o valor `i` no cluster `c`. Retorna `false` se o cluster não existir. |
| `insert(unsigned int c, unsigned int i, int count)` | Insere o valor `i`, com contador `count`, no van Emde Boas de valor `c`. O cluster deve ter sido criado antes com `insertVEB`. |
| `insertVEB(VEB* veb)` | Insere um van Emde Boas (cluster) na hash table, na posição indicada pela hash de seu `c_value`, ou na próxima livre. Se a ocupação chegar a 75%, chama `tableDoubling()`. |
| `removeVEB(VEB* veb)` | Remove o van Emde Boas da hash table e libera sua memória. Depois da remoção, os clusters seguintes da sequência de sondagem são realocados para que a busca linear continue funcionando. Se a ocupação cair a 25% ou menos, chama `tableHalving()`. |

### `VEB`

Nó da árvore de van Emde Boas.

#### Inserção e busca

| Função | O que faz |
|---|---|
| `insert(unsigned int x, int count)` | Insere o elemento de valor `x` e contador `count` no van Emde Boas. Se a estrutura está vazia, `x` vira `min` e `max`. No caso `size == 2` atualiza `min`/`max` diretamente. Se `x` é igual ao `min`, apenas incrementa o contador. Caso contrário, se `x` é menor que `min`, troca os dois (o antigo `min` desce para os clusters); atualiza `max` se necessário; cria o `summary` e o cluster `c` quando não existirem; e insere a parte baixa `i` no cluster. |
| `search(unsigned int x)` | Procura o elemento de valor `x`. Retorna `true` se `x` for `min` ou `max`. Em `size == 2` retorna `false` nos outros casos. Senão consulta o `summary` e, se o cluster existe, procura `i` nele. |

#### Sucessor e predecessor

| Função | O que faz |
|---|---|
| `sucessor(unsigned int x)` | Procura o sucessor de `x`, isto é, o menor elemento maior que `x`. Retorna um `Element` novo (valor e contador) ou `NULL` se não houver. Se `x < min`, o sucessor é `min`. Se existe no próprio cluster um elemento maior, busca recursivamente nele. Caso contrário, pede ao `summary` o próximo cluster não vazio e devolve o `min` dele. |
| `predecessor(unsigned int x)` | Procura o predecessor de `x`, isto é, o maior elemento menor que `x`. Retorna um `Element` novo ou `NULL`. O código trata cinco casos (comentados no código): **1)** `size == 2`; **2)** `x > max`, então o predecessor é `max`; **3)** existe no cluster de `x` um elemento menor, busca recursiva nele; **4)** busca o cluster não vazio anterior no `summary` e devolve o `max` dele; **5)** o predecessor é o próprio `min`. |
| `callPredecessor(unsigned int x)` | Imprime o predecessor de `x`. Se não existir, imprime `-inf`. |

#### Impressão

| Função | O que faz |
|---|---|
| `print()` | Imprime todos os elementos em ordem crescente, separados por vírgula, e **repetidos de acordo com o contador**. Começa pelo `min` e percorre a estrutura com `sucessor()`. |

#### Remoção

| Função | O que faz |
|---|---|
| `remove(unsigned int x, int num_to_remove)` | Remove `num_to_remove` ocorrências do elemento de valor `x`. Não faz nada se `x` não existe. Os casos tratados, numerados como no código: |

Casos de `remove`:

1. **Um elemento na estrutura** (`min == max`): decrementa o contador; se chegar a zero, a estrutura fica vazia.
2. **Tamanho 2 e dois elementos na estrutura:** decrementa o contador de `min` (se `x == 0`) ou de `max` (se `x == 1`), promovendo o outro quando o contador zera.
3. **Removendo o mínimo:** decrementa o contador do `min`; se zerar, promove o sucessor a novo `min` e passa a remover esse sucessor dos clusters.
4. **(caso 3.1) Removendo `x` do seu cluster:** localiza o cluster `c` e chama `remove` recursivamente com a parte baixa `i`.
5. **Cluster ficou vazio:** retira `c` do `summary`; se `x` era o `max`, recalcula o `max` pelo último cluster do `summary` (ou usa o `min` se não sobrou nenhum cluster); por fim remove o cluster da `HashTable` com `removeVEB`.
6. **Cluster não ficou vazio, mas `x` era o `max`:** atualiza o `max` com o maior elemento do cluster.

---

## Programa principal (`main.cpp`)

Lê comandos da entrada padrão, um por linha, e aplica-os a uma única estrutura `VEB v1` (universo 2³²). Cada inserção ou remoção atua sobre **1 unidade** do valor.

| Comando | Efeito | Saída |
|---|---|---|
| `INC x` | `insert(x, 1)` | — |
| `REM x` | `remove(x, 1)` | — |
| `SUC x` | Sucessor de `x` | `SUC x` e, na linha seguinte, o sucessor ou `inf` |
| `PRE x` | Predecessor de `x` (`callPredecessor`) | `PRE x` e, na linha seguinte, o predecessor ou `-inf` |
| `IMP` | `print()` | `IMP` e, na linha seguinte, os elementos (linha vazia se a estrutura está vazia) |

Exemplo de entrada (`teste/entrada/teste01.in`) e a saída correspondente:

Entrada:
```
INC 1
IMP
INC 2
IMP
```

Saída:
```
IMP
1
IMP
1, 2
```

---

## Compilação e testes (como usar o `makefile`)

O `makefile` compila o programa, executa uma entrada isolada e roda uma bateria de testes comparando a saída do programa com a saída esperada. Ele deve ser executado **na raiz do projeto** (a pasta onde estão `main.cpp` e `makefile`), com `make` e `g++` instalados.

### 1. Pastas usadas

| Pasta | Quem cria | Conteúdo |
|---|---|---|
| `teste/entrada/` | **Você** | Arquivos `nome.in` com os comandos de entrada. |
| `teste/saida_esperada/` | **Você** | Arquivos `nome.out` com a saída correta de cada entrada. |
| `teste/saida/` | `make test` | Arquivos `nome.resp` com a saída real do programa. |
| `teste/diferenca/` | `make test` | Arquivos `nome.diff` com as diferenças entre `.resp` e `.out`. |

As pastas `teste/saida/` e `teste/diferenca/` são criadas automaticamente. As pastas `teste/entrada/` e `teste/saida_esperada/` precisam existir e ser preenchidas por você.

### 2. Como adicionar um teste novo

1. Crie o arquivo de entrada em `teste/entrada/`, por exemplo `teste09.in`, com um comando por linha (veja os comandos `INC`, `REM`, `SUC`, `PRE` e `IMP` na seção do `main.cpp`):

   ```
   INC 5
   INC 5
   INC 10
   IMP
   SUC 5
   REM 5
   IMP
   ```

2. Crie o arquivo com a saída que o programa **deve** produzir em `teste/saida_esperada/`, com **o mesmo nome base** e extensão `.out`, ou seja, `teste09.out`:

   ```
   IMP
   5, 5, 10
   SUC 5
   10
   IMP
   5, 10
   ```

3. Rode `make test`. O teste novo é encontrado automaticamente, não é preciso editar o `makefile`.

Regras importantes:

- O nome base deve ser idêntico nos dois arquivos (`teste09.in` e `teste09.out`). O `make` busca o `.out` pelo nome do `.in`.
- Se existir um `.in` sem o `.out` correspondente, o `make test` para com o erro `No rule to make target 'teste/diferenca/nome.diff', needed by 'test'`.
- A saída esperada deve ser **exatamente** igual à do programa, incluindo vírgulas, espaços e linhas em branco. Cada comando `SUC`, `PRE` e `IMP` imprime primeiro uma linha com o próprio comando (por exemplo, `IMP`) e depois o resultado. Use `inf` (sucessor) e `-inf` (predecessor) quando não houver resposta, e uma linha vazia para `IMP` com a estrutura vazia. Os comandos `INC` e `REM` não imprimem nada.

### 3. Comandos

#### `make build`

Compila `main.cpp` com `g++ -o programa main.cpp` e gera o executável `programa`. O executável é refeito sempre que `main.cpp` ou qualquer arquivo de `functions/` ou `headers/` mudar.

#### `make run`

Executa o `programa` com um único arquivo de entrada e mostra a saída no terminal. Compila antes, se for preciso. O arquivo usado vem da variável `INPUT`, que no `makefile` vale `teste/entrada/teste06.in`. Para usar outro arquivo, passe a variável na linha de comando, sem editar o `makefile`:

```
make run INPUT=teste/entrada/teste03.in
```

Também dá para executar à mão, digitando os comandos (termine com `Ctrl+D`):

```
./programa
```

ou redirecionando um arquivo:

```
./programa < teste/entrada/teste03.in
```

#### `make test`

Para cada arquivo `teste/entrada/nome.in`:

1. gera `teste/saida/nome.resp` executando `./programa < nome.in`;
2. compara `nome.resp` com `teste/saida_esperada/nome.out` usando `diff` e grava o resultado em `teste/diferenca/nome.diff`;
3. no final, imprime uma linha por teste:

```
OK:     teste/diferenca/teste01.diff
FALHOU: teste/diferenca/teste05.diff
```

`OK` quer dizer que o arquivo `.diff` está vazio (saídas idênticas). `FALHOU` quer dizer que há diferenças. Para ver o que difere, abra o `.diff`:

```
cat teste/diferenca/teste05.diff
```

Linhas começando com `<` vêm da saída do programa (`.resp`) e linhas começando com `>` vêm da saída esperada (`.out`).

Observações:

- O `make` só refaz o que ficou desatualizado. Se você altera o código, o programa é recompilado e todas as saídas são refeitas. Se altera só um `.in` ou um `.out`, apenas o teste correspondente é refeito.
- Se o programa terminar com erro em algum teste (por exemplo, *segmentation fault*), o `make` interrompe com uma mensagem como `Error 139` e **não** imprime a lista de `OK`/`FALHOU`. Nesse caso o arquivo `.resp` daquele teste fica incompleto. Execute `make run INPUT=teste/entrada/nome.in` para ver o erro de perto. Para continuar com os outros testes mesmo assim, use `make -k test` e depois consulte os `.diff`.

#### `make clean`

Apaga o executável `programa` e todos os arquivos `.resp` e `.diff` gerados. Os arquivos `.in` e `.out` não são apagados.

### 4. Resumo do fluxo de trabalho

```
# 1. criar teste/entrada/teste09.in e teste/saida_esperada/teste09.out
# 2. compilar e rodar todos os testes
make test
# 3. se algum falhar, ver a diferença
cat teste/diferenca/teste09.diff
# 4. rodar só uma entrada para depurar
make run INPUT=teste/entrada/teste09.in
# 5. limpar os arquivos gerados
make clean
```