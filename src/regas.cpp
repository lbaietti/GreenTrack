#include <cstdio>
#include "../Include/regas.hpp"
#include "../Include/plantas.hpp"

#define MAX_REGAS 500

/**
 * @struct Rega
 * @brief Representa um registo de rega
 */
typedef struct {
    int id;
    int id_planta;
    int data;
    int quantidade;
} Rega;

static Rega regas[MAX_REGAS];
static int total_regas = 0;

int registar_rega(int id_planta, int data, int quantidade) {
    /**
     * Validação de limites
     */
    if (total_regas >= MAX_REGAS) return 0;

    /**
     * Validação de existência da planta
     */
    if (!obter_planta_por_id(id_planta)) return 0;

    regas[total_regas].id = total_regas + 1;
    regas[total_regas].id_planta = id_planta;
    regas[total_regas].data = data;
    regas[total_regas].quantidade = quantidade;

    /**
     * Atualização obrigatória da última rega
     */
    atualizar_ultima_rega(id_planta, data);

    total_regas++;
    return 1;
}
