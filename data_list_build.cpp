/*
练习从数组建立带头结点的单链表。
尾插法保留数组的顺序，头插法得到相反顺序。
*/

#include <iostream>

namespace {

#define MAX 10
struct Sqlist
{
	int data[MAX];
	int length;
};
struct Node
{
	int data;
	struct Node* next;
};
typedef struct DLNode
{
	int data;
	struct DLNode* piror;
	struct DLNode* next;
}DLNode;


void ListNodeR(Node*& C, int a[], int n)
{
	C = (Node*)malloc(sizeof(Node));
	C->next = NULL;
	Node* now = C;
	for (int i = 0; i < n; i++)
	{
		Node* newNode = (Node*)malloc(sizeof(Node));
		newNode->data = a[i];
		now->next = newNode;
		now = now->next;
	}
	now->next = NULL;
}

void ListNodeF(Node*& C, int a[], int n)
{
	C = (Node*)malloc(sizeof(Node));
	C->next = NULL;
	Node* now = C;
	for (int i = 0; i < n; i++)
	{
		Node* newNode = (Node*)malloc(sizeof(Node));
		newNode->data = a[i];
		newNode->next = now->next;
		now->next = newNode;
	}
}

}
