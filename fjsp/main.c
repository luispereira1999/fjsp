/**
 * @brief	Ficheiro principal da aplicação, com menu e chamada de funções.
 * @file	main.c
 * @author	Luís Pereira
 * @date	15/08/2024
 *
 * -------------------
 *
 * Flexible Job Shop Problem - Solução de escalonamento para minimizar o tempo necessário
 * na produção de um determinado produto numa fábrica, que envolve várias operações e
 * a utilização de várias máquinas e seus colaboradores.
 * @see https://github.com/luispereira1999/fjsp
*/

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "data-types.h"
#include "lists.h"
#include "hashing.h"
#include "utils.h"


/**
* @brief	Função principal do programa
* @return	Resultado do programa na linha de comandos
*/
int main()
{
	setlocale(LC_ALL, "Portuguese"); // permitir caracteres especiais (portugueses)

	// listas
	Job* jobs = NULL;
	Machine* machines = NULL;
	Operation* operations = NULL;

	// tabela hash das execuções
	// { NULL } - todos os elementos (ponteiros) da tabela são NULL
	ExecutionNode* executionsTable[HASH_TABLE_SIZE] = { NULL };

	// matriz do plano de produção
	Cell plan[NUMBER_MACHINES][MAX_TIME];
	startPlan(plan, -1, -1, -1);

	int menuOption = 0;

	do
	{
		// menu 
		printf("--------------------------------------\n\n");
		printf("   M E N U\n\n");
		printf("   Flexible Job Shop Problem\n");
		printf("   1 -> Carregar dados de exemplo\n");
		printf("   2 -> Carregar dados\n");
		printf("   3 -> Mostrar todos os dados\n");
		printf("   4 -> Remover todos os dados\n");
		printf("   5 -> Proposta de escalonamento\n");
		printf("   6 -> Inserir uma máquina\n");
		printf("   7 -> Atualizar nome de uma máquina\n");
		printf("   8 -> Remover uma máquina\n");
		printf("   9 -> Inserir uma tarefa\n");
		printf("   10 -> Atualizar nome de uma tarefa\n");
		printf("   11 -> Remover uma tarefa\n");
		printf("   12 -> Inserir uma operação\n");
		printf("   13 -> Atualizar nome de uma operação\n");
		printf("   14 -> Atualizar tempo de uma execução de operação\n");
		printf("   15 -> Trocar ordem de 2 operações\n");
		printf("   16 -> Remover uma operação\n");
		printf("   17 -> Guardar dados\n");
		printf("   18 -> Sobre\n");
		printf("   0 -> Sair\n\n");
		printf("   © Luís Pereira | 2022\n\n");
		printf("--------------------------------------\n");
		printf("Escolha uma das opções acima: ");

		if (!readNumber(&menuOption)) // se não introduzir um número
		{
			printf("\n");
			printf("Opção inválida, tente novamente.\n");
		}
		else
		{
			printf("\n");

			switch (menuOption)
			{
			case 1:
#pragma region opção 1: carregar dados de exemplo
				printf("-> Opção 1. Carregar dados de exemplo\n");

				// definir listas como NULL para limpar os dados
				cleanJobs(&jobs);
				cleanMachines(&machines);
				cleanOperations(&operations);
				cleanExecutions_Table(executionsTable);
				startPlan(plan, -1, -1, -1);

				// carregar listas em memória a partir de dados em código
				jobs = readJobs_Example();
				machines = readMachines_Example();
				operations = readOperations_Example();

				// carregar tabela hash em memória a partir de dados em código
				readExecutions_AtTable_Example(executionsTable);

				printf("Dados carregados em memória com sucesso!\n");
#pragma endregion
				break;

			case 2:
#pragma region opção 2: carregar dados
				printf("-> Opção 2. Carregar dados\n");

				// definir listas como NULL para limpar os dados
				cleanJobs(&jobs);
				cleanMachines(&machines);
				cleanOperations(&operations);
				cleanExecutions_Table(executionsTable);
				startPlan(plan, -1, -1, -1);

				// carregar listas em memória a partir de ficheiros .csv
				jobs = readJobs_Text(JOBS_FILENAME_TEXT);
				machines = readMachines_Text(MACHINES_FILENAME_TEXT);
				operations = readOperations_Text(OPERATIONS_FILENAME_TEXT);

				// carregar tabela hash em memória a partir de um ficheiro .csv
				readExecutions_AtTable_Text(EXECUTIONS_FILENAME_TEXT, executionsTable);

				// carregar listas em memória a partir de ficheiros binários
				//jobs = readJobs_Binary(JOBS_FILENAME_BINARY);
				//machines = readMachines_Binary(MACHINES_FILENAME_BINARY);
				//operations = readOperations_Binary(OPERATIONS_FILENAME_BINARY);

				// carregar tabela hash em memória a partir de um ficheiro binário
				//readExecutions_AtTable_Binary(EXECUTIONS_FILENAME_BINARY, executionsTable);

				if (jobs == NULL && machines == NULL && operations == NULL)
				{
					printf("Não existem dados para carregar.\n");
					break;
				}

				printf("Dados carregados com sucesso!\n");
#pragma endregion
				break;

			case 3:
#pragma region opção 3: Mostrar todos os dados
				printf("-> Opção 3. Mostrar todos os dados\n");

				// mostrar dados na consola
				printf("Máquinas:\n");
				if (!displayMachines(machines))
				{
					printf("Não existem máquinas.\n");
				}

				printf("Tarefas:\n");
				if (!displayJobs(jobs))
				{
					printf("Não existem tarefas.\n");
				}

				printf("Operações:\n");
				if (!displayOperations(operations))
				{
					printf("Não existem operações.\n");
				}

				printf("Execuções de Operações:\n");
				if (!displayExecutions_AtTable(executionsTable))
				{
					printf("Não existem execuções de operações.\n");
				}

				printf("Plano de escalonamento:\n");
				if (!displayPlan(plan))
				{
					printf("Não existe um plano de escalonamento.\n");
				}
#pragma endregion
				break;

			case 4:
#pragma region opção 4: Remover todos os dados
				printf("-> Opção 4. Remover todos os dados\n");

				// definir listas como NULL para limpar os dados
				cleanJobs(&jobs);
				cleanMachines(&machines);
				cleanOperations(&operations);
				cleanExecutions_Table(executionsTable);
				startPlan(plan, -1, -1, -1);

				printf("Dados removidos com sucesso!\n");
#pragma endregion
				break;

			case 5:
#pragma region opção 5: proposta de escalonamento
				printf("-> Opção 5. Proposta de escalonamento\n");

				// obter todos os dados das execuções numa lista
				Execution* executions = getExecutions_AtTable(executionsTable);

				// criar os planos das quatro propostas noutra matriz, para comparar os tempos sem perder o plano atual
				Cell proposalPlan[NUMBER_MACHINES][MAX_TIME];
				const char* proposalNames[] = { "Produto a produto", "Sempre a mais rápida", "Primeiro os demorados", "Por tentativas" };
				int proposalTime = 0;
				int numberOfPlans = 0;

				printf("Planos:\n");
				for (int i = PROPOSAL_BY_JOB; i <= PROPOSAL_IMPROVED; i++)
				{
					proposalTime = createPlan(proposalPlan, jobs, operations, executions, i, MAX_ATTEMPTS, NULL, 0);
					if (proposalTime == 0) // se não houver operações para planear
					{
						break;
					}

					if (proposalTime == -1)
					{
						printf("%d -> %s: não cabe no plano\n", i, proposalNames[i - 1]);
						continue;
					}

					printf("%d -> %s: %d horas\n", i, proposalNames[i - 1], proposalTime);
					numberOfPlans++;
				}

				if (proposalTime == 0)
				{
					printf("Não existem dados para criar um plano.\n");
					cleanExecutions_List(&executions);
					break;
				}

				if (numberOfPlans == 0)
				{
					printf("O plano não cabe em %d unidades de tempo e %d máquinas.\n", MAX_TIME, NUMBER_MACHINES);
					cleanExecutions_List(&executions);
					break;
				}

				int proposalToExport;
				printf("Escolha o plano a guardar: ");
				readNumber(&proposalToExport);

				if (proposalToExport < PROPOSAL_BY_JOB || proposalToExport > PROPOSAL_IMPROVED)
				{
					printf("Esse plano não existe. Nenhum plano foi guardado.\n");
					cleanExecutions_List(&executions);
					break;
				}

				// criar o plano de produção escolhido
				int fullTime = createPlan(plan, jobs, operations, executions, proposalToExport, MAX_ATTEMPTS, NULL, 0);
				int minTime = getMinTime_ToCompleteAllJobs(jobs, operations, executions, countMachines(machines));
				cleanExecutions_List(&executions);

				if (fullTime == -1)
				{
					printf("O plano não cabe em %d unidades de tempo e %d máquinas.\n", MAX_TIME, NUMBER_MACHINES);
					break;
				}

				displayPlan(plan);
				printf("Tempo total do plano: %d (mínimo teórico: %d)\n", fullTime, minTime);

				// obter as células do plano, ordenadas por máquina
				FileCell* cells = getCellsToExport(plan);
				cells = sortFileCells_ByMachine(cells);

				// exportar plano para ficheiro .csv
				bool exported = exportPlan(PLAN_FILENAME_TEXT, cells);
				cleanFileCells(&cells);

				if (!exported)
				{
					printf("Não foi possível exportar o plano.\n");
					break;
				}

				printf("Plano escalonado e exportado com sucesso!\n");
#pragma endregion
				break;

			case 6:
#pragma region opção 6: inserir uma máquina
				printf("-> Opção 6. Inserir uma máquina\n");

				printf("Máquinas:\n");
				if (!displayMachines(machines))
				{
					printf("Não existem máquinas.\n");
				}

				char newMachineName[NAME_SIZE];
				printf("Introduza o nome da nova máquina: ");
				fgets(newMachineName, sizeof(newMachineName), stdin);

				removeNewLine(newMachineName); // remover a nova linha do final da string

				Machine* machine = newMachine(machines, newMachineName);
				if (machine == NULL)
				{
					printf("Não foi possível adicionar a máquina.\n");
					break;
				}

				machines = insertMachine_AtStart(machines, machine);
				printf("Máquina adicionada com sucesso!\n");
#pragma endregion
				break;

			case 7:
#pragma region opção 7: atualizar nome de uma máquina
				printf("-> Opção 7. Atualizar nome de uma máquina\n");

				printf("Máquinas:\n");
				if (!displayMachines(machines))
				{
					printf("Não existem máquinas.\n");
					break;
				}

				int machineIdToUpdate;
				printf("Introduza o ID da máquina a ser atualizada: ");
				readNumber(&machineIdToUpdate);

				char updatedMachineName[NAME_SIZE];
				printf("Introduza o novo nome da máquina: ");
				fgets(updatedMachineName, sizeof(updatedMachineName), stdin);

				removeNewLine(updatedMachineName);

				if (!updateMachine(&machines, machineIdToUpdate, updatedMachineName))
				{
					printf("Não foi possível atualizar a máquina.\n");
					break;
				}

				printf("Máquina atualizada com sucesso!\n");
#pragma endregion
				break;

			case 8:
#pragma region opção 8: remover uma máquina
				printf("-> Opção 8. Remover uma máquina\n");

				printf("Máquinas:\n");
				if (!displayMachines(machines))
				{
					printf("Não existem máquinas.\n");
					break;
				}

				int machineIdToDelete;
				printf("Introduza o ID da máquina a ser removida: ");
				readNumber(&machineIdToDelete);

				if (!deleteMachine(&machines, machineIdToDelete))
				{
					printf("Não foi possível remover a máquina.\n");
					break;
				}

				printf("Máquina removida com sucesso!\n");

				// remover todas as execuções de operações associadas à máquina
				deleteExecutions_ByMachine_AtTable(executionsTable, machineIdToDelete);
				printf("Execuções de operações associadas à máquina removidas com sucesso!\n");
#pragma endregion
				break;

			case 9:
#pragma region opção 9: inserir uma tarefa
				printf("-> Opção 9. Inserir uma tarefa\n");

				printf("Tarefas:\n");
				if (!displayJobs(jobs))
				{
					printf("Não existem tarefas.\n");
				}

				char newJobName[NAME_SIZE];
				printf("Introduza o nome da nova tarefa: ");
				fgets(newJobName, sizeof(newJobName), stdin);

				removeNewLine(newJobName);

				Job* job = newJob(jobs, newJobName);
				if (job == NULL)
				{
					printf("Não foi possível adicionar a tarefa.\n");
					break;
				}

				jobs = insertJob_AtStart(jobs, job);
				printf("Tarefa adicionada com sucesso!\n");
#pragma endregion
				break;

			case 10:
#pragma region opção 10: atualizar nome de uma tarefa
				printf("-> Opção 10. Atualizar nome de uma tarefa\n");

				printf("Tarefas:\n");
				if (!displayJobs(jobs))
				{
					printf("Não existem tarefas.\n");
					break;
				}

				int jobIdToUpdate;
				printf("Introduza o ID da tarefa a ser atualizado: ");
				readNumber(&jobIdToUpdate);

				char updatedJobName[NAME_SIZE];
				printf("Introduza o novo nome da tarefa: ");
				fgets(updatedJobName, sizeof(updatedJobName), stdin);

				removeNewLine(updatedJobName);

				if (!updateJob(&jobs, jobIdToUpdate, updatedJobName))
				{
					printf("Não foi possível atualizar a tarefa.\n");
					break;
				}

				printf("Tarefa atualizada com sucesso!\n");
#pragma endregion
				break;

			case 11:
#pragma region opção 11: remover uma tarefa
				printf("-> Opção 11. Remover uma tarefa\n");

				printf("Tarefas:\n");
				if (!displayJobs(jobs))
				{
					printf("Não existem tarefas.\n");
					break;
				}

				int jobIdToDelete;
				printf("Introduza o ID da tarefa a ser removida: ");
				readNumber(&jobIdToDelete);

				if (!deleteJob(&jobs, jobIdToDelete))
				{
					printf("Não foi possível remover a tarefa.\n");
					break;
				}

				printf("Tarefa removida com sucesso!\n");

				int operationDeletedID = 0;

				do
				{
					// remover as operações associadas à tarefa
					operationDeletedID = deleteOperation_ByJob(&operations, jobIdToDelete);

					// remover as execuções de operações associadas a cada operação
					deleteExecutions_ByOperation_AtTable(executionsTable, operationDeletedID);
				} while (operationDeletedID != -1);

				printf("Operações associadas à tarefa removidas com sucesso!\n");
				printf("Execuções de Operações associadas à operação removidas com sucesso!\n");
#pragma endregion
				break;

			case 12:
#pragma region opção 12: inserir uma operação
				printf("-> Opção 12. Inserir uma operação\n");

				printf("Máquinas:\n");
				if (!displayMachines(machines))
				{
					printf("Não existem máquinas.\n");
				}

				printf("Tarefas:\n");
				if (!displayJobs(jobs))
				{
					printf("Não existem tarefas.\n");
				}

				printf("Operações:\n");
				if (!displayOperations(operations))
				{
					printf("Não existem operações.\n");
				}

				printf("Execuções de Operações:\n");
				if (!displayExecutions_AtTable(executionsTable))
				{
					printf("Não existem execuções de operações.\n");
				}

				int jobIdToInsertOperation;
				printf("Introduza o ID da tarefa à qual deseja adicionar a operação: ");
				readNumber(&jobIdToInsertOperation);

				int positionToInsertOperation;
				printf("Introduza a ordem de execução da operação dentro da tarefa: ");
				readNumber(&positionToInsertOperation);

				char newOperationName[NAME_SIZE];
				printf("Introduza o novo nome da operação: ");
				fgets(newOperationName, sizeof(newOperationName), stdin);

				removeNewLine(newOperationName);

				int machineIdToInsertOperation;
				printf("Introduza o ID da máquina onde a operação será realizada: ");
				readNumber(&machineIdToInsertOperation);

				int runtimeToInsertExecution;
				printf("Introduza o tempo de execução associada à execução da operação: ");
				readNumber(&runtimeToInsertExecution);

				if (!searchJob(jobs, jobIdToInsertOperation) || !searchMachine(machines, machineIdToInsertOperation)
					|| positionToInsertOperation < 1 || runtimeToInsertExecution < 1)
				{
					printf("Não foi possível adicionar a operação. A tarefa e a máquina têm de existir, e a ordem e o tempo têm de ser maiores que 0.\n");
					break;
				}

				Operation* operation = newOperation(operations, jobIdToInsertOperation, positionToInsertOperation, newOperationName);
				if (operation == NULL)
				{
					printf("Não foi possível adicionar a operação.\n");
					break;
				}

				// inserir nova operação
				operations = insertOperation_AtStart(operations, operation);
				printf("Operação adicionada com sucesso!\n");

				Execution* execution = newExecution(operation->operationID, machineIdToInsertOperation, runtimeToInsertExecution);
				if (execution == NULL)
				{
					printf("Não foi possível adicionar a execução de operação.\n");
					break;
				}

				// inserir nova execução de uma operação
				if (insertExecution_AtTable(executionsTable, execution) == NULL)
				{
					free(execution);
					printf("Não foi possível adicionar a execução de operação.\n");
					break;
				}

				printf("Execução de operação adicionada com sucesso!\n");
#pragma endregion
				break;

			case 13:
#pragma region opção 13: atualizar nome de uma operação
				printf("-> Opção 13. Atualizar nome de uma operação\n");

				printf("Operações:\n");
				if (!displayOperations(operations))
				{
					printf("Não existem operações.\n");
					break;
				}

				int operationIdToUpdate;
				printf("Introduza o ID da operação a ser atualizada: ");
				readNumber(&operationIdToUpdate);

				char updatedOperationName[NAME_SIZE];
				printf("Introduza o novo nome da operação: ");
				fgets(updatedOperationName, sizeof(updatedOperationName), stdin);

				removeNewLine(updatedOperationName);

				if (!updateOperation_Name(&operations, operationIdToUpdate, updatedOperationName))
				{
					printf("Não foi possível atualizar a operação.\n");
					break;
				}

				printf("Operação atualizada com sucesso!\n");
#pragma endregion
				break;

			case 14:
#pragma region opção 14: atualizar tempo de uma execução de operação
				printf("-> Opção 14. Atualizar tempo de uma execução de operação\n");

				printf("Execuções de Operações:\n");
				if (!displayExecutions_AtTable(executionsTable))
				{
					printf("Não existem execuções de operações.\n");
				}

				int operationIdToUpdateRuntime;
				printf("Introduza o ID da operação: ");
				readNumber(&operationIdToUpdateRuntime);

				int machineIdToUpdateRuntime;
				printf("Introduza o ID da máquina: ");
				readNumber(&machineIdToUpdateRuntime);

				int runtimeToUpdateRuntime;
				printf("Introduza o novo tempo de execução: ");
				readNumber(&runtimeToUpdateRuntime);

				if (!updateRuntime_ByOperation_AtTable(executionsTable, operationIdToUpdateRuntime, machineIdToUpdateRuntime, runtimeToUpdateRuntime))
				{
					printf("Não foi possível atualizar a execução de operação.\n");
					break;
				}

				printf("Execução de operação atualizada com sucesso!\n");
#pragma endregion
				break;

			case 15:
#pragma region opção 15: trocar ordem de 2 operações
				printf("-> Opção 15. Trocar ordem de 2 operações\n");

				printf("Operações:\n");
				if (!displayOperations(operations))
				{
					printf("Não existem operações.\n");
					break;
				}

				int jobIdToUpdatePositions;
				printf("Introduza o ID da tarefa que as posições fazem parte: ");
				readNumber(&jobIdToUpdatePositions);

				int operation1IdToUpdate;
				printf("Introduza o ID da 1º operação para trocar: ");
				readNumber(&operation1IdToUpdate);

				int operation2IdToUpdate;
				printf("Introduza o ID da 2º operação para trocar: ");
				readNumber(&operation2IdToUpdate);

				if (!updateOperation_Position(&operations, jobIdToUpdatePositions, operation1IdToUpdate, operation2IdToUpdate))
				{
					printf("Não foi possível trocar a ordem das operações.\n");
					break;
				}

				printf("Ordem das operações trocadas com sucesso!\n");
#pragma endregion
				break;

			case 16:
#pragma region opção 16: remover uma operação
				printf("-> Opção 16. Remover uma operação\n");

				printf("Operações:\n");
				if (!displayOperations(operations))
				{
					printf("Não existem operações.\n");
					break;
				}

				int operationIdToDelete;
				printf("Introduza o ID da operação a ser removida: ");
				readNumber(&operationIdToDelete);

				// remover operação
				if (!deleteOperation(&operations, operationIdToDelete))
				{
					printf("Não foi possível remover a operação.\n");
					break;
				}

				printf("Operação removida com sucesso!\n");

				// remover execuções de operações associadas à operação
				if (!deleteExecutions_ByOperation_AtTable(executionsTable, operationIdToDelete))
				{
					printf("Não foi possível remover as execuções de operações associadas à operação.\n");
					break;
				}

				printf("Execuções de operações associadas à operação removidas com sucesso!\n");
#pragma endregion
				break;

			case 17:
#pragma region opção 17: guardar dados
				printf("-> Opção 17. Guardar dados\n");

				// guardar os dados em ficheiros .csv
				writeJobs_Text(JOBS_FILENAME_TEXT, jobs);
				writeMachines_Text(MACHINES_FILENAME_TEXT, machines);
				writeOperations_Text(OPERATIONS_FILENAME_TEXT, operations);
				writeExecutions_AtTable_Text(EXECUTIONS_FILENAME_TEXT, executionsTable);

				// guardar os dados em ficheiros binários
				//writeJobs_Binary(JOBS_FILENAME_BINARY, jobs);
				//writeMachines_Binary(MACHINES_FILENAME_BINARY, machines);
				//writeOperations_Binary(OPERATIONS_FILENAME_BINARY, operations);
				//writeExecutions_AtTable_Binary(EXECUTIONS_FILENAME_BINARY, executionsTable);

				printf("Dados guardados com sucesso!\n");
#pragma endregion
				break;

			case 18:
#pragma region opção 18: sobre
				printf("-> Opção 18. Sobre\n");

				printf("Flexible Job Shop Problem - Solução de escalonamento para minimizar o tempo necessário na produção de vários produtos numa fábrica, que envolve várias operações e a utilização de várias máquinas.\n");
				printf("Neste contexto, uma tarefa (trabalho) refere-se à produção de um produto e uma operação a cada um dos passos dessa produção, feitos por ordem e cada um numa das máquinas capazes de o executar.\n");
				printf("A proposta começa pelas tarefas a que falta mais tempo, dá cada operação à máquina que a acaba mais cedo e, no fim, testa até %d trocas para encurtar o plano.\n", MAX_ATTEMPTS);
				printf("Projeto desenvolvido na unidade curricular Estruturas de Dados Avançadas, da Licenciatura em Engenharia em Desenvolvimento de Jogos Digitais do Instituto Politécnico do Cávado e do Ave, entre 14 e 31 de março de 2022, no 2º semestre do 1º ano. Revisto em 2026, quando ganhou também uma interface web.\n");
#pragma endregion
				break;

			case 0:
				printf("Até à próxima!\n");
				break;

			default:
				printf("Opção inválida. Tente novamente.\n");
				break;
			}
		}

		printf("\n");
	} while (menuOption != 0 && !feof(stdin));

	// libertar memória das estruturas dinâmicas antes de fechar o programa
	cleanJobs(&jobs);
	cleanMachines(&machines);
	cleanOperations(&operations);
	cleanExecutions_Table(executionsTable);

	return 0;
}