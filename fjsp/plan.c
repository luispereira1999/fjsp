/**
 * @brief	Ficheiro com todas as funções relativas aos planos de produção.
 * @file	plan.c
 * @author	Luís Pereira
 * @date	15/08/2024
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data-types.h"
#include "lists.h"


#pragma region planos de produção em memória

/**
 * @brief	Criar uma nova célula para um plano
 * @param	jobID			Identificador do trabalho
 * @param	operationID		Identificador da operação
 * @param	currentTime		Tempo atual no plano
 * @return	Célula criada
*/
Cell newCell(int jobID, int operationID, int currentTime)
{
	Cell new;

	new.jobID = jobID;
	new.operationID = operationID;
	new.currentTime = currentTime;

	return new;
}


/**
 * @brief	Iniciar um novo plano com todos as células vazias
 * @param	plan			Plano a ser iniciado
 * @param	jobID			Identificador do trabalho
 * @param	operationID		Identificador da operação
 * @param	currentTime		Tempo atual no plano
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool startPlan(Cell plan[][MAX_TIME], int jobID, int operationID, int currentTime)
{
	for (int i = 0; i < NUMBER_MACHINES; i++)
	{
		for (int j = 0; j < MAX_TIME; j++)
		{
			plan[i][j] = newCell(jobID, operationID, currentTime);
		}
	}

	return true;
}


/**
 * @brief	Preencher células do plano em um intervalo de tempo
 * @param	plan			Plano atual
 * @param	machineID		Identificador da máquina
 * @param	jobID			Identificador do trabalho
 * @param	operationID		Identificador da operação
 * @param	initialTime		Tempo inicial do intervalo
 * @param	runtime			Unidades de tempo a preencher
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool fillCells(Cell plan[][MAX_TIME], int machineID, int jobID, int operationID, int initialTime, int runtime)
{
	int finalTime = initialTime + runtime;

	// não permite preencher fora dos limites do plano
	if (machineID < 1 || machineID > NUMBER_MACHINES || finalTime > MAX_TIME)
	{
		return false;
	}

	// não permite ativar células que já estão ativas
	if (searchActiveCells(plan, machineID, initialTime, finalTime))
	{
		return false;
	}

	// preenche o intervalo de células disponíveis para este escalonamento
	for (int i = initialTime; i < finalTime; i++)
	{
		// machineID - 1 porque os IDs das máquinas começam em 1 e a matriz do plano começa em 0
		plan[machineID - 1][i] = newCell(jobID, operationID, finalTime);
	}

	return true;
}


/**
 * @brief	Obter última célula preenchida de uma máquina
 * @param	plan		Plano atual
 * @param	machineID	Identificador da máquina
 * @return	Célula obtida (com tempo 0 se a máquina ainda não tiver operações)
*/
Cell getLastCellFilled_InMachine(Cell plan[][MAX_TIME], int machineID)
{
	Cell last = newCell(-1, -1, 0);

	if (machineID < 1 || machineID > NUMBER_MACHINES)
	{
		return last;
	}

	for (int j = MAX_TIME - 1; j >= 0; j--) // do fim para o início, a primeira que aparecer é a última preenchida
	{
		// -1 porque o índice na matriz é -1 do que o identificador
		if (plan[machineID - 1][j].jobID != -1)
		{
			return plan[machineID - 1][j];
		}
	}

	return last;
}


/**
 * @brief	Obter o tempo total do plano, desde o início até acabar a última operação
 * @param	plan	Plano atual
 * @return	Quantidade de tempo
*/
int getTimeOfPlan(Cell plan[][MAX_TIME])
{
	int time = 0;

	for (int i = 0; i < NUMBER_MACHINES; i++)
	{
		Cell last = getLastCellFilled_InMachine(plan, i + 1);

		if (last.currentTime > time)
		{
			time = last.currentTime;
		}
	}

	return time;
}


/**
 * @brief	Preencher todas as células do plano relativamente a uma lista de planos de trabalhos
 * @param	plan			Plano atual
 * @param	workPlans		Lista de planos de trabalhos, já com a máquina e os tempos escolhidos
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool fillAllPlan(Cell plan[][MAX_TIME], WorkPlan* workPlans)
{
	WorkPlan* current = workPlans;

	while (current)
	{
		if (!fillCells(plan, current->machineID, current->jobID, current->operationID, current->initialTime, current->runtime))
		{
			return false;
		}

		current = current->next;
	}

	return true;
}


/**
 * @brief	Criar o plano de produção com todas as operações, segundo uma proposta de escalonamento
 * @param	plan			Plano a ser criado
 * @param	jobs			Lista de trabalhos
 * @param	operations		Lista de operações
 * @param	executions		Lista de execuções de operações
 * @param	proposal		Proposta de escalonamento
 * @param	attempts		Quantidade máxima de tentativas para melhorar o plano (só conta na PROPOSAL_IMPROVED)
 * @param	jobsOrder		Identificadores dos trabalhos, do primeiro ao último (só conta na PROPOSAL_BY_JOB, NULL para usar a ordem dos identificadores)
 * @param	numberOfJobs	Quantidade de identificadores em jobsOrder
 * @return	Tempo total do plano (ou -1 se não couber nos limites do plano)
*/
int createPlan(Cell plan[][MAX_TIME], Job* jobs, Operation* operations, Execution* executions, int proposal, int attempts, const int jobsOrder[], int numberOfJobs)
{
	// obter todos os planos de trabalhos necessários para realizar um plano de produção
	WorkPlan* workPlans = getAllWorkPlans(jobs, operations, executions);
	updateJobPositions_AtWorkPlans(workPlans, jobsOrder, numberOfJobs);
	workPlans = sortWorkPlans_ByProposal(workPlans, proposal);

	if (proposal == PROPOSAL_IMPROVED)
	{
		improveWorkPlans(workPlans, executions, attempts);
	}
	else
	{
		scheduleWorkPlans(workPlans, executions, proposal == PROPOSAL_BY_TURN);
	}

	startPlan(plan, -1, -1, -1);
	bool filled = fillAllPlan(plan, workPlans);
	cleanWorkPlans(&workPlans);

	if (!filled)
	{
		startPlan(plan, -1, -1, -1);
		return -1;
	}

	return getTimeOfPlan(plan);
}


/**
 * @brief	Mostrar plano de escalonamento na consola
 * @param	plan	Plano a ser mostrado
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool displayPlan(Cell plan[][MAX_TIME])
{
	int time = getTimeOfPlan(plan);

	if (time == 0) // se não existir nenhuma célula preenchida
	{
		return false;
	}

	printf("\n");
	for (int i = 0; i < NUMBER_MACHINES; i++)
	{
		if (getLastCellFilled_InMachine(plan, i + 1).jobID == -1)
		{
			continue; // não mostrar máquinas sem operações
		}

		printf("Máquina %-2d ", i + 1);

		for (int j = 0; j < time; j++)
		{
			if (plan[i][j].jobID != -1)
			{
				printf("|j%-2d o%-2d", plan[i][j].jobID, plan[i][j].operationID);
			}
			else
			{
				printf("|       ");
			}
		}
		printf("|\n");
	}
	printf("\n");

	return true;
}


/**
 * @brief	Procurar num intervalo de células do plano, se existem células ativas
 * @param	plan			Plano atual
 * @param	machineID		Identificador da máquina
 * @param	initialTime		Tempo inicial desta célula
 * @param	finalTime		Tempo final desta célula
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool searchActiveCells(Cell plan[][MAX_TIME], int machineID, int initialTime, int finalTime)
{
	for (int i = initialTime; i < finalTime; i++)
	{
		if (plan[machineID - 1][i].jobID > -1 || plan[machineID - 1][i].operationID > -1)
		{
			return true;
		}
	}

	return false;
}

#pragma endregion


#pragma region planos de produção para exportar para ficheiro

/**
 * @brief	Criar nova célula do plano que será exportada para um ficheiro
 * @param	machineID		Identificador da máquina
 * @param	jobID			Identificador do job
 * @param	operationID		Identificador da operação
 * @param	initialTime		Tempo inicial no plano de produção relativamente a esta operação
 * @param	finalTime		Tempo final no plano de produção relativamente a esta operação
 * @return	Nova célula
*/
FileCell* newFileCell(int machineID, int jobID, int operationID, int initialTime, int finalTime)
{
	FileCell* new = (FileCell*)malloc(sizeof(FileCell));
	if (new == NULL) // se não houver memória para alocar
	{
		return NULL;
	}

	new->machineID = machineID;
	new->jobID = jobID;
	new->operationID = operationID;
	new->initialTime = initialTime;
	new->finalTime = finalTime;
	new->next = NULL; // o próximo elemento é associado na função insert

	return new;
}


/**
 * @brief	Inserir célula do plano no início da lista de células
 * @param	head	Lista de células do plano
 * @param	new		Nova célula do plano
 * @return	A lista de células do plano
*/
FileCell* insertFileCell_AtStart(FileCell* head, FileCell* new)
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
 * @brief	Inserir célula ordenada por máquina, na lista de células
 * @param	head	Lista de células
 * @param	new		Nova célula
 * @return	A lista de células atualizada
*/
FileCell* insertFileCell_ByMachine(FileCell* head, FileCell* new)
{
	if (head == NULL)
	{
		head = new; // inserir no início
	}
	else
	{
		FileCell* current = head;
		FileCell* previous = NULL;

		// enquanto que o atual tem o ID da máquina menor que o novo
		while (current != NULL && current->machineID < new->machineID)
		{
			previous = current;
			current = current->next;

		}

		if (previous == NULL)
		{
			new->next = head;
			head = new; // inserir no meio
		}
		else
		{
			previous->next = new;
			new->next = current; // inserir no fim
		}
	}

	return head;
}


/**
 * @brief	Ordenar células por ordem crescente das máquinas
 * @param	head	Lista de células
 * @return	A lista de células ordenada
*/
FileCell* sortFileCells_ByMachine(FileCell* head)
{
	FileCell* current = head;
	FileCell* sorted = NULL;
	FileCell* next = NULL;

	while (current != NULL)
	{
		next = current->next;
		current->next = NULL;
		sorted = insertFileCell_ByMachine(sorted, current);
		current = next;
	}

	return sorted;
}


/**
 * @brief	Obter células de um plano, para depois serem exportadas para um ficheiro
 * @param	plan		Plano atual
 * @return	Células que serão exportadas
*/
FileCell* getCellsToExport(Cell plan[][MAX_TIME])
{
	FileCell* cells = NULL;

	for (int i = 0; i < NUMBER_MACHINES; i++)
	{
		for (int j = 0; j < MAX_TIME; j++)
		{
			if (plan[i][j].jobID == -1)
			{
				continue;
			}

			int initialTime = j;

			// avançar até à última célula seguida da mesma operação
			while (j + 1 < MAX_TIME && plan[i][j + 1].operationID == plan[i][j].operationID)
			{
				j++;
			}

			FileCell* cell = newFileCell(i + 1, plan[i][j].jobID, plan[i][j].operationID, initialTime, j + 1);
			cells = insertFileCell_AtStart(cells, cell);
		}
	}

	return cells;
}


/**
 * @brief	Limpar a lista de células da memória
 * @param	head	Apontador para a lista de células
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool cleanFileCells(FileCell* head[])
{
	if (head == NULL)
	{
		return false;
	}

	FileCell* current;

	while (*head != NULL)
	{
		current = *head;
		*head = (*head)->next;
		free(current);
	}

	return true;
}


/**
 * @brief	Exportar plano para um ficheiro
 * @param	fileName	Nome do ficheiro onde será guardado as células
 * @param	head		Lista de células para exportar
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool exportPlan(char fileName[], FileCell* head)
{
	if (head == NULL)
	{
		return false;
	}

	FILE* file = fopen(fileName, "w");
	if (file == NULL)
	{
		return false;
	}

	FileCell* current = head;
	while (current)
	{
		fprintf(file, "Maquina %d, Trabalho %d - Operacao %d, %d, %d\n", current->machineID, current->jobID, current->operationID, current->initialTime, current->finalTime);
		current = current->next;
	}

	fclose(file);

	return true;
}

#pragma endregion