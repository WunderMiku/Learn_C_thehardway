// File: ex22_test.c

static int magical_num = 42;
const int secret_num = 114514;
void val_Reference(int val)
{
    val *= 10;
}

void ptr_Reference(int *ptr)
{
    *ptr *= 10;
}

int* get_static_ptr()
{
    return &magical_num;
}

int get_static_val()
{
    return magical_num;
}