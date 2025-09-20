/**
 * @file main.c
 * @author Aluno Carlos Alexandre Costa Junior
 * @brief Main function and logic for the game. Simplified template for game
 * development in C using Raylib (https://www.raylib.com/).
 * 
 * @copyright Copyright (c) 2025
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/*---------------------------------------------
 * Library headers.
 *-------------------------------------------*/
#include "raylib/raylib.h"
//#include "raylib/raymath.h"

/*---------------------------------------------
 * Project headers.
 *-------------------------------------------*/


/*---------------------------------------------
 * Macros. 
 *-------------------------------------------*/
#define LINHAS 7
#define COLUNAS 9
#define MAX_PARTICULAS 100
#define MAX_TEMPBOLINHAS 5
int totalDeAlvos=COLUNAS*LINHAS;
int maiorPontuacao=0;

/*--------------------------------------------
 * Constants. 
 *------------------------------------------*/
const int PARADO = 0;
const int RODANDO = 1;

/*---------------------------------------------
 * Custom types (enums, structs, unions, etc.)
 *-------------------------------------------*/
typedef struct Jogador{
    Vector2 pos;
    Vector2 dim;
    float vel;
    int pontuacao;
    int vidas;
    Color cor;
    bool ganhou;
    bool perdeu;
}Jogador;

typedef struct Bolinha{
    Vector2 pos;
    Vector2 vel;
    float raio;
    Color cor;
    bool temporaria;
    bool ativa;
}Bolinha;

typedef struct Bloco {
    Rectangle retangulo;
    Color cor;
    bool ativo;
    int pontos;
    bool especial;
} Bloco;

typedef struct Particula{
    Vector2 pos;
    Vector2 vel;
    Color cor;
    float duracao;
    bool ativa;
}Particula;

/*---------------------------------------------
 * Global variables.
 *-------------------------------------------*/
int estado = PARADO;
Jogador jogador;
Bolinha bolinha;
Bolinha bolinhasTemporarias[MAX_TEMPBOLINHAS];
Bloco blocos[LINHAS][COLUNAS];
Color cores[8];
Particula particulas[MAX_PARTICULAS];

int numerosDeAlvosParaSortear = LINHAS*COLUNAS;
int qBolinhasTemp = 0;
int qBlocosEspeciais = 0;

/*---------------------------------------------
 * Function prototypes. 
 *-------------------------------------------*/
/**
 * @brief Reads user input and updates the state of the game.
 */
void update( float delta );

/**
 * @brief Draws the state of the game.
 */
void draw( void );

void desenharJogador( Jogador *jogador );
void atualizarJogador( Jogador *jogador, int teclaEsquerda, int teclaDireita, float delta );
void desenharBolinha( Bolinha *bolinha );
void atualizarBolinha( Bolinha *bolinha, float delta );
void colisao( Bolinha *b, Jogador *j );
void desenharBlocos( Bloco blocos[LINHAS][COLUNAS] );
void desenharVidas ( Jogador *jogador );
void gameOver( Jogador *jogador, Bolinha *bolinha, Bloco bolocso[LINHAS][COLUNAS] );
void vitoriaJogador( Jogador *jogador, Bloco blocos[LINHAS][COLUNAS], Bolinha *bolinha );
void reiniciarJogo( Jogador *jogador, Bolinha *bolinha, Bloco blocos[LINHAS][COLUNAS] );
void reposicionarJogador( Jogador *jogador);
void dispararParticulas( Vector2 origem, Color cor );
void sortearBlocosEspeciais(void);
Bolinha instaciarBolinhaTemporaria( Vector2 origem, Color cor );
void limparBolinhasTemporarias(void);

/**
 * @brief Game entry point.
 */
int main( void ) {

    // local variables and initial user input

    // antialiasing
    SetConfigFlags( FLAG_MSAA_4X_HINT );

    // creates a new window 800 pixels wide and 450 pixels high
    InitWindow( 650, 750, "Breakout!" );

    // init audio device only if your game uses sounds
    //InitAudioDevice();

    // FPS: frames per second
    SetTargetFPS( 60 );    

    // you must load game resources here

    //Instanciando os Blocos/Alvos
    float largura = 60;
    float altura = 20;
    float espaco = 5;
    float offsetX = 33;
    float offsetY = 50;
    cores[0] = RED;
    cores[1] = ORANGE;
    cores[2] = YELLOW;
    cores[3] = GREEN;
    cores[4] = BLUE;
    cores[5] = PURPLE;
    cores[6] = PINK;
    cores[7] = GRAY;

    for(int i = 0; i<LINHAS ; i++) {
        for(int j = 0; j<COLUNAS ; j++){
            
            blocos[i][j] = ( Bloco ) {
                .retangulo = {
                    .x = offsetX + j * (largura + espaco),
                    .y = offsetY + i * (altura + espaco),
                    .width = largura,
                    .height = altura
                },
                .cor = cores[i],
                .ativo = true,
                .pontos = (LINHAS - i) * 10,
                .especial = false
                
            };
        }
    }

    jogador = (Jogador) {
        .pos = {
            .x = (GetScreenWidth() / 2) - 50,
            .y = 610
        },
        .dim = {
            .x = 100,
            .y = 20
        },
        .vel = 300,
        .pontuacao = 0,
        .cor = WHITE,
        .vidas = 3,
        .ganhou = false,
        .perdeu = false 

    };

    bolinha = ( Bolinha ) {
        .pos = {
            .x = GetScreenWidth() / 2,
            .y = 575
        },
        .vel = {
            .x = 150,
            .y = 150
        },
        .raio = 10,
        .cor = WHITE,
        .temporaria=false,
        .ativa=true
    };

    sortearBlocosEspeciais();

    // game loop
    while ( !WindowShouldClose() ) {
        update( GetFrameTime() );
        draw();
    }

    // you should unload game resources here

    
    // close audio device only if your game uses sounds
    //CloseAudioDevice();
    CloseWindow();

    return 0;

}

void update( float delta ) {

    if( estado==PARADO ){

        
    }
    else{

        atualizarJogador( &jogador, KEY_LEFT, KEY_RIGHT , delta );
        atualizarBolinha( &bolinha, delta );
        for(int i = 0; i < qBolinhasTemp; i++){
            if(bolinhasTemporarias[i].ativa==true){
                atualizarBolinha(&bolinhasTemporarias[i], delta);
                colisao( &bolinhasTemporarias[i], &jogador );
            }
        }
        colisao( &bolinha, &jogador );
        
    }
    for (int i = 0; i < MAX_PARTICULAS; i++) {
    if (particulas[i].ativa) {
        particulas[i].pos.x += particulas[i].vel.x * delta;
        particulas[i].pos.y += particulas[i].vel.y * delta;
        particulas[i].duracao -= delta;
        if (particulas[i].duracao <= 0) {
            particulas[i].ativa = false;
        }
    }
}


    
}

void draw( void ) {

    BeginDrawing();
    ClearBackground( BLACK );

    desenharJogador( &jogador );
    desenharBolinha( &bolinha );
    for(int i = 0; i<MAX_TEMPBOLINHAS;i++ ){
        if(bolinhasTemporarias[i].ativa==true){
            desenharBolinha( &bolinhasTemporarias[i] );
        }
    }
    desenharBlocos(blocos);
    for (int i = 0; i < MAX_PARTICULAS; i++) {
        if (particulas[i].ativa) {
            DrawCircleV(particulas[i].pos, 2, particulas[i].cor);
        }
    }

    desenharVidas( &jogador );

    if ( IsKeyPressed( KEY_ENTER ) ){
        if (jogador.perdeu==true){
            jogador.pontuacao=0;
        }
        estado=RODANDO;
        jogador.perdeu=false;
        jogador.ganhou=false;
    }
    else if( jogador.perdeu==true){
        DrawText(TextFormat("Puts...  Tente outra vez!"), GetScreenWidth()/2-125, GetScreenHeight()/2-40 , 20, WHITE);
        DrawText(TextFormat("Pressione < ENTER >"), GetScreenWidth()/2-100, GetScreenHeight()/2+40 , 20, WHITE);
    }
    else if( jogador.ganhou == true){
        DrawText(TextFormat("Mandou bem demais parabéns!"), GetScreenWidth()/2-235, GetScreenHeight()/2-40 , 30, WHITE);
        DrawText(TextFormat("Pressione < ENTER >"), GetScreenWidth()/2-100, GetScreenHeight()/2+40 , 20, WHITE);
        desenharBlocos(blocos);
    }
    else if (estado==PARADO) {
        DrawText(TextFormat("Pressione < ENTER >"), GetScreenWidth()/2-100, GetScreenHeight()/2+40 , 20, WHITE);
    }

    EndDrawing();

}

void desenharJogador( Jogador *jogador ) {
    DrawRectangle(
        jogador->pos.x,
        jogador->pos.y,
        jogador->dim.x,
        jogador->dim.y,
        jogador->cor
    );
}


void atualizarJogador( Jogador *jogador, int teclaEsquerda, int teclaDireita, float delta ) {

    if ( IsKeyDown( teclaEsquerda ) ) {
        jogador->pos.x -= jogador->vel * delta;
    }

    if ( IsKeyDown( teclaDireita ) ) {
        jogador->pos.x += jogador->vel * delta;
    }

    if ( jogador->pos.x < 0 ) {
        jogador->pos.x = 0;
    } else if ( jogador->pos.x + jogador->dim.x > GetScreenWidth() ) {
        jogador->pos.x = GetScreenWidth() - jogador->dim.x;
    }

}

void desenharBolinha( Bolinha *bolinha ) {
    
    DrawCircle(
        bolinha->pos.x,
        bolinha->pos.y,
        bolinha->raio,
        bolinha->cor
    );
}

void atualizarBolinha( Bolinha *bolinha, float delta ) {

    bolinha->pos.x += bolinha->vel.x * delta;
    bolinha->pos.y += bolinha->vel.y * delta;
    
    
    if(bolinha->pos.y - bolinha->raio < 0 ){
        bolinha->pos.y = bolinha->raio;
        bolinha->vel.y = -bolinha->vel.y;
    }
    else if(bolinha->pos.y + bolinha->raio > GetScreenHeight() && bolinha->temporaria==false){
        reposicionarJogador(&jogador);
        bolinha->pos.x = GetScreenWidth() / 2;
        bolinha->pos.y = 575;
        bolinha->vel.x = 150;
        bolinha->vel.y = -150; 
        estado = PARADO;
        jogador.vidas--;
        limparBolinhasTemporarias();        
        
    }
    else if(bolinha->pos.y + bolinha->raio > GetScreenHeight() && bolinha->temporaria==true){
        bolinha->ativa=false;
        for (int i = 0; i < qBolinhasTemp; ) {
            if (!bolinhasTemporarias[i].ativa) {
                bolinhasTemporarias[i] = bolinhasTemporarias[--qBolinhasTemp];
            } 
            else {
            i++;
            }
        }
    }
    if(jogador.vidas<=0){
        gameOver(&jogador, bolinha, blocos);
    }
    
    
    if(bolinha->pos.x + bolinha->raio > GetScreenWidth()){
        bolinha->pos.x = GetScreenWidth() - bolinha->raio;
        bolinha->vel.x = -bolinha->vel.x; 
    }
    else if(bolinha->pos.x - bolinha->raio < 0){
        bolinha->pos.x = bolinha->raio;
        bolinha->vel.x = -bolinha->vel.x; 
    }
}

void colisao(Bolinha *b, Jogador *j) {
    Rectangle jogador = {
        .x = j->pos.x,
        .y = j->pos.y,
        .width = j->dim.x,
        .height = j->dim.y,
    };

    if (CheckCollisionCircleRec(b->pos, b->raio, jogador)) {
        
        b->pos.y = j->pos.y - b->raio;

        b->vel.y *= -1;

        
        float centroJogador = j->pos.x + j->dim.x / 2;
        float distanciaDoCentro = (b->pos.x - centroJogador) / (j->dim.x / 2);
        b->vel.x += distanciaDoCentro * 100; 
    }
    for (int i = 0; i < LINHAS; i++) {
        for (int c = 0; c < COLUNAS; c++) {
      
             
            if ( blocos[i][c].ativo && CheckCollisionCircleRec(b->pos, b->raio, blocos[i][c].retangulo) ) {
                j->pontuacao += blocos[i][c].pontos;
                blocos[i][c].ativo = false;
                b->vel.y *= -1;
                totalDeAlvos--;

                Vector2 origem = {
                    blocos[i][c].retangulo.x + blocos[i][c].retangulo.width / 2,
                    blocos[i][c].retangulo.y + blocos[i][c].retangulo.height / 2
                };
                if(qBolinhasTemp < MAX_TEMPBOLINHAS && blocos[i][c].especial==true){
                    bolinhasTemporarias[qBolinhasTemp] = instaciarBolinhaTemporaria(origem, blocos[i][c].cor);
                    qBolinhasTemp++;
                }
                dispararParticulas( origem, blocos[i][c].cor );
            }
        }
    }

    if (totalDeAlvos == 0 && estado == RODANDO) {
            vitoriaJogador(j, blocos, b);
            estado = PARADO;
        }
}
void desenharBlocos( Bloco blocos[LINHAS][COLUNAS] ) {
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            if (blocos[i][j].ativo) {
                DrawRectangleRec(blocos[i][j].retangulo, blocos[i][j].cor);
            }
        }
    }
}

void desenharVidas( Jogador *jogador){
    DrawText(TextFormat("Score: %d", jogador->pontuacao), 20, 10, 20, WHITE);
    DrawText(TextFormat("Melhor partida: %d", maiorPontuacao), GetScreenWidth()/3+15, 10, 20, GOLD);
    for (int i=0; jogador->vidas>i;i++ ) {
        Color cor;
        if (jogador->vidas>=3){
            cor=GREEN;
        }
        else if(jogador->vidas==2){
            cor=ORANGE;
        }
        else {
            cor=RED;
        }
        DrawCircle(GetScreenWidth() - 20 - i * 30, 20, 10, cor);
    }
}

void gameOver(Jogador *jogador, Bolinha *bolinha, Bloco blocos[LINHAS][COLUNAS]){
    jogador->perdeu = true;
    if(maiorPontuacao < jogador->pontuacao){
        maiorPontuacao = jogador->pontuacao;
    }
    reiniciarJogo(jogador, bolinha, blocos);
}
void vitoriaJogador(Jogador *jogador, Bloco blocos[LINHAS][COLUNAS], Bolinha *bolinha){
    jogador->ganhou=true;
    if(maiorPontuacao < jogador->pontuacao){
        maiorPontuacao = jogador->pontuacao;
    }
    reiniciarJogo(jogador, bolinha, blocos);
}
void reposicionarJogador(Jogador *jogador){
    jogador->pos.x = (GetScreenWidth() / 2) - 50;
    jogador->pos.y = 610;
}
void reiniciarJogo(Jogador *jogador, Bolinha *bolinha, Bloco blocos[LINHAS][COLUNAS]){
    estado=PARADO;
    totalDeAlvos=COLUNAS*LINHAS;
    reposicionarJogador(jogador);
    jogador->vidas = 3;
    jogador->pontuacao=0;
    bolinha->pos.x = GetScreenWidth() / 2;
    bolinha->pos.y = 575;
    bolinha->vel.x = 150;
    bolinha->vel.y = -150;
    for(int i=0;i<LINHAS;i++){
        for(int j=0;j<COLUNAS;j++){
            blocos[i][j].ativo=true;
        }
    }
    limparBolinhasTemporarias();
    sortearBlocosEspeciais();
}
void dispararParticulas( Vector2 origem, Color cor ) {
    int disparos = 10;
    for ( int d = 0; d < disparos; d++ ) {
        for ( int i = 0; i < MAX_PARTICULAS; i++ ) {
            if ( !particulas[i].ativa ) {
                particulas[i].ativa = true;
                particulas[i].pos = origem;
                particulas[i].vel = (Vector2){
                    GetRandomValue( -100, 100 ) / 5.0f,
                    GetRandomValue( -100, 100 ) / 5.0f
                };
                particulas[i].cor = cor;
                particulas[i].duracao = 0.6f;
                break; 
            }
        }
    }
}
Bolinha instaciarBolinhaTemporaria( Vector2 origem, Color corEsp ){
    Bolinha bolinhaT = ( Bolinha ) {
        .pos = {
            .x = origem.x,
            .y = origem.y
        },
        .vel = {
            .x = 150,
            .y = -150
        },
        .raio = 10,
        .cor = corEsp,
        .temporaria=true,
        .ativa=true
    };
    return bolinhaT;
}
void sortearBlocosEspeciais(void){
    int qBlocosEsp=0;
    for (int i=0;i<LINHAS;i++){
        for (int j=0;j<COLUNAS;j++){
            if(qBlocosEsp<MAX_TEMPBOLINHAS && i>=5){
                bool esp = (GetRandomValue(0,99) < 15);   
                blocos[i][j].especial = esp;
                if(blocos[i][j].especial == true){
                    blocos[i][j].cor = cores[7];
                    qBlocosEsp++;    
                }
                else{
                    blocos[i][j].cor = cores[i];
                }
            }
        }
    }  
}
void limparBolinhasTemporarias(void){
    for (int i = 0; i < qBolinhasTemp; i++){
        bolinhasTemporarias[i].ativa = false;
    }
    qBolinhasTemp = 0;
}