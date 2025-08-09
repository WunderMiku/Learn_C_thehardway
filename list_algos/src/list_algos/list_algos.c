// File: src/list_algos/list_algos.c

#include "list_algos.h"
#include "../lcthw/list.h"
#include "../dbg.h"
#include <stdio.h>
#include <string.h>


// 定义一个宏用于控制是否启用排序后验证
#ifndef NDEBUG_SORT_CHECK
#define NDEBUG_SORT_CHECK 1
#endif

// 如果启用了排序验证，则包含验证函数
#if NDEBUG_SORT_CHECK
static int is_sorted_internal(List *list, List_compare cmp) {
	check(list != NULL, "List cannot be NULL.");
	check(cmp != NULL, "Compare function cannot be NULL.");
    if (list->count <= 1) return 1;
    
    LIST_FOREACH(list, first, next, cur) {
        if (cur->next && cmp(cur->value, cur->next->value) > 0) {
            return 0;
        }
    }
    return 1;

error:
	return 0;
}
#endif


/**
 * 交换两个链表节点的值
 * 
 * @param a 第一个链表节点指针
 * @param b 第二个链表节点指针
 * @return 成功返回0，失败返回-1
 * 
 * 该函数通过交换两个节点中存储的值指针来实现节点值的交换，
 * 而不改变节点在链表中的位置关系。
 */
static int swap_values(ListNode *a, ListNode *b) {
	check(a != NULL, "First node cannot be NULL.");
	check(b != NULL, "Second node cannot be NULL.");

	void *temp = a->value;
	a->value = b->value;
	b->value = temp;

	int tmp = a->size;
	a->size = b->size;
	b->size = tmp;
	
	return 0;

error:
	return -1;
}


/**
 * 将链表从中间分割成两个链表

 * @param list 要分割的链表
 * @return 返回分割后的新链表，如果无法分割则返回NULL
 */
static List *List_split_in_half(List *list) {
    check(list != NULL, "List cannot be NULL.");
    
    if (list->count <= 1) {
        return NULL; // 无法分割时返回空指针
    }
    
    int mid = (list->count) / 2;
	int i = 1;
	ListNode *midNode = NULL;
    
    // 找到中点前一个节点
    LIST_FOREACH(list, first, next, cur) {
		if (i == mid) {
			midNode = cur;
			break;
		}
		i++;
	}

	List *newList = List_create();
	check_mem(newList);

	newList->first = midNode->next;
	newList->first->prev = NULL;
	newList->last = list->last;

	// 更新原链表的尾节点
	list->last = midNode;
	list->last->next = NULL;
	
	// 更新计数
	newList->count = list->count - mid;
	list->count = mid;

	return newList;
    
error:
    return NULL;
}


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
int List_bubble_sort(List *list, List_compare cmp) {
	check(list != NULL, "List cannot be NULL.");
	check(cmp != NULL, "Compare function cannot be NULL.");

	int sorted = 0;
	
	while(!sorted) {
		sorted = 1;
		LIST_FOREACH(list, first, next, cur) {
			if(cur->next && cmp(cur->value, cur->next->value) > 0) {
				swap_values(cur, cur->next);
				sorted = 0;
			}
		}
	}
#if NDEBUG_SORT_CHECK
	check(is_sorted_internal(list, cmp), "List is not sorted.");
#endif

	return 0;

error:
	return -1;
}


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
void *List_merge_sort(List *raw_list, List_compare cmp) { 
	check(raw_list != NULL, "List cannot be NULL.");
	check(cmp != NULL, "Compare function cannot be NULL.");
	List *newList, *rightList;

	debug("Copying data list");
	List *list = List_copy(raw_list);
	check_mem(list);

    debug("Starting merge sort on list with %d elements", list ? list->count : -1);
    rightList = List_split_in_half(list);
    debug("Splitting list into two parts: left part has %d elements, right part has %d elements", 
          list->count, rightList ? rightList->count : -1);

	
    if (rightList != NULL) {
        debug("Recursively sorting left part");
        list = List_merge_sort(list, cmp);
		debug("Left part sorting completed, current left part list has %d elements", list ? list->count : -1);
        debug("Recursively sorting right part");
        rightList = List_merge_sort(rightList, cmp);
		debug("Right part sorting completed, current right part list has %d elements", rightList ? rightList->count : -1);

        check(list != NULL, "Left part list cannot be NULL after merge sort.");
        check(rightList != NULL, "Right part list cannot be NULL after merge sort.");
    }
    else {
        debug("List has only one element, returning directly");
        return list; // 如果无法分割，直接返回原链表
    }

    debug("Creating new list to store merge result");
    newList = List_create();
    check_mem(newList);

    debug("Merging two sorted lists");
    while(list->count > 0 && rightList->count > 0) {
        char *leftValue = (char *)list->first->value;
        char *rightValue = (char *)rightList->first->value;

        check(leftValue != NULL, "Left value cannot be NULL.");
        check(rightValue != NULL, "Right value cannot be NULL.");

        debug("Comparing left and right values");
        if (cmp(leftValue, rightValue) <= 0) {
			debug("Taking element from left list");
            char *leftValue = List_shift(list);
            check(leftValue != NULL, "Left node data cannot be NULL.");;
            List_push(newList, leftValue, strlen(leftValue) + 1);
        } else {
			debug("Taking element from right list");
            char *rightValue = List_shift(rightList);
            check(rightValue != NULL, "Right node data cannot be NULL.");
            List_push(newList, rightValue, strlen(rightValue) + 1);
        }
    }

    while(list->count > 0) {
		debug("Adding remaining %d elements from left list to result list", list->count);

        char *leftValue = List_shift(list);
        check(leftValue != NULL, "Left node data cannot be NULL.");
        List_push(newList, leftValue, strlen(leftValue) + 1);
    }

    while(rightList->count > 0) {
		debug("Adding remaining %d elements from right list to result list", rightList->count);

        char *rightValue = List_shift(rightList);
		check(rightValue != NULL, "Right node data cannot be NULL.");
        List_push(newList, rightValue, strlen(rightValue) + 1);
    }

    debug("Merge sort completed, freeing temporary lists");
    free(list);
	list = NULL;
    free(rightList);
	rightList = NULL;

    debug("Returning sorted list with %d elements", newList->count);

#if NDEBUG_SORT_CHECK
	check(is_sorted_internal(newList, cmp), "Merged list is not sorted.");
#endif

    return newList;
    
error:
    log_err("Error occurred during merge sort");
    if(list != NULL)
        free(list);
    if(rightList != NULL)
        free(rightList);
    if(newList != NULL)
        free(newList);

    return NULL;
}


/**
 * 将链表分割成指定大小的块
 * @param list 原始链表
 * @param size 块大小
 * @return 包含所有块的链表
 */
static List *List_split_to_chunks(List *list, int size) {
	check(list != NULL, "Invalid list");
	check(size > 0, "Invalid size");
	check(List_count(list) > 0, "List is empty");

    List *chunks = List_create();
    check_mem(chunks);

    List *current = list;
    while (current->count > 0) {
        List *chunk = List_create();
        check_mem(chunk);

        // 从原链表中取出size个元素
        for (int i = 0; i < size && current->count > 0; i++) {
            void *value = List_shift(current);
            // 注意：这里需要根据实际数据类型处理size
            List_push(chunk, value, strlen((char*)value) + 1);
        }

        List_push(chunks, chunk, sizeof(List));
    }

    return chunks;

error:
    if (chunks) List_clear_destroy(chunks);
    return NULL;
}

/**
 * 合并两个已排序的链表
 * @param left 左侧已排序链表
 * @param right 右侧已排序链表
 * @param cmp 比较函数
 * @return 合并后的已排序链表
 */
static List *List_merge_sorted(List *left, List *right, List_compare cmp) {
	check(left != NULL, "Left list cannot be NULL.");
	check(right != NULL, "Right list cannot be NULL.");
	check(cmp != NULL, "Comparison function cannot be NULL.");

    List *result = List_create();
    check_mem(result);

    // 合并两个已排序的链表
    while (left->count > 0 && right->count > 0) {
        void *left_value = List_first(left);
        void *right_value = List_first(right);

        if (cmp(left_value, right_value) <= 0) {
            void *value = List_shift(left);
            List_push(result, value, strlen((char*)value) + 1);
        } else {
            void *value = List_shift(right);
            List_push(result, value, strlen((char*)value) + 1);
        }
    }

    // 添加剩余元素
    while (left->count > 0) {
        void *value = List_shift(left);
        List_push(result, value, strlen((char*)value) + 1);
    }

    while (right->count > 0) {
        void *value = List_shift(right);
        List_push(result, value, strlen((char*)value) + 1);
    }

    return result;

error:
    if (result) List_clear_destroy(result);
    return NULL;
}

/**
 * 对链表进行自底向上的归并排序
 *
 * @param list 要排序的链表
 * @param cmp 比较函数
 * @return 排序后的新链表
 */
void *List_merge_sort_bottom_up(List *list, List_compare cmp) {
    check(list != NULL, "List cannot be NULL.");
    check(cmp != NULL, "Compare function cannot be NULL.");

    // 空链表或单元素链表
    if (list->count <= 1) {
        List *result = List_create();
        check_mem(result);
        
        if (list->count == 1) {
            void *value = malloc(list->first->size);
            check_mem(value);
            memcpy(value, list->first->value, list->first->size);
            List_push(result, value, list->first->size);
        }
        
        return result;
    }

    // 创建包含所有元素的链表副本
    List *work_list = List_copy(list);
    check_mem(work_list);

    // 从大小为1的块开始，逐步增大块大小
    for (int size = 1; size < work_list->count; size *= 2) {
        // 创建新的块列表
        List *new_chunks = List_create();
        check_mem(new_chunks);

        // 将链表分割成大小为size的块
        List *chunks = List_split_to_chunks(work_list, size);
        check(chunks != NULL, "Failed to split list into chunks.");

        // 合并相邻的块
        while (chunks->count > 0) {
            List *left = List_shift(chunks);
            if (chunks->count > 0) {
                List *right = List_shift(chunks);
                List *merged = List_merge_sorted(left, right, cmp);
                check(merged != NULL, "Failed to merge chunks.");
                List_push(new_chunks, merged, sizeof(List));
                
                List_destroy(left);
                List_destroy(right);
            } else {
                // 奇数个块，最后一个直接添加
                List_push(new_chunks, left, sizeof(List));
            }
        }

        List_destroy(chunks);
        List_destroy(work_list);
        work_list = new_chunks;
    }

    // 最终结果应该是只有一个块
    List *result = List_shift(work_list);
    List_destroy(work_list);
    
    return result;

error:
    return NULL;
}

/**
 * 将值插入到已排序链表的正确位置
 * @param list 已排序的链表指针
 * @param value 要插入的值指针
 * @param cmp 比较函数指针
 * @return 成功返回1，失败返回0
 */
int List_insert_sorted(List *list, void *value, size_t size, List_compare cmp)
{
    check(list != NULL, "Cannot insert into a NULL list.");
    check(value != NULL, "Cannot insert a NULL value.");
    check(cmp != NULL, "Cannot use a NULL comparison function.");
    check(list->count >= 0, "List count cannot be negative.");
    check(list->first != NULL || list->count == 0, "List first cannot be NULL if count is not zero.");

    // 创建新节点
    ListNode *node = calloc(1, sizeof(ListNode));
    check_mem(node);
    
    // 复制值以避免内存问题
    void *value_copy = malloc(size);
    check_mem(value_copy);
    memcpy(value_copy, value, size);
    
    node->value = value_copy;
    node->size = size;

    // 如果链表为空，直接插入
    if (list->first == NULL) {
        list->first = node;
        list->last = node;
        list->count++;
        return 1;
    }

    // 遍历链表找到正确的插入位置
    LIST_FOREACH(list, first, next, cur) {
        // 如果新值应该插入在当前节点之前
        if (cmp(value, cur->value) <= 0) {
            // 在链表头部插入
            if (cur == list->first) {
                node->next = list->first;
                list->first->prev = node;
                list->first = node;
            } else {
                // 在中间插入
                node->next = cur;
                node->prev = cur->prev;
                cur->prev->next = node;
                cur->prev = node;
            }
            list->count++;
            return 1;
        }
    }

    // 如果没有找到合适的位置，说明应该插入到链表末尾
    list->last->next = node;
    node->prev = list->last;
    list->last = node;
    list->count++;
    return 1;

error:
    if (node != NULL) {
        if (node->value != NULL) {
            free(node->value);
        }
        free(node);
    }
    return 0;
}