// File: tests/list_algos_tests.c

#include "../src/minunit.h"
#include "../src/list_algos/list_algos.h"
#include "../src/lcthw/list.h"
#include <assert.h>
#include <string.h>
#include <time.h>


// 生成大量随机字符串用于测试
// 这里的随机字符串长度在1到20之间，字符范围是可打印ASCII
#define GENERATED_VALUES 5000

List *create_words()
{
    int i = 0;
    List *words = List_create();

    // 自动生成大量测试数据
    srand(42); // 固定种子以确保可重复性
    for (i = 0; i < GENERATED_VALUES; i++) {
        // 生成长度在1到20之间的随机字符串
        int len = rand() % 10 + 1;
        char *value_copy = malloc(len + 1);
        check(value_copy != NULL, "Failed to allocate value.");
        
        // 填充随机ASCII字符（33到126是可打印ASCII字符）
        for (int j = 0; j < len; j++) {
            value_copy[j] = rand() % (126 - 33 + 1) + 33;
        }
        value_copy[len] = '\0';
        
        List_push(words, value_copy, len + 1);
    }

    return words;

error:
	return NULL;
}
int is_sorted(List *words)
{
    LIST_FOREACH(words, first, next, cur) {
        if(cur->next && strcmp(cur->value, cur->next->value) > 0) {
            debug("%s %s", (char *)cur->value, (char *)cur->next->value);
            return 0;
        }
    }

    return 1;
}

char *test_bubble_sort()
{
    List *words = create_words();

    // should work on a list that needs sorting
    int rc = List_bubble_sort(words, (List_compare)strcmp);
    mu_assert(rc == 0, "Bubble sort failed.");
    mu_assert(is_sorted(words), "Words are not sorted after bubble sort.");

    // should work on an already sorted list
    rc = List_bubble_sort(words, (List_compare)strcmp);
    mu_assert(rc == 0, "Bubble sort of already sorted failed.");
    mu_assert(is_sorted(words), "Words should be sort if already bubble sorted.");

    List_destroy(words);

    // should work on an empty list
    words = List_create();
    rc = List_bubble_sort(words, (List_compare)strcmp);
    mu_assert(rc == 0, "Bubble sort failed on empty list.");
    mu_assert(is_sorted(words), "Words should be sorted if empty.");

    List_destroy(words);

    return NULL;
}

char *test_merge_sort()
{
    List *words = create_words();

    // should work on a list that needs sorting
    List *res = List_merge_sort(words, (List_compare)strcmp);
	check(res != NULL, "Merge sort failed on non-empty list.");
    mu_assert(is_sorted(res), "Words are not sorted after merge sort.");

	log_info("Merge sort completed, checking if the result is sorted.");
    List *res2 = List_merge_sort(res, (List_compare)strcmp);
	check(res2 != NULL, "Merge sort failed on non-empty list.");
    mu_assert(is_sorted(res), "Should still be sorted after merge sort.");

	
    List_destroy(res2);
    List_destroy(res);
	List_destroy(words);
    
    return NULL;
error:
	return NULL;
}

char *test_merge_sort_bottom_up()
{
    List *words = create_words();

    // should work on a list that needs sorting
    List *res = List_merge_sort_bottom_up(words, (List_compare)strcmp);
	check(res != NULL, "Merge sort failed on non-empty list.");
    mu_assert(is_sorted(res), "Words are not sorted after merge sort.");

	log_info("Merge sort completed, checking if the result is sorted.");
    List *res2 = List_merge_sort_bottom_up(res, (List_compare)strcmp);
	check(res2 != NULL, "Merge sort failed on non-empty list.");
    mu_assert(is_sorted(res), "Should still be sorted after merge sort.");

	
    List_destroy(res2);
    List_destroy(res);
	List_destroy(words);
    
    return NULL;
error:
	return NULL;
}

char *test_insert_sorted()
{
    List *list = List_create();
    
    // 测试插入到空链表
    char *value1 = strdup("Charlie");
    int rc = List_insert_sorted(list, value1, strlen(value1) + 1, (List_compare)strcmp);
    mu_assert(rc == 1, "Insert sorted failed on empty list.");
    mu_assert(List_count(list) == 1, "Wrong count after first insert.");
    mu_assert(strcmp(List_first(list), "Charlie") == 0, "Wrong first value.");
    
    // 测试插入到开头
    char *value2 = strdup("Alice");
    rc = List_insert_sorted(list, value2, strlen(value2) + 1, (List_compare)strcmp);
    mu_assert(rc == 1, "Insert sorted failed.");
    mu_assert(List_count(list) == 2, "Wrong count after second insert.");
    mu_assert(strcmp(List_first(list), "Alice") == 0, "Wrong first value after insert at beginning.");
    
    // 测试插入到末尾
    char *value3 = strdup("David");
    rc = List_insert_sorted(list, value3, strlen(value3) + 1, (List_compare)strcmp);
    mu_assert(rc == 1, "Insert sorted failed.");
    mu_assert(List_count(list) == 3, "Wrong count after third insert.");
    mu_assert(strcmp(List_last(list), "David") == 0, "Wrong last value after insert at end.");
    
    // 测试插入到中间
    char *value4 = strdup("Bob");
    rc = List_insert_sorted(list, value4, strlen(value4) + 1, (List_compare)strcmp);
    mu_assert(rc == 1, "Insert sorted failed.");
    mu_assert(List_count(list) == 4, "Wrong count after fourth insert.");
    
    // 验证链表是否有序
    mu_assert(is_sorted(list), "List is not sorted after insertions.");
    
    // 测试插入重复值
    char *value5 = strdup("Alice");
    rc = List_insert_sorted(list, value5, strlen(value5) + 1, (List_compare)strcmp);
    mu_assert(rc == 1, "Insert sorted failed with duplicate value.");
    mu_assert(List_count(list) == 5, "Wrong count after duplicate insert.");
    
    // 验证链表仍然有序
    mu_assert(is_sorted(list), "List is not sorted after duplicate insertion.");
    
    List_destroy(list);
    return NULL;
}

char *all_tests()
{
    mu_suite_start();

	clock_t start = clock();
    mu_run_test(test_bubble_sort);
	clock_t end = clock();
	double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
	printf("Bubble sort test completed in %f seconds\n", time_spent);

	start = clock();
    mu_run_test(test_merge_sort);
	end = clock();
	time_spent = (double)(end - start) / CLOCKS_PER_SEC;
	printf("Merge sort test completed in %f seconds\n", time_spent);

	start = clock();
	mu_run_test(test_merge_sort_bottom_up);
	end = clock();
	time_spent = (double)(end - start) / CLOCKS_PER_SEC;
	printf("Merge sort bottom up test completed in %f seconds\n", time_spent);

	mu_run_test(test_insert_sorted);

    return NULL;
}

RUN_TESTS(all_tests);