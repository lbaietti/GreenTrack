#ifndef PLANTAS_HPP
#define PLANTAS_HPP

#define MAX_PLANTAS 100

/**
 * @struct Planta
 * @brief Representa uma planta no sistema.
 */
typedef struct {
    int  id;                 /**< Identificador único */
    char nome[50];           /**< Nome da planta */
    char especie[50];        /**< Espécie da planta */
    char data_plantio[11];   /**< Data de plantio */
    int  intervalo_rega;     /**< Intervalo de rega em dias */
    int  ultima_rega;        /**< Última rega (timestamp) */
} Planta;

/**
 * @brief Adiciona uma nova planta ao sistema.
 * @param nome Nome da planta
 * @param especie Espécie
 * @param data Data de plantio
 * @param intervalo Intervalo de rega
 * @return 1 se sucesso, 0 caso contrário
 */
int adicionar_planta(const char* nome, const char* especie, const char* data, int intervalo);

/** @brief Lista todas as plantas */
void listar_plantas();

/** @brief Obtém planta por ID */
Planta* obter_planta_por_id(int id);

/** @brief Atualiza última rega */
void atualizar_ultima_rega(int id, int data);

/** @brief Persistência */
void guardar_plantas();
void carregar_plantas();

#endif
