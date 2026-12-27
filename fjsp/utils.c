/**
 * @brief	Ficheiro com todas as funções que podem ser reutilizadas em vários sítios do projeto.
 * @file	utils.c
 * @author	Luís Pereira
 * @date	15/08/2024
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data-types.h"
#include "utils.h"


/**
 * @brief	Remover a nova linha do final de uma string, se existir
 * @param	text	Texto
 * @return	Texto com nova linha removida
*/
bool removeNewLine(char* text)
{
	bool removed = false;
	size_t len = strlen(text);

	if (len > 0 && text[len - 1] == '\n')
	{
		text[len - 1] = '\0';
		removed = true;
	}

	return removed;
}


/**
 * @brief	Ler um número inteiro da consola e limpar o resto da linha
 * @param	number	Apontador para guardar o número lido (fica a -1 se não for introduzido um número)
 * @return	Booleano para o resultado da função (se funcionou ou não)
*/
bool readNumber(int* number)
{
	bool isNumber = scanf("%d", number) == 1;

	if (!isNumber)
	{
		*number = -1;
	}

	int character = getchar();
	while (character != '\n' && character != EOF)
	{
		character = getchar();
	}

	return isNumber;
}