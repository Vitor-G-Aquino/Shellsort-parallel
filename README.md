

# Shellsort
Shellsort é uma otimização do Insertion Sort, em que o algorítmo separa o vetor em "pulos" (gerando subvetores) cada vez menores, até que, com intervalo 1, a última iteração seja um insertion sort padrão.

No caso do código dado pela Sexta Maratona de Programação Paralela, o maior custo computacional paralelizável (mais detalhes nos comentários no código) está na função shell_sort_pass() do arquivo shellsort.c, que realiza uma iteração do shellsort, dado um intervalo para os "pulos". Portanto, como cada subvetor em iterações maiores que 1 é ordenado de forma independente, podemos fazer uma distribuição de carga entre threads, em que cada uma cuida de um subvetor.
Para tanto, utilizamos a API OpenMP em C.

## Ambiente de Testes
O computador utilizado para os testes possui 8 GB de memória RAM LPDDR5 de 5500 MT/s, o sistema operacional EndeavourOS (base Arch) e o processador AMD Ryzen 5 7520U, o qual possui:
+ Núcleos: 4
+ Threads: 8
+ Cache L3: 4 MB

Além disso, de acordo com o Makefile, o código foi compilado pelos seguintes comandos:

`gcc -c -fopenmp shellsort.c -o shellsort.o`

`gcc -fopenmp main.c shellsort.o -o shellsort`

## Metodologia
A fim de realizar os testes, foi gerado um arquivo contendo 10 milhões de strings de 7 caracteres aleatoriamente. Tal arquivo será a entrada em todos os testes para garantir que as comparações sejam justas.

Primeiramente, foi-se executado a versão sequencial do programa e obtido sua média de tempo e desvio padrão:
+ Média: 7458.147 ms
+ Desvio Padrão: 98.75007128548754

Além disso, para cada quantidade de threads (sendo 1, 2, 4 e 8), o código foi executado 10 vezes, sua média, desvio padrão e speedup em comparação à versão sequencial foram calculados e expostos na seguinte tabela:
| Threads | Média | Desvio Padrão | Speedup |
|---------|-------|---------------|---------|
| 1       | 9910.482 ms     | 166.06047069934777             | 0,75255139        |
| 2       | 6411.777 ms     | 50.3317651080199               | 1,163195008       |
| 4       | 4076.836995 ms  | 21.483289656019732             | 1,829395438       |
| 8       | 3049.279 ms     | 53.484705280004064             | 2,445872287       |


## Resultados
A tabela mostra que a paralelizaçãp produz ganhos, mas o speedup cresce menos que o número de threads. Entretanto, tal resultado é de certa forma esperado, dado a natureza do shell sort e a forma de paralelização utilizada, pois, mesmo que sublistas distintas sejam independentes, cada sublista precisa ser processada de forma sequencial, e, em casos de poucas sublistas, algumas threads podem ficar sem trabalho para realizar, tanto que em sua última iteração o programa se assemelha a um insertion sort. Assim, justificando-se a baixa proporção speedup/threads.

> Projeto com fins educacionais realizado inteiramente por Vitor Gabriel de Aquino como parte do currículo do curso de graduação de Bacharelado de Ciência da Computação pela Universidade Estadual Paulista "Júlio de Mesquita Filho"


### Dados Brutos
+ Execuções Sequenciais

7414.85
7460.09
7599.86
7554.2
7505.25
7554.04
7435.52
7300.34
7438.29
7319.03

+ Execuções Paralelizadas com 1 Thread

9905.84
9866.08
9860.32
10153.2
10120.3
9942.27
9571.38
9807.03
9860.5
10017.9

+ Execuções Paralelizadas com 2 Thread

6337.69
6495
6445.45
6443.92
6452.29
6374.64
6367.39
6435.88
6360.83
6404.68

+ Execuções Paralelizadas com 4 Thread

4030.67
4062.99
4061.77
4076.36
4072.2
4094.14
4085.96
4100.01
4101.99
4082.28

+ Execuções Paralelizadas com 8 Thread

2926.04
3108.38
3051.25
3030.96
3062.97
3048.71
3129.55
3048.56
3040.08
3046.29
