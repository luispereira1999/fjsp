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
#include "utils.h"


/**
 * @brief	Criar novo plano de trabalho
 * @param	jobID			Identificador do job
 * @param	operationID		Identificador da operação
 * @param	machineID		Identificador da máquina
 * @param	runtime			Tempo de execução da operação
 * @param	remainingTime	Tempo que falta para acabar o trabalho, a contar com esta operação
 * @param	position		Posição da operação dentro do trabalho
 * @return	Novo plano de trabalho
*/
WorkPlan* newWorkPlan(int jobID, int operationID, int machineID, int runtime, int remainingTime, int position)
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
	new->position = position;
	new->jobPosition = jobID; // por omissão, os trabalhos ficam pela ordem dos identificadores
	new->initialTime = 0; // os tempos no plano são definidos na função schedule
	new->finalTime = 0;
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
 * @brief	Verificar se um plano de trabalho fica antes de outro, segundo a ordem de uma proposta de escalonamento.
 *			Em todas as propostas, as operações do mesmo trabalho mantêm a ordem
 * @param	x			Plano de trabalho qualquer X
 * @param	y			Plano de trabalho qualquer Y
 * @param	proposal	Proposta de escalonamento
 * @return	Booleano para o resultado da função (se X fica antes de Y ou não)
*/
bool isWorkPlan_Before(WorkPlan* x, WorkPlan* y, int proposal)
{
	if (proposal == PROPOSAL_BY_JOB && x->jobPosition != y->jobPosition)
	{
		return x->jobPosition < y->jobPosition;
	}

	if (proposal == PROPOSAL_BY_JOB || proposal == PROPOSAL_BY_TURN)
	{
		if (x->position != y->position)
		{
			return x->position < y->position;
		}

		if (x->jobID != y->jobID)
		{
			return x->jobID < y->jobID;
		}
	}
	else if (x->remainingTime != y->remainingTime)
	{
		return x->remainingTime > y->remainingTime;
	}

	return x->operationID < y->operationID;
}


/**
 * @brief	Inserir plano de trabalho na lista, pela ordem de uma proposta de escalonamento
 * @param	head		Lista de planos de trabalhos
 * @param	new			Novo plano de trabalho
 * @param	proposal	Proposta de escalonamento
 * @return	A lista de planos de trabalhos atualizada
*/
WorkPlan* insertWorkPlan_ByProposal_AtList(WorkPlan* head, WorkPlan* new, int proposal)
{
	WorkPlan* current = head;
	WorkPlan* previous = NULL;

	while (current != NULL && isWorkPlan_Before(current, new, proposal))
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
 * @brief	Ordenar planos de trabalhos, pela ordem de uma proposta de escalonamento
 * @param	head		Lista de planos de trabalhos
 * @param	proposal	Proposta de escalonamento
 * @return	A lista de planos de trabalhos ordenada
*/
WorkPlan* sortWorkPlans_ByProposal(WorkPlan* head, int proposal)
{
	WorkPlan* current = head;
	WorkPlan* sorted = NULL;
	WorkPlan* next = NULL;

	while (current != NULL)
	{
		next = current->next;
		sorted = insertWorkPlan_ByProposal_AtList(sorted, current, proposal);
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

			WorkPlan* workPlan = newWorkPlan(jobs->id, current->operationID, current->machineID, current->runtime, remainingTime, position);
			workPlans = insertWorkPlan_AtStart(workPlans, workPlan);
		}

		cleanExecutions_List(&minExecutions);
		jobs = jobs->next;
	}

	return workPlans;
}


/**
 * @brief	Atualizar a posição dos trabalhos na PROPOSAL_BY_JOB, segundo uma ordem escolhida
 * @param	head			Lista de planos de trabalhos
 * @param	jobsOrder		Identificadores dos trabalhos, do primeiro ao último (NULL para manter a ordem dos identificadores)
 * @param	numberOfJobs	Quantidade de identificadores
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool updateJobPositions_AtWorkPlans(WorkPlan* head, const int jobsOrder[], int numberOfJobs)
{
	if (head == NULL || jobsOrder == NULL)
	{
		return false;
	}

	while (head != NULL)
	{
		for (int i = 0; i < numberOfJobs; i++)
		{
			if (jobsOrder[i] == head->jobID)
			{
				head->jobPosition = i;
			}
		}

		head = head->next;
	}

	return true;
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
 * @brief	Mover um plano de trabalho para outro índice da lista. Para antes, se encontrar uma operação do mesmo trabalho,
 *			porque a ordem das operações de um trabalho não pode mudar
 * @param	head	Lista de planos de trabalhos
 * @param	from	Índice atual (a começar em 0)
 * @param	to		Índice pretendido (a começar em 0)
 * @return	Índice onde ficou
*/
int moveWorkPlan(WorkPlan* head, int from, int to)
{
	while (from < to && getWorkPlan_AtIndex(head, from)->jobID != getWorkPlan_AtIndex(head, from + 1)->jobID)
	{
		swapWorkPlan_WithNext(head, from);
		from++;
	}

	while (from > to && getWorkPlan_AtIndex(head, from)->jobID != getWorkPlan_AtIndex(head, from - 1)->jobID)
	{
		from--;
		swapWorkPlan_WithNext(head, from);
	}

	return from;
}


/**
 * @brief	Obter o tempo mais cedo em que uma máquina pode começar a operação de um plano de trabalho. A máquina tem de
 *			estar livre e a operação anterior do mesmo trabalho tem de ter acabado
 * @param	head		Lista de planos de trabalhos
 * @param	workPlan	Plano de trabalho que está na lista (só contam os que estão antes dele)
 * @param	machineID	Identificador da máquina
 * @return	Tempo inicial
*/
int getInitialTime_OfWorkPlan(WorkPlan* head, WorkPlan* workPlan, int machineID)
{
	int initialTime = 0;

	while (head != NULL && head != workPlan)
	{
		if ((head->machineID == machineID || head->jobID == workPlan->jobID) && head->finalTime > initialTime)
		{
			initialTime = head->finalTime;
		}

		head = head->next;
	}

	return initialTime;
}


/**
 * @brief	Escolher a máquina e os tempos de todos os planos de trabalhos, pela ordem em que estão na lista
 * @param	head			Lista de planos de trabalhos
 * @param	executions		Lista de execuções de operações
 * @param	onlyFastest		Se usa sempre a máquina mais rápida, mesmo ocupada, em vez da que acaba a operação mais cedo
 * @return	Tempo total, desde o início até acabar a última operação
*/
int scheduleWorkPlans(WorkPlan* head, Execution* executions, bool onlyFastest)
{
	int fullTime = 0;

	for (WorkPlan* workPlan = head; workPlan != NULL; workPlan = workPlan->next)
	{
		Execution* best = NULL;
		int bestInitialTime = 0;

		for (Execution* current = executions; current != NULL; current = current->next)
		{
			if (current->operationID != workPlan->operationID)
			{
				continue;
			}

			int initialTime = getInitialTime_OfWorkPlan(head, workPlan, current->machineID);
			int difference = -1;

			if (best != NULL)
			{
				difference = current->runtime - best->runtime;

				if (!onlyFastest)
				{
					difference += initialTime - bestInitialTime;
				}
			}

			// em caso de empate, prefere a execução mais curta e depois a máquina com menor ID
			if (difference < 0 || (difference == 0 && (current->runtime < best->runtime
				|| (current->runtime == best->runtime && current->machineID < best->machineID))))
			{
				best = current;
				bestInitialTime = initialTime;
			}
		}

		if (best == NULL) // nenhuma máquina consegue executar a operação
		{
			continue;
		}

		workPlan->machineID = best->machineID;
		workPlan->runtime = best->runtime;
		workPlan->initialTime = bestInitialTime;
		workPlan->finalTime = bestInitialTime + best->runtime;

		if (workPlan->finalTime > fullTime)
		{
			fullTime = workPlan->finalTime;
		}
	}

	return fullTime;
}


/**
 * @brief	Melhorar a ordem dos planos de trabalhos. Muda uma operação de sítio de cada vez e só desfaz a mudança se o tempo
 *			total aumentar. As mudanças que não alteram o tempo também ficam, porque abrem caminho a outras melhores
 * @param	head			Lista de planos de trabalhos, ordenada pelo tempo que falta
 * @param	executions		Lista de execuções de operações
 * @param	attempts		Quantidade máxima de tentativas
 * @return	Tempo total
*/
int improveWorkPlans(WorkPlan* head, Execution* executions, int attempts)
{
	int bestTime = scheduleWorkPlans(head, executions, false);
	int numberOfWorkPlans = countWorkPlans(head);
	unsigned int seed = 1;

	// nenhum plano demora menos do que o trabalho mais longo, que é o primeiro da lista
	int longestJob = head == NULL ? 0 : head->remainingTime;

	for (int i = 0; i < attempts && bestTime > longestJob; i++)
	{
		int from = getRandomNumber(&seed, numberOfWorkPlans);
		int to = moveWorkPlan(head, from, getRandomNumber(&seed, numberOfWorkPlans));

		if (to == from)
		{
			continue;
		}

		int time = scheduleWorkPlans(head, executions, false);

		if (time <= bestTime)
		{
			bestTime = time;
		}
		else
		{
			moveWorkPlan(head, to, from); // volta a pôr a operação onde estava
		}
	}

	return scheduleWorkPlans(head, executions, false);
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