#include <cstdio>
#include <cstring>
#include "../Include/tarefas.hpp"

#define MAX_TAREFAS 200

/**
 * @struct Tarefa
 */
typedef struct {
    int id;
    char desc[100];
    int data;
    int concluida;
} Tarefa;

static Tarefa tarefas[MAX_TAREFAS];
static int total_tarefas = 0;

void criar_tarefa(const char* desc, int data) {
    /**
     * Prevenção de overflow
     */
    if (total_tarefas >= MAX_TAREFAS) return;

    tarefas[total_tarefas].id = total_tarefas + 1;
    strncpy(tarefas[total_tarefas].desc, desc, 99);
    tarefas[total_tarefas].data = data;
    tarefas[total_tarefas].concluida = 0;

    total_tarefas++;
}

void concluir_tarefa(int id) {
    for (int i = 0; i < total_tarefas; i++) {
        /**
         * Correção: uso de == em vez de =
         */
        if (tarefas[i].id == id) {
            tarefas[i].concluida = 1;
            return;
        }
    }
}

void listar_tarefas_pendentes() {
    printf("=== TAREFAS PENDENTES ===\n");

    for (int i = 0; i < total_tarefas; i++) {
        /**
         * Correção: comparação correta
         */
        if (tarefas[i].concluida == 0) {
            printf("%d: %s\n", tarefas[i].id, tarefas[i].desc);
        }
    }
}
