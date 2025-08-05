// File: loop_test.c
void loop_test()
{
    if(1)
    {
        loop_test();
    }
}
int main()
{
    loop_test();
    return 0;
}