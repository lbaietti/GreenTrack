#include <cstdio>
#include <cstring>
#include "../Include/plantas.hpp"
#include "../Include/regas.hpp"
#include "../Include/tarefas.hpp"

int main() {
    int opcao;

    carregar_plantas();

    do {
        printf("\n1.Listar plantas\n2.Adicionar planta\n3.Registar rega\n4.Criar tarefa\n5.Listar tarefas\n6.Sair\nOpcao: ");
        scanf("%d", &opcao);
        getchar();

        if (opcao == 1) {
            listar_plantas();

        } else if (opcao == 2) {
            char nome[50], especie[50], data[11];
            int intervalo;

            printf("Nome da planta: ");
            fgets(nome, 50, stdin);
            nome[strcspn(nome, "\n")] = 0;

            printf("Especie: ");
            fgets(especie, 50, stdin);
            especie[strcspn(especie, "\n")] = 0;

            printf("Data de plantio (DD/MM/AAAA): ");
            fgets(data, 11, stdin);
            data[strcspn(data, "\n")] = 0;
            getchar(); /* consumir resto da linha */

            printf("Intervalo de rega (dias): ");
            scanf("%d", &intervalo);
            getchar();

            if (adicionar_planta(nome, especie, data, intervalo))
                printf("Planta adicionada com sucesso!\n");
            else
                printf("Erro: limite de plantas atingido.\n");

        } else if (opcao == 3) {
            int id_planta, data, quantidade;

            printf("ID da planta: ");
            scanf("%d", &id_planta);
            getchar();

            printf("Data (numero de dias desde inicio): ");
            scanf("%d", &data);
            getchar();

            printf("Quantidade (ml): ");
            scanf("%d", &quantidade);
            getchar();

            if (registar_rega(id_planta, data, quantidade))
                printf("Rega registada com sucesso!\n");
            else
                printf("Erro: planta nao encontrada ou limite atingido.\n");

        } else if (opcao == 4) {
            char desc[100];
            int data;

            printf("Descricao da tarefa: ");
            fgets(desc, 100, stdin);
            desc[strcspn(desc, "\n")] = 0;

            printf("Data (numero de dias desde inicio): ");
            scanf("%d", &data);
            getchar();

            criar_tarefa(desc, data);
            printf("Tarefa criada com sucesso!\n");

        } else if (opcao == 5) {
            listar_tarefas_pendentes();

        } else if (opcao != 6) {
            printf("Opcao invalida.\n");
        }

    } while (opcao != 6);

    guardar_plantas();
    return 0;
}
