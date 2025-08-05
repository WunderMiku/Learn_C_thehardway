// File: ex22_test_main.c

#include "ex22_test.h"
#include "dbg.h"
int main()
{
    int a = 5;
    int b = 10;

    log_info("Before val_Reference: a = %d\n", a);
    val_Reference(a);
    log_info("After val_Reference: a = %d\n", a);

    log_info("Before ptr_Reference: b = %d\n", b);
    ptr_Reference(&b);
    log_info("After ptr_Reference: b = %d\n", b);

    log_info("Before Static value: %d\n", get_static_val());
    int *num = get_static_ptr();
    *num = 10;
    log_info("After Static value: %d\n", get_static_val());

    secret_num = 1000;

    return 0;
}