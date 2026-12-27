/**
 * @brief	Ficheiro com todas as funções relativas às execuções de operações com listas e hash table.
 * @file	executions.c
 * @author	Luís Pereira
 * @date	15/08/2024
*/

#include <stdio.h>
#include <stdlib.h>
#include "data-types.h"
#include "lists.h"
#include "hashing.h"


#pragma region listas

/**
 * @brief	Criar nova execução de operação
 * @param	operationID		Identificador da operação
 * @param	machineID		Identificador da máquina
 * @param	runtime			Unidades de tempo necessárias para a execução da operação
 * @return	Nova execução de operação
*/
Execution* newExecution(int operationID, int machineID, int runtime)
{
	Execution* new = (Execution*)malloc(sizeof(Execution));
	if (new == NULL) // se não houver memória para alocar
	{
		return NULL;
	}

	new->operationID = operationID;
	new->machineID = machineID;
	new->runtime = runtime;
	new->next = NULL; // o próximo elemento é associado na função insert

	return new;
}


/**
 * @brief	Inserir nova execução no início da lista de execuções de operações
 * @param	head	Lista de execuções de operações
 * @param	new		Nova execução
 * @return	A lista de execuções de operações atualizada
*/
Execution* insertExecution_AtStart_AtList(Execution* head, Execution* new)
{
	if (searchExecution_AtList(head, new->operationID, new->machineID)) // não permitir inserir uma nova com o mesmo ID de operação e ID de máquina
	{
		return head;
	}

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
 * @brief	Inserir execução ordenada pelo ID da operação na lista de execuções
 * @param	head	Lista de execuções de operações
 * @param	new		Nova execução
 * @return	A lista de execuções de operações atualizada
*/
Execution* insertExecution_ByOperation_AtList(Execution* head, Execution* new)
{
	if (searchExecution_AtList(head, new->operationID, new->machineID)) // não permitir inserir uma nova com o mesmo ID de operação e ID de máquina
	{
		return head;
	}

	if (head == NULL)
	{
		head = new; // inserir no início
	}
	else
	{
		Execution* current = head;
		Execution* previous = NULL;

		// enquanto que atual tem o ID menor que a nova
		while (current != NULL && current->operationID < new->operationID)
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
 * @brief	Atualizar as unidades de tempo necessárias para a execução de uma operação
 * @param	head			Apontador para a lista de execuções de operações
 * @param	operationID		Identificador da operação
 * @param	machineID		Identificador da máquina
 * @param	runtime			Unidades de tempo
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool updateRuntime_AtList(Execution* head[], int operationID, int machineID, int runtime)
{
	if (head == NULL || runtime < 1)
	{
		return false;
	}

	if (!searchExecution_AtList(*head, operationID, machineID)) // se não existir a execução de operação para remover
	{
		return false;
	}

	Execution* current = *head;

	while (current != NULL)
	{
		if (current->operationID == operationID && current->machineID == machineID)
		{
			current->runtime = runtime;
			return true;
		}
		current = current->next;
	}

	return false;
}


/**
 * @brief	Remover execução de operação pelo identificador da operação
 * @param	head			Apontador para a lista de execuções de operações
 * @param	operationID		Identificador da operação
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool deleteExecution_ByOperation_AtList(Execution* head[], int operationID)
{
	if (head == NULL || *head == NULL)
	{
		return false;
	}

	if (!searchExecution_ByOperation_AtList(*head, operationID)) // se não existir a execução de operação para remover
	{
		return false;
	}

	Execution* current = *head;
	Execution* previous = NULL;

	if (current != NULL && current->operationID == operationID) // se o elemento que será apagado é o primeiro da lista
	{
		*head = current->next;
		free(current);
		return true;
	}

	while (current != NULL && current->operationID != operationID) // procurar o elemento a ser apagado
	{
		previous = current;
		current = current->next;
	}

	if (current == NULL) // se o elemento não foi encontrado
	{
		return false;
	}

	previous->next = current->next; // desassociar o elemento da lista
	free(current);

	return true;
}


/**
 * @brief	Remover execução de operação pelo identificador da máquina
 * @param	head			Apontador para a lista de execuções de operações
 * @param	machineID		Identificador da máquina
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool deleteExecution_ByMachine_AtList(Execution* head[], int machineID)
{
	if (head == NULL)
	{
		return false;
	}

	if (!searchExecution_ByMachine_AtList(*head, machineID)) // se não existir a execução de operação para remover
	{
		return false;
	}

	Execution* current = *head;
	Execution* previous = NULL;

	if (current != NULL && current->machineID == machineID) // se o elemento que será apagado é o primeiro da lista
	{
		*head = current->next;
		free(current);
		return true;
	}

	while (current != NULL && current->machineID != machineID) // procurar o elemento a ser apagado
	{
		previous = current;
		current = current->next;
	}

	if (current == NULL) // se o elemento não foi encontrado
	{
		return false;
	}

	previous->next = current->next; // desassociar o elemento da lista
	free(current);

	return true;
}


/**
 * @brief	Ler lista de execuções de operações a partir do código
 * @return	A lista de execuções de operações
*/
Execution* readExecutions_AtList_Example()
{
	Execution* executions = NULL;
	Execution* execution = NULL;

	// execuções de operações do trabalho 1
	execution = newExecution(1, 1, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(1, 3, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(2, 2, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(2, 4, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(3, 3, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(3, 5, 6);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(4, 4, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(4, 5, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(4, 6, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(4, 7, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(4, 8, 9);
	executions = insertExecution_AtStart_AtList(executions, execution);

	// execuções de operações do trabalho 2
	execution = newExecution(5, 1, 1);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(5, 3, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(5, 5, 7);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(6, 4, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(6, 8, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(7, 4, 1);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(7, 6, 6);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(8, 4, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(8, 7, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(8, 8, 7);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(9, 4, 1);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(9, 6, 2);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(10, 1, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(10, 6, 6);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(10, 8, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(11, 4, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);

	// execuções de operações do trabalho 3
	execution = newExecution(12, 2, 7);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(12, 3, 6);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(12, 8, 8);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(13, 4, 7);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(13, 8, 7);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(14, 3, 7);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(14, 5, 8);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(14, 7, 7);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(15, 4, 7);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(15, 6, 8);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(16, 1, 1);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(16, 2, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);

	// execuções de operações do trabalho 4
	execution = newExecution(17, 1, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(17, 3, 3);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(17, 5, 7);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(18, 2, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(18, 8, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(19, 3, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(19, 4, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(19, 6, 6);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(19, 7, 7);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(20, 5, 3);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(20, 6, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(20, 8, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);

	// execuções de operações do trabalho 5
	execution = newExecution(21, 1, 3);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(22, 2, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(22, 4, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(23, 3, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(23, 8, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(24, 5, 3);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(24, 6, 3);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(24, 8, 3);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(25, 4, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(25, 6, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);

	// execuções de operações do trabalho 6
	execution = newExecution(26, 1, 3);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(26, 2, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(26, 3, 6);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(27, 4, 7);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(27, 5, 8);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(28, 3, 9);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(28, 6, 8);
	executions = insertExecution_AtStart_AtList(executions, execution);

	// execuções de operações do trabalho 7
	execution = newExecution(29, 3, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(29, 5, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(29, 6, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(30, 4, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(30, 7, 6);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(30, 8, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(31, 1, 3);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(31, 3, 3);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(31, 4, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(31, 5, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(32, 4, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(32, 6, 6);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(32, 8, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(33, 1, 3);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(33, 3, 3);
	executions = insertExecution_AtStart_AtList(executions, execution);

	// execuções de operações do trabalho 8
	execution = newExecution(34, 1, 3);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(34, 2, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(34, 6, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(35, 4, 6);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(35, 5, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(35, 8, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(36, 3, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(36, 7, 5);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(37, 4, 4);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(37, 6, 6);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(38, 7, 1);
	executions = insertExecution_AtStart_AtList(executions, execution);
	execution = newExecution(38, 8, 2);
	executions = insertExecution_AtStart_AtList(executions, execution);

	return executions; // 95 execuções de operações
}


/**
 * @brief	Ler lista de execuções de operações de ficheiro binário
 * @param	fileName	Nome do ficheiro para ler a lista
 * @return	A lista de execuções de operações
*/
Execution* readExecutions_AtList_Binary(char fileName[])
{
	FILE* file = NULL;
	if ((file = fopen(fileName, "rb")) == NULL) // erro ao abrir o ficheiro
	{
		return NULL;
	}

	Execution* head = NULL;
	Execution* current = NULL;
	FileExecution currentInFile; // é a mesma estrutura mas sem o campo *next, uma vez que esse campo não é armazenado no ficheiro

	while (fread(&currentInFile, sizeof(FileExecution), 1, file)) // lê todos os registos do ficheiro e guarda na lista
	{
		current = newExecution(currentInFile.operationID, currentInFile.machineID, currentInFile.runtime);
		head = insertExecution_AtStart_AtList(head, current);
	}

	fclose(file);

	return head;
}


/**
 * @brief	Carrega dados das execuções de operações de um ficheiro .csv para uma lista em memória
 * @param	fileName		Nome do ficheiro
 * @return	A lista de execuções de operações
*/
Execution* readExecutions_AtList_Text(char fileName[])
{
	FILE* file = fopen(fileName, "r");
	if (file == NULL)
	{
		return NULL;
	}

	char line[FILE_LINE_SIZE];
	int operationID = 0;
	int machineID = 0;
	int runtime = 0;

	Execution* execution = NULL;
	Execution* executions = NULL;

	while (fgets(line, FILE_LINE_SIZE, file) != NULL)
	{
		if (sscanf(line, "%d;%d;%d", &operationID, &machineID, &runtime) == 3 && runtime > 0) // ignora o cabeçalho do .csv
		{
			execution = newExecution(operationID, machineID, runtime);
			if (execution == NULL)
			{
				fclose(file);
				return NULL;
			}

			executions = insertExecution_AtStart_AtList(executions, execution);
		}
	}

	fclose(file);

	return executions;
}


/**
 * @brief	Armazenar lista de execuções de operações em ficheiro binário
 * @param	fileName	Nome do ficheiro para armazenar a lista
 * @param	head		Lista de execuções de operações
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool writeExecutions_AtList_Binary(char fileName[], Execution* head)
{
	if (head == NULL)
	{
		return false;
	}

	FILE* file = NULL;
	if ((file = fopen(fileName, "wb")) == NULL) // erro ao abrir o ficheiro
	{
		return false;
	}

	Execution* current = head;
	FileExecution currentInFile; // é a mesma estrutura mas sem o campo *next, uma vez que esse campo não é armazenado no ficheiro

	while (current != NULL)
	{
		currentInFile.operationID = current->operationID;
		currentInFile.machineID = current->machineID;
		currentInFile.runtime = current->runtime;

		fwrite(&currentInFile, sizeof(FileExecution), 1, file); // guarda cada registo da lista no ficheiro

		current = current->next;
	}

	fclose(file);

	return true;
}


/**
 * @brief	Armazenar lista de execuções de operações em ficheiro de texto
 * @param	fileName	Nome do ficheiro para armazenar a lista
 * @param	head		Lista de execuções de operações
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool writeExecutions_AtList_Text(char fileName[], Execution* head)
{
	if (head == NULL)
	{
		return false;
	}

	FILE* file = NULL;
	if ((file = fopen(fileName, "w")) == NULL) // erro ao abrir o ficheiro
	{
		return false;
	}

	Execution* current = head;

	fprintf(file, "ID da Operação;ID da Máquina;Tempo de Execução\n"); // escreve o cabeçalho do .csv

	while (current != NULL)
	{
		fprintf(file, "%d;%d;%d\n", current->operationID, current->machineID, current->runtime);
		current = current->next;
	}

	fclose(file);

	return true;
}


/**
 * @brief	Mostrar a lista de execuções de operações na consola
 * @param	head	Lista de execuções de operações
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool displayExecutions_AtList(Execution* head)
{
	if (head == NULL)
	{
		return false;
	}

	Execution* current = head;

	while (current != NULL)
	{
		printf("ID da Operação: %d, ID da Máquina: %d, Tempo de Execução: %d;\n", current->operationID, current->machineID, current->runtime);
		current = current->next;
	}

	return true;
}


/**
 * @brief	Procurar por uma execução na lista de execuções de operações
 * @param	head			Lista de execuções de operações
 * @param	operationID		Identificador da operação
 * @param	machineID		Identificador da máquina
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool searchExecution_AtList(Execution* head, int operationID, int machineID)
{
	if (head == NULL)
	{
		return false;
	}

	Execution* current = head;

	while (current != NULL)
	{
		if (current->operationID == operationID && current->machineID == machineID)
		{
			return true;
		}

		current = current->next;
	}

	return false;
}


/**
 * @brief	Procurar por uma execução através do identificador da operação, na lista de execuções de operações
 * @param	head			Lista de execuções de operações
 * @param	operationID		Identificador da operação
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool searchExecution_ByOperation_AtList(Execution* head, int operationID)
{
	if (head == NULL)
	{
		return false;
	}

	Execution* current = head;

	while (current != NULL)
	{
		if (current->operationID == operationID)
		{
			return true;
		}
		current = current->next;
	}

	return false;
}


/**
 * @brief	Procurar por uma execução através do identificador da máquina, na lista de execuções de operações
 * @param	head			Lista de execuções de operações
 * @param	machineID		Identificador da máquina
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool searchExecution_ByMachine_AtList(Execution* head, int machineID)
{
	if (head == NULL)
	{
		return false;
	}

	Execution* current = head;

	while (current != NULL)
	{
		if (current->machineID == machineID)
		{
			return true;
		}
		current = current->next;
	}

	return false;
}


/**
 * @brief	Ordenar lista de execuções de operações por ordem crescente do identificador da operação
 * @param	head	Lista de execuções de operações
 * @return	A lista de execuções de operações ordenada
*/
Execution* sortExecutions_ByOperation_AtList(Execution* head)
{
	if (head == NULL)
	{
		return NULL;
	}

	Execution* current = head;
	Execution* sorted = NULL;
	Execution* new = NULL;

	while (current != NULL)
	{
		new = newExecution(current->operationID, current->machineID, current->runtime);
		sorted = insertExecution_ByOperation_AtList(sorted, new);
		current = current->next;
	}

	return sorted;
}


/**
 * @brief	Obter uma execução na lista de execuções de operações
 * @param	head			Lista de execuções de operações
 * @param	operationID		Identificador da operação
 * @param	machineID		Identificador da máquina
 * @return	Execução encontrada (ou NULL se não encontrou)
*/
Execution* getExecution_AtList(Execution* head, int operationID, int machineID)
{
	if (head == NULL)
	{
		return NULL;
	}

	Execution* current = head;

	while (current != NULL)
	{
		if (current->operationID == operationID && current->machineID == machineID)
		{
			return current;
		}
		current = current->next;
	}

	return NULL;
}


/**
 * @brief	Obter a última execução de uma lista de execuções de operações
 * @return	Última execução da lista
*/
Execution* getLastExecution_AtList(Execution* head)
{
	if (head == NULL)
	{
		return NULL;
	}

	Execution* current = head;

	while (current->next != NULL) // enquanto o próximo elemento for nulo
	{
		current = current->next;
	}

	return current;
}


/**
 * @brief	Limpar a lista de execuções de operações da memória
 * @param	head	Lista de execuções de operações
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool cleanExecutions_List(Execution* head[])
{
	if (head == NULL)
	{
		return false;
	}

	Execution* current;

	while (*head)
	{
		current = *head;
		*head = (*head)->next;
		free(current);
	}

	return true;
}

#pragma endregion


#pragma region hashing

/**
 * @brief	Criar nó vazio para uma posição da tabela hash das execuções de operações
 * @return	Nó vazio da tabela hash das execuções de operações criado
*/
ExecutionNode* newExecutionNode()
{
	ExecutionNode* node = malloc(sizeof(ExecutionNode));
	if (node == NULL)
	{
		return NULL;
	}

	node->start = NULL;
	node->numberOfExecutions = 0;

	return node;
}


/**
 * @brief	Criar tabela hash das execuções de operações vazia
 * @param	table	Tabela hash das execuções de operações
 * @return	A tabela hash das execuções de operações criada
*/
ExecutionNode** newExecutionsTable_Empty(ExecutionNode* table[])
{
	// inicializar cada posição da tabela hash com um nó vazio
	for (int i = 0; i < HASH_TABLE_SIZE; i++)
	{
		table[i] = newExecutionNode();

		if (table[i] == NULL) // se falhou ao alocar memória, liberta a memória previamente alocada
		{
			for (int j = 0; j < i; j++)
			{
				free(table[j]);
				table[j] = NULL;
			}

			return NULL;
		}
	}

	return table;
}


/**
 * @brief	Gerar hash para adicionar cada execução de operação a uma posição da tabela
 * @param	machineID	Identificador da máquina
 * @return	Valor calculado pela função hash
*/
int generateHash(int machineID)
{
	return abs(machineID - 1) % HASH_TABLE_SIZE; // abs para nunca dar uma posição negativa, fora da tabela
}


/**
 * @brief	Inserir nova execução na tabela hash das execuções de operações, numa determinada posição
 * @param	table	Tabela hash das execuções de operações
 * @param	new		Nova execução
 * @return	A tabela hash das execuções de operações atualizada (ou NULL se não foi possível inserir)
*/
ExecutionNode** insertExecution_AtTable(ExecutionNode* table[], Execution* new)
{
	if (searchExecution_AtTable(table, new->operationID, new->machineID) != NULL) // não permitir inserir uma nova com o mesmo ID de operação e ID de máquina
	{
		return NULL;
	}

	int index = generateHash(new->machineID);

	if (table[index] == NULL) // se ainda não foram carregados dados, a posição não existe
	{
		table[index] = newExecutionNode();
		if (table[index] == NULL)
		{
			return NULL;
		}
	}

	table[index]->start = insertExecution_AtStart_AtList(table[index]->start, new);
	table[index]->numberOfExecutions++;

	return table;
}


/**
 * @brief	Atualizar as unidades de tempo necessárias para a execução de uma operação na tabela hash
 * @param	table			Tabela hash das execuções de operações
 * @param	operationID		Identificador da operação
 * @param	machineID		Identificador da máquina
 * @param	runtime			Unidades de tempo
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool updateRuntime_ByOperation_AtTable(ExecutionNode* table[], int operationID, int machineID, int runtime)
{
	int index = generateHash(machineID);

	if (table == NULL || table[index] == NULL)
	{
		return false;
	}

	return updateRuntime_AtList(&table[index]->start, operationID, machineID, runtime);
}


/**
 * @brief	Remover todas as execuções de operações pelo identificador da operação na tabela hash
 * @param	table			Tabela hash das execuções de operações
 * @param	operationID		Identificador da operação
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool deleteExecutions_ByOperation_AtTable(ExecutionNode* table[], int operationID)
{
	if (table == NULL)
	{
		return false;
	}

	bool deletedAny = false;

	for (int i = 0; i < HASH_TABLE_SIZE; i++) // percorre todas as posições da tabela
	{
		if (table[i] == NULL || table[i]->start == NULL)
		{
			continue; // se a posição da tabela estiver vazia, passa para a próxima
		}

		bool deleted;

		do
		{
			// enquanto que remover, significa que ainda existem operações e portanto continuará a remover, até remover todas
			// apagar execuções de operações associadas à operação na lista
			deleted = deleteExecution_ByOperation_AtList(&table[i]->start, operationID);

			if (deleted)
			{
				table[i]->numberOfExecutions--;
				deletedAny = true;
			}
		} while (deleted);
	}

	return deletedAny;
}


/**
 * @brief	Remover todas as execuções de operações pelo identificador da máquina na tabela hash
 * @param	table			Tabela hash das execuções de operações
 * @param	machineID		Identificador da máquina
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool deleteExecutions_ByMachine_AtTable(ExecutionNode* table[], int machineID)
{
	if (table == NULL)
	{
		return false;
	}

	bool deletedAny = false;

	for (int i = 0; i < HASH_TABLE_SIZE; i++) // percorre todas as posições da tabela
	{
		if (table[i] == NULL || table[i]->start == NULL)
		{
			continue; // se a posição da tabela estiver vazia, passa para a próxima
		}

		bool deleted;

		do
		{
			// enquanto que remover, significa que ainda existem operações e portanto continuará a remover, até remover todas
			// apagar execuções de operações associadas à máquina na lista
			deleted = deleteExecution_ByMachine_AtList(&table[i]->start, machineID);

			if (deleted)
			{
				table[i]->numberOfExecutions--;
				deletedAny = true;
			}
		} while (deleted);
	}

	return deletedAny;
}


/**
 * @brief	Ler tabela hash de execuções de operações a partir do código
 * @param	table	Tabela hash das execuções de operações
 * @return	A tabela hash de execuções de operações
*/
ExecutionNode** readExecutions_AtTable_Example(ExecutionNode* table[])
{
	// iniciar tabela hash vazia
	if (newExecutionsTable_Empty(table) == NULL)
	{
		return NULL;
	}

	Execution* execution = NULL;

	// execuções de operações do trabalho 1
	execution = newExecution(1, 1, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(1, 3, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(2, 2, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(2, 4, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(3, 3, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(3, 5, 6);
	insertExecution_AtTable(table, execution);
	execution = newExecution(4, 4, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(4, 5, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(4, 6, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(4, 7, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(4, 8, 9);
	insertExecution_AtTable(table, execution);

	// execuções de operações do trabalho 2
	execution = newExecution(5, 1, 1);
	insertExecution_AtTable(table, execution);
	execution = newExecution(5, 3, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(5, 5, 7);
	insertExecution_AtTable(table, execution);
	execution = newExecution(6, 4, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(6, 8, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(7, 4, 1);
	insertExecution_AtTable(table, execution);
	execution = newExecution(7, 6, 6);
	insertExecution_AtTable(table, execution);
	execution = newExecution(8, 4, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(8, 7, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(8, 8, 7);
	insertExecution_AtTable(table, execution);
	execution = newExecution(9, 4, 1);
	insertExecution_AtTable(table, execution);
	execution = newExecution(9, 6, 2);
	insertExecution_AtTable(table, execution);
	execution = newExecution(10, 1, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(10, 6, 6);
	insertExecution_AtTable(table, execution);
	execution = newExecution(10, 8, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(11, 4, 4);
	insertExecution_AtTable(table, execution);

	// execuções de operações do trabalho 3
	execution = newExecution(12, 2, 7);
	insertExecution_AtTable(table, execution);
	execution = newExecution(12, 3, 6);
	insertExecution_AtTable(table, execution);
	execution = newExecution(12, 8, 8);
	insertExecution_AtTable(table, execution);
	execution = newExecution(13, 4, 7);
	insertExecution_AtTable(table, execution);
	execution = newExecution(13, 8, 7);
	insertExecution_AtTable(table, execution);
	execution = newExecution(14, 3, 7);
	insertExecution_AtTable(table, execution);
	execution = newExecution(14, 5, 8);
	insertExecution_AtTable(table, execution);
	execution = newExecution(14, 7, 7);
	insertExecution_AtTable(table, execution);
	execution = newExecution(15, 4, 7);
	insertExecution_AtTable(table, execution);
	execution = newExecution(15, 6, 8);
	insertExecution_AtTable(table, execution);
	execution = newExecution(16, 1, 1);
	insertExecution_AtTable(table, execution);
	execution = newExecution(16, 2, 4);
	insertExecution_AtTable(table, execution);

	// execuções de operações do trabalho 4
	execution = newExecution(17, 1, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(17, 3, 3);
	insertExecution_AtTable(table, execution);
	execution = newExecution(17, 5, 7);
	insertExecution_AtTable(table, execution);
	execution = newExecution(18, 2, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(18, 8, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(19, 3, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(19, 4, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(19, 6, 6);
	insertExecution_AtTable(table, execution);
	execution = newExecution(19, 7, 7);
	insertExecution_AtTable(table, execution);
	execution = newExecution(20, 5, 3);
	insertExecution_AtTable(table, execution);
	execution = newExecution(20, 6, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(20, 8, 5);
	insertExecution_AtTable(table, execution);

	// execuções de operações do trabalho 5
	execution = newExecution(21, 1, 3);
	insertExecution_AtTable(table, execution);
	execution = newExecution(22, 2, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(22, 4, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(23, 3, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(23, 8, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(24, 5, 3);
	insertExecution_AtTable(table, execution);
	execution = newExecution(24, 6, 3);
	insertExecution_AtTable(table, execution);
	execution = newExecution(24, 8, 3);
	insertExecution_AtTable(table, execution);
	execution = newExecution(25, 4, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(25, 6, 4);
	insertExecution_AtTable(table, execution);

	// execuções de operações do trabalho 6
	execution = newExecution(26, 1, 3);
	insertExecution_AtTable(table, execution);
	execution = newExecution(26, 2, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(26, 3, 6);
	insertExecution_AtTable(table, execution);
	execution = newExecution(27, 4, 7);
	insertExecution_AtTable(table, execution);
	execution = newExecution(27, 5, 8);
	insertExecution_AtTable(table, execution);
	execution = newExecution(28, 3, 9);
	insertExecution_AtTable(table, execution);
	execution = newExecution(28, 6, 8);
	insertExecution_AtTable(table, execution);

	// execuções de operações do trabalho 7
	execution = newExecution(29, 3, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(29, 5, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(29, 6, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(30, 4, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(30, 7, 6);
	insertExecution_AtTable(table, execution);
	execution = newExecution(30, 8, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(31, 1, 3);
	insertExecution_AtTable(table, execution);
	execution = newExecution(31, 3, 3);
	insertExecution_AtTable(table, execution);
	execution = newExecution(31, 4, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(31, 5, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(32, 4, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(32, 6, 6);
	insertExecution_AtTable(table, execution);
	execution = newExecution(32, 8, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(33, 1, 3);
	insertExecution_AtTable(table, execution);
	execution = newExecution(33, 3, 3);
	insertExecution_AtTable(table, execution);

	// execuções de operações do trabalho 8
	execution = newExecution(34, 1, 3);
	insertExecution_AtTable(table, execution);
	execution = newExecution(34, 2, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(34, 6, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(35, 4, 6);
	insertExecution_AtTable(table, execution);
	execution = newExecution(35, 5, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(35, 8, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(36, 3, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(36, 7, 5);
	insertExecution_AtTable(table, execution);
	execution = newExecution(37, 4, 4);
	insertExecution_AtTable(table, execution);
	execution = newExecution(37, 6, 6);
	insertExecution_AtTable(table, execution);
	execution = newExecution(38, 7, 1);
	insertExecution_AtTable(table, execution);
	execution = newExecution(38, 8, 2);
	insertExecution_AtTable(table, execution);

	return table; // 95 execuções de operações
}


/**
 * @brief	Ler de ficheiro binário, os registos de todas as execuções de operações para a tabela hash
 * @param	fileName	Nome do ficheiro para ler a lista
 * @param	table		Tabela hash de execuções de operações
 * @return	A tabela hash de execuções de operações
*/
ExecutionNode** readExecutions_AtTable_Binary(char fileName[], ExecutionNode* table[])
{
	// iniciar tabela hash vazia
	if (newExecutionsTable_Empty(table) == NULL)
	{
		return NULL;
	}

	Execution* list = readExecutions_AtList_Binary(fileName);
	Execution* current = list;

	while (current != NULL) // enquanto que houver dados na lista, guarda-os na tabela
	{
		Execution* execution = newExecution(current->operationID, current->machineID, current->runtime);
		if (execution == NULL)
		{
			cleanExecutions_List(&list);
			return NULL;
		}

		insertExecution_AtTable(table, execution);

		current = current->next;
	}

	cleanExecutions_List(&list);

	return table;
}


/**
 * @brief Carregar dados das execuções de operações um ficheiro .csv para uma tabela hash em memória
 * @param	fileName	Nome do ficheiro
 * @param	table		Tabela hash de execuções de operações
 * @return	A tabela hash de execuções de operações do ficheiro .csv
*/
ExecutionNode** readExecutions_AtTable_Text(char fileName[], ExecutionNode* table[])
{
	// iniciar tabela hash vazia
	if (newExecutionsTable_Empty(table) == NULL)
	{
		return NULL;
	}

	FILE* file = fopen(fileName, "r");
	if (file == NULL)
	{
		return NULL;
	}

	char line[FILE_LINE_SIZE];
	int operationID = 0;
	int machineID = 0;
	int runtime = 0;

	Execution* execution = NULL;

	while (fgets(line, FILE_LINE_SIZE, file) != NULL)
	{
		if (sscanf(line, "%d;%d;%d", &operationID, &machineID, &runtime) == 3 && runtime > 0) // ignora o cabeçalho do .csv
		{
			execution = newExecution(operationID, machineID, runtime);
			if (execution == NULL)
			{
				fclose(file);
				return NULL;
			}

			if (insertExecution_AtTable(table, execution) == NULL)
			{
				free(execution); // linha repetida no ficheiro
			}
		}
	}

	fclose(file);

	return table;
}


/**
 * @brief	Armazenar os registos de todas as listas de execuções de operações na tabela hash, em ficheiro binário
 * @param	fileName	Nome do ficheiro para armazenar os registos
 * @param	table		Tabela hash de execuções de operações
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool writeExecutions_AtTable_Binary(char fileName[], ExecutionNode* table[])
{
	if (table == NULL)
	{
		return false;
	}

	FILE* file = NULL;
	if ((file = fopen(fileName, "wb")) == NULL) // erro ao abrir o ficheiro
	{
		return false;
	}

	for (int i = 0; i < HASH_TABLE_SIZE; i++)
	{
		Execution* current = table[i] != NULL ? table[i]->start : NULL;
		FileExecution currentInFile; // é a mesma estrutura mas sem o campo *next, uma vez que esse campo não é armazenado no ficheiro

		while (current != NULL)
		{
			currentInFile.operationID = current->operationID;
			currentInFile.machineID = current->machineID;
			currentInFile.runtime = current->runtime;
			fwrite(&currentInFile, sizeof(FileExecution), 1, file); // guarda cada registo da lista no ficheiro

			current = current->next;
		}
	}

	fclose(file);

	return true;
}


/**
 * @brief	Armazenar os registos de todas as listas de execuções de operações na tabela hash, em ficheiro .csv
 * @param	fileName	Nome do ficheiro para armazenar os registos
 * @param	table		Tabela hash das execuções de operações
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool writeExecutions_AtTable_Text(char fileName[], ExecutionNode* table[])
{
	if (table == NULL)
	{
		return false;
	}

	FILE* file = NULL;
	if ((file = fopen(fileName, "w")) == NULL) // erro ao abrir o ficheiro
	{
		return false;
	}

	fprintf(file, "ID da Operação;ID da Máquina;Tempo de Execução\n"); // escreve o cabeçalho do .csv

	for (int i = 0; i < HASH_TABLE_SIZE; i++)
	{
		Execution* current = table[i] != NULL ? table[i]->start : NULL;

		while (current != NULL)
		{
			fprintf(file, "%d;%d;%d\n", current->operationID, current->machineID, current->runtime);
			current = current->next;
		}
	}

	fclose(file);

	return true;
}


/**
 * @brief	Mostrar a tabela hash com as listas de execuções de operações na consola
 * @param	table	Tabela hash das execuções de operações
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool displayExecutions_AtTable(ExecutionNode* table[])
{
	if (table == NULL)
	{
		return false;
	}

	bool hasData = false;

	for (int i = 0; i < HASH_TABLE_SIZE; i++)
	{
		if (table[i] != NULL && table[i]->start != NULL)
		{
			hasData = true;
			printf("Lista %d - Número de elementos: %d\n", i + 1, table[i]->numberOfExecutions);
			displayExecutions_AtList(table[i]->start);
		}
	}

	return hasData;
}


/**
 * @brief	Procurar por uma execução na tabela hash
 * @param	table			Tabela hash das execuções de operações
 * @param	operationID		Identificador da operação
 * @param	machineID		Identificador da máquina
 * @return	Execução encontrada ou retorna nulo se não encontrar
*/
Execution* searchExecution_AtTable(ExecutionNode* table[], int operationID, int machineID)
{
	int index = generateHash(machineID);

	if (table == NULL || table[index] == NULL)
	{
		return NULL;
	}

	return getExecution_AtList(table[index]->start, operationID, machineID);
}


/**
 * @brief	Obter uma lista com uma cópia de todas as execuções de operações da tabela hash
 * @param	table	Tabela hash das execuções de operações
 * @return	A lista de execuções de operações
*/
Execution* getExecutions_AtTable(ExecutionNode* table[])
{
	Execution* executions = NULL;

	if (table == NULL)
	{
		return NULL;
	}

	for (int i = 0; i < HASH_TABLE_SIZE; i++)
	{
		Execution* current = table[i] != NULL ? table[i]->start : NULL;

		while (current != NULL)
		{
			executions = insertExecution_AtStart_AtList(executions, newExecution(current->operationID, current->machineID, current->runtime));
			current = current->next;
		}
	}

	return executions;
}


/**
 * @brief	Limpar a tabela hash de execuções de operações da memória
 * @param	table	Lista de execuções de operações
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool cleanExecutions_Table(ExecutionNode* table[])
{
	if (table == NULL)
	{
		return false;
	}

	for (int i = 0; i < HASH_TABLE_SIZE; i++)
	{
		if (table[i] == NULL)
		{
			continue; // se uma posição da tabela estiver vazia, passa para a próxima
		}

		cleanExecutions_List(&table[i]->start);
		free(table[i]);
		table[i] = NULL;
	}

	return true;
}

#pragma endregion