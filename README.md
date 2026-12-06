# Algoritmo de Huffman

Programa desenvolvido em linguagem C que implementa o algoritmo de Huffman para gerar códigos de tamanho variável a partir da frequência dos caracteres. O programa permite cadastrar frequências, calcular os códigos Huffman, codificar e decodificar sequências de caracteres.

A implementação utiliza uma árvore de Huffman para construir uma codificação mínima, atribuindo códigos menores aos caracteres com maior frequência.

## Como compilar e executar

Para compilar:
```bash
make
```

Para executar:
```bash
./huffman
```

## Entrada e saída

A entrada é composta por comandos que permitem informar as frequências dos caracteres, calcular os códigos e realizar operações de codificação e decodificação.

Exemplo de entrada:
```text
add A 3
add C 2
add B 1
add D 1
calc
print
cod ABACCDA
dec 0100011111010
exit
```

Saída:
```text
A com frequencia 3 codificado como 0
B com frequencia 1 codificado como 100
C com frequencia 2 codificado como 11
D com frequencia 1 codificado como 101
0100011111010 23.21% 92.86%
ABACCDA
```

## Comandos disponíveis

- `add <E> <freq>`: adiciona ou atualiza a frequência de um caractere.
- `calc`: calcula os códigos Huffman dos caracteres informados.
- `print`: imprime a tabela de códigos Huffman calculados.
- `cod <str>`: codifica uma sequência de caracteres e apresenta as taxas de compactação em relação à codificação de 8 bits e ao número mínimo de bits necessários para representar os caracteres.
- `dec <bits>`: decodifica uma sequência de bits.
- `clear`: limpa a tabela de frequências.
- `exit`: encerra o programa.

## Integrantes

- Juliana Yumi Nishimura