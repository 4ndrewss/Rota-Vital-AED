# 🩸 Rota Vital — AED (Unidade 1)

Projeto Integrador Rota Vital: sistema de gestão e distribuição de hemocomponentes.

Esta entrega é referente à disciplina de Algoritmos e Estruturas de Dados (AED), Unidade 1: implementação das estruturas básicas do domínio (estoque, requisições e histórico) em C, com reimplementação equivalente em Java.

## 🗂️ Organização

- [`C/`](./C/) — implementação das estruturas em C (malloc/free, ponteiros explícitos).
- [`Java/`](./Java/) — reimplementação das mesmas estruturas em Java.

## 🧱 Estruturas

- **Estoque** → lista encadeada
- **Requisições hospitalares** → fila
- **Histórico de operações** → pilha

## ⚙️ Implementação em C (Estoque, Fila e Pilha)

Código em [`C/`](./C/):
- `comum.h` / `comum.c`: tipos compartilhados (hemocomponente) e validações (tipo sanguíneo, data `AAAA-MM-DD`).
- `estoque.h` / `estoque.c` — **lista encadeada**: nó `NoEstoque`, `malloc`/`free`, inserir, remover, retirar bolsas e consultar (busca por código, total por tipo sanguíneo + hemocomponente). Novos itens entram no fim da lista.
- `fila.h` / `fila.c` — **fila** de requisições hospitalares: nó `NoRequisicao`, ponteiros `inicio` e `fim`, enqueue/dequeue em O(1), consultas (frente, busca por id, posição na fila, pendências por hospital). Ordem FIFO.
- `pilha.h` / `pilha.c` — **pilha** do histórico de operações: nó `NoOperacao`, ponteiro `topo`, push/pop em O(1), consultas (topo, contagem por tipo). Ordem LIFO — permite desfazer a última operação.
- `main.c`: demonstração — mostra inserir/remover/consultar em cada estrutura separadamente (estoque, fila e histórico, com exemplo de desfazer).
- `teste.h` + `teste_estoque.c`, `teste_fila.c`, `teste_pilha.c`: casos de teste de inserir/remover/consultar para cada estrutura, com saída `[PASSOU]`/`[FALHOU]` por caso.

### ▶️ Rodando os testes pelo terminal

Requer `gcc` no PATH (MinGW/MSYS2 no Windows).

```
cd C
testar.bat        # Windows (cmd ou PowerShell)
./testar.sh       # Linux, macOS, WSL ou Git Bash
```

Saída esperada (trecho):

```
=== Testes: Estoque (lista encadeada) ===

 Inserir
  [PASSOU] Inserir em lista vazia
  [PASSOU] Inserir no fim mantem ordem de cadastro
  ...
Resultado: 14/14 casos passaram
...
=== TODOS OS TESTES PASSARAM ===
```

O script retorna código de saída 0 se tudo passar e 1 se algum caso falhar.

### 🖥️ Rodando a demonstração

```
cd C
mkdir bin         # só na primeira vez (os scripts de teste também criam)
gcc -std=c99 -o bin/rotavital main.c estoque.c fila.c pilha.c comum.c
bin\rotavital     # Windows
./bin/rotavital   # Linux, macOS, WSL ou Git Bash
```

## ☕ Implementação em Java (Estoque, Fila e Pilha)

Código em [`Java/src/br/org/cesar/rotavital/`](./Java/src/br/org/cesar/rotavital/):
- `comum/TipoHemocomponente.java` e `comum/Validacao.java`: equivalentes a `comum.h` / `comum.c`.
- `estoque/ItemEstoque.java`: modelo do lote (equivalente ao struct `ItemEstoque` de `estoque.h`).
- `estoque/Estoque.java` — **lista encadeada** com nós próprios (sem `java.util.LinkedList`), referência `inicio`, inserir no fim, remover, retirar bolsas e as mesmas consultas da versão em C (busca por código, total por tipo sanguíneo + hemocomponente). Dados inválidos lançam `IllegalArgumentException`; código duplicado, item inexistente e quantidade insuficiente lançam `EstoqueException` (com o `Motivo`, equivalente a `ResultadoEstoque` em C).
- `estoque/TesteEstoque.java`: casos de teste equivalentes a `teste_estoque.c`, com a mesma saída `[PASSOU]`/`[FALHOU]`.
- `fila/Requisicao.java`: modelo da requisição (POJO com construtor vazio e getters/setters, pronto para virar JSON no Spring Boot).
- `fila/FilaRequisicoes.java` — **fila** com nós próprios (sem `java.util.Queue`), referências `inicio` e `fim`, `enfileirar`/`desenfileirar` em O(1) e as mesmas consultas da versão em C. Dados inválidos lançam `IllegalArgumentException` e desenfileirar fila vazia lança `FilaVaziaException`. Os métodos não usam `synchronized` nesta entrega (Unidade 1) — controle de concorrência fica fora do escopo de AED e pode ser adicionado depois, se a classe virar um `@Service` do Spring.
- `fila/TesteFila.java`: casos de teste equivalentes a `teste_fila.c`, com a mesma saída `[PASSOU]`/`[FALHOU]`.
- `historico/TipoOperacao.java` e `historico/Operacao.java`: equivalentes ao enum `TipoOperacao` e ao struct `Operacao` de `pilha.h`.
- `historico/PilhaHistorico.java` — **pilha** com nós próprios (sem `java.util.Stack`/`Deque`), referência `topo`, `empilhar`/`desempilhar` em O(1) e as mesmas consultas da versão em C (topo, contagem por tipo). Dados inválidos lançam `IllegalArgumentException` e desempilhar histórico vazio lança `PilhaVaziaException`.
- `historico/TestePilha.java`: casos de teste equivalentes a `teste_pilha.c`, com a mesma saída `[PASSOU]`/`[FALHOU]`.

### ▶️ Rodando os testes em Java

Requer JDK 11+ no PATH. No Git Bash, Linux ou macOS:

```
cd Java
javac -d bin $(find src -name "*.java")
java -cp bin br.org.cesar.rotavital.estoque.TesteEstoque
java -cp bin br.org.cesar.rotavital.fila.TesteFila
java -cp bin br.org.cesar.rotavital.historico.TestePilha
java -cp bin br.org.cesar.rotavital.compatibilidade.TesteCompatibilidade   # Unidade 2
java -cp bin br.org.cesar.rotavital.estoque.TesteValidade                  # Unidade 2
java -cp bin br.org.cesar.rotavital.hash.TesteHashEstoque                  # Unidade 2
java -cp bin br.org.cesar.rotavital.rota.TesteRota                         # Unidade 2
```

No PowerShell, troque a linha do `javac` por:

```
javac -d bin (Get-ChildItem -Recurse src -Filter *.java).FullName
```

## 🧬 Unidade 2: Compatibilidade ABO/Rh e prioridade por validade

Os mesmos algoritmos estão em C e em Java, com nomes equivalentes e os mesmos casos de teste (mesmos resultados nas duas linguagens). A complexidade de cada função está comentada no código, ao lado dela.

### Matriz de compatibilidade ABO/Rh

Matriz 8×8 doador × receptor para concentrado de hemácias, com os índices `0=A+ 1=A- 2=B+ 3=B- 4=AB+ 5=AB- 6=O+ 7=O-`. Por simplificação, plasma e plaquetas usam a mesma matriz (na prática eles têm regras próprias).

| C (`compatibilidade.h` / `.c`) | Java (`compatibilidade/CompatibilidadeABO.java`) | Complexidade |
|---|---|---|
| `compat_indice_tipo(tipo)`: texto para índice, ou `TIPO_INVALIDO` (-1) | `indiceTipo(tipo)` | O(1) |
| `compat_nome_tipo(indice)` | `nomeTipo(indice)` | O(1) |
| `compat_pode_doar_indice(doador, receptor)` | `podeDoarIndice(doador, receptor)` | O(1) |
| `compat_pode_doar("O-", "A+")`: tipo inválido retorna 0 | `podeDoar("O-", "A+")`: tipo inválido retorna `false` | O(1) |

### Prioridade por validade (o que vence primeiro sai primeiro)

Usa a lista encadeada de estoque da Unidade 1, mantida ordenada por validade, com a data mais próxima no início. As datas `AAAA-MM-DD` são comparadas como o inteiro `AAAAMMDD`. Quando duas validades são iguais, quem chegou antes sai antes. **Num estoque ordenado por validade, insira sempre com a função de inserção por validade**, porque o `inserir` da Unidade 1 põe o lote no fim e quebra a ordem.

| C (`validade.h` / `.c`) | Java (`estoque/Validade.java` e métodos em `estoque/Estoque.java`) | Complexidade |
|---|---|---|
| `validade_para_int(data)`: `AAAAMMDD`, ou -1 se a data for inválida | `Validade.paraInt(data)` | O(1) |
| `validade_converter_ddmmaaaa("10/12/2026", saida)`: formato do grupo para `AAAA-MM-DD` | `Validade.converterDdMmAaaa("10/12/2026")` | O(1) |
| `estoque_inserir_por_validade(estoque, &item)` | `inserirPorValidade(item)` | O(n) |
| `estoque_ordenado_por_validade(estoque)`: confere a ordem e detecta mistura com o `inserir` da Unidade 1 | `ordenadoPorValidade()` | O(n) |
| `estoque_vence_primeiro(estoque)` | `vencePrimeiro()` | O(1) |
| `estoque_dar_baixa_vence_primeiro(estoque, &removido)`: tira o nó e libera com `free` | `darBaixaVencePrimeiro()` | O(1) |
| `estoque_vence_primeiro_compativel(estoque, tipoReceptor, componente)` | `vencePrimeiroCompativel(tipoReceptor, componente)` | O(n) |

`estoque_vence_primeiro_compativel` / `vencePrimeiroCompativel` são o ponto de integração: devolvem o lote do hemocomponente pedido que vence antes entre os tipos compatíveis com o receptor. Para dar baixa em parte dele, use `estoque_retirar` / `retirar` da Unidade 1 com o código do lote.

### Tradução C → Java: structs, campos e variáveis

**Matriz de compatibilidade** (`compatibilidade.h` / `.c` → `CompatibilidadeABO.java`)

| C | Java | Observação |
|---|---|---|
| `#define NUM_TIPOS_SANGUINEOS 8` | `public static final int NUM_TIPOS_SANGUINEOS = 8` | constante de compilação → constante de classe |
| `#define TIPO_INVALIDO (-1)` | `public static final int TIPO_INVALIDO = -1` | mesmo valor sentinela nas duas linguagens |
| `static const char *NOMES_TIPOS[NUM_TIPOS_SANGUINEOS]` | `private static final String[] NOMES_TIPOS` | vetor de ponteiros para `char` → vetor de `String`; a comparação troca `strcmp(...) == 0` por `equals` |
| `static const int MATRIZ[8][8]` (valores 0/1) | `private static final boolean[][] MATRIZ` (valores `T`/`F`) | `int` usado como booleano → `boolean` de verdade; em Java, `T` e `F` são apelidos de `true` e `false` |
| retorno `int` (1/0) de `compat_pode_doar` | retorno `boolean` de `podeDoar` | |
| `const char *tipo` = `NULL` | `String tipo` = `null` | |
| `int i` (laço de `compat_indice_tipo`) | `int i` | |

**Prioridade por validade** (`estoque.h` + `validade.h` / `.c` → `ItemEstoque.java`, `Estoque.java`, `Validade.java`)

| C | Java | Observação |
|---|---|---|
| `typedef struct { ... } ItemEstoque` | `public class ItemEstoque` | struct → classe com campos privados e getters/setters |
| `char codigo[TAM_CODIGO]` (`TAM_CODIGO` 16, com o `'\0'`) | `private String codigo` (`ItemEstoque.TAM_CODIGO` = 15 caracteres) | vetor de tamanho fixo → `String`; em Java não há `'\0'`, por isso 15 |
| `char tipoSanguineo[TAM_TIPO_SANGUINEO]` | `private String tipoSanguineo` | `TAM_TIPO_SANGUINEO` não tem equivalente: a validação usa `Validacao.tipoSanguineoValido` |
| `TipoHemocomponente componente` | `private TipoHemocomponente componente` | `enum` de C → `enum` de Java (`comum/TipoHemocomponente.java`) |
| `int quantidade` | `private int quantidade` | |
| `char validade[TAM_DATA]` (`"AAAA-MM-DD"`) | `private String validade` | `TAM_DATA` não tem equivalente: a validação usa `Validacao.dataValida` |
| `typedef struct NoEstoque { ItemEstoque item; struct NoEstoque *proximo; } NoEstoque` | `private static class NoEstoque { final ItemEstoque item; NoEstoque proximo; }` (dentro de `Estoque`) | o nó com **ponteiro** `*proximo` vira classe com **referência** `proximo`. Em C o item fica **por valor** dentro do nó; em Java o nó guarda a referência a uma **cópia** (`new ItemEstoque(item)`) |
| `typedef struct { NoEstoque *inicio; int tamanho; } Estoque` | `public class Estoque` com `private NoEstoque inicio; private int tamanho;` | a struct passada por ponteiro (`Estoque *estoque`) vira o próprio objeto (`this`) |
| `Estoque *estoque_criar(void)` / `estoque_destruir(&estoque)` | `new Estoque()` / sem equivalente | o coletor de lixo libera a memória |
| `typedef enum { ESTOQUE_OK, ... } ResultadoEstoque` | exceções | `ESTOQUE_OK` → retorno normal; `ESTOQUE_PARAMETRO_INVALIDO` → `IllegalArgumentException`; `ESTOQUE_CODIGO_DUPLICADO`, `ESTOQUE_NAO_ENCONTRADO` e `ESTOQUE_QUANTIDADE_INSUFICIENTE` → `EstoqueException` com `Motivo.CODIGO_DUPLICADO`, `NAO_ENCONTRADO` e `QUANTIDADE_INSUFICIENTE`; `ESTOQUE_ERRO_MEMORIA` → sem equivalente (a JVM lança `OutOfMemoryError`) |
| `NoEstoque *novo = malloc(sizeof(NoEstoque))` (em `estoque_inserir_por_validade`) | `NoEstoque novo = new NoEstoque(new ItemEstoque(item))` (em `inserirPorValidade`) | `malloc` → `new` |
| `NoEstoque *anterior` | `NoEstoque anterior` | percorre a lista até a posição de inserção |
| `int dataNovo` | `int dataNovo` | validade do novo lote como `AAAAMMDD` |
| `NoEstoque *primeiro` + `free(primeiro)` (em `estoque_dar_baixa_vence_primeiro`) | `inicio = inicio.proximo` (em `darBaixaVencePrimeiro`) | sem `free`: o nó sem referência é recolhido pelo coletor de lixo |
| parâmetro de saída `ItemEstoque *removido` (cópia feita antes do `free`) | valor de retorno `ItemEstoque removido` | |
| retorno `NoEstoque *` de `estoque_vence_primeiro` e `estoque_vence_primeiro_compativel` (ponteiro para o nó interno) | retorno `ItemEstoque` (cópia) de `vencePrimeiro` e `vencePrimeiroCompativel` | Java não expõe o nó: devolve uma cópia do item, como o `buscar` da Unidade 1 |
| `int receptor` / `NoEstoque *atual` | `int receptor` / `NoEstoque atual` | índice do receptor na matriz e nó corrente do laço |
| `int ano, mes, dia` (em `validade_para_int`) | `int ano, mes, dia` (em `Validade.paraInt`) | em C, aritmética com `data[i] - '0'`; em Java, `Integer.parseInt(substring)` |

### Índice de estoque por hash (encadeamento separado)

Tabela hash feita à mão (sem `java.util.HashMap`), usando como chave composta `<tipoSanguineo>|<componente>` (ex.: `"O+|Hemacias"`, `"A-|Hemacias"`). A escolha dessa chave — em vez do código do lote — reflete o fluxo do pedido hospitalar: o hospital informa tipo sanguíneo + hemocomponente, e a hash devolve diretamente os lotes daquele grupo, já mantidos ordenados por validade (`Estoque` + `inserirPorValidade`). A função de espalhamento é polinomial de base 31 com módulo a cada caractere (`capacidade` padrão `17`, número primo), garantindo índices idênticos em C e Java. Colisões são tratadas por **encadeamento separado** (`EntradaHash.proximo`).

| C (`hash_estoque.h` / `.c`) | Java (`hash/IndiceEstoqueHash.java`) | Complexidade (médio / pior) |
|---|---|---|
| `hash_montar_chave(tipo, comp, saida)` | `IndiceEstoqueHash.montarChave(tipo, comp)` | O(1) |
| `hash_calcular_indice(chave, cap)` | `IndiceEstoqueHash.calcularIndice(chave, cap)` | O(1) no domínio (≤ 19 chars) |
| `hash_criar(cap)` / `hash_criar_padrao()` | `new IndiceEstoqueHash(cap)` / `new IndiceEstoqueHash()` | O(m) / O(1) |
| `hash_inserir(tabela, &item)` | `inserir(item)` | O(1 + α + l) / O(k + l) |
| `hash_consultar(tabela, tipo, comp)` | `consultar(tipo, comp)` | O(1 + α) / O(k) |
| `hash_vence_primeiro(tabela, tipo, comp)` | `vencePrimeiro(tipo, comp)` | O(1 + α) / O(k) |
| `hash_buscar_lote(tabela, tipo, comp, cod)` | `buscarLote(tipo, comp, cod)` | O(1 + α + l) / O(k + l) |
| `hash_retirar(tabela, tipo, comp, cod, qtd)` | `retirar(tipo, comp, cod, qtd)` | O(1 + α + l) / O(k + l) |
| `hash_remover_chave(tabela, tipo, comp)` | `removerChave(tipo, comp)` | O(1 + α + l) / O(k + l) |
| `hash_total_disponivel(tabela, tipo, comp)` | `totalDisponivel(tipo, comp)` | O(1 + α + l) / O(k + l) |

### Roteirização por vizinho mais próximo

Heurística gulosa que parte de `origem` (Hemocentro `(0, 0)`) e, a cada passo, visita o hospital ainda não visitado com menor distância Euclidiana até o ponto atual, devolvendo a ordem da rota e a distância total. Em caso de empate de distância, prevalece o menor índice no vetor de entrada (`<` estrito), assegurando exatamente a mesma rota em C e Java.

| C (`rota.h` / `.c`) | Java (`rota/Roteirizador.java`, `Ponto.java`, `ResultadoRota.java`) | Complexidade |
|---|---|---|
| `rota_distancia(a, b)` | `Roteirizador.distancia(a, b)` | O(1) |
| `rota_vizinho_mais_proximo(origem, hospitais, n, &res)` | `Roteirizador.vizinhoMaisProximo(origem, hospitais)` | O(n²) tempo, O(n) espaço |
| `rota_destruir(&res)` | sem equivalente (coletor de lixo) | O(1) |

No cenário oficial do grupo — Hemocentro `(0, 0)`, Hospital Restauração `(10, 20)`, Hospital Português `(15, 5)` e Hospital Oswaldo Cruz `(5, 12)` — a rota obtida nas duas linguagens é: `Hemocentro -> Hospital Oswaldo Cruz -> Hospital Restauração -> Hospital Português` (distância total ≈ `38.25`).

### ▶️ Rodando os testes da Unidade 2

Em C, todos os testes (`teste_compatibilidade.c`, `teste_validade.c`, `teste_hash_estoque.c` e `teste_rota.c`) já rodam junto com os outros em `testar.bat`, `./testar.sh` e `make teste`. Para compilar só eles:

```
cd C
gcc -std=c99 -Wall -Wextra -pedantic -o bin/teste_compatibilidade teste_compatibilidade.c compatibilidade.c
gcc -std=c99 -Wall -Wextra -pedantic -o bin/teste_validade teste_validade.c validade.c compatibilidade.c estoque.c comum.c
gcc -std=c99 -Wall -Wextra -pedantic -o bin/teste_hash_estoque teste_hash_estoque.c hash_estoque.c validade.c compatibilidade.c estoque.c comum.c
gcc -std=c99 -Wall -Wextra -pedantic -o bin/teste_rota teste_rota.c rota.c -lm
./bin/teste_compatibilidade
./bin/teste_validade
./bin/teste_hash_estoque
./bin/teste_rota
```

Em Java, rode `TesteCompatibilidade`, `TesteValidade`, `TesteHashEstoque` e `TesteRota` (veja os comandos acima).

Os testes de validade usam o **cenário oficial do grupo**: as bolsas 01 (O+, 10/12/2026), 02 (O+, 05/12/2026), 03 (A-, 08/12/2026) e 04 (AB+, 15/12/2026), e o pedido do Hospital Restauração por 2 bolsas A+. O teste de ponta a ponta insere as bolsas fora de ordem, confere a ordem por validade (02, 03, 01, 04), atende o pedido com o filtro de compatíveis (sai a 02 e depois a 03) e confere que sobram a 01 e a 04. As posições dos hospitais são usadas pela rota, que é de outro membro. Os demais lotes dos testes (L\*, V\*, X\*) são casos de borda sintéticos.

---

## 👥 Membros da Equipe

| Integrante | GitHub |
|---|---|
| Andrews Queiroz | [@4ndrewss](https://github.com/4ndrewss) |
| Caio Gilles | [@CaioGilles](https://github.com/CaioGilles) |
| Enzo Amorim | [ENZOBRS](https://github.com/ENZOBRS)
| Gabriela Bayo | [@gabibayo](https://github.com/gabibayo) |
| Glauco Santos| [@glaucosantos002](https://github.com/glaucosantos002) |
| Gustavo Veloso | [@velosogustavo](https://github.com/velosogustavo) |
| Hilton Resende | [@HResende23](https://github.com/HResende23) |

---

## 📌 Gestão e Organização

O acompanhamento das etapas de construção do Rota Vital, a divisão técnica da equipe e o backlog
do projeto foram gerenciados via Trello.

📋 **Acesso ao Quadro:** [Acessar Trello da Equipe](https://trello.com/b/2mXGnXOQ/rota-vitalaedav1)

<img width="1277" height="718" alt="image" src="https://github.com/user-attachments/assets/9515d18a-1147-4551-adb4-b8f2a16c0ba7" />

---

## 📄 Relatório Técnico

Toda a tradução comentada C ↔ Java das três estruturas (estoque, fila, histórico):
[`Rota_Vital__Traducoes_C_Java.pdf`](./docs/Rota_Vital_Traducoes_C_Java.pdf)
