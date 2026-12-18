#include "operations.h"


//Будет выводить ошибки регулярных выражений
void printRegErrors( int errorCode, regex_t *regex)
{
	char messageBuff[256]; //Буфер, в котором будет записана ошибка
	regerror( errorCode, regex, messageBuff, sizeof(messageBuff));
	fprintf( stderr, "%s\n", messageBuff);
}

//Заполняет структуру Comand вводимой пользователем командой
int calculationComand( char *inputComand, Comand *comand )
{
	//Для результата компиляции регулярного выражения
	int resultReg = 0;
	//Длинна шаблона
	int lenStr = strlen(inputComand);
	//Количество знаков '/'
	int countLine = 0;

	for( int symbol = 0; symbol < lenStr; symbol++)
	{
		if( strchr(inputComand, '/') != NULL )
		{
			countLine++;
		}
	}

	if( inputComand[0] == 's' && inputComand[1] == '/' )
	{
		char *comands = strtok(inputComand, "/");
		comands = strtok(NULL, "/");
		if( *comands == '\0' )
		{
			fprintf( stderr, "Пустой шаблон\n" );
			return 1;
		}
		if(( resultReg = regcomp( &comand->regex, comands, REG_EXTENDED )) != 0)
		{
			printRegErrors( resultReg, &comand->regex );
			regfree( &comand->regex );
			return 1;
		}

		if( comands[0] == '^' )
		{
			comand->statusAnchor = 1;
		}
		else if( comands[strlen(comands) - 1 ] == '$' )
		{
			comand->statusAnchor = -1;
		}
		else
		{
			comand->statusAnchor = 0;
		}

		comands = strtok(NULL, "/");

		comand->stringToChange = comands;
		comand->lenString = strlen(comands);
		comands = strtok(NULL, "/");

		comand->delFlag = 0;
		return 0;
	}
	else if( inputComand[lenStr - 1] == 'd' && inputComand[lenStr - 2] == '/' && 
			inputComand[0] == '/')
	{
		char *comands = strtok(inputComand, "/");
		if( *comands == '\0' )
                {
                        fprintf( stderr, "Пустой шаблон\n" );
                        return 1;
                }

		if(regcomp( &comand->regex, comands, REG_EXTENDED ) != 0)
		{
			printRegErrors( resultReg, &comand->regex );
			regfree( &comand->regex );
			return 1;
		}
		if( comands == "" )
		{
			printf("Ошибка ввода: пустая строка для удаление\n");
		}

		 if( comands[0] == '^' )
                {
                        comand->statusAnchor = 1;
                }
                else if( comands[strlen(comands) - 1 ] == '$' )
                {
                        comand->statusAnchor = -1;
                }
                else
                {
                        comand->statusAnchor = 0;
                }

		comands = strtok(NULL, "/");
		comands = strtok(NULL, "/");

		comand->stringToChange = "";
		comand->lenString = 0;
		comand->delFlag = 1;
		return 0;
	}
	else
	{
		printf("Ошибка ввода шаблона\n");
		return 1;
	}
}

//Поиск совпадений с шаблоном в строке
int findCoincid( Comand *comand, char *inputString)
{
	//Поиск совпадений по шблону
	int result = regexec( &comand->regex, inputString, 0, NULL, 0 );
	
	//По шаблону было найдено совпадение
	if( result == 0 )
	{
		return 1;
	}
	
	//По шаблону не было найдено совпадений
	if ( result == REG_NOMATCH )
	{
		return 0;
	}

	printRegErrors( result, &comand->regex);
	return -1;
}

//Изменяет строку, передаваемую из файла
int changeString( Comand *inputComand, char *inputStr, FILE *file )
{
	//Изначальная длинна строки, без '\0'
        size_t leightStr = strlen( inputStr );
        //Поиция в строке, с которой ищем совпадения
        size_t searchPos = 0; 
	//Проверка был ли сработан '^'
	int notBOL = 0;
	//1 - если предыдущее совпадение было непустым
	int lastFindEmpty = 0;

   	while( searchPos <= leightStr )
	{
		//Будет хранить границы совпадения
        	regmatch_t match;
		//Хранит флаги regexec
		int regFlag = 0;

		if( notBOL )
                {
                        regFlag = REG_NOTBOL;
                }

		//Ищем совпадения в строке с позиции searchPos	
        	int result = regexec( &inputComand->regex, inputStr + searchPos, 1, &match, regFlag );
 
	        if( result == REG_NOMATCH )
        	{
	            break;
        	}
        	if( result != 0 )
	        {
			printRegErrors( result, &inputComand->regex );
			return -1;
        	}

		//Начало совпадения, относительно начала строки
                size_t matchStart = searchPos + (size_t)match.rm_so;
                //Конец совпадения, относительно начала строки
                size_t matchEnd = searchPos + (size_t)match.rm_eo; 
	        
	        if( matchEnd == matchStart )
	        {
			int isStartAnchor = 0, isEndAnchor = 0;
			if( inputComand->statusAnchor == 1 && matchStart == 0 && !notBOL )
			{
				isStartAnchor = 1;
			}
			else if( inputComand->statusAnchor == -1 && matchEnd == leightStr &&
					!(lastFindEmpty && matchStart == searchPos) )
			{
				isEndAnchor = 1;
			} 

			if( !isStartAnchor && !isEndAnchor)
			{
            			if( matchStart > searchPos  )
				{
					fwrite( inputStr + searchPos, 1, matchStart - searchPos, file );
					searchPos = matchStart;
				}
				if( searchPos >= leightStr )
				{
			                break;
				}
			
				fputc( inputStr[searchPos], file );
				searchPos++;
				lastFindEmpty = 0;
				continue;
			}
			if( matchStart > searchPos)
			{
				fwrite( inputStr + searchPos, 1, matchStart - searchPos, file );
				searchPos = matchStart;
			}

			fputs( inputComand->stringToChange, file );

			if( isEndAnchor )
			{
				searchPos = leightStr;
				break;
			}

			notBOL = 1;
			lastFindEmpty = 0;
			continue;
		}
	        
		fwrite( inputStr + searchPos, 1, matchStart - searchPos, file );
	        fputs( inputComand->stringToChange, file );
		
		searchPos = matchEnd;
	        notBOL = 1;
        	lastFindEmpty = 1;
    }  

    fwrite( inputStr + searchPos, 1, leightStr - searchPos, file );
 
    if( ferror( file ) )
    {
        fprintf( stderr, "Ошибка записи\n" );
        return -1;
    }
 
    return 0;
}

int editFile( char *pathFile, Comand *inputComand )
{
	//Открытие файла с возможностью читать и записывать в файл
	FILE *originFile = fopen( pathFile, "r+" );

	if( originFile == NULL )
	{
		perror( pathFile );
		return -1;
	}

	//Создаем путь к временному файлу с расширением .tmp
	char *tempPath = malloc( strlen(pathFile) + 5);
	
	if( tempPath == NULL )
	{
		fprintf( stderr, "Ошибка памяти\n");
		fclose( originFile );
		return -1;
	}

	//Делаем имя для временного файла
	sprintf( tempPath, "%s.tmp", pathFile );
	//Создаем временный файл, в который будем записывать измененные строки
	FILE *tempFile = fopen( tempPath,"w");

	if( tempFile == NULL )
	{
		perror( tempPath );
		fclose( originFile );
		fclose( tempFile );
		return -1;
	}

	//Проверка правильности прочтения файла
	int statusOfEdit = readFileByLine( originFile, tempFile, inputComand );
	fclose( originFile );

	if( fclose(tempFile) != 0 )
	{
		fprintf( stderr, "Ошибка записи\n" );
		statusOfEdit = -1;
	}
	if( statusOfEdit == 0 && rename(tempPath, pathFile) != 0 )
	{
		perror("Ошибка помены файлов\n");
		statusOfEdit = -1;
	}
	if( statusOfEdit != 0 ) 
	{
		remove( tempPath );
	}

	free( tempPath );
	return statusOfEdit;
}

int readFileByLine( FILE *originFile, FILE *tempFile, Comand *inputComand)
{
	//Буфер с нашей строкой
	char *currentStr = NULL;
	//Размер нашего буфера
	size_t capacityStr = 0;
	//Кол-во прочитанных байт
	ssize_t readBytes;
	//Статус наличия ошибок
	int status = 0;

	while( (readBytes = getline( &currentStr, &capacityStr, originFile)) != -1 )
	{
		//Длинна считанной строки с учетом '\n'
		size_t leightStr = (size_t)readBytes;
		//0 - отсутствие '\n' в прочитанной строке 
		int hadNewStr = 0;

		if( leightStr > 0 && currentStr[leightStr - 1] == '\n' )
		{
			hadNewStr = 1;
			currentStr[leightStr - 1] = '\0';
		}

		if( changeString(inputComand, currentStr, tempFile) != 0 )
		{
			status = -1;
			break;
		}

		if( hadNewStr && fputc('\n', tempFile) == EOF )
		{
			status = -1;
			break;
		}
	}

	if( status == 0 && ferror(originFile) )
	{
		fprintf( stderr, "ошибка чтения файла\n" );
		status = -1;
	}

	free( currentStr );
	return status;
}
