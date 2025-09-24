#ifndef PROCESSO_H
#define PROCESSO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING 256
#define MAX_PROCESSOS 100000

typedef struct {
    char id_processo[MAX_STRING];
    char numero_sigilo[MAX_STRING];
    char sigla_grau[10];
    char procedimento[MAX_STRING];
    char ramo_justica[10];
    char sigla_tribunal[20];
    int id_tribunal;
    int recurso;
    char id_ultimo_oj[MAX_STRING];
    char dt_recebimento[20];
    char id_ultima_classe[MAX_STRING];
    int flag_violencia_domestica;
    int flag_feminicidio;
    int flag_ambiental;
    int flag_quilombolas;
    int flag_indigenas;
    int flag_infancia;
    char decisao[MAX_STRING];
    char dt_resolvido[20];
    int cnm1;
    int primeirasentm1;
    int baixm1;
    int decm1;
    int mpum1;
    int julgadom1;
    int desm1;
    int susm1;
} Processo;

typedef struct {
    Processo *processos;
    int total_processos;
    int capacidade;
} ListaProcessos;


ListaProcessos* criar_lista_processos();
void destruir_lista_processos(ListaProcessos *lista);
int carregar_processos_csv(ListaProcessos *lista, const char *arquivo);
void imprimir_processo(const Processo *p);


int contar_processos(const ListaProcessos *lista);
char* buscar_ultimo_oj_por_id(const ListaProcessos *lista, const char *id_processo);
char* encontrar_processo_mais_antigo(const ListaProcessos *lista);
int contar_violencia_domestica(const ListaProcessos *lista);
int contar_feminicidio(const ListaProcessos *lista);
int contar_ambiental(const ListaProcessos *lista);
int contar_quilombolas(const ListaProcessos *lista);
int contar_indigenas(const ListaProcessos *lista);
int contar_infancia(const ListaProcessos *lista);
int calcular_dias_tramitacao(const char *dt_recebimento, const char *dt_resolvido);
double calcular_meta1(const ListaProcessos *lista);
int gerar_csv_julgados_meta1(const ListaProcessos *lista, const char *arquivo_saida);


void limpar_string(char *str);
void separar_linha_csv(char *linha, Processo *processo);

#endif