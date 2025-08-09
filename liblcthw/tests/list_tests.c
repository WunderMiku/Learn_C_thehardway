#include "../src/minunit.h"
#include "../src/lcthw/list.h"
#include <assert.h>

static List *list = NULL;
char *test1;
char *test2;
char *test3;
char *test4;


char *setup_strings() {
    test1 = strdup("test1 data");
    test2 = strdup("test2 data");
    test3 = strdup("test3 data");
    test4 = strdup("test4 data");

	return NULL;
}

char *teardown_strings() {
    free(test1);
    free(test2);
    free(test3);
    free(test4);

	return NULL;
}
char *test_create()
{
    list = List_create();
    mu_assert(list != NULL, "Failed to create list.");

    return NULL;
}


char *test_destroy()
{
    List_clear_destroy(list);

    return NULL;

}


char *test_push_pop()
{
    List_push(list, test1, 11);
    mu_assert(List_last(list) == test1, "Wrong last value.");

    List_push(list, test2, 11);
    mu_assert(List_last(list) == test2, "Wrong last value");

    List_push(list, test3, 11);
    mu_assert(List_last(list) == test3, "Wrong last value.");
    mu_assert(List_count(list) == 3, "Wrong count on push.");

    char *val = List_pop(list);
    mu_assert(val == test3, "Wrong value on pop.");

    val = List_pop(list);
    mu_assert(val == test2, "Wrong value on pop.");

    val = List_pop(list);
    mu_assert(val == test1, "Wrong value on pop.");
    mu_assert(List_count(list) == 0, "Wrong count after pop.");

    return NULL;
}

char *test_unshift()
{
    List_unshift(list, test1, 11);
    mu_assert(List_first(list) == test1, "Wrong first value.");

    List_unshift(list, test2, 11);
    mu_assert(List_first(list) == test2, "Wrong first value");

    List_unshift(list, test3, 11);
    mu_assert(List_first(list) == test3, "Wrong last value.");
    mu_assert(List_count(list) == 3, "Wrong count on unshift.");

    return NULL;
}

char *test_remove()
{
    // we only need to test the middle remove case since push/shift
    // already tests the other cases

    char *val = List_remove(list, list->first->next);
    mu_assert(val == test2, "Wrong removed element.");
    mu_assert(List_count(list) == 2, "Wrong count after remove.");
    mu_assert(List_first(list) == test3, "Wrong first after remove.");
    mu_assert(List_last(list) == test1, "Wrong last after remove.");

    return NULL;
}


char *test_shift()
{
    mu_assert(List_count(list) != 0, "Wrong count before shift.");

    char *val = List_shift(list);
    mu_assert(val == test3, "Wrong value on shift.");

    val = List_shift(list);
    mu_assert(val == test1, "Wrong value on shift.");
    mu_assert(List_count(list) == 0, "Wrong count after shift.");

    return NULL;
}

char *test_copy()
{
    // 创建一个副本并测试它是否正确复制了所有元素
    List *copy = List_copy(list);
    mu_assert(copy != NULL, "Failed to copy list.");
    mu_assert(copy->count == list->count, "Copy count doesn't match original.");
    
	char *val1 = List_first(copy);
	char *val2 = List_last(copy);

    // 验证复制的元素是否正确（使用字符串内容比较而不是指针比较）
    mu_assert(strcmp(val1, test3) == 0, "Wrong first value in copy.");
    mu_assert(strcmp(val2, test1) == 0, "Wrong last value in copy.");
    
    // 验证修改副本不会影响原始列表   
    List_unshift(copy, test4, 11);
	char *val3 = List_first(copy);
	char *val4 = List_first(list);
	
    mu_assert(strcmp(val3, test4) == 0, "Wrong first value in copy after modification.");
    mu_assert(strcmp(val4, test3) == 0, "Original list was incorrectly modified.");
    
    List_clear_destroy(copy);
    printf("OKOK");
    return NULL;
}


char *test_connect_lists()
{
    // 创建两个列表用于测试连接功能
    List *list_a = List_create();
    List *list_b = List_create();
    
    // 填充第一个列表
    List_push(list_a, test1, 11);
    List_push(list_a, test2, 11);
    
    // 填充第二个列表
    List_push(list_b, test3, 11);
    
    // 测试连接功能
    List *connected = connect_lists(list_a, list_b);
    mu_assert(connected != NULL, "Failed to connect lists.");
    mu_assert(connected->count == 3, "Connected list count is wrong.");
    mu_assert(strcmp(List_first(connected), test1) == 0, "Wrong first element in connected list.");
    mu_assert(strcmp(List_last(connected), test3) == 0, "Wrong last element in connected list.");
    
    // 测试连接空列表的情况
    List *empty_list = List_create();
    List *result = connect_lists(connected, empty_list);
    mu_assert(result == connected, "Should return first list when second is empty.");
    mu_assert(result->count == 3, "Count changed when connecting empty list.");
    
    List_clear_destroy(result);
    
    return NULL;
}

char *all_tests() {
    mu_suite_start();

	mu_run_test(setup_strings);
    mu_run_test(test_create);
    mu_run_test(test_push_pop);
    mu_run_test(test_unshift);
    mu_run_test(test_remove);
	mu_run_test(test_copy);
    mu_run_test(test_shift);
	mu_run_test(test_connect_lists);
    mu_run_test(test_destroy);
	// mu_run_test(teardown_strings);

    return NULL;
}

RUN_TESTS(all_tests);