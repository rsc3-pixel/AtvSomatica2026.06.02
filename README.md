# Sistema de Manutenção de Contas

Programa em **C** que guarda contas de clientes em um arquivo e permite cadastrar,
consultar, atualizar, remover e listar essas contas através de um menu.

Este projeto é um exercício para aprender a **trabalhar com arquivos em C** — ou seja,
salvar dados no disco para que eles não se percam quando o programa fecha.

---

## O que o exercício pede

Criar um sistema com um menu de 7 opções:

1. Cadastrar um novo cliente em uma posição específica.
2. Consultar um cliente pelo número da conta.
3. Atualizar o saldo de um cliente.
4. Encerrar conta (remover cliente).
5. Listar todos os clientes.
6. Repetir a listagem desde o começo do arquivo.
7. Encerrar o programa.

O arquivo precisa ser **binário** e com **registros de tamanho fixo**, usando as funções
`fseek()`, `fread()`, `fwrite()` e `rewind()`.

---

## Conceitos básicos (para quem está começando)

Antes de entender o código, vale conhecer algumas ideias:

### O que é um "arquivo binário"?

Existem dois jeitos de salvar dados em arquivo:

- **Arquivo de texto:** os dados ficam legíveis para humanos (como um `.txt`). Um saldo
  de `500.50` seria salvo como os caracteres `5`, `0`, `0`, `.`, `5`, `0`.
- **Arquivo binário:** os dados são gravados do mesmo jeito que ficam na memória do
  computador. É mais rápido e ocupa um tamanho previsível, mas se você abrir o arquivo
  num bloco de notas vai ver "símbolos estranhos". É esse tipo que usamos aqui (o
  arquivo `contas.dat`).

### O que é "registro de tamanho fixo"?

Um **registro** é o conjunto de informações de um cliente (número da conta, nome, saldo).
Como cada cliente é guardado em uma `struct` igual, **todo registro ocupa exatamente o
mesmo número de bytes**.

Pense numa **estante com gavetas do mesmo tamanho**: como todas têm o mesmo tamanho, se
você quer chegar na gaveta nº 5, é só pular as 4 primeiras. É exatamente isso que permite
"pular" direto para uma posição no arquivo.

### As 4 funções principais

| Função | O que faz (em palavras simples) | Analogia da estante |
|--------|----------------------------------|---------------------|
| `fseek()` | Move o "cursor" do arquivo para uma posição exata | "vá até a gaveta nº 5" |
| `fwrite()` | Grava (escreve) um registro no arquivo | guardar algo na gaveta |
| `fread()` | Lê um registro do arquivo | tirar e olhar o que tem na gaveta |
| `rewind()` | Volta o cursor para o começo do arquivo | "volte para a primeira gaveta" |

---

## Como o programa guarda um cliente

Cada cliente é uma `struct` (uma "ficha" que agrupa vários dados juntos):

```c
typedef struct {
    int   ativo;          // 1 = a posição tem um cliente / 0 = está vazia
    int   numero_conta;
    char  nome[50];
    float saldo;
} Cliente;
```

O campo `ativo` é um truque importante: como o arquivo tem 100 "gavetas" fixas, esse
campo serve para sabermos **se a gaveta está ocupada ou vazia**. Quando uma conta é
encerrada, em vez de apagar a gaveta, só mudamos `ativo` para `0` (gaveta "livre").

---

## Como cada opção do menu funciona

| Opção | O que faz | Funções usadas |
|-------|-----------|----------------|
| 1 — Cadastrar | Pula até a posição escolhida e grava o cliente | `fseek()` + `fwrite()` |
| 2 — Consultar | Volta ao início e lê uma por uma até achar a conta | `rewind()` + `fread()` |
| 3 — Atualizar saldo | Acha a conta, volta até ela e regrava com o novo saldo | `fread()` + `fseek()` + `fwrite()` |
| 4 — Encerrar conta | Marca a posição como vazia (`ativo = 0`) e regrava | `fseek()` + `fwrite()` |
| 5 — Listar | Volta ao início e mostra todas as contas ocupadas | `rewind()` + `fread()` |
| 6 — Repetir listagem | Volta ao começo do arquivo e lista de novo | `rewind()` |
| 7 — Encerrar | Fecha o arquivo e sai | `fclose()` |

### Exemplo: cadastrar em uma posição específica

Quando você escolhe a posição (de 1 a 100), o programa calcula em quantos bytes está
aquela "gaveta" e pula direto até lá para gravar:

```c
fseek(arquivo, (long)indice * sizeof(Cliente), SEEK_SET); // vá até a gaveta certa
fwrite(&novo, sizeof(Cliente), 1, arquivo);               // guarde o cliente nela
```

> `sizeof(Cliente)` é o tamanho de uma gaveta. Multiplicando pelo número da gaveta,
> descobrimos a posição exata em bytes.

### Exemplo: procurar uma conta

Para encontrar uma conta, o programa **volta ao início** e lê registro por registro até
achar o número procurado:

```c
rewind(arquivo);                                   // volta para a primeira gaveta
while (fread(&c, sizeof(Cliente), 1, arquivo) == 1) {  // lê uma gaveta por vez
    if (c.ativo && c.numero_conta == conta) {
        // achou!
    }
}
```

---

## Por que os dados não somem ao fechar o programa?

Porque eles ficam salvos no arquivo `contas.dat`, no disco. Você pode fechar o programa,
abrir de novo, e os clientes cadastrados continuam lá. Isso se chama **persistência**.

---

## Como compilar e executar

Você precisa do compilador **gcc** instalado. No terminal, dentro da pasta do projeto:

```bash
gcc -Wall manutencao_contas.c -o manutencao_contas.exe
./manutencao_contas.exe
```

Na primeira vez que rodar, o programa cria sozinho o arquivo `contas.dat` com 100
posições vazias.

---

## Arquivos do projeto

```
manutencao-contas/
├── manutencao_contas.c   o código do programa
├── .gitignore            diz ao Git para ignorar o executável (.exe) e os dados (.dat)
└── README.md             este arquivo de explicação
```
