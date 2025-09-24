#include "processo.h"

void exibir_menu() {
    printf("\n====== SISTEMA DATAJUD - TJDFT ======\n");
    printf("1  - Contar total de processos\n");
    printf("2  - Buscar ultimo OJ por ID\n");
    printf("3  - Encontrar processo mais antigo\n");
    printf("4  - Contar violencia domestica\n");
    printf("5  - Contar feminicidio\n");
    printf("6  - Contar causas ambientais\n");
    printf("7  - Contar causas quilombolas\n");
    printf("8  - Contar causas indigenas\n");
    printf("9  - Contar infancia e juventude\n");
    printf("10 - Calcular dias de tramitacao\n");
    printf("11 - Calcular cumprimento Meta 1\n");
    printf("12 - Gerar CSV processos julgados\n");
    printf("13 - Executar todos os relatorios\n");
    printf("0  - Sair\n");
    printf("=====================================\n");
    printf("Escolha uma opcao: ");
}

void executar_todos_relatorios(ListaProcessos *lista) {
    printf("\n========== RELATORIO COMPLETO ==========\n");
    
    printf("1 - Total de processos: %d\n", contar_processos(lista));
    
    char *processo_antigo = encontrar_processo_mais_antigo(lista);
    printf("3 - Processo mais antigo: %s\n", processo_antigo ? processo_antigo : "N/A");
    
    printf("4 - Violencia domestica: %d processos\n", contar_violencia_domestica(lista));
    printf("5 - Feminicidio: %d processos\n", contar_feminicidio(lista));
    printf("6 - Causas ambientais: %d processos\n", contar_ambiental(lista));
    printf("7 - Causas quilombolas: %d processos\n", contar_quilombolas(lista));
    printf("8 - Causas indigenas: %d processos\n", contar_indigenas(lista));
    printf("9 - Infancia e juventude: %d processos\n", contar_infancia(lista));
    
    double meta1 = calcular_meta1(lista);
    printf("11 - Cumprimento Meta 1: %.2f%%\n", meta1);
    if (meta1 >= 100.0) {
        printf("     Meta ATINGIDA! (%.2f%% acima)\n", meta1 - 100.0);
    } else {
        printf("     Meta NAO atingida (%.2f%% abaixo)\n", 100.0 - meta1);
    }
    
    int julgados = gerar_csv_julgados_meta1(lista, "processos_julgados_meta1.csv");
    printf("12 - Arquivo CSV gerado com %d processos\n", julgados);
    
    printf("========================================\n");
}

int main() {
    printf("Inicializando Sistema DataJud...\n");
    
    ListaProcessos *lista = criar_lista_processos();
    if (!lista) {
        printf("Erro ao criar lista de processos!\n");
        return 1;
    }
    
    char arquivo[100];
    printf("Digite o nome do arquivo CSV (ou Enter para 'TJDFT_amostra.csv'): ");
    fgets(arquivo, sizeof(arquivo), stdin);
    
    if (arquivo[strlen(arquivo)-1] == '\n') {
        arquivo[strlen(arquivo)-1] = '\0';
    }
    
    if (strlen(arquivo) == 0) {
        strcpy(arquivo, "TJDFT_amostra.csv");
    }
    
    if (carregar_processos_csv(lista, arquivo) == 0) {
        printf("Falha ao carregar dados. Verifique se o arquivo existe.\n");
        destruir_lista_processos(lista);
        return 1;
    }
    
    int opcao;
    char id_processo[MAX_STRING];
    char dt_rec[20], dt_res[20];
    
    do {
        exibir_menu();
        scanf("%d", &opcao);
        getchar(); 
        
        switch (opcao) {
            case 1:
                printf("\nTotal de processos: %d\n", contar_processos(lista));
                break;
                
            case 2:
                printf("\nDigite o ID do processo: ");
                fgets(id_processo, sizeof(id_processo), stdin);
                id_processo[strcspn(id_processo, "\n")] = 0;
                
                char *ultimo_oj = buscar_ultimo_oj_por_id(lista, id_processo);
                if (ultimo_oj) {
                    printf("Ultimo OJ: %s\n", ultimo_oj);
                } else {
                    printf("Processo nao encontrado!\n");
                }
                break;
                
            case 3: {
                char *processo_antigo = encontrar_processo_mais_antigo(lista);
                printf("\nProcesso mais antigo: %s\n", processo_antigo ? processo_antigo : "N/A");
                break;
            }
            
            case 4:
                printf("\nViolencia domestica: %d processos\n", contar_violencia_domestica(lista));
                break;
                
            case 5:
                printf("\nFeminicidio: %d processos\n", contar_feminicidio(lista));
                break;
                
            case 6:
                printf("\nCausas ambientais: %d processos\n", contar_ambiental(lista));
                break;
                
            case 7:
                printf("\nCausas quilombolas: %d processos\n", contar_quilombolas(lista));
                break;
                
            case 8:
                printf("\nCausas indigenas: %d processos\n", contar_indigenas(lista));
                break;
                
            case 9:
                printf("\nInfancia e juventude: %d processos\n", contar_infancia(lista));
                break;
                
            case 10:
                printf("\nDigite a data de recebimento (YYYY-MM-DD): ");
                fgets(dt_rec, sizeof(dt_rec), stdin);
                dt_rec[strcspn(dt_rec, "\n")] = 0;
                
                printf("Digite a data de resolucao (YYYY-MM-DD): ");
                fgets(dt_res, sizeof(dt_res), stdin);
                dt_res[strcspn(dt_res, "\n")] = 0;
                
                int dias = calcular_dias_tramitacao(dt_rec, dt_res);
                if (dias >= 0) {
                    printf("Dias de tramitacao: %d dias\n", dias);
                } else {
                    printf("Erro no formato das datas!\n");
                }
                break;
                
            case 11: {
                double meta1 = calcular_meta1(lista);
                printf("\nCumprimento da Meta 1: %.2f%%\n", meta1);
                if (meta1 >= 100.0) {
                    printf("Meta ATINGIDA! (%.2f%% acima)\n", meta1 - 100.0);
                } else {
                    printf("Meta NAO atingida (%.2f%% abaixo)\n", 100.0 - meta1);
                }
                break;
            }
            
            case 12: {
                int julgados = gerar_csv_julgados_meta1(lista, "processos_julgados_meta1.csv");
                printf("\nArquivo gerado com %d processos julgados!\n", julgados);
                break;
            }
            
            case 13:
                executar_todos_relatorios(lista);
                break;
                
            case 0:
                printf("\nEncerrando sistema...\n");
                break;
                
            default:
                printf("\nOpcao invalida!\n");
        }
        
        if (opcao != 0) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }
        
    } while (opcao != 0);
    
    destruir_lista_processos(lista);
    printf("Sistema finalizado com sucesso!\n");
    
    return 0;
}