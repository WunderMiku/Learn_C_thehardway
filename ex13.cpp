#include <stdio.h>

int main(int argc, char *argv[])
{
	for(int j = 1; j < argc; j++) {
		
		int i = 0;
		char letter;
		for(i = 0; letter = argv[j][i], argv[j][i] != '\0'; i++) {
		
			if(letter >= 'a' && letter <= 'z') {
				printf("%c", letter);
			}

			else if(letter >= 'A' && letter <= 'Z') {
				printf("%c", letter + 32);
			}

			else {
				printf("\n%d: %c is not a letter\n", i, letter);
			}
    	}
		printf("\n");
	}
    return 0;
}
