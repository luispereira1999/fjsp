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


/**
 * @brief	Obter o próximo número de uma sequência que parece aleatória, mas é sempre igual para a mesma semente.
 *			Não usa o rand(), porque dava planos diferentes na consola e na interface web
 * @param	seed	Apontador para a semente, que muda em cada chamada
 * @param	limit	Limite do número (que nunca é atingido)
 * @return	Número entre 0 e limit - 1
*/
int getRandomNumber(unsigned int* seed, int limit)
{
	*seed = (*seed * 1103515245u + 12345u) & 0x7fffffff;

	return (int)((*seed >> 16) % (unsigned int)limit);
}
