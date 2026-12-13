# Algoritmo 13 · Treap

Aluno: Alexandre Lacerda Fernandes Silva,
Matrícula: 20250017854  
Vídeo: https://www.youtube.com/watch?v=Hjl3FlgG8Fc

## Execução

Na pasta que contém os arquivos C, compile e execute no terminal.

```sh
gcc -std=c11 -Wall -Wextra -pedantic main.c treap.c -o treap
```

Digite um comando por linha, com chave inteira no intervalo de int. Use `i 30` para inserir, `b 30` para buscar, `r 30` para remover e `s` para sair. O fim do arquivo também encerra o programa. Chaves repetidas são ignoradas. A saída mostra chave (prioridade), com E para filho esquerdo e D para direito. Cada nível acrescenta dois espaços.

## Prioridades

As prioridades são geradas aleatoriamente entre 1 e 100,
utilizando a função rand() da biblioteca stdlib.h.

Na execução normal, o programa utiliza srand(time(NULL))
para gerar uma sequência de prioridades baseada no horário atual.

Para reproduzir o exemplo, execute:

./treap --demo < exemplo.txt

O modo de demonstração utiliza uma semente fixa, srand(1).
O exemplo foi executado no macOS e os valores das prioridades
podem variar conforme o sistema operacional.

Prioridades iguais são permitidas e não provocam rotação
na inserção.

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
