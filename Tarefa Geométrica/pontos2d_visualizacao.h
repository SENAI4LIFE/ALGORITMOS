#ifndef PONTOS2D_VISUALIZACAO_H
#define PONTOS2D_VISUALIZACAO_H

struct ponto2d {
    int x;
    int y;
};
typedef struct ponto2d t_ponto2d;

struct figura_geometrica {
    t_ponto2d* pontos;
    int quantidade;
};
typedef struct figura_geometrica t_figura_geometrica;

/* função pública da biblioteca */
void visualizar(t_figura_geometrica figura);

#endif