#include <cstdio>
#include <cstring>
#include "../Include/plantas.hpp"

/**
 * @brief Array privado de plantas
 * @details Encapsulamento: impede acesso direto externo
 */
static Planta plantas[MAX_PLANTAS];
static int total = 0;

int adicionar_planta(const char* nome, const char* especie, const char* data, int intervalo) {
    /**
     * Validação de limite para evitar overflow
     */
    if (total >= MAX_PLANTAS) return 0;

    /**
     * ID gerado automaticamente
     */
    plantas[total].id = total + 1;

    /**
     * Uso de strncpy para evitar overflow de buffer
     */
    strncpy(plantas[total].nome, nome, 49);
    strncpy(plantas[total].especie, especie, 49);
    strncpy(plantas[total].data_plantio, data, 10);

    plantas[total].intervalo_rega = intervalo;
    plantas[total].ultima_rega = 0;

    total++;
    return 1;
}

void listar_plantas() {
    printf("=== PLANTAS ===\n");

    /**
     * Correção: uso de i < total (evita acesso inválido)
     */
    for (int i = 0; i < total; i++) {
        printf("ID:%d | %s (%s) | Intervalo:%d dias\n",
            plantas[i].id, plantas[i].nome,
            plantas[i].especie, plantas[i].intervalo_rega);
    }
}

Planta* obter_planta_por_id(int id) {
    for (int i = 0; i < total; i++) {
        if (plantas[i].id == id) return &plantas[i];
    }
    return nullptr;
}

void atualizar_ultima_rega(int id, int data) {
    Planta* p = obter_planta_por_id(id);
    if (p) p->ultima_rega = data;
}

void guardar_plantas() {
    FILE* f = fopen("plantas.csv", "w");

    /**
     * Verificação de erro de ficheiro
     */
    if (!f) return;

    for (int i = 0; i < total; i++) {
        fprintf(f, "%d,%s,%s,%s,%d,%d\n",
            plantas[i].id,
            plantas[i].nome,
            plantas[i].especie,
            plantas[i].data_plantio,
            plantas[i].intervalo_rega,
            plantas[i].ultima_rega);
    }

    fclose(f);
}

void carregar_plantas() {
    FILE* f = fopen("plantas.csv", "r");
    if (!f) return;

    /**
     * Correção crítica: evitar uso de feof
     * Usa-se fscanf com validação de retorno
     */
    while (total < MAX_PLANTAS &&
        fscanf(f, "%d,%49[^,],%49[^,],%10[^,],%d,%d",
        &plantas[total].id,
        plantas[total].nome,
        plantas[total].especie,
        plantas[total].data_plantio,
        &plantas[total].intervalo_rega,
        &plantas[total].ultima_rega) == 6) {
        total++;
    }

    fclose(f);
}
