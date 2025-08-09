// File: lcthw/list.h

#ifndef lcthw_List_h
#define lcthw_List_h

#include <stdlib.h>

struct ListNode;

/**
 * 双向链表节点结构体
 * @brief 表示链表中的一个节点，包含指向前一个和后一个节点的指针以及节点值
 * @field next 指向链表中下一个节点的指针
 * @field prev 指向链表中前一个节点的指针
 * @field value 指向节点存储的数据的指针
 */
typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
    void *value;
	size_t size;
} ListNode;

/**
 * 双向链表结构体
 * @brief 表示一个双向链表，维护节点数量以及指向第一个和最后一个节点的指针
 * @field count 链表中节点的数量
 * @field first 指向链表中第一个节点的指针
 * @field last 指向链表中最后一个节点的指针
 */
typedef struct List {
    int count;
    ListNode *first;
    ListNode *last;
} List;

/**
 * 创建一个新的链表
 * @brief 分配并初始化一个空的链表结构
 * @return 成功时返回指向新链表的指针，失败时返回NULL
 */
List *List_create();

/**
 * 销毁链表
 * @brief 释放链表结构本身占用的内存，但不释放节点或节点值占用的内存
 * @param list 指向要销毁的链表的指针
 */
void List_destroy(List *list);

/**
 * 清空链表中的所有节点
 * @brief 释放链表中所有节点占用的内存，但不释放节点值占用的内存，也不释放链表结构本身
 * @param list 指向要清空的链表的指针
 */
void List_clear(List *list);

/**
 * 清空并销毁链表
 * @brief 释放链表中所有节点占用的内存以及链表结构本身占用的内存，但不释放节点值占用的内存
 * @param list 指向要清空并销毁的链表的指针
 */
void List_clear_destroy(List *list);

/**
 * 获取链表中节点的数量
 * @param A 链表指针
 * @return 链表中节点的数量
 */
#define List_count(A) ((A)->count)

/**
 * 获取链表第一个节点的值
 * @param A 链表指针
 * @return 如果链表不为空，返回第一个节点的数据指针；否则返回NULL
 */
#define List_first(A) ((A)->first != NULL ? (A)->first->value : NULL)

/**
 * 获取链表最后一个节点的值
 * @param A 链表指针
 * @return 如果链表不为空，返回最后一个节点的数据指针；否则返回NULL
 */
#define List_last(A) ((A)->last != NULL ? (A)->last->value : NULL)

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
int List_push(List *list, void *value, size_t size);

/**
 * 从链表末尾移除一个节点
 * @brief 移除链表的最后一个节点并返回其值
 * @param list 指向链表的指针
 * @return 被移除节点的数据指针，如果链表为空则返回NULL
 */
void *List_pop(List *list);

/**
 * 在链表开头添加一个节点
 * @brief 将指定值作为新节点添加到链表的开头
 * @param list 指向链表的指针
 * @param value 要添加的值的指针
 */
void List_unshift(List *list, void *value, size_t size);

/**
 * 从链表开头移除一个节点
 * @brief 移除链表的第一个节点并返回其值
 * @param list 指向链表的指针
 * @return 被移除节点的数据指针，如果链表为空则返回NULL
 */
void *List_shift(List *list);

/**
 * 从链表中移除指定节点
 * @brief 从链表中移除指定的节点并返回其值
 * @param list 指向链表的指针
 * @param node 指向要移除的节点的指针
 * @return 被移除节点的数据指针，如果节点不存在则返回NULL
 */
void *List_remove(List *list, ListNode *node);


/**
 * 复制一个链表
 * @param list 要复制的链表指针
 * @return 成功时返回新创建的链表副本指针，失败时返回NULL
 */
void *List_copy(List *list);


/**
 * 将两个链表连接在一起
 * @param list1 - 第一个链表，连接后作为返回结果
 * @param list2 - 第二个链表，其节点将被连接到list1的末尾
 * @return 连接后的链表指针，如果出错则返回NULL
 */
List *connect_lists(List *list1, List *list2);

/**
 * 遍历链表的宏
 * @brief 用于遍历链表中的每个节点
 * @param L 链表指针
 * @param S 起始节点字段名（first或last）
 * @param M 移动方向字段名（next或prev）
 * @param V 用于迭代的变量名
 */
#define LIST_FOREACH(L, S, M, V) ListNode *_node = NULL;\
    ListNode *V = NULL;\
    for(V = _node = L->S; _node != NULL; V = _node = _node->M)

#endif
