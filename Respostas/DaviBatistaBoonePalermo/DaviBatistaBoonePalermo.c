#include <stdio.h>
#include <ctype.h>

#define ALTURA 11
#define LARGURA 21
#define MAX_ALIENS 8
#define MAX_TIROS_INIMIGOS 3
#define TAM_CAMINHO 1000

//Types

typedef struct {
    int x;
    int y;
    int ativo;
} tTiro;

typedef struct {
    int x;
    int y;
    int vidas;
    int vivo;
    int tipoSprite;
} tAlien;

typedef struct {
    int x;
    int y;
    int vivo;
} tJogador;

typedef struct {
    char tiroJogador;
    char jogador[2][4];

    char tiroAlien;
    char alien1[2][4];
    char alien2[2][4];
} tPersonagens;

typedef struct {
    int flag;
    int pontos;
    int iteracoes;
    int direcaoAliens;
    int numAliensPorFileira;
    int tipoFileira1;
    int tipoFileira2;

    int qtdAliens;
    tAlien aliens[MAX_ALIENS];

    tJogador jogador;

    tTiro tiroJogador;
    tTiro tirosInimigos[MAX_TIROS_INIMIGOS];

    int mapaCalor[ALTURA][LARGURA];

    tPersonagens personagens;
} tJogo;



// Funções

//Funções para leitura de arquivos de configuração e personagens
int ler_configuracao(char diretorio[], tJogo *jogo);
int ler_personagens(char diretorio[], tPersonagens *personagens);

//Inicialização do jogo, aliens e jogador
void inicializar_jogo(tJogo *jogo);
void inicializar_aliens(tJogo *jogo, int numAliens, int tipoFileira1, int tipoFileira2);
void inicializar_jogador(tJogo *jogo);

void imprimir_jogo(tJogo *jogo);
void executar_partida(tJogo *jogo);

//Movimentos
void processar_comando(tJogo *jogo, char comando);
void mover_aliens(tJogo *jogo);
void alien_atirar(tJogo *jogo);
void mover_tiros(tJogo *jogo);

//Verificação de colisões
void verificar_colisao_tiro_jogador(tJogo *jogo);
void verificar_colisao_tiros_inimigos(tJogo *jogo);

void gerar_arquivo_saida(char diretorio[], tJogo *jogo);

void inicializar_tiros(tJogo *jogo);
void inicializar_mapa_calor(tJogo *jogo);

void limpar_mapa(char mapa[ALTURA][LARGURA]);

//Desenhos
void desenhar_sprite(char mapa[ALTURA][LARGURA], int centroX, int topoY, char sprite[2][4]);
void desenhar_jogador(char mapa[ALTURA][LARGURA], tJogo *jogo);
void desenhar_aliens(char mapa[ALTURA][LARGURA], tJogo *jogo);


void imprimir_matriz(char mapa[ALTURA][LARGURA]);

void desenhar_tiros(char mapa[ALTURA][LARGURA], tJogo *jogo);

int contar_tiros_inimigos_ativos(tJogo *jogo);
int encontrar_tiro_inimigo_livre(tJogo *jogo);
int escolher_alien_que_atira(tJogo *jogo);

void atualizar_mapa_calor(tJogo *jogo);

int tiro_colidiu_com_alien(tTiro tiro, tAlien alien);

int tiro_colidiu_com_jogador(tTiro tiro, tJogador jogador);

int todos_aliens_mortos(tJogo *jogo);
int jogo_terminou(tJogo *jogo);
void imprimir_mensagem_fim(tJogo *jogo);

// Main
int main(int argc, char *argv[]) {
    tJogo jogo;

    if (argc < 2) {
        printf("ERRO: Informe o diretorio com os arquivos de configuracao.\n");
        return 1;
    }

    if (!ler_configuracao(argv[1], &jogo)) {
        return 1;
    }

    if (!ler_personagens(argv[1], &jogo.personagens)) {
        return 1;
    }
    inicializar_jogo(&jogo);



   imprimir_jogo(&jogo);

    executar_partida(&jogo);

    gerar_arquivo_saida(argv[1], &jogo); 

    return 0;
}



int ler_configuracao(char diretorio[], tJogo *jogo) {
    FILE *arquivo;
    char caminho[TAM_CAMINHO + 50];

    sprintf(caminho, "%s/config_inicial.txt", diretorio);

    arquivo = fopen(caminho, "r");

    if (arquivo == NULL) {
        printf("ERRO: Nao foi possivel ler o arquivo %s\n", caminho);
        return 0;
    }

    fscanf(arquivo, "%d", &jogo->flag);

    fscanf(
        arquivo,
        "%d %d %d",
        &jogo->numAliensPorFileira,
        &jogo->tipoFileira1,
        &jogo->tipoFileira2
    );

    fclose(arquivo);

    return 1;
}


int ler_personagens(char diretorio[], tPersonagens *personagens) {
    FILE *arquivo;
    char caminho[TAM_CAMINHO + 50];

    sprintf(caminho, "%s/personagens.txt", diretorio);

    arquivo = fopen(caminho, "r");

    if (arquivo == NULL) {
        printf("ERRO: Nao foi possivel ler o arquivo %s\n", caminho);
        return 0;
    }

    fscanf(arquivo, " %c", &personagens->tiroJogador);

    fscanf(arquivo, "%s", personagens->jogador[0]);
    fscanf(arquivo, "%s", personagens->jogador[1]);

    fscanf(arquivo, " %c", &personagens->tiroAlien);

    fscanf(arquivo, "%s", personagens->alien1[0]);
    fscanf(arquivo, "%s", personagens->alien1[1]);

    fscanf(arquivo, "%s", personagens->alien2[0]);
    fscanf(arquivo, "%s", personagens->alien2[1]);

    fclose(arquivo);

    return 1;
}


void inicializar_jogo(tJogo *jogo) {
    jogo->pontos = 0;
    jogo->iteracoes = 0;
    jogo->direcaoAliens = 1;

    inicializar_jogador(jogo);

    inicializar_aliens(
        jogo,
        jogo->numAliensPorFileira,
        jogo->tipoFileira1,
        jogo->tipoFileira2
    );

    inicializar_tiros(jogo);
    inicializar_mapa_calor(jogo);
}


void inicializar_jogador(tJogo *jogo) {
    jogo->jogador.x = 10; //centralizar
    jogo->jogador.y = 9; //iniciar na base
    jogo->jogador.vivo = 1;
}


void inicializar_tiros(tJogo *jogo) {
    int i;

    jogo->tiroJogador.x = -1; // fora do mapa pra não dar BO
    jogo->tiroJogador.y = -1;
    jogo->tiroJogador.ativo = 0;

    for (i = 0; i < MAX_TIROS_INIMIGOS; i++) {
        jogo->tirosInimigos[i].x = -1;
        jogo->tirosInimigos[i].y = -1;
        jogo->tirosInimigos[i].ativo = 0;
    }
}

void inicializar_mapa_calor(tJogo *jogo) {
    int i, j;

    for (i = 0; i < ALTURA; i++) {
        for (j = 0; j < LARGURA; j++) {
            jogo->mapaCalor[i][j] = 0;
        }
    }
}

void limpar_mapa(char mapa[ALTURA][LARGURA]) {
    int i, j;

    for (i = 0; i < ALTURA; i++) {
        for (j = 0; j < LARGURA; j++) {
            mapa[i][j] = ' ';
        }
    }
}

void inicializar_aliens(tJogo *jogo, int numAliens, int tipoFileira1, int tipoFileira2) {
    int i;
    int indice;
    int x;

    jogo->qtdAliens = numAliens * 2;

    indice = 0;

    for (i = 0; i < numAliens; i++) {
        x = 1 + i * 4; // distância entre os dois centros dos aliens considerando o espaço que tem que ter entre eles

        jogo->aliens[indice].x = x;
        jogo->aliens[indice].y = 0;
        jogo->aliens[indice].vidas = 2;
        jogo->aliens[indice].vivo = 1;
        jogo->aliens[indice].tipoSprite = tipoFileira1;

        indice++;
    }

    for (i = 0; i < numAliens; i++) {
        x = 1 + i * 4;

        jogo->aliens[indice].x = x;
        jogo->aliens[indice].y = 3;
        jogo->aliens[indice].vidas = 2;
        jogo->aliens[indice].vivo = 1;
        jogo->aliens[indice].tipoSprite = tipoFileira2;

        indice++;
    }
}


void desenhar_sprite(char mapa[ALTURA][LARGURA], int centroX, int topoY, char sprite[2][4]) {
    int i, j;
    int x, y;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            x = centroX - 1 + j;
            y = topoY + i;

            if (x >= 0 && x < LARGURA && y >= 0 && y < ALTURA) {
                mapa[y][x] = sprite[i][j];
            }
        }
    }
}

void desenhar_jogador(char mapa[ALTURA][LARGURA], tJogo *jogo) {
    if (jogo->jogador.vivo) {
        desenhar_sprite(
            mapa,
            jogo->jogador.x,
            jogo->jogador.y,
            jogo->personagens.jogador
        );
    }
}


void desenhar_aliens(char mapa[ALTURA][LARGURA], tJogo *jogo) {
    int i;

    for (i = 0; i < jogo->qtdAliens; i++) {
        if (jogo->aliens[i].vivo) {
            if (jogo->aliens[i].tipoSprite == 1) {
                desenhar_sprite(
                    mapa,
                    jogo->aliens[i].x,
                    jogo->aliens[i].y,
                    jogo->personagens.alien1
                );
            } else {
                desenhar_sprite(
                    mapa,
                    jogo->aliens[i].x,
                    jogo->aliens[i].y,
                    jogo->personagens.alien2
                );
            }
        }
    }
}

void imprimir_matriz(char mapa[ALTURA][LARGURA]) {
    int i, j;

    for (i = 0; i < LARGURA + 2; i++) {
        printf("_");
    }
    printf("\n");

    for (i = 0; i < ALTURA; i++) {
        printf("|");

        for (j = 0; j < LARGURA; j++) {
            printf("%c", mapa[i][j]);
        }

        printf("|\n");
    }

    printf("|");
    for (i = 0; i < LARGURA; i++) {
        printf("_");
    }
    printf("|\n");
}

void imprimir_jogo(tJogo *jogo) {
    char mapa[ALTURA][LARGURA];

    limpar_mapa(mapa);

    desenhar_tiros(mapa, jogo);
    desenhar_jogador(mapa, jogo);
    desenhar_aliens(mapa, jogo);

    printf("Pontos: %d | Iteracoes: %d\n", jogo->pontos, jogo->iteracoes);

    imprimir_matriz(mapa);
}

// a == esquerda, s == parado, d == direita, ' ' == Atirar
void processar_comando(tJogo *jogo, char comando) {
    if (comando == 'a') {
        if (jogo->jogador.x > 1) {
            jogo->jogador.x--;
        }
    } else if (comando == 'd') {
        if (jogo->jogador.x < LARGURA - 2) {
            jogo->jogador.x++;
        }
    } else if (comando == ' ') {
        if (!jogo->tiroJogador.ativo) {
            jogo->tiroJogador.x = jogo->jogador.x;
            jogo->tiroJogador.y = jogo->jogador.y;
            jogo->tiroJogador.ativo = 1;
        }
    } else if (comando == 's') {

    }
}


//Chamar todas as funções necessárias nesse void.
void executar_partida(tJogo *jogo) {
    char comando;
    int lidos;

    while (!jogo_terminou(jogo)) {
        lidos = scanf("%c", &comando);

        if (lidos != 1) {
            break;
        }

        if (comando == '\n' || comando == '\r') {
            continue;
        }

        processar_comando(jogo, comando);

        mover_aliens(jogo);

        alien_atirar(jogo);

        mover_tiros(jogo);

        atualizar_mapa_calor(jogo);

        verificar_colisao_tiro_jogador(jogo);

        if (!todos_aliens_mortos(jogo)) {
            verificar_colisao_tiros_inimigos(jogo);
        }

        jogo->iteracoes++;

        imprimir_jogo(jogo);

        if (jogo_terminou(jogo)) {
            imprimir_mensagem_fim(jogo);
        }

        
    }
}


void mover_tiros(tJogo *jogo) {
    int i;

    if (jogo->tiroJogador.ativo) {
        jogo->tiroJogador.y--;

        if (jogo->tiroJogador.y < 0) {
            jogo->tiroJogador.ativo = 0;
            jogo->tiroJogador.x = -1;
            jogo->tiroJogador.y = -1;
        }
    }

    for (i = 0; i < MAX_TIROS_INIMIGOS; i++) {
        if (jogo->tirosInimigos[i].ativo) {
            jogo->tirosInimigos[i].y++;

            if (jogo->tirosInimigos[i].y >= ALTURA) {
                jogo->tirosInimigos[i].ativo = 0;
                jogo->tirosInimigos[i].x = -1;
                jogo->tirosInimigos[i].y = -1;
            }
        }
    }
}


void desenhar_tiros(char mapa[ALTURA][LARGURA], tJogo *jogo) {
    int i;
    int x, y;

    if (jogo->tiroJogador.ativo) {
        x = jogo->tiroJogador.x;
        y = jogo->tiroJogador.y;

        if (x >= 0 && x < LARGURA && y >= 0 && y < ALTURA) {
            mapa[y][x] = jogo->personagens.tiroJogador;
        }
    }

    for (i = 0; i < MAX_TIROS_INIMIGOS; i++) {
        if (jogo->tirosInimigos[i].ativo) {
            x = jogo->tirosInimigos[i].x;
            y = jogo->tirosInimigos[i].y;

            if (x >= 0 && x < LARGURA && y >= 0 && y < ALTURA) {
                mapa[y][x] = jogo->personagens.tiroAlien;
            }
        }
    }
}


void mover_aliens(tJogo *jogo) {
    int i;
    int deveMudarDirecao;

    if (jogo->iteracoes % 2 != 0) {
        return;
    }

    deveMudarDirecao = 0;

    for (i = 0; i < jogo->qtdAliens; i++) {
        if (jogo->aliens[i].vivo) {
            if (jogo->direcaoAliens == 1 && jogo->aliens[i].x == LARGURA - 2) {
                deveMudarDirecao = 1;
            } else if (jogo->direcaoAliens == -1 && jogo->aliens[i].x == 1) {
                deveMudarDirecao = 1;
            }
        }
    }

    if (deveMudarDirecao) {
        jogo->direcaoAliens = jogo->direcaoAliens * -1;
    }

    for (i = 0; i < jogo->qtdAliens; i++) {
        if (jogo->aliens[i].vivo) {
            jogo->aliens[i].x += jogo->direcaoAliens;
        }
    }
}


int contar_tiros_inimigos_ativos(tJogo *jogo) {
    int i;
    int qtd;

    qtd = 0;

    for (i = 0; i < MAX_TIROS_INIMIGOS; i++) {
        if (jogo->tirosInimigos[i].ativo) {
            qtd++;
        }
    }

    return qtd;
}

int encontrar_tiro_inimigo_livre(tJogo *jogo) {
    int i;

    for (i = 0; i < MAX_TIROS_INIMIGOS; i++) {
        if (!jogo->tirosInimigos[i].ativo) {
            return i;
        }
    }

    return -1;
}

// A de maiaor y é a fileira mais próxima do jogador.
int escolher_alien_que_atira(tJogo *jogo) {
    int i;
    int escolhido;
    int melhorY;
    int melhorDistancia;
    int distancia;

    escolhido = -1;
    melhorY = -1;
    melhorDistancia = 9999;

    for (i = 0; i < jogo->qtdAliens; i++) {
        if (jogo->aliens[i].vivo) {
            if (jogo->aliens[i].y > melhorY) {
                escolhido = i;
                melhorY = jogo->aliens[i].y;

                distancia = jogo->aliens[i].x - jogo->jogador.x;
                if (distancia < 0) {
                    distancia = -distancia;
                }

                melhorDistancia = distancia;
            } else if (jogo->aliens[i].y == melhorY) {
                distancia = jogo->aliens[i].x - jogo->jogador.x;
                if (distancia < 0) {
                    distancia = -distancia;
                }

                if (distancia < melhorDistancia) {
                    escolhido = i;
                    melhorDistancia = distancia;
                } else if (distancia == melhorDistancia) {
                    if (jogo->aliens[i].x > jogo->aliens[escolhido].x) {
                        escolhido = i;
                    }
                }
            }
        }
    }

    return escolhido;
}

void alien_atirar(tJogo *jogo) {
    int indiceAlien;
    int indiceTiro;

    if (jogo->iteracoes % 2 == 0) {
        return;
    }

    if (jogo->iteracoes % 3 != 0) {
        return;
    }

    if (contar_tiros_inimigos_ativos(jogo) >= MAX_TIROS_INIMIGOS) {
        return;
    }

    indiceAlien = escolher_alien_que_atira(jogo);

    if (indiceAlien == -1) {
        return;
    }

    indiceTiro = encontrar_tiro_inimigo_livre(jogo);

    if (indiceTiro == -1) {
        return;
    }

    jogo->tirosInimigos[indiceTiro].x = jogo->aliens[indiceAlien].x;
    jogo->tirosInimigos[indiceTiro].y = jogo->aliens[indiceAlien].y + 1;
    jogo->tirosInimigos[indiceTiro].ativo = 1;
}

void atualizar_mapa_calor(tJogo *jogo) {
    int i;
    int x, y;

    if (jogo->tiroJogador.ativo) {
        x = jogo->tiroJogador.x;
        y = jogo->tiroJogador.y;

        if (x >= 0 && x < LARGURA && y >= 0 && y < ALTURA) {
            if (jogo->mapaCalor[y][x] < 99) {
                jogo->mapaCalor[y][x]++;
            }
        }
    }

    for (i = 0; i < MAX_TIROS_INIMIGOS; i++) {
        if (jogo->tirosInimigos[i].ativo) {
            x = jogo->tirosInimigos[i].x;
            y = jogo->tirosInimigos[i].y;

            if (x >= 0 && x < LARGURA && y >= 0 && y < ALTURA) {
                if (jogo->mapaCalor[y][x] < 99) {
                    jogo->mapaCalor[y][x]++;
                }
            }
        }
    }
}

void gerar_arquivo_saida(char diretorio[], tJogo *jogo) {
    FILE *arquivo;
    char caminho[TAM_CAMINHO + 50];
    int i, j;

    sprintf(caminho, "%s/saida/arquivo_saida.txt", diretorio);

    arquivo = fopen(caminho, "w");

    if (arquivo == NULL) {
        printf("ERRO: Nao foi possivel criar o arquivo %s\n", caminho);
        return;
    }

    if (jogo->flag == 0) {
        fprintf(arquivo, "Ainda a ser implementado!\n");
    } else if (jogo->flag == 1) {
        for (i = 0; i < ALTURA; i++) {
            for (j = 0; j < LARGURA; j++) {
                fprintf(arquivo, "%02d ", jogo->mapaCalor[i][j]);
            }

            fprintf(arquivo, "\n");
        }
    }

    fclose(arquivo);
}

int tiro_colidiu_com_alien(tTiro tiro, tAlien alien) {
    if (!tiro.ativo || !alien.vivo) {
        return 0;
    }

    if (tiro.x >= alien.x - 1 &&
        tiro.x <= alien.x + 1 &&
        tiro.y >= alien.y &&
        tiro.y <= alien.y + 1) {
        return 1;
    }

    return 0;
}

//Tiro do jogador
void verificar_colisao_tiro_jogador(tJogo *jogo) {
    int i;

    if (!jogo->tiroJogador.ativo) {
        return;
    }

    for (i = 0; i < jogo->qtdAliens; i++) {
        if (tiro_colidiu_com_alien(jogo->tiroJogador, jogo->aliens[i])) {
            jogo->aliens[i].vidas--;

            if (jogo->aliens[i].vidas <= 0) {
                jogo->aliens[i].vivo = 0;
                jogo->pontos += 3;
            } else {
                jogo->pontos += 1;
            }

            jogo->tiroJogador.ativo = 0;
            jogo->tiroJogador.x = -1;
            jogo->tiroJogador.y = -1;

            return;
        }
    }
}

int tiro_colidiu_com_jogador(tTiro tiro, tJogador jogador) {
    if (!tiro.ativo || !jogador.vivo) {
        return 0;
    }

    if (tiro.x >= jogador.x - 1 &&
        tiro.x <= jogador.x + 1 &&
        tiro.y >= jogador.y &&
        tiro.y <= jogador.y + 1) {
        return 1;
    }

    return 0;
}

//Tiros dos inimigos
void verificar_colisao_tiros_inimigos(tJogo *jogo) {
    int i;

    for (i = 0; i < MAX_TIROS_INIMIGOS; i++) {
        if (tiro_colidiu_com_jogador(jogo->tirosInimigos[i], jogo->jogador)) {
            jogo->jogador.vivo = 0;

            jogo->tirosInimigos[i].ativo = 0;
            jogo->tirosInimigos[i].x = -1;
            jogo->tirosInimigos[i].y = -1;

            return;
        }
    }
}

int todos_aliens_mortos(tJogo *jogo) {
    int i;

    for (i = 0; i < jogo->qtdAliens; i++) {
        if (jogo->aliens[i].vivo) {
            return 0;
        }
    }

    return 1;
}

int jogo_terminou(tJogo *jogo) {
    if (todos_aliens_mortos(jogo)) {
        return 1;
    }

    if (!jogo->jogador.vivo) {
        return 1;
    }

    return 0;
}

void imprimir_mensagem_fim(tJogo *jogo) {
    if (todos_aliens_mortos(jogo)) {
        printf("Parabens! Voce eliminou todas as naves alienigenas e venceu!\n");
    } else if (!jogo->jogador.vivo) {
        printf("As naves alienigenas te eliminaram! Fim de jogo.\n");
    }
}