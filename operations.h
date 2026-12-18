#ifndef OPERATIONS_H
#define OPERATIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

//Содержит в себе вводимую пользователем команду, разбитую на составляющие
typedef struct
{
	//Хранит строку на которую будут менять 
        char *stringToChange;
        //Хранит длинну строку, на которую будут менять
        int lenString;
	//0 - изменение строоки, 1 - удаление
	int delFlag;
	//1 - ^, -1 - $, 0 - нет якорей
	int statusAnchor;
        //Регулярное выражение по которому будем искать нужные строки для изменения
        regex_t regex;
}Comand;

//Будет выводить ошибки регулярных выражений
void printRegErrors( int errorCode, regex_t *regex );
//Заполняет структуру Comand вводимой пользователем командой
int calculationComand( char *inputComand, Comand *comand );
//Поиск совпадений с шаблоном в строке
int findCoincid( Comand *comand, char *inputString );
//Изменяет строку, передаваемую из файла
int changeString( Comand *inputComand, char *inputStr, FILE *file );
//Создает временный файл, в который записывается измененный текст
//после чего он подменяет оригинальный файл
int editFile( char *pathFile, Comand *inputComand );
//Читает файл построчно
int readFileByLine( FILE *originFile, FILE *tempFile, Comand *inputComand);

#endif
