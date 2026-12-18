#include "operations.h"

int main( int lenArray, char **userArray )
{
	if( lenArray != 3 )
	{
		fprintf( stderr, "Неправильный ввод: %d\n", lenArray );
		return 1;
	}

	//Путь к файлу
	char *pathFile = userArray[1];
	//Копируем шаблон команды
	char *copyComand = strdup( userArray[2] );

	if( copyComand == NULL )
	{
		fprintf( stderr, "Ошибка выделения памяти\n" );
		return 1;
	}
	
	//Создаем  структуру для изменений файла
	Comand comand;

	if( calculationComand( copyComand, &comand ) != 0 )
	{
		free( copyComand );
		return 1;
	}
	
	//Хранит информацио как завершилась программа
	int statusOfEdit = editFile( pathFile, &comand );
	regfree( &comand.regex );
	free( copyComand );
	
	if( statusOfEdit != 0 )
	{
		return 1;
	}
	return 0;
}
