# 🩸 Rota Vital — Algoritmos e Estruturas de Dados (AED)

Sistema de gestão, triagem e roteirização de distribuição de hemocomponentes, desenvolvido em **C** (alocação manual com `malloc`/`free` e ponteiros explícitos) e reimplementado em **Java** (estruturas construídas manualmente, sem coleções prontas da biblioteca padrão como `HashMap`, `LinkedList` ou `PriorityQueue`).

---

## 📄 Documentação Técnica e Relatórios

* **Unidade 1 (Estruturas Básicas):** [`Rota_Vital_Traducoes_C_Java.pdf`](./docs/Rota_Vital_Traducoes_C_Java.pdf)
* **Unidade 2 (Algoritmos, Complexidade e Integração):** [`Rota_Vital_U2_Traducao_e_Complexidade.pdf`](./docs/Rota_Vital_U2_Traducao_e_Complexidade.pdf)

---

## 👥 Membros da Equipe

| Integrante | GitHub |
|---|---|
| Andrews Queiroz | [@4ndrewss](https://github.com/4ndrewss) |
| Caio Gilles | [@CaioGilles](https://github.com/CaioGilles) |
| Enzo Amorim | [@ENZOBRS](https://github.com/ENZOBRS) |
| Gabriela Bayo | [@gabibayo](https://github.com/gabibayo) |
| Glauco Santos | [@glaucosantos002](https://github.com/glaucosantos002) |
| Gustavo Veloso | [@velosogustavo](https://github.com/velosogustavo) |
| Hilton Resende | [@HResende23](https://github.com/HResende23) |

---

## 📌 Gestão e Organização

O acompanhamento das entregas, divisão de tarefas e backlog do projeto foram gerenciados via Trello:
* 📋 **Quadro da Equipe:** [Acessar Trello](https://trello.com/b/2mXGnXOQ/rota-vitalaedav2)
<img width="1345" height="812" alt="image" src="https://github.com/user-attachments/assets/c32e97fc-ea60-4aa1-813a-c5750132e329" />

---

## 🗂️ Estrutura do Repositório

* [`C/`](./C/) — Implementação das estruturas e algoritmos em C (`-std=c99`), suites de teste unitários e demonstração integrada (`main.c`).
* [`Java/`](./Java/) — Reimplementação equivalente em Java (`src/br/org/cesar/rotavital/`), testes unitários e integração ponta a ponta (`ProcessadorPedido`).

---

## 🧱 Resumo das Entregas por Unidade

### Unidade 1 — Estruturas Básicas de Domínio
* **Estoque (`estoque.h/.c` ↔ `Estoque.java`):** Lista simplesmente encadeada com inserção no fim, remoção, baixa de quantidade e consultas.
* **Requisições Hospitalares (`fila.h/.c` ↔ `FilaRequisicoes.java`):** Fila FIFO com ponteiros/referências `inicio` e `fim` (`O(1)` para enfileirar e desenfileirar).
* **Histórico de Operações (`pilha.h/.c` ↔ `PilhaHistorico.java`):** Pilha LIFO com ponteiro/referência `topo` (`O(1)` para empilhar e desempilhar, permitindo desfazer operações).

### Unidade 2 — Algoritmos de Inteligência e Integração
1. **Matriz de Compatibilidade ABO/Rh (`compatibilidade.h/.c` ↔ `CompatibilidadeABO.java`):** Matriz `8×8` (doador × receptor) para validação de doação em `O(1)`.
2. **Prioridade por Validade / FEFO (`validade.h/.c` ↔ `Validade.java` e `Estoque.java`):** Inserção ordenada por data de validade (`AAAAMMDD`) em `O(n)`, garantindo que o lote que vence primeiro fique na cabeça da lista para consulta e baixa em `O(1)`.
3. **Índice de Estoque por Hash (`hash_estoque.h/.c` ↔ `IndiceEstoqueHash.java`):** Tabela hash feita à mão com encadeamento separado (*separate chaining*), chave composta `<tipoSanguineo>|<componente>` e hash polinomial base 31.
4. **Roteirização por Vizinho Mais Próximo (`rota.h/.c` ↔ `Roteirizador.java`):** Heurística gulosa em `O(n²)` que calcula a rota de menor distância Euclidiana a partir do Hemocentro.
5. **Integração Completa (`main.c` ↔ `integracao/ProcessadorPedido.java`):** Dado um pedido hospitalar, consulta tipos compatíveis na matriz, localiza os lotes na tabela hash, prioriza o vencimento mais próximo (FEFO), dá baixa no estoque e calcula a rota de entrega.

---

## ▶️ Como Compilar e Executar

### 1. Versão em C (requer `gcc` no PATH)

**Rodar todos os testes (Unidade 1 + Unidade 2):**
```bash
cd C
testar.bat        # Windows (cmd ou PowerShell)
./testar.sh       # Linux, macOS, WSL ou Git Bash
```

**Rodar a demonstração integrada (`main.c`):**
```bash
cd C
mkdir -p bin
gcc -std=c99 -Wall -Wextra -pedantic -o bin/rotavital main.c compatibilidade.c hash_estoque.c validade.c rota.c estoque.c comum.c -lm
./bin/rotavital   # ou bin\rotavital no Windows
```

### 2. Versão em Java (requer JDK 11+ no PATH)

**Compilar todo o projeto:**
```bash
cd Java
# Linux / macOS / Git Bash:
javac -encoding UTF-8 -d bin $(find src -name "*.java")

# Windows PowerShell:
javac -encoding UTF-8 -d bin (Get-ChildItem -Recurse src -Filter *.java).FullName
```

**Executar as suítes de teste (Unidade 1 + Unidade 2 + Integração):**
```bash
# Unidade 1
java -cp bin br.org.cesar.rotavital.estoque.TesteEstoque
java -cp bin br.org.cesar.rotavital.fila.TesteFila
java -cp bin br.org.cesar.rotavital.historico.TestePilha

# Unidade 2 e Integração Ponta a Ponta
java -cp bin br.org.cesar.rotavital.compatibilidade.TesteCompatibilidade
java -cp bin br.org.cesar.rotavital.estoque.TesteValidade
java -cp bin br.org.cesar.rotavital.hash.TesteHashEstoque
java -cp bin br.org.cesar.rotavital.rota.TesteRota
java -cp bin br.org.cesar.rotavital.integracao.TestePedidoCompleto
```

---

## 🧬 Unidade 2: Detalhamento Técnico, Complexidade e Tradução C ↔ Java

### 1. Matriz de Compatibilidade ABO/Rh

Matriz `8×8` (doador × receptor) seguindo os índices `0=A+ 1=A- 2=B+ 3=B- 4=AB+ 5=AB- 6=O+ 7=O-`.
* **Nota de domínio:** Por simplificação documentada no projeto, plasma e plaquetas utilizam a mesma matriz de compatibilidade do concentrado de hemácias.

| C (`compatibilidade.h` / `.c`) | Java (`CompatibilidadeABO.java`) | Complexidade |
|---|---|---|
| `compat_indice_tipo(tipo)` | `indiceTipo(tipo)` | **O(1)** — laço fixo de no máximo 8 comparações |
| `compat_nome_tipo(indice)` | `nomeTipo(indice)` | **O(1)** — acesso direto ao vetor por índice |
| `compat_pode_doar_indice(d, r)` | `podeDoarIndice(d, r)` | **O(1)** — acesso direto `MATRIZ[d][r]` |
| `compat_pode_doar(doador, receptor)` | `podeDoar(doador, receptor)` | **O(1)** — duas buscas fixas + acesso `O(1)` |

---

### 2. Prioridade por Validade (FEFO — *First Expired, First Out*)

Reutiliza a lista encadeada `Estoque` da Unidade 1, mantendo os nós ordenados de forma crescente pela validade convertida para inteiro `AAAAMMDD`. Em caso de validades iguais, aplica-se FIFO (quem chegou antes permanece na frente).

| C (`validade.h` / `.c`) | Java (`Validade.java` / `Estoque.java`) | Complexidade |
|---|---|---|
| `validade_para_int(data)` | `Validade.paraInt(data)` | **O(1)** — conversão de string de tamanho fixo (10 chars) |
| `validade_converter_ddmmaaaa(in, out)` | `Validade.converterDdMmAaaa(in)` | **O(1)** — reposicionamento fixo de substrings |
| `estoque_inserir_por_validade(est, &item)` | `inserirPorValidade(item)` | **O(n)** — checagem de duplicidade `O(n)` + busca da posição `O(n)` |
| `estoque_ordenado_por_validade(est)` | `ordenadoPorValidade()` | **O(n)** — varredura linear única comparando nós adjacentes |
| `estoque_vence_primeiro(est)` | `vencePrimeiro()` | **O(1)** — acesso direto à cabeça da lista (`inicio`) |
| `estoque_dar_baixa_vence_primeiro(est, &rem)` | `darBaixaVencePrimeiro()` | **O(1)** — religação do ponteiro/referência `inicio` |
| `estoque_vence_primeiro_compativel(est, rec, comp)` | `vencePrimeiroCompativel(rec, comp)` | **O(n)** — varredura até o primeiro nó compatível (`O(1)` por nó) |

---

### 3. Índice de Estoque por Hash (Encadeamento Separado)

* **Escolha da Chave:** `<tipoSanguineo>|<componente>` (ex.: `"O+|Hemacias"`), pois a requisição hospitalar informa tipo sanguíneo e hemocomponente (nunca o código interno do lote). Cada entrada aponta para uma lista `Estoque` já ordenada por validade.
* **Função de Espalhamento e Colisão:** Hash polinomial de base 31 com módulo a cada caractere (`capacidade` padrão `17`, número primo), garantindo índices idênticos entre C (`unsigned long`) e Java (`long` com `& 0xFF`). Colisões são tratadas por **encadeamento separado** (`EntradaHash.proximo`).

| C (`hash_estoque.h` / `.c`) | Java (`IndiceEstoqueHash.java`) | Complexidade (Médio / Pior) |
|---|---|---|
| `hash_montar_chave(tipo, comp, saida)` | `montarChave(tipo, comp)` | **O(1)** |
| `hash_calcular_indice(chave, cap)` | `calcularIndice(chave, cap)` | **O(1)** no domínio (chaves ≤ 19 chars) |
| `hash_criar(cap)` / `hash_criar_padrao()` | `new IndiceEstoqueHash(cap)` / `()` | **O(m)** (alocação dos `m` baldes) / **O(1)** padrão |
| `hash_inserir(tab, &item)` | `inserir(item)` | **O(1 + α + l)** médio / **O(k + l)** pior caso |
| `hash_consultar(tab, tipo, comp)` | `consultar(tipo, comp)` | **O(1 + α)** médio / **O(k)** pior caso |
| `hash_vence_primeiro(tab, tipo, comp)` | `vencePrimeiro(tipo, comp)` | **O(1 + α)** médio / **O(k)** pior caso |
| `hash_buscar_lote(tab, tipo, comp, cod)` | `buscarLote(tipo, comp, cod)` | **O(1 + α + l)** médio / **O(k + l)** pior caso |
| `hash_retirar(tab, tipo, comp, cod, qtd)` | `retirar(tipo, comp, cod, qtd)` | **O(1 + α + l)** médio / **O(k + l)** pior caso |
| `hash_remover_chave(tab, tipo, comp)` | `removerChave(tipo, comp)` | **O(1 + α + l)** médio / **O(k + l)** pior caso |
| `hash_total_disponivel(tab, tipo, comp)` | `totalDisponivel(tipo, comp)` | **O(1 + α + l)** médio / **O(k + l)** pior caso |

*(Onde `m` = capacidade de baldes, `k` = chaves distintas, `α = k/m` = fator de carga, e `l` = lotes na chave).*

---

### 4. Roteirização por Vizinho Mais Próximo

Heurística gulosa que parte do ponto de origem (`Hemocentro`) e visita iterativamente o hospital não visitado de menor distância Euclidiana. Em caso de empate de distância, prevalece o menor índice (`<` estrito), assegurando rotas idênticas nas duas linguagens.

| C (`rota.h` / `.c`) | Java (`Roteirizador.java`) | Complexidade |
|---|---|---|
| `rota_distancia(a, b)` | `distancia(a, b)` | **O(1)** — aritmética fixa + raiz quadrada |
| `rota_vizinho_mais_proximo(orig, hosp, n, &res)` | `vizinhoMaisProximo(orig, hosp)` | **O(n²)** tempo (laços aninhados) / **O(n)** espaço (`visitado` + `ordem`) |
| `rota_destruir(&res)` | *(Coletor de lixo da JVM)* | **O(1)** |

---

### 5. Integração Completa (`main.c` ↔ `ProcessadorPedido.java`)

Dado um pedido hospitalar (tipo receptor, hemocomponente, quantidade e destinos), o algoritmo executa os 4 módulos em conjunto:
1. Itera pelos 8 tipos sanguíneos filtrando doadores compatíveis via `CompatibilidadeABO.podeDoar` (`O(1)`).
2. Consulta na `IndiceEstoqueHash` o lote que vence antes (`vencePrimeiro`) para cada tipo compatível (`O(1 + α)` médio).
3. Seleciona globalmente a bolsa de menor validade (`Validade.paraInt`), dá baixa via `retirar` e repete até suprir a quantidade pedida (`O(q · (1 + α + l))` médio, onde `q` é a quantidade pedida).
4. Calcula a rota de entrega entre os hospitais via `Roteirizador.vizinhoMaisProximo` (`O(n²)`).

---

## 🔄 Tradução Comentada C → Java (Structs, Ponteiros e Memória)

### Estruturas e Tipos da Unidade 2

| Conceito em C | Equivalente em Java | Justificativa Técnica |
|---|---|---|
| `static const int MATRIZ[8][8]` (`1`/`0`) | `private static final boolean[][] MATRIZ` (`T`/`F`) | Substitui inteiros usados como flags por tipo booleano nativo, mantendo o mesmo mapeamento `MATRIZ[doador][receptor]`. |
| `typedef struct NoEstoque { ItemEstoque item; struct NoEstoque *proximo; }` | `private static class NoEstoque { final ItemEstoque item; NoEstoque proximo; }` | O ponteiro auto-referenciado `*proximo` torna-se referência de objeto. Em C, `item` é copiado por valor dentro da struct; em Java, o construtor cria uma cópia defensiva (`new ItemEstoque(item)`). |
| `typedef struct EntradaHash { char chave[32]; Estoque *lotes; struct EntradaHash *proximo; }` | `private static class EntradaHash { final String chave; final Estoque lotes; EntradaHash proximo; }` | Implementa o encadeamento separado manualmente sem `HashMap` ou `LinkedList`. |
| `EntradaHash **baldes` alocado com `calloc` | `private final EntradaHash[] baldes = new EntradaHash[capacidade]` | Vetor dinâmico de ponteiros inicializados com `NULL` equivale diretamente ao array de referências inicializadas com `null` na JVM. |
| `unsigned long hash` em `hash_calcular_indice` | `long hash` com `(chave.charAt(i) & 0xFF)` | Garante aritmética sem sinal de byte e evita *overflow*, produzindo exatamente os mesmos índices de balde nas duas linguagens. |
| `Ponto *ordem` e `int *visitado` (`malloc`/`calloc`/`free`) | `Ponto[] ordem` e `boolean[] visitado` | Vetores alocados dinamicamente em C viram arrays tipados em Java, dispensando `rota_destruir` graças ao *Garbage Collector*. |
| `ResultadoEstoque` / `ResultadoHash` (`enum` de retorno) | `IllegalArgumentException` e `EstoqueException` | Códigos de erro retornados por valor em C são traduzidos para exceções de validação e domínio em Java. |

---

## 🧪 Cenário Oficial Validado (Ponta a Ponta)

Nos testes integrados (`C/main.c` e `TestePedidoCompleto.java`), ambas as linguagens executam o mesmo cenário e produzem exatamente a mesma saída:
* **Estoque inicial:** `Bolsa 01` (`O+`, `10/12/2026`), `Bolsa 02` (`O+`, `05/12/2026`), `Bolsa 03` (`A-`, `08/12/2026`) e `Bolsa 04` (`AB+`, `15/12/2026`).
* **Pedido:** Hospital Restauração solicita **2 bolsas de Hemácias** para receptor **`A+`**.
* **Alocação (Matriz + Hash + FEFO):**
  1. Compatíveis com `A+`: `A+`, `A-`, `O+`, `O-` (`Bolsa 04` de `AB+` é descartada).
  2. Entre os compatíveis, sai primeiro **`Bolsa 02` (`O+`, vence `05/12/2026`)** e em seguida **`Bolsa 03` (`A-`, vence `08/12/2026`)**.
* **Rota (Vizinho Mais Próximo):** Partindo de `Hemocentro (0, 0)` → `Hospital Oswaldo Cruz (5, 12)` → `Hospital Restauração (10, 20)` → `Hospital Português (15, 5)`, com distância total **`≈ 38.25`**.
