#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cidades.h"


// funções auxiliares
Cidade * criarCidade(int Posicao, const char * N){
    Cidade * novaCidade = (Cidade *) malloc(sizeof(Cidade));
    if(novaCidade == NULL){
        return NULL;
    }

    novaCidade->Posicao = Posicao;
    strcpy(novaCidade->Nome, N);
    novaCidade->Proximo = NULL;
    return novaCidade;
}

void freeEstrada(Estrada * E){
    if(E == NULL){
        return;
    }

    Cidade * Atual = E->Inicio->Proximo;
    while (Atual != NULL) {
        Cidade *proximo = Atual->Proximo;
        free(Atual);
        Atual = proximo;
    }

    free(E);
    
}


// funcões principais

Estrada * getEstrada(const char * nomeDoArquivo){
    FILE * arquivo = fopen(nomeDoArquivo, "r");
    if(arquivo == NULL){
        perror("Erro ao abrir arquivo.");
        return NULL;
    }

    Estrada * E = (Estrada *) malloc(sizeof(Estrada));
    if(E == NULL){
        fclose(arquivo);
        return NULL;
    }

    E->Inicio->Proximo = NULL;

    // ler T e N; validar restrições.
    if(scanf(arquivo, "%d %d", &E->T, &E->N) != 2){
        free(E);
        fclose(arquivo);
        return NULL;
    }

    if (E->T < 3 || E->T > 1000000 || E->N < 2 || E->N > 10000) {
        free(E);
        fclose(arquivo);
        return NULL;
    }

    // ler cidades
    for(int i = 0; i < E->N; i++){
        int Posicao;
        char nome[256];

        if (fscanf(arquivo, "%d %255[^\n]", &Posicao, nome) != 2) {
            freeEstrada(E);
            fclose(arquivo);
            return NULL;
        }

        if (Posicao <= 0 || Posicao >= E->T) {
            freeEstrada(E);
            fclose(arquivo);
            return NULL;
        }

        // inserção ordenada na lista
        Cidade * Anterior = &(E->Inicio);
        Cidade * Atual = E->Inicio->Proximo;

        while (Atual != NULL && Atual->Posicao < Posicao) {
            Anterior = Atual;
            Atual = Atual->Proximo;
        }

        // validação de posições distintas
        if (Atual != NULL && Atual->Posicao == Posicao) {
            freeEstrada(E);
            fclose(arquivo);
            return NULL; 
        }

        Cidade *novaCidade = criarCidade(Posicao, nome);
        if (novaCidade == NULL) {
            freeEstrada(E);
            fclose(arquivo);
            return NULL;
        }

        Anterior->Proximo = novaCidade;
        novaCidade->Proximo = Atual;
    }

    fclose(arquivo);

    return E;

};



