/**
 * @brief	Ficheiro com todas as funções relativas aos trabalhos para produção.
 * @file	work-plans.c
 * @author	Luís Pereira
 * @date	15/08/2024
*/

#include <stdio.h>
#include <stdlib.h>
#include "data-types.h"
#include "lists.h"


/**
 * @brief	Criar novo plano de trabalho
 * @param	jobID			Identificador do job
 * @param	operationID		Identificador da operação
 * @param	machineID		Identificador da máquina
 * @param	runtime			Tempo de execução da operação
 * @param	remainingTime	Tempo que falta para acabar o trabalho, a contar com esta operação
 * @return	Novo plano de trabalho
*/
WorkPlan* newWorkPlan(int jobID, int operationID, int machineID, int runtime, int remainingTime)
{
	WorkPlan* new = (WorkPlan*)malloc(sizeof(WorkPlan));
	if (new == NULL) // se não houver memória para alocar
	{
		return NULL;
	}

	new->jobID = jobID;
	new->machineID = machineID;
	new->operationID = operationID;
	new->runtime = runtime;
	new->remainingTime = remainingTime;
	new->next = NULL; // o próximo elemento é associado na função insert

	return new;
}


/**
 * @brief	Inserir no plano de trabalho no início da lista de operações
 * @param	head	Lista de planos de trabalhos
 * @param	new		Nova plano de trabalho
 * @return	A lista de planos de trabalhos
*/
WorkPlan* insertWorkPlan_AtStart(WorkPlan* head, WorkPlan* new)
{
	if (head == NULL)
	{
		head = new;
	}
	else // se existir algum elemento na lista
	{
		new->next = head;
		head = new;
	}

	return head;
}


/**
 * @brief	Inserir plano de trabalho ordenado pelo tempo que falta para acabar o trabalho, do maior para o menor
 * @param	head	Lista de planos de trabalhos
 * @param	new		Novo plano de trabalho
 * @return	A lista de planos de trabalhos atualizada
*/
WorkPlan* insertWorkPlan_ByRemainingTime_AtList(WorkPlan* head, WorkPlan* new)
{
	WorkPlan* current = head;
	WorkPlan* previous = NULL;

	// enquanto que ao atual falta mais tempo do que ao novo (em caso de empate, fica primeiro o menor ID de operação)
	while (current != NULL && (current->remainingTime > new->remainingTime
		|| (current->remainingTime == new->remainingTime && current->operationID < new->operationID)))
	{
		previous = current;
		current = current->next;
	}

	new->next = current;

	if (previous == NULL)
	{
		return new; // inserir no início
	}

	previous->next = new; // inserir no meio ou no fim

	return head;
}


/**
 * @brief	Mostrar a lista de planos de trabalhos na consola
 * @param	head	Lista de planos de trabalhos
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool displayWorkPlans(WorkPlan* head)
{
	if (head == NULL)
	{
		return false;
	}

	WorkPlan* current = head;

	while (current != NULL)
	{
		printf("ID da Tarefa: %d, ID da Operação: %d, ID da Máquina: %d, Tempo de Execução: %d, Tempo em Falta no Trabalho: %d;\n", current->jobID, current->operationID, current->machineID, current->runtime, current->remainingTime);
		current = current->next;
	}

	return true;
}


/**
 * @brief	Ordenar planos de trabalhos, para começar pelos trabalhos a que falta mais tempo.
 *			Dentro do mesmo trabalho, a ordem das operações mantém-se, porque a cada uma falta sempre menos tempo do que à anterior
 * @param	head	Lista de planos de trabalhos
 * @return	A lista de planos de trabalhos ordenada
*/
WorkPlan* sortWorkPlans_ByRemainingTime(WorkPlan* head)
{
	WorkPlan* current = head;
	WorkPlan* sorted = NULL;
	WorkPlan* next = NULL;

	while (current != NULL)
	{
		next = current->next;
		sorted = insertWorkPlan_ByRemainingTime_AtList(sorted, current);
		current = next;
	}

	return sorted;
}


/**
 * @brief	Obter todos os planos de trabalhos para realizar um plano de produção
 * @param	jobs		Lista de trabalhos
 * @param	operations	Lista de operações
 * @param	executions	Lista de execuções de operações
 * @return	A lista de planos de trabalhos (sem as operações que nenhuma máquina consegue executar)
*/
WorkPlan* getAllWorkPlans(Job* jobs, Operation* operations, Execution* executions)
{
	WorkPlan* workPlans = NULL;

	while (jobs)
	{
		// obter o tempo mínimo para completar um job e as respetivas operações
		Execution* minExecutions = NULL;
		getMinTime_ToCompleteJob(operations, executions, jobs->id, &minExecutions);

		for (Execution* current = minExecutions; current != NULL; current = current->next)
		{
			int position = getOperation(operations, current->operationID)->position;
			int remainingTime = 0;

			// somar o tempo desta operação e das que vêm a seguir no mesmo trabalho
			for (Execution* other = minExecutions; other != NULL; other = other->next)
			{
				int otherPosition = getOperation(operations, other->operationID)->position;

				if (otherPosition > position || (otherPosition == position && other->operationID >= current->operationID))
				{
					remainingTime += other->runtime;
				}
			}

			WorkPlan* workPlan = newWorkPlan(jobs->id, current->operationID, current->machineID, current->runtime, remainingTime);
			workPlans = insertWorkPlan_AtStart(workPlans, workPlan);
		}

		cleanExecutions_List(&minExecutions);
		jobs = jobs->next;
	}

	return workPlans;
}


/**
 * @brief	Obter o mínimo teórico de tempo para completar todos os trabalhos. Nenhum plano consegue demorar menos do que
 *			o trabalho mais longo, nem menos do que todo o trabalho dividido igualmente pelas máquinas
 * @param	jobs				Lista de trabalhos
 * @param	operations			Lista de operações
 * @param	executions			Lista de execuções de operações
 * @param	numberOfMachines	Quantidade de máquinas
 * @return	Quantidade de tempo
*/
int getMinTime_ToCompleteAllJobs(Job* jobs, Operation* operations, Execution* executions, int numberOfMachines)
{
	if (jobs == NULL || operations == NULL || executions == NULL || numberOfMachines < 1)
	{
		return 0;
	}

	int longestJob = 0;
	int sum = 0;

	while (jobs)
	{
		Execution* minExecutions = NULL;
		int time = getMinTime_ToCompleteJob(operations, executions, jobs->id, &minExecutions);
		cleanExecutions_List(&minExecutions);

		if (time > longestJob)
		{
			longestJob = time;
		}

		sum += time;
		jobs = jobs->next;
	}

	int sharedTime = (sum + numberOfMachines - 1) / numberOfMachines; // divisão arredondada para cima

	return longestJob > sharedTime ? longestJob : sharedTime;
}


/**
 * @brief	Contar o número de planos de trabalhos existentes na lista
 * @param	head	Lista de planos de trabalhos
 * @return	Quantidade de planos de trabalhos
*/
int countWorkPlans(WorkPlan* head)
{
	int counter = 0;

	while (head != NULL)
	{
		counter++;
		head = head->next;
	}

	return counter;
}


/**
 * @brief	Obter um plano de trabalho pelo índice na lista
 * @param	head	Lista de planos de trabalhos
 * @param	index	Índice na lista (a começar em 0)
 * @return	Plano de trabalho encontrado (ou NULL se não encontrou)
*/
WorkPlan* getWorkPlan_AtIndex(WorkPlan* head, int index)
{
	while (head != NULL && index > 0)
	{
		head = head->next;
		index--;
	}

	return head;
}


/**
 * @brief	Trocar um plano de trabalho com o que está a seguir na lista
 * @param	head	Lista de planos de trabalhos
 * @param	index	Índice na lista (a começar em 0)
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool swapWorkPlan_WithNext(WorkPlan* head, int index)
{
	WorkPlan* x = getWorkPlan_AtIndex(head, index);

	if (x == NULL || x->next == NULL)
	{
		return false;
	}

	WorkPlan* y = x->next;
	WorkPlan* afterY = y->next;
	WorkPlan temp = *x;

	// trocar os dados e manter as ligações da lista
	*x = *y;
	x->next = y;
	*y = temp;
	y->next = afterY;

	return true;
}


/**
 * @brief	Limpar a lista de planos de trabalhos da memória
 * @param	head	Apontador para a lista de planos de trabalhos
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool cleanWorkPlans(WorkPlan* head[])
{
	if (head == NULL)
	{
		return false;
	}

	WorkPlan* current;

	while (*head != NULL)
	{
		current = *head;
		*head = (*head)->next;
		free(current);
	}

	return true;
}