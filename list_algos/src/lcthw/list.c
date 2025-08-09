// File: lcthw/list.c

#include "list.h"
#include "../dbg.h"
#include <stdio.h>

#define MAXSIZE 1000

/**
 * 创建一个新的链表对象
 * 
 * 该函数分配并初始化一个空的链表结构体，
 * 使用calloc确保所有字段都被初始化为0
 * 
 * @return 返回指向新创建链表的指针，如果内存分配失败则返回NULL
 */
List *List_create()
{
    return calloc(1, sizeof(List));
}


 /**
 * 销毁链表并释放所有节点内存
 * @param list 指向要销毁的链表指针
 * 
 * 该函数会遍历链表中的每个节点，释放节点占用的内存，
 * 最后释放链表结构体本身占用的内存。
 */
void List_destroy(List *list)
{
	check(list != NULL, "Cannot destroy a NULL list.");
	check(list->first != NULL || list->count == 0, "List first cannot be NULL if count is not zero.");

    LIST_FOREACH(list, first, next, cur) {
        if(cur->prev != NULL) {
            free(cur->prev);
        }
    }

	if(list->last != NULL) {
    	free(list->last);
	}
	free(list);

	error:
		return;
}


/**
 * 清空链表中的所有元素
 * @param list 指向要清空的链表的指针
 * 
 * 该函数遍历链表中的每个节点，释放每个节点存储的值所占用的内存空间。
 * 注意：此函数只释放节点值的内存，不释放节点本身或其他链表结构的内存。
 */
void List_clear(List *list)
{
	check(list != NULL, "Cannot clear a NULL list.");
	check(list->first != NULL || list->count == 0, "List first cannot be NULL if count is not zero.");

    LIST_FOREACH(list, first, next, cur) {
		if(cur != NULL && cur->value != NULL)
        free(cur->value);
    }

	error:
		return;
}


/**
 * 清空链表元素并销毁链表
 * @param list 指向要清空并销毁的链表指针
 * 
 * 该函数会遍历链表中的每个节点，释放节点存储的值所占用的内存，
 * 同时释放链表节点本身占用的内存，最后释放链表结构体本身的内存。
 */
void List_clear_destroy(List *list)
{	
	check(list != NULL, "Cannot destroy a NULL list.");
	check(list->first != NULL || list->count == 0, "List first cannot be NULL if count is not zero.");


    LIST_FOREACH(list, first, next, cur) {
		if(cur->value != NULL)
			free(cur->value);
		
		
        if(cur->prev) {
			free(cur->prev);
        }
    }

	free(list->last);
    free(list);

	error:
		return;
}

/**
 * 向链表末尾添加一个新节点
 * 
 * @param list 要操作的链表指针，不能为NULL
 * @param value 要添加的值指针，不能为NULL
 * @return 成功返回1，失败返回0
 * 
 * 该函数会在链表末尾创建一个新节点，并将给定的值存储在该节点中。
 * 如果链表为空，则新节点同时成为首节点和尾节点；
 * 如果链表不为空，则将新节点链接到当前尾节点之后，并更新尾节点指针。
 */
int List_push(List *list, void *value, size_t size)
{
	check(list != NULL, "Cannot push to a NULL list.");
	check(value != NULL, "Cannot push a NULL value.");
	check(list->count >= 0, "List count cannot be negative.");
	check(list->first != NULL || list->count == 0, "List first cannot be NULL if count is not zero.");

    ListNode *node = calloc(1, sizeof(ListNode));
    check_mem(node);

    node->value = value;
	node->size = size;

    if(list->last == NULL) {
        list->first = node;
        list->last = node;
    } else {
        list->last->next = node;
        node->prev = list->last;
        list->last = node;
    }

    list->count++;

	return 1;

error:
	if(node != NULL) {
		free(node);
	}
    return 0;
}


/**
 * 从链表尾部弹出一个节点
 * @param list: 要操作的链表指针
 * @return: 成功时返回被移除节点的数据指针，链表为空时返回NULL
 */
void *List_pop(List *list)
{	
	check(list != NULL, "Cannot pop from a NULL list.");
	check(list->first != NULL || list->count == 0, "List first cannot be NULL if count is not zero.");

    ListNode *node = list->last;
    return node != NULL ? List_remove(list, node) : NULL;

	error:
		return NULL;
}


/**
 * 在链表头部插入一个新节点
 * @param list 要操作的链表指针
 * @param value 要插入的节点值的数据指针
 */
void List_unshift(List *list, void *value, size_t size)
{
	check(list != NULL, "Cannot unshift to a NULL list.");
	check(value != NULL, "Cannot unshift a NULL value.");
	check(list->count >= 0, "List count cannot be negative.");
	check(list->first != NULL || list->count == 0, "List first cannot be NULL if count is not zero.");

    ListNode *node = calloc(1, sizeof(ListNode));
    check_mem(node);

    node->value = value;
	node->size = size;

    if(list->first == NULL) {
        list->first = node;
        list->last = node;
    } else {
        node->next = list->first;
        list->first->prev = node;
        list->first = node;
    }

    list->count++;

error:
    return;
}


/**
 * 从链表头部移除并返回第一个节点的数据
 * @param list: 要操作的链表指针
 * @return: 成功时返回被移除节点的数据指针，链表为空时返回NULL
 */
void *List_shift(List *list)
{
	check(list != NULL, "Cannot shift from a NULL list.");
	check(list->first != NULL || list->count == 0, "List first cannot be NULL if count is not zero.");

    ListNode *node = list->first;
    return node != NULL ? List_remove(list, node) : NULL;

	error:
		return NULL;
}


/**
 * 从链表中移除指定节点
 * @param list 要操作的链表指针
 * @param node 要移除的节点指针
 * @return 返回被移除节点存储的数据指针，如果出错则返回NULL
 */
void *List_remove(List *list, ListNode *node)
{
	check(list != NULL, "Cannot remove from a NULL list.");
	check(list->count > 0 && list->first != NULL, "List is empty or invalid.");

    void *result = NULL;

    check(list->first && list->last, "List is empty.");
    check(node, "node can't be NULL");

    if(node == list->first && node == list->last) {
        list->first = NULL;
        list->last = NULL;
    } else if(node == list->first) {
        list->first = node->next;
        check(list->first != NULL, "Invalid list, somehow got a first that is NULL.");
        list->first->prev = NULL;
    } else if (node == list->last) {
        list->last = node->prev;
        check(list->last != NULL, "Invalid list, somehow got a next that is NULL.");
        list->last->next = NULL;
    } else {
        ListNode *after = node->next;
        ListNode *before = node->prev;
        after->prev = before;
        before->next = after;
    }

    list->count--;
    result = node->value;
    free(node);

error:
    return result;
}

/**
 * 复制一个链表
 * @param list 要复制的链表指针
 * @return 成功时返回新创建的链表副本指针，失败时返回NULL
 */
void *List_copy(List *list) {
	check(list != NULL, "Cannot copy a NULL list.");
	check(list->first != NULL || list->count == 0, "List first cannot be NULL if count is not zero.");

	List *copy = List_create();
	check_mem(copy);
	int cr = 0;
	
	LIST_FOREACH(list, first, next, cur) {
		void *value = calloc(1, cur->size);
		check_mem(value);

		memcpy(value, cur->value, cur->size);
		cr = List_push(copy, value, cur->size);
		check(cr, "Failed to push to copy.");
	}

	return copy;

	error:
		if(copy != NULL)
			List_clear_destroy(copy);
		return NULL;
}


/**
 * 将两个链表连接在一起
 * @param list1 - 第一个链表，连接后作为返回结果
 * @param list2 - 第二个链表，其节点将被连接到list1的末尾
 * @return 连接后的链表指针，如果出错则返回NULL
 */
List *connect_lists(List *list1, List *list2) {
	check(list1 != NULL, "Cannot connect a NULL list1.");
	check(list2 != NULL, "Cannot connect a NULL list2.");
	check(list1->first != NULL || list1->count == 0, "List1 first cannot be NULL if count is not zero.");
	check(list2->first != NULL || list2->count == 0, "List2 first cannot be NULL if count is not zero.");

	if(list2->first == NULL) {
		return list1; // If list2 is empty, return list1 as is.
	} else {
		if(list1->last != NULL) {
			// If list1 is not empty, connect the last node of list1 to the first node of list2
			list1->last->next = list2->first;
			list2->first->prev = list1->last;

			list1->last = list2->last;
		} else {
			// list1 is empty, so just set its first and last to list2's first
			list1->first = list2->first;
		}
	}

	list1->count += list2->count;
	free(list2);

	return list1;

	error:
		return NULL;
}

