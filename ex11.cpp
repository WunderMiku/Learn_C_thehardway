#include <stdio.h>


void ptr_print(char **ptr, int len) 
{
	for(int i = 0; i < len; i++)
	{
		printf("%s\n", *ptr++);
	}
}


int main(int argc, char *argv[])
{
    // go through each string in argv

    int i = 0;
	char **argv_ptr = argv;
	
	ptr_print(argv_ptr, argc);

    // let's make our own array of strings
    char *states[] = {
        "California", "Oregon",
        "Washington", "Texas"
    };

	int j = 0;
	while(j < 4) {
		states[j] = argv[j];
		j++;
	}
    
	int num_states = 4;
	char **state = states;
    i = 0;  // watch for this
    while(i < num_states) {
        printf("state %d: %s\n", i, *state++);
        i++;
    }

    return 0;
}
