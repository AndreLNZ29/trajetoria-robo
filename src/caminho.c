#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "caminho.h"

static int EhComandoValido(char c)
{
    return (c == 'N' || c == 'S' || c == 'L' || c == 'O');
}

static Posicao *CriarPosicao(int x, int y)
{
    Posicao *p = (Posicao *)malloc(sizeof(Posicao));
    if (p == NULL)
        return NULL;
    p->X = x;
    p->Y = y;
    p->Proximo = NULL;
    return p;
}

static Comando *CriarComando(char direcao)
{
    Comando *c = (Comando *)malloc(sizeof(Comando));
    if (c == NULL)
        return NULL;
    c->Direcao = direcao;
    c->Proximo = NULL;
    return c;
}

static void LiberarListaPosicao(Posicao *p)
{
    while (p != NULL)
    {
        Posicao *proximo = p->Proximo;
        free(p);
        p = proximo;
    }
}

static void LiberarListaComando(Comando *c)
{
    while (c != NULL)
    {
        Comando *proximo = c->Proximo;
        free(c);
        c = proximo;
    }
}

Caminho *InicializarCaminho(const char *Sequencia, int xInicial, int yInicial)
{
    if (Sequencia == NULL)
        return NULL;

        int tamanho = (int)strlen(Sequencia);
        int i;
        for (i = 0; i < tamanho; i++)
    {
        if (!EhComandoValido(Sequencia[i]))
            return NULL;
    }

    Caminho *C = (Caminho *)malloc(sizeof(Caminho));
    if (C == NULL)
        return NULL;

    C->Inicio = NULL;
    C->Fim = NULL;
    C->Historico = NULL;
    C->Instrucoes = NULL;
    C->N = 0;

    Posicao *inicio = CriarPosicao(xInicial, yInicial);
    if (inicio == NULL)
    {
        free(C);
        return NULL;
    }
    C->Inicio = inicio;

    int xAtual = xInicial;
    int yAtual = yInicial;
    int contagem = 0;

    Comando *primCmd = NULL;
    Comando *ultCmd = NULL;

    for (i = 0; i < tamanho; i++)
    {
        Comando *novoCmd = CriarComando(Sequencia[i]);
        if (novoCmd == NULL)
        {
            LiberarListaComando(primCmd);
            LiberarListaPosicao(C->Inicio);
            free(C);
            return NULL;
        }

        if (primCmd == NULL)
        {
            primCmd = novoCmd;
            ultCmd = novoCmd;
        }
        else
        {
            ultCmd->Proximo = novoCmd;
            ultCmd = novoCmd;
        }

        switch (Sequencia[i])
        {
        case 'N':
            yAtual++;
            break;
        case 'S':
            yAtual--;
            break;
        case 'L':
            xAtual++;
            break;
        case 'O':
            xAtual--;
            break;
        }
        contagem++;
    }

    C->Instrucoes = primCmd;
    C->N = contagem;

    Posicao *fim = CriarPosicao(xAtual, yAtual);
    if (fim == NULL)
    {
        LiberarListaComando(C->Instrucoes);
        LiberarListaPosicao(C->Inicio);
        free(C);
        return NULL;
    }
    C->Fim = fim;

    xAtual = xInicial;
    yAtual = yInicial;

    Posicao *primPos = CriarPosicao(xAtual, yAtual);
    if (primPos == NULL)
    {
        LiberarListaComando(C->Instrucoes);
        LiberarListaPosicao(C->Inicio);
        free(C->Fim);
        free(C);
        return NULL;
    }

    Posicao *ultPos = primPos;

    Comando *cmd = C->Instrucoes;
    while (cmd != NULL)
    {
        switch (cmd->Direcao)
        {
        case 'N':
            yAtual++;
            break;
        case 'S':
            yAtual--;
            break;
        case 'L':
            xAtual++;
            break;
        case 'O':
            xAtual--;
            break;
        }

        Posicao *novaPosicao = CriarPosicao(xAtual, yAtual);
        if (novaPosicao == NULL)
        {
            LiberarListaComando(C->Instrucoes);
            LiberarListaPosicao(C->Inicio);
            free(C->Fim);
            LiberarListaPosicao(primPos);
            free(C);
            return NULL;
        }

        ultPos->Proximo = novaPosicao;
        ultPos = novaPosicao;
        cmd = cmd->Proximo;
    }

    C->Historico = primPos;

    return C;
}

void DestruirCaminho(Caminho *C)
{
    if (C == NULL)
        return;

    LiberarListaPosicao(C->Historico);
    LiberarListaComando(C->Instrucoes);

    if (C->Inicio != NULL)
        free(C->Inicio);
    if (C->Fim != NULL)
        free(C->Fim);

    free(C);
}

Posicao *DeterminarFim(Caminho *C)
{
    if (C == NULL)
        return NULL;
    return C->Fim;
}

Posicao *HistoricoPosicoes(Caminho *C)
{
    if (C == NULL)
        return NULL;
    return C->Historico;
}

int CalcularDistanciaTotal(Caminho *C)
{
    if (C == NULL)
        return -1;
    return C->N;
}

double CalcularDistanciaGeometrica(Caminho *C)
{
    if (C == NULL || C->Inicio == NULL || C->Fim == NULL)
        return -1.0;

    double dx = (double)(C->Inicio->X - C->Fim->X);
    double dy = (double)(C->Inicio->Y - C->Fim->Y);

    return sqrt(dx * dx + dy * dy);
}

int CalcularDistanciaManhattan(Caminho *C)
{
    if (C == NULL || C->Inicio == NULL || C->Fim == NULL)
        return -1;

    int dx = abs(C->Inicio->X - C->Fim->X);
    int dy = abs(C->Inicio->Y - C->Fim->Y);

    return dx + dy;
}

int ContarInstrucoes(Caminho *C)
{
    if (C == NULL)
        return -1;
    return C->N;
}