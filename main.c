#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "shuffle.h"

#define N_ARG 6
#define ll long long

typedef struct formiga {
    int i;
    int j;
    int estaCarregando;
} Formiga;

// Argumentos
int x;
int y;
int qtd_itens;
int qtd_formigas;
int raio;
ll epocas;

// Validacao
int lim_inferior;
int lim_superior;

// Estruturas importantes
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

#define BLANK "░"
#define LIVE_ANT "\x1b[38;5;15m█\x1b[0m"
#define DEAD_ANT "\x1b[38;5;250m█\x1b[0m"
#define ITEM "\x1b[38;5;226m█\x1b[0m"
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
                printf("%s", BLANK);
        }
        printf("\n");
    }
}


double count(Formiga* f) {
	int p, q;
	int d_i_0 = f->i - raio < 0 ? 0 : f->i - raio;
	int d_j_0 = f->j - raio < 0 ? 0 : f->j - raio;
	int d_i_1 = f->i + raio > x - 1 ? x-1 : f->i + raio;
	int d_j_1 = f->j + raio > y - 1 ? y-1 : f->j + raio;
	double count = 0;
 	for(p = d_i_0; p <= d_i_1; p++) {
 		for(q = d_j_0; q <= d_j_1; q++) {
 			if(itens[p][q])
 				count++;
 		}
	}
	return count;
}

int wrap_i(int i) {
    if (i < 0) return x - 1;
    if (i >= x) return 0;
    return i;
}

int wrap_j(int j) {
    if (j < 0) return y - 1;
    if (j >= y) return 0;
    return j;
}

void andar(Formiga* f, ll epoca_atual) {
	
	//printf("COUNT: %d\n", count);
	//int half = ((2*r+1)*(2*r+1))/2;
	int old_i = f->i, old_j = f->j;
	double celulas = (2*raio+1)*(2*raio+1);
	double density = count(f) / celulas;

    double k1 = .1;
    double k2 = .3;

    //double p_pick = 1.0 - density;
    //double p_drop = density;
    
    double p_pick = k1 / (k1 + density);
    double p_drop = density / (k2 + density);

    p_pick *= p_pick;
    p_drop *= p_drop;

    double r1 = rand() / ((double)RAND_MAX + 1);
    double r2 = rand() / ((double)RAND_MAX + 1);

	//printf("HALF: %d\n", half);
	int fezAcao = 0;
	
	if(p_drop > r1 && !itens[f->i][f->j] && f->estaCarregando == 1) {
		f->estaCarregando = 0; // SOLTAR
		itens[f->i][f->j] = 1; // COLOCA NO MAPA
		fezAcao = 1;
	} 
	
	if(r2 < p_pick && itens[f->i][f->j] && f->estaCarregando == 0 && epoca_atual < epocas) {
		f->estaCarregando = 1; // CARREGANDO
		itens[f->i][f->j] = 0; // TIRA DO MAPA
		fezAcao = 1;
	} 
	if(!fezAcao) {
		int dir[4] = {1,2,3,4}; //LURD
		shuffle(dir, 4);
		int new_i = old_i, new_j = old_j;

		for(int k = 0; k < 4; k++) {
            if(dir[k] == 1 && ocupacao[wrap_i(f->i-1)][f->j] != NULL) dir[k] = 0;
            if(dir[k] == 2 && ocupacao[f->i][wrap_j(f->j-1)] != NULL) dir[k] = 0;
            if(dir[k] == 3 && ocupacao[wrap_i(f->i+1)][f->j] != NULL) dir[k] = 0;
            if(dir[k] == 4 && ocupacao[f->i][wrap_j(f->j+1)] != NULL) dir[k] = 0;
        }

        int i, moveu = 0;
        for(i = 0; i < 4; i++) {
            if(dir[i] == 0) continue;

            switch(dir[i]) {
                case 1: new_i = wrap_i(old_i - 1); break;
                case 2: new_j = wrap_j(old_j - 1); break;
                case 3: new_i = wrap_i(old_i + 1); break;
                case 4: new_j = wrap_j(old_j + 1); break;
            }
            moveu = 1;
            break;
        }

        /*
        

        if(dir[0] == 1) {
            new_i = wrap_i(old_i - 1);
            //printf("CIMA\n");
        } else if(dir[1] == 2) {
            new_j = wrap_j(old_j - 1);
            //printf("ESQUERDA\n");
        } else if(dir[2] == 3) {
            new_i = wrap_i(old_i + 1);
            //printf("BAIXO\n");
        } else if(dir[3] == 4) {
            new_j = wrap_j(old_j + 1);
            //printf("DIREITA\n");
        }
    
        */
        if(moveu) {
            ocupacao[f->i][f->j] = NULL;
            f->i = new_i;
            f->j = new_j;
            ocupacao[new_i][new_j] = f;
        }
	}
}

void andar_formigas(ll epoca_atual) {
    int i;
    for(i = 0; i < qtd_formigas; i++) {
        Formiga* f = &formigas[i];
        andar(f, epoca_atual);
    }
}


void liberarMemoria() {
    int i;
    for(i = 0; i < x; i++) 
        free(itens[i]);
    free(itens);
    for(i = 0; i < x; i++) 
        free(ocupacao[i]);
    free(ocupacao);
    free(formigas);
}

int aindaCarregando() {
    for(int i = 0; i < qtd_formigas; i++) {
        if(formigas[i].estaCarregando) return 1;
    }
    return 0;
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
        qtd_itens = atoi(argv[3]);
        qtd_formigas = atoi(argv[4]);
        raio = atoi(argv[5]);
        epocas = strtoll(argv[6], NULL, 10);

        lim_inferior = 0;
        lim_superior = x * y;

        printf("Verificando argumentos\n");
        verificacaoArgumentos();
        printf("Criando itens\n");
        criaItens();
        criaFormigas();
        
        
        srand(time(NULL));
        preencherItens();
        preencherFormigas();
        
        printf("Estado inicial\n");
        mostraMapa();
        //mapaFormigas();

        ll c;
        time_t inicio, fim;
        time(&inicio);
        for(c = 0LL; c < epocas || aindaCarregando(); c++) {
            andar_formigas(c);
        }
        time(&fim);
        double diff = difftime(fim, inicio);
        printf("Estado final\n");
        printf("Tempo de execução: %d (em segundos)", diff);
        mostraMapa();
        liberarMemoria();
        //mapaFormigas();
    }
}