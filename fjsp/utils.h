/**
 * @brief	Ficheiro com todas as assinaturas necessários para a utilização de funções que podem ser reutilizadas em vários sítios do projeto.
 * @file	utils.h
 * @author	Luís Pereira
 * @date	15/08/2024
*/


#ifndef UTILS
#define UTILS 1

bool removeNewLine(char* text);
bool readNumber(int* number);
int getRandomNumber(unsigned int* seed, int limit);

#endif