#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N_ARG 6
#define ll long long

int x;
int y;
int qtd_formigas;
int qtd_itens;
int raio;
ll epocas;

int lim_inferior;
int lim_superior;

int** itens;

void criaItens() {
    itens = (int**) malloc(sizeof(int*)*x);
    int i;
    for(i = 0; i < x; i++) 
        itens[i] = (int*) calloc(y, sizeof(int));
}

void preencherItens() {
    int i;
    for(i = 0; i < qtd_itens; i++) {
        int r, a, b;
        do {
            r = rand() % lim_superior;
            a = r / y;
            b = r % y;
        } while(itens[a][b]);
        itens[a][b] = 1;
    }
}
#define BLANK "#"
#define LIVE_ANT "\x1b[38;5;15m█\x1b[0m"
#define DEAD_ANT "\x1b[38;5;250m█\x1b[0m"
#define ITEM "\x1b[38;5;226mI\x1b[0m"
#define DEAD_ANT_ITEM "\x1b[38;5;208m█\x1b[0m"
#define LIVE_ANT_ITEM "\x1b[38;5;120m█\x1b[0m"

void mostraMapa() {
    int i, j;
    for(i = 0; i < x; i++) {
        for(j = 0; j < y; j++) {
            if(itens[i][j] == 0) {
				printf("%s", BLANK);
			} else if(itens[i][j] == 1) {
				printf("%s", ITEM);
			}
        }
        printf("\n");
    }
}


int main(int argc, char** argv) {
    if(argc < N_ARG + 1) {

    } else {
        x = atoi(argv[1]);
        y = atoi(argv[2]);
        qtd_formigas = atoi(argv[3]);
        qtd_itens = atoi(argv[4]);

        lim_inferior = 0;
        lim_superior = x * y;

        criaItens();

        srand(time(NULL));
        preencherItens();
        mostraMapa();
    }
}