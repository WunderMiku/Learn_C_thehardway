#include <bits/stdc++.h>

#define MAXSIZE 512

using namespace std;

struct ListNode {
	struct ListNode *pre;
	struct ListNode *next;
	void *data;
};

struct List {
	struct ListNode *head;
	struct ListNode *tail;
	int count;
};

void die(const char *message)
{
    if(errno) {
        perror(message);
    } else {
        printf("ERROR: %s\n", message);
    }

    exit(1);
}

struct List *create_list() {
	struct List *list = (struct List *) malloc(sizeof (struct List));
	if(!list) die("Memory Error");
	struct ListNode *head = (struct ListNode *) malloc(sizeof(struct ListNode));
	if(!head) die("Memory Error");
	struct ListNode *tail = (struct ListNode *) malloc(sizeof(struct ListNode));
	if(!tail) die("Memory Error");

	head->next = tail, tail->next = NULL;
	head->pre = NULL, tail->pre = head;

	list->head = head, list->tail = tail;
	list->count = 2;
	
	return list;
}

void *Gethead_valptr(struct List *list) {
	return list->head->next->data;
}

void *Gettail_valptr(struct List *list) {
	return list->tail->pre->data;
}

void back_push(struct List *list, void *dataptr) {
	struct ListNode *tail_node = list->tail;
	struct ListNode *pre_tail = tail_node->pre;

	struct ListNode *new_node = (ListNode *) malloc(sizeof(struct ListNode));
	if(!new_node) die("Memory Error");
	void *local_dataptr = malloc(MAXSIZE);
	if(!local_dataptr) die("Memory Error");
	memcpy(local_dataptr, dataptr, MAXSIZE);
	
	new_node->next = tail_node;
	new_node->pre = tail_node->pre;
	new_node->data = local_dataptr;

	tail_node->pre = new_node;
	pre_tail->next = new_node;
}

void forward_push(struct List *list, void *dataptr) {
	struct ListNode *head_node = list->head;
	struct ListNode *next_head = head_node->next;

	struct ListNode *new_node = (ListNode *) malloc(sizeof(struct ListNode));
	if(!new_node) die("Memory Error");
	void *local_dataptr = malloc(MAXSIZE);
	if(!local_dataptr) die("Memory Error");
	memcpy(local_dataptr, dataptr, MAXSIZE);

	new_node->pre = head_node;
	new_node->next = head_node->next;
	new_node->data = local_dataptr;

	head_node->next = new_node;
	next_head->pre = new_node;
}

void forward_del(struct List *list) {
	if(!list) die("Invalid List");

	struct ListNode *head_node = list->head;
	struct ListNode *first_node = head_node->next;
	struct ListNode *second_node = first_node->next;

	if(!second_node) {
		printf("List is empty!\n");
		return;
	}

	head_node->next = second_node;
	second_node->pre = head_node;
	free(first_node->data);
	free(first_node);
}

void back_del(struct List *list) {
	if(!list) die("Invalid List");

	struct ListNode *tail_node = list->tail;
	struct ListNode *last_node = tail_node->pre;
	struct ListNode *second_node = last_node->pre;

	if(!second_node) {
		printf("List is empty!\n");
		return;
	}

	tail_node->pre = second_node;
	second_node->next = tail_node;
	free(last_node->data);
	free(last_node);
}

void List_destory(struct List *list) {
	if(!list) return;
	
	struct ListNode *node_ptr = list->head;
	while(node_ptr) {
		struct ListNode *next_ptr = node_ptr->next;
		if(node_ptr->data) {
		free(node_ptr->data);
		}
		free(node_ptr);
		node_ptr = next_ptr;
	}
	free(list);
}

int main()
{
	struct List *list = create_list();

	while(true) {
		string op;
		cin >> op;
		if(op == "f") {
			char data[MAXSIZE];
			cin >> data;
			forward_push(list, &data);
		}

		else if(op == "b") {
			char data[MAXSIZE];
			scanf("%s", data);
			back_push(list, &data);
		}

		else if(op == "fg") {
			if(Gethead_valptr(list) != NULL)
			printf("first item in list is : %s\n", (char*)Gethead_valptr(list));
			else
			printf("List is empty\n!");
		}

		else if(op == "bg") {
			if(Gettail_valptr(list) != NULL)
			printf("last item in the list is : %s\n", (char *)Gettail_valptr(list));
			else
			printf("List is empty!\n");
		}

		else if(op == "fd") {
			forward_del(list);
		}

		else if(op == "bd") {
			back_del(list);
		}

		else if(op == "exit") break;
		else {
			printf("Invalid Input\n");
		}
	}
	List_destory(list);

	return 0;
}
