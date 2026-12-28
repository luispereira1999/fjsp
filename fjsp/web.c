/**
 * @brief	Ficheiro com todas as funções que a interface web chama. O código em C é compilado para WebAssembly e corre no browser.
 *			Não faz parte da aplicação de consola (main.c), por isso não está incluído no projeto do Visual Studio
 * @file	web.c
 * @author	Luís Pereira
 * @date	27/12/2026
*/

#include <stdio.h>
#include <stdlib.h>
#include <emscripten.h>
#include "data-types.h"
#include "lists.h"
#include "hashing.h"


// dados em memória, que se mantêm entre as chamadas da interface
Job* jobs = NULL;
Machine* machines = NULL;
Operation* operations = NULL;
ExecutionNode* executionsTable[HASH_TABLE_SIZE] = { NULL };
Cell plan[NUMBER_MACHINES][MAX_TIME];


#pragma region dados

/**
 * @brief	Carregar todos os dados de uma pasta com ficheiros .csv
 * @param	folder	Nome da pasta
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
EMSCRIPTEN_KEEPALIVE bool loadData_Web(const char* folder)
{
	char fileName[FILE_LINE_SIZE];

	cleanJobs(&jobs);
	cleanMachines(&machines);
	cleanOperations(&operations);
	cleanExecutions_Table(executionsTable);

	snprintf(fileName, FILE_LINE_SIZE, "%s/jobs.csv", folder);
	jobs = readJobs_Text(fileName);
	snprintf(fileName, FILE_LINE_SIZE, "%s/machines.csv", folder);
	machines = readMachines_Text(fileName);
	snprintf(fileName, FILE_LINE_SIZE, "%s/operations.csv", folder);
	operations = readOperations_Text(fileName);
	snprintf(fileName, FILE_LINE_SIZE, "%s/executions.csv", folder);
	readExecutions_AtTable_Text(fileName, executionsTable);

	return jobs != NULL && machines != NULL;
}


/**
 * @brief	Guardar todos os dados numa pasta com ficheiros .csv, de onde a interface os lê
 * @param	folder	Nome da pasta
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
EMSCRIPTEN_KEEPALIVE bool saveData_Web(const char* folder)
{
	char fileName[FILE_LINE_SIZE];

	snprintf(fileName, FILE_LINE_SIZE, "%s/jobs.csv", folder);
	bool saved = writeJobs_Text(fileName, jobs);
	snprintf(fileName, FILE_LINE_SIZE, "%s/machines.csv", folder);
	saved = writeMachines_Text(fileName, machines) && saved;
	snprintf(fileName, FILE_LINE_SIZE, "%s/operations.csv", folder);
	saved = writeOperations_Text(fileName, operations) && saved;
	snprintf(fileName, FILE_LINE_SIZE, "%s/executions.csv", folder);
	saved = writeExecutions_AtTable_Text(fileName, executionsTable) && saved;

	return saved;
}

#pragma endregion


#pragma region plano de produção

/**
 * @brief	Criar o plano de produção e exportá-lo para um ficheiro .csv
 * @param	fileName		Nome do ficheiro
 * @param	proposal		Proposta de escalonamento
 * @param	attempts		Quantidade máxima de tentativas para melhorar o plano
 * @param	jobsOrder		Identificadores dos trabalhos, pela ordem escolhida na interface
 * @param	numberOfJobs	Quantidade de identificadores
 * @return	Tempo total do plano (0 se não existirem operações para planear ou -1 se não couber nos limites do plano)
*/
EMSCRIPTEN_KEEPALIVE int createPlan_Web(char fileName[], int proposal, int attempts, const int jobsOrder[], int numberOfJobs)
{
	Execution* executions = getExecutions_AtTable(executionsTable);
	int time = createPlan(plan, jobs, operations, executions, proposal, attempts, jobsOrder, numberOfJobs);
	cleanExecutions_List(&executions);

	FileCell* cells = getCellsToExport(plan);
	cells = sortFileCells_ByMachine(cells);
	exportPlan(fileName, cells);
	cleanFileCells(&cells);

	return time;
}


/**
 * @brief	Obter o mínimo teórico de tempo para completar todos os trabalhos
 * @return	Quantidade de tempo
*/
EMSCRIPTEN_KEEPALIVE int getMinTime_Web()
{
	Execution* executions = getExecutions_AtTable(executionsTable);
	int time = getMinTime_ToCompleteAllJobs(jobs, operations, executions, countMachines(machines));
	cleanExecutions_List(&executions);

	return time;
}

#pragma endregion


#pragma region máquinas

/**
 * @brief	Inserir uma máquina
 * @param	name	Nome da máquina
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
EMSCRIPTEN_KEEPALIVE bool insertMachine_Web(const char* name)
{
	Machine* machine = newMachine(machines, name);
	if (machine == NULL)
	{
		return false;
	}

	machines = insertMachine_AtStart(machines, machine);

	return true;
}


/**
 * @brief	Atualizar o nome de uma máquina
 * @param	id		Identificador da máquina
 * @param	name	Novo nome da máquina
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
EMSCRIPTEN_KEEPALIVE bool updateMachine_Web(int id, const char* name)
{
	return updateMachine(&machines, id, name);
}


/**
 * @brief	Remover uma máquina e as execuções de operações associadas
 * @param	id	Identificador da máquina
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
EMSCRIPTEN_KEEPALIVE bool deleteMachine_Web(int id)
{
	deleteExecutions_ByMachine_AtTable(executionsTable, id);

	return deleteMachine(&machines, id);
}

#pragma endregion


#pragma region trabalhos

/**
 * @brief	Inserir um trabalho
 * @param	name	Nome do trabalho
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
EMSCRIPTEN_KEEPALIVE bool insertJob_Web(const char* name)
{
	Job* job = newJob(jobs, name);
	if (job == NULL)
	{
		return false;
	}

	jobs = insertJob_AtStart(jobs, job);

	return true;
}


/**
 * @brief	Atualizar o nome de um trabalho
 * @param	id		Identificador do trabalho
 * @param	name	Novo nome do trabalho
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
EMSCRIPTEN_KEEPALIVE bool updateJob_Web(int id, const char* name)
{
	return updateJob(&jobs, id, name);
}


/**
 * @brief	Remover um trabalho, as operações do trabalho e as execuções dessas operações
 * @param	id	Identificador do trabalho
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
EMSCRIPTEN_KEEPALIVE bool deleteJob_Web(int id)
{
	int operationID = deleteOperation_ByJob(&operations, id);

	while (operationID != -1)
	{
		deleteExecutions_ByOperation_AtTable(executionsTable, operationID);
		operationID = deleteOperation_ByJob(&operations, id);
	}

	return deleteJob(&jobs, id);
}

#pragma endregion


#pragma region operações

/**
 * @brief	Inserir uma operação no fim de um trabalho
 * @param	jobID	Identificador do trabalho
 * @param	name	Nome da operação
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
EMSCRIPTEN_KEEPALIVE bool insertOperation_Web(int jobID, const char* name)
{
	if (!searchJob(jobs, jobID))
	{
		return false;
	}

	Operation* operation = newOperation(operations, jobID, getNextPosition_OfJob(operations, jobID), name);
	if (operation == NULL)
	{
		return false;
	}

	operations = insertOperation_AtStart(operations, operation);

	return true;
}


/**
 * @brief	Atualizar o nome de uma operação
 * @param	id		Identificador da operação
 * @param	name	Novo nome da operação
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
EMSCRIPTEN_KEEPALIVE bool updateOperation_Web(int id, const char* name)
{
	return updateOperation_Name(&operations, id, name);
}


/**
 * @brief	Trocar a ordem de duas operações do mesmo trabalho
 * @param	jobID			Identificador do trabalho
 * @param	xOperationID	Identificador de uma operação qualquer X
 * @param	yOperationID	Identificador de uma operação qualquer Y
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
EMSCRIPTEN_KEEPALIVE bool updateOperation_Position_Web(int jobID, int xOperationID, int yOperationID)
{
	return updateOperation_Position(&operations, jobID, xOperationID, yOperationID);
}


/**
 * @brief	Remover uma operação e as execuções associadas
 * @param	operationID	Identificador da operação
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
EMSCRIPTEN_KEEPALIVE bool deleteOperation_Web(int operationID)
{
	deleteExecutions_ByOperation_AtTable(executionsTable, operationID);

	return deleteOperation(&operations, operationID);
}


/**
 * @brief	Definir o tempo que uma máquina demora a fazer uma operação
 * @param	operationID		Identificador da operação
 * @param	machineID		Identificador da máquina
 * @param	runtime			Unidades de tempo (0 se a máquina não consegue fazer a operação)
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
EMSCRIPTEN_KEEPALIVE bool setRuntime_Web(int operationID, int machineID, int runtime)
{
	if (runtime < 1)
	{
		return deleteExecution_AtTable(executionsTable, operationID, machineID);
	}

	if (searchExecution_AtTable(executionsTable, operationID, machineID) != NULL)
	{
		return updateRuntime_ByOperation_AtTable(executionsTable, operationID, machineID, runtime);
	}

	if (!searchOperation(operations, operationID) || !searchMachine(machines, machineID))
	{
		return false;
	}

	Execution* execution = newExecution(operationID, machineID, runtime);
	if (execution == NULL)
	{
		return false;
	}

	return insertExecution_AtTable(executionsTable, execution) != NULL;
}

#pragma endregion
