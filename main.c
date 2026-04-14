#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N_ARG 6
#define ll long long

typedef struct formiga {
    int i;
    int j;
    int estaCarregando;
} Formiga;


int x;
int y;
int qtd_formigas;
int qtd_itens;
int raio;
ll epocas;

int lim_inferior;
int lim_superior;

int** itens;
Formiga* formigas;
Formiga*** ocupacao;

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

void verificacaoArgumentos() {
    if(qtd_itens > lim_superior) {
        fprintf(stderr, "Quantidade de itens %d eh excessiva para a matriz (%dx%d)", qtd_itens, x, y);
        exit(1);
    }
    if(qtd_formigas > lim_superior) {
        fprintf(stderr, "Quantidade de formigas %d eh excessiva para a matriz (%dx%d)", qtd_formigas, x, y);
        exit(2);
    }
}  

void criaFormigas() {
    formigas = (Formiga*) malloc(sizeof(Formiga)*qtd_formigas);
    int i, j;
    for(i = 0; i < qtd_formigas; i++) {
        Formiga* f = &formigas[i];
        f->i = f->j = -1;
        f->estaCarregando = 0;
    }
    ocupacao = (Formiga***) malloc(sizeof(Formiga**)*x);
    for(i = 0; i < x; i++) {
        ocupacao[i]= (Formiga**) malloc(sizeof(Formiga*)*y);
        for(j = 0; j < y; j++) {
            ocupacao[i][j] = (Formiga*) NULL;
        }
    }

}

void preencherFormigas() {
    int i;
    for(i = 0; i < qtd_formigas; i++) {
        int r, a, b;
        do {
            r = rand() % lim_superior;
            a = r / y;
            b = r % y;
        } while(ocupacao[a][b] != NULL);
        Formiga* f = &formigas[i];
        f->i = a;
        f->j = b;
        ocupacao[a][b] = f;
    }
}

void mapaFormigas() {
    int i, j;
    for(i = 0; i < x; i++) {
        for(j = 0; j < y; j++) {
            if(ocupacao[i][j] != NULL)
                printf("F");
            else
                printf("#");
        }
        printf("\n");
    }
}


int main(int argc, char** argv) {
    if(argc < N_ARG + 1) {
        printf("Como executar o arquivo:\n");
        printf("> main.exe 64 64 600 15 1 100000\n");
        printf("para gerar uma matriz (64x64)\n");
        printf("com 600 itens e 15 formigas\n");
        printf("com raio de visao 1\n");
        printf("por 100.000 iteracoes\n");
    } else {
        x = atoi(argv[1]);
        y = atoi(argv[2]);
        qtd_formigas = atoi(argv[3]);
        qtd_itens = atoi(argv[4]);

        lim_inferior = 0;
        lim_superior = x * y;

        printf("Verificando argumentos\n");
        verificacaoArgumentos();
        printf("Criando itens\n");
        criaItens();
        criaFormigas();
        
        printf("q\n");
        srand(time(NULL));
        preencherItens();
        mostraMapa();
        printf("q2\n");
        preencherFormigas();
        
        mapaFormigas();
    }
}