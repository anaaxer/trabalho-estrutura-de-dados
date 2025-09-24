#include "processo.h"

ListaProcessos* criar_lista_processos() {
    ListaProcessos *lista = (ListaProcessos*)malloc(sizeof(ListaProcessos));
    if (!lista) return NULL;
    
    lista->processos = (Processo*)malloc(sizeof(Processo) * MAX_PROCESSOS);
    lista->total_processos = 0;
    lista->capacidade = MAX_PROCESSOS;
    
    return lista;
}

void destruir_lista_processos(ListaProcessos *lista) {
    if (lista) {
        free(lista->processos);
        free(lista);
    }
}

void limpar_string(char *str) {
    int len = strlen(str);
    while (len > 0 && (str[len-1] == '\n' || str[len-1] == '\r')) {
        str[--len] = '\0';
    }
}

void separar_linha_csv(char *linha, Processo *processo) {
    char *token;
    int campo = 0;
    
    token = strtok(linha, ";");
    while (token != NULL && campo < 28) {
        switch (campo) {
            case 0: strcpy(processo->id_processo, token); break;
            case 1: strcpy(processo->numero_sigilo, token); break;
            case 2: strcpy(processo->sigla_grau, token); break;
            case 3: strcpy(processo->procedimento, token); break;
            case 4: strcpy(processo->ramo_justica, token); break;
            case 5: strcpy(processo->sigla_tribunal, token); break;
            case 6: processo->id_tribunal = atoi(token); break;
            case 7: processo->recurso = atoi(token); break;
            case 8: strcpy(processo->id_ultimo_oj, token); break;
            case 9: strcpy(processo->dt_recebimento, token); break;
            case 10: strcpy(processo->id_ultima_classe, token); break;
            case 11: processo->flag_violencia_domestica = atoi(token); break;
            case 12: processo->flag_feminicidio = atoi(token); break;
            case 13: processo->flag_ambiental = atoi(token); break;
            case 14: processo->flag_quilombolas = atoi(token); break;
            case 15: processo->flag_indigenas = atoi(token); break;
            case 16: processo->flag_infancia = atoi(token); break;
            case 17: strcpy(processo->decisao, token); break;
            case 18: strcpy(processo->dt_resolvido, token); break;
            case 19: processo->cnm1 = atoi(token); break;
            case 20: processo->primeirasentm1 = atoi(token); break;
            case 21: processo->baixm1 = atoi(token); break;
            case 22: processo->decm1 = atoi(token); break;
            case 23: processo->mpum1 = atoi(token); break;
            case 24: processo->julgadom1 = atoi(token); break;
            case 25: processo->desm1 = atoi(token); break;
            case 26: processo->susm1 = atoi(token); break;
        }
        token = strtok(NULL, ";");
        campo++;
    }
}

int carregar_processos_csv(ListaProcessos *lista, const char *arquivo) {
    FILE *file = fopen(arquivo, "r");
    if (!file) {
        printf("Erro: Nao foi possivel abrir o arquivo %s\n", arquivo);
        return 0;
    }
    
    char linha[2048];
    
    if (fgets(linha, sizeof(linha), file)) {
    }
    
    while (fgets(linha, sizeof(linha), file) && lista->total_processos < lista->capacidade) {
        limpar_string(linha);
        if (strlen(linha) > 0) {
            separar_linha_csv(linha, &lista->processos[lista->total_processos]);
            lista->total_processos++;
        }
    }
    
    fclose(file);
    printf("Carregados %d processos do arquivo %s\n", lista->total_processos, arquivo);
    return lista->total_processos;
}

int contar_processos(const ListaProcessos *lista) {
    return lista->total_processos;
}

char* buscar_ultimo_oj_por_id(const ListaProcessos *lista, const char *id_processo) {
    static char resultado[MAX_STRING];
    for (int i = 0; i < lista->total_processos; i++) {
        if (strcmp(lista->processos[i].id_processo, id_processo) == 0) {
            strcpy(resultado, lista->processos[i].id_ultimo_oj);
            return resultado;
        }
    }
    return NULL;
}

char* encontrar_processo_mais_antigo(const ListaProcessos *lista) {
    static char resultado[MAX_STRING];
    if (lista->total_processos == 0) return NULL;
    
    int indice_mais_antigo = 0;
    char *data_mais_antiga = lista->processos[0].dt_recebimento;
    
    for (int i = 1; i < lista->total_processos; i++) {
        if (strcmp(lista->processos[i].dt_recebimento, data_mais_antiga) < 0) {
            data_mais_antiga = lista->processos[i].dt_recebimento;
            indice_mais_antigo = i;
        }
    }
    
    strcpy(resultado, lista->processos[indice_mais_antigo].id_processo);
    return resultado;
}

int contar_violencia_domestica(const ListaProcessos *lista) {
    int count = 0;
    for (int i = 0; i < lista->total_processos; i++) {
        if (lista->processos[i].flag_violencia_domestica == 1) {
            count++;
        }
    }
    return count;
}

int contar_feminicidio(const ListaProcessos *lista) {
    int count = 0;
    for (int i = 0; i < lista->total_processos; i++) {
        if (lista->processos[i].flag_feminicidio == 1) {
            count++;
        }
    }
    return count;
}

int contar_ambiental(const ListaProcessos *lista) {
    int count = 0;
    for (int i = 0; i < lista->total_processos; i++) {
        if (lista->processos[i].flag_ambiental == 1) {
            count++;
        }
    }
    return count;
}

int contar_quilombolas(const ListaProcessos *lista) {
    int count = 0;
    for (int i = 0; i < lista->total_processos; i++) {
        if (lista->processos[i].flag_quilombolas == 1) {
            count++;
        }
    }
    return count;
}


int contar_indigenas(const ListaProcessos *lista) {
    int count = 0;
    for (int i = 0; i < lista->total_processos; i++) {
        if (lista->processos[i].flag_indigenas == 1) {
            count++;
        }
    }
    return count;
}

int contar_infancia(const ListaProcessos *lista) {
    int count = 0;
    for (int i = 0; i < lista->total_processos; i++) {
        if (lista->processos[i].flag_infancia == 1) {
            count++;
        }
    }
    return count;
}

int calcular_dias_tramitacao(const char *dt_recebimento, const char *dt_resolvido) {
    if (strlen(dt_recebimento) < 10 || strlen(dt_resolvido) < 10) {
        return -1;
    }
    
    int ano_rec, mes_rec, dia_rec;
    int ano_res, mes_res, dia_res;
    
    sscanf(dt_recebimento, "%d-%d-%d", &ano_rec, &mes_rec, &dia_rec);
    sscanf(dt_resolvido, "%d-%d-%d", &ano_res, &mes_res, &dia_res);
    
    int dias_rec = ano_rec * 365 + mes_rec * 30 + dia_rec;
    int dias_res = ano_res * 365 + mes_res * 30 + dia_res;
    
    return dias_res - dias_rec;
}

double calcular_meta1(const ListaProcessos *lista) {
    int total_cnm1 = 0, total_julgadom1 = 0, total_desm1 = 0, total_susm1 = 0;
    
    for (int i = 0; i < lista->total_processos; i++) {
        total_cnm1 += lista->processos[i].cnm1;
        total_julgadom1 += lista->processos[i].julgadom1;
        total_desm1 += lista->processos[i].desm1;
        total_susm1 += lista->processos[i].susm1;
    }
    
    int denominador = total_cnm1 + total_desm1 - total_susm1;
    if (denominador == 0) return 0.0;
    
    return ((double)total_julgadom1 / denominador) * 100.0;
}

int gerar_csv_julgados_meta1(const ListaProcessos *lista, const char *arquivo_saida) {
    FILE *file = fopen(arquivo_saida, "w");
    if (!file) {
        printf("Erro: Nao foi possivel criar o arquivo %s\n", arquivo_saida);
        return 0;
    }
    
    fprintf(file, "id_processo,numero_sigilo,dt_recebimento,julgadom1\n");
    
    int count = 0;
    for (int i = 0; i < lista->total_processos; i++) {
        if (lista->processos[i].julgadom1 > 0) {
            fprintf(file, "%s,%s,%s,%d\n", 
                    lista->processos[i].id_processo,
                    lista->processos[i].numero_sigilo,
                    lista->processos[i].dt_recebimento,
                    lista->processos[i].julgadom1);
            count++;
        }
    }
    
    fclose(file);
    printf("Arquivo %s gerado com %d processos julgados\n", arquivo_saida, count);
    return count;
}

void imprimir_processo(const Processo *p) {
    printf("ID: %s | Tribunal: %s | Recebimento: %s\n", 
           p->id_processo, p->sigla_tribunal, p->dt_recebimento);
}