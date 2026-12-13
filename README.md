# Algoritmo 13 · Treap

Alexandre Fernandes --> matrícula 20250017854  
Vídeo: 

## Execução

Na pasta que contém os arquivos C, compile e execute no terminal.

```sh
gcc -std=c11 -Wall -Wextra -pedantic main.c treap.c -o treap
./treap
```

Digite um comando por linha, com chave inteira no intervalo de int. Use `i 30` para inserir, `b 30` para buscar, `r 30` para remover e `s` para sair. O fim do arquivo também encerra o programa. Chaves repetidas são ignoradas. A saída mostra chave (prioridade), com E para filho esquerdo e D para direito. Cada nível acrescenta dois espaços.

O programa usa uma semente baseada no relógio. Para reproduzir o exemplo, use a semente fixa do modo de demonstração com `./treap --demo < exemplo.txt`. Você também pode usar seu próprio arquivo no lugar de exemplo.txt. Cada tentativa de inserção consome um sorteio. Prioridades iguais são permitidas e não provocam rotação na inserção.

## Prioridades

As prioridades são geradas aleatoriamente entre 1 e 100,
utilizando a função rand() da biblioteca stdlib.h.

O exemplo abaixo foi executado no macOS utilizando o modo
de demonstração (--demo), com semente fixa srand(1).
Os valores gerados podem variar conforme a implementação
da biblioteca padrão de C utilizada pelo sistema operacional.

## Entrada de exemplo

```
i 30
i 10
i 20
b 30
r 20
s
```

## Saída esperada com --demo

```
Inserida
Raiz 30 (8)
Inserida
Raiz 10 (50)
  D 30 (8)
Inserida
Raiz 20 (74)
  E 10 (50)
  D 30 (8)
Encontrada
Raiz 20 (74)
  E 10 (50)
  D 30 (8)
Removida
Raiz 10 (50)
  D 30 (8)
```

## Organização e funcionamento

- `main.c` lê comandos e sorteia prioridades.
- `treap.h` declara a interface do TAD.
- `treap.c` define os nós, as rotações, as operações e a liberação de memória.

A busca segue as chaves menores à esquerda e as maiores à direita. Na inserção, rotações fazem o novo nó subir enquanto sua prioridade for maior que a do pai. Na remoção de um nó com dois filhos, sobe o filho de maior prioridade. Com no máximo um filho, basta ligar o pai ao filho restante ou a NULL.

Com prioridades aleatórias independentes e poucos empates, as operações têm tempo esperado O(log n) e pior caso O(n). A impressão percorre os n nós e ainda escreve os espaços de recuo.
