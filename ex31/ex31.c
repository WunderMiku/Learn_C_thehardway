#include <unistd.h>

int main(int argc, char *argv[])
{
    int i = 0;
	int* ptr = NULL;

    while(i < 1000) {
        usleep(3000);
		i++;
    } 
	while(i >= 10) {
		int a = *ptr;
	}


    return 0;
}