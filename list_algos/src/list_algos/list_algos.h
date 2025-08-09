// File: src/list_algos/list_algos.h

#include "../lcthw/list.h"

#ifndef lcthw_List_algos_h
#define lcthw_List_algos_h

#include <stdlib.h>

typedef int (*List_compare)(const void *a, const void *b);


/**
 * 对链表执行冒泡排序算法
 * 
 * @param list 指向要排序的链表的指针
 * @param cmp 指向比较函数的指针，用于确定元素的排序顺序
 * @return 成功返回0，失败返回-1
 * 
 * 该函数使用冒泡排序算法对链表中的元素进行排序。它会重复遍历链表，
 * 比较相邻元素并在必要时交换它们，直到整个链表有序。
 */
int List_bubble_sort(List *list, List_compare cmp);


/**
 * 对链表进行归并排序
 * 
 * @param raw_list 要排序的链表指针
 * @param cmp 比较函数指针，用于确定元素的排序顺序
 * @return 成功时返回排序后的新链表指针，失败时返回NULL
 * 
 * 该函数使用归并排序算法对链表进行排序。归并排序是一种分治算法，
 * 它将链表递归地分割成较小的子链表，然后将这些子链表合并成有序的链表。
 */
void *List_merge_sort(List *list, List_compare cmp);


/**
 * 对链表进行自底向上的归并排序
 *
 * @param list 要排序的链表
 * @param cmp 比较函数
 * @return 排序后的新链表
 */
void *List_merge_sort_bottom_up(List *list, List_compare cmp);


/**
 * 将值插入到已排序链表的正确位置
 * @param list 已排序的链表指针
 * @param value 要插入的值指针
 * @param cmp 比较函数指针
 * @return 成功返回1，失败返回0
 */
int List_insert_sorted(List *list, void *value, size_t size, List_compare cmp);

#endif