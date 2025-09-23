#include <stdio.h>
#include <string.h>	
#include <stdlib.h>

#define MAX_FILES 100

int main(int argc, const char* argv[]) 
{
	if(argc > MAX_FILES) 
	{
		printf("Error: Too many files. Maximum is %d\n", MAX_FILES);
		return 1;
	}

	char buffer[1024];

	if (fgets(buffer, sizeof(buffer), stdin) != NULL)
	{
		fputs(buffer, stdout);
	}

	if (argc < 2)
	{
		return 0;
	}

	FILE* fd[MAX_FILES] = { NULL };

	for(int i = 0; i < argc-1; i++) 
	{
		if ((fd[i] = fopen(argv[i+1], "r")) == NULL) 
		{
			for(int i = 1; i < argc; i++) 
			{
				printf("%s ", argv[i]);

				if(fd[i] != NULL) fclose(fd[i]);
			}
			return 0;
		}
	}

	int c;
	for(int i = 0; i < argc-1; i++) 
	{
		while ((c = getc(fd[i])) != EOF) 
		{
			putc(c, stdout);
		}
		fclose(fd[i]);
	}

	return 0;
}