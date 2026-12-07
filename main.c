#include <sys/time.h>
#include <stdio.h>
#include <stdlib.h>
#include "shellsort.h"

#define LENGTH 8

FILE *fin, *fout;

char *strings;
long int N;

void openfiles() {
	fin = fopen("shellsort.in", "r+");
	if (fin == NULL) {
		perror("fopen fin");
		exit(EXIT_FAILURE);
	}

	fout = fopen("shellsort.out", "w");
	if (fout == NULL) {
		perror("fopen fout");
		exit(EXIT_FAILURE);
	}
}

void closefiles(void) {
	fclose(fin);
	fclose(fout);
}

int main(int argc, char* argv[]) {

	long int i;
	struct timeval start, stop;

	openfiles();

	//Le quantidade de elementos e aloca o vetor
	fscanf(fin, "%ld", &N);
	strings = (char*) malloc(N * LENGTH);
	if (strings == NULL) {
		perror("malloc strings");
		exit(EXIT_FAILURE);
	}

	//Atribui valores ao vetor
	for (i = 0; i < N; i++){
		fscanf(fin, "%s", strings + (i * LENGTH));
	}

	gettimeofday(&start, NULL);

	shell_sort(strings, LENGTH, N);

	gettimeofday(&stop, NULL);

	double tempo = \
    (((double)(stop.tv_sec)*1000.0 + (double)(stop.tv_usec/1000.0)) - \
    ((double)(start.tv_sec)*1000.0 + (double)(start.tv_usec/1000.0)));

	//Imprime o vetor ordenado no arquivo de saida
	for (i = 0; i < N; i++){
		fprintf(fout, "%s\n", strings + (i * LENGTH));
	}

	//Libera o espaco e fecha os arquivos
	free(strings);
	closefiles();

	fprintf(stdout, "Tempo total gasto = %g ms\n", tempo);

	return EXIT_SUCCESS;
}
