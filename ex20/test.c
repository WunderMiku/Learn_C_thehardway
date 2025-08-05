#include <stdio.h>
#include <stdint.h>
int main() {
    uint8_t a = 10;
	int c = 10;
	int d = -c;
    uint8_t b = -a; // 计算：256 - 10 = 246
    printf("a = %u\n", a); // 输出: 10
    printf("-a = %u\n", b); // 输出: 246
	printf("c = %d\n", c);
	printf("-c = %d\n",d);
	return 0;
}
