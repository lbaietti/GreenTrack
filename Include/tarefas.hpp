#ifndef TAREFAS_HPP
#define TAREFAS_HPP

void criar_tarefa(const char* desc, int data);
void concluir_tarefa(int id);
void listar_tarefas_pendentes();
void guardar_tarefas();
void carregar_tarefas();

#endif
