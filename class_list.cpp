/*
线性表：具有相同特性数据元素的一个有限序列
			顺序表：随机访问，占用连续的存储空间
			链表(默认带头结点)：
*/
#include <iostream>

namespace {

#define MAXSIZE 100
typedef struct
{
	int data[MAXSIZE];
	int length;
}Sqlist;				//顺序表

typedef struct LNode
{
	int date;
	struct LNode* next;
}LNode;					//单链表

typedef struct DLNode
{
	int data;
	struct DLNode* prior;
	struct DLNode* next;
}DLNode;				//双链表


typedef struct 
{
	int data[MAXSIZE];
	int top;//栈顶指针
}SqStack;				//顺序栈

typedef struct LinkNode
{
	int data;
	struct LinkNode* next;
}LinkStack;				//链栈

typedef struct
{
	int data[MAXSIZE];
	int front;//队首指针
	int rear;//队尾指针
}SqQueue;				//顺序队列

typedef struct QNode
{
	int data;
	struct QNode* next;
}QNode;//队结点
typedef struct
{
	QNode* front;
	QNode* rear;
}LinkQueue;				//链队列


//初始化顺序表
void initList(Sqlist& L)
{
	L.length = 0;
}

//查找x的放置位置
int findElem(Sqlist L, int x)
{
	int i, j;
	for (i = 0; i < L.length; i++)
		if (x > L.data[i])     //如果x大于当前元素，则把x放置于此
			return i;

	return i;
}

//放置x
int insertElem(Sqlist& L, int x)		//要改变的变量用引用型
{
	int j;
	int p = findElem(L, x);//插入的位置

	if (p < 0 || p > L.length || L.length == MAXSIZE)
		return -1;

	for (j = L.length - 1; j >= p; j--)
		L.data[j + 1] = L.data[j];//将后面的元素后移一位
	L.data[p] = x;
	++(L.length);

	return 1;
}

//删除元素
int deleteElem(Sqlist& L, int p)
{
	int Elem = L.data[p];

	if (p < 0 || p > L.length - 1)
		return 0;

	for (p; p < L.length - 1; p++)
		L.data[p] = L.data[p+1];//将后面的元素前移一位
	--(L.length);

	return 1;
}



//尾插法创建单链表C
void createListR(LNode*& C, int a[], int n)
{
	int i;
	LNode* newNode, * now;
	C = (LNode*)malloc(sizeof(LNode));
	C->next = NULL;
	now = C;//C的终端结点

	for (i = 0; i < n; i++)
	{
		newNode = (LNode*)malloc(sizeof(LNode));
		newNode->date = a[i];
		now->next = newNode;//创建的新Node接入now
		now = now->next;//新的终端结点
	}

	now->next = NULL;//最后的终端结点指向NULL
}

//头插法创建单链表C  新链表逆序
void createListF(LNode*& C, int a[], int n)
{
	LNode* newNode;
	int i;

	for (i = 0; i < n; i++)
	{
		newNode = (LNode*)malloc(sizeof(LNode));
		newNode->date = a[i];

		newNode->next = C->next;//新结点的next指向上一次C的next
		C->next = newNode;
	}
}

//将两个单链表（递增，带表头）合并成一个单链表
void merge(LNode* A, LNode* B, LNode*& C)
{
	LNode* p = A->next;
	LNode* q = B->next;//代表最小值结点
	LNode* now;//代表新链表的终端结点
	C = A;//给新链表头结点
	C->next = NULL;
	now = C;//now为C的终端结点

	//A，B两个链表没有结束插入
	while (p != NULL || q != NULL)
	{
		if (p->date <= q->date)
		{
			now->next = p;//将p的结点接入now
			now = now->next;//新的终端结点
			p = p->next;//移动接入的单链表
		}
		else
		{
			now->next = q;//或者将q的结点接入now
			now = now->next;
			q = q->next;
		}
	}

	//有一个原始链表已经结束插入，将剩下的链表全部接入now
	if (p == NULL)
		now->next = q;
	else
		now->next = p;
}

//查找单链表是否有结点存储x的结点，存在则删除并返回1，不存在则返回0
int findAndDelete(LNode*& C, int x)
{
	LNode* upRightNode = C;
	LNode* rightNode;
	while (upRightNode->next != NULL)
	{
		if (upRightNode->next->date == x)  //查找正确结点
			break;
		upRightNode = upRightNode->next;
	}

	if (upRightNode->next == NULL)
		return 0;
	else
	{
		upRightNode->next = upRightNode->next->next;//舍弃找到的结点
		rightNode = upRightNode->next;
		free(rightNode);
		return 0;
	}
}



//尾插法创建双链表
void createDlistR(DLNode*& L, int a[], int n)
{
	DLNode* newNode, * now;
	int i;
	L = (DLNode*) malloc(sizeof(DLNode));
	L->prior = NULL;
	L->next = NULL;
	now = L;

	for (i = 0; i < n; i++)
	{
		newNode = (DLNode*)malloc(sizeof(DLNode));
		newNode->data = a[i];

		now->next = newNode;
		newNode->prior = now;
		now = newNode;
	}
	now->next = NULL;
}



//初始化顺序栈
void initStack(SqStack& st)
{
	st.top = MAXSIZE - 1;//栈满状态
	st.top = -1;//栈空状态
}

//进栈
int push(SqStack& st, int x)
{
	if (st.top == MAXSIZE - 1)
		return 0;
	else
	{
		++(st.top);
		st.data[st.top] = x;
		return 1;
	}
}

//出栈
int pop(SqStack& st, int& x)
{
	if (st.top == -1)
		return 0;
	else
	{
		x = st.data[st.top];
		--(st.top);
		return 1;
	}
}


//初始化链栈
void initStack(LinkNode*& lst)
{
	lst = (LinkNode*)malloc(sizeof(LinkNode));
	lst->next = NULL;
}

//进栈.头插法
void push(LinkNode* lst, int x)
{
	LinkNode* newNode = (LinkNode*)malloc(sizeof(LinkNode));
	newNode->next = NULL;

	newNode->data = x;
	newNode->next = lst->next;
	lst->next = newNode;
}

//出栈  出lst后面的元素
int pop(LinkNode* lst, int& x)
{
	if (lst->next == NULL)
		return 0;
	else
	{
		LinkNode* node = lst->next;//出的元素
		x = node->data;
		lst->next = node->next;
		free(node);
		return 1;
	}
}


//初始化顺序队列(循环队列  防止假溢出)
void initQueue(LinkQueue& qu)
{
	qu.front = qu.rear = 0;//队空状态
}						   //rear指向刚入队列的元素位置，front指向刚出队的元素位置

//入队
int enQueue(SqQueue& qu, int x)
{
	if ((qu.rear + 1) % MAXSIZE == qu.front)  //排除队满
		return 0;
	qu.rear = (qu.rear + 1) % MAXSIZE; 
	qu.data[qu.rear] = x;
	return 1;
}

//出队
int deQueue(SqQueue& qu, int& x)
{
	if (qu.front == qu.rear)
		return 0;
	qu.front = (qu.front + 1) % MAXSIZE;
	x = qu.data[qu.front];
	return 1;
}


//初始化链队  不存在队满后上溢
void initQueue(LinkQueue*& lqu)
{
	lqu = (LinkQueue*)malloc(sizeof(LinkQueue));
	lqu->front = lqu->rear = NULL;
}								//front指向第一个入队的元素位置，rear指向最后进队的元素位置

//入队
void enQueue(LinkQueue*& lqu, int x)
{
	QNode* newNode;
	newNode = (QNode*)malloc(sizeof(QNode));
	newNode->data = x;
	newNode->next = NULL;
	if (lqu->rear == NULL)
		lqu->front = lqu->rear = newNode;//队列只有一个结点的情况
	else
	{
		lqu->rear->next = newNode;
		lqu->rear = newNode;
	}
}

//出队
int deQueue(LinkQueue*& lqu, int& x)
{
	QNode* Node;
	if (lqu->rear == NULL)
		return 0;//排除空队
	else
		Node = lqu->front;

	if (lqu->rear == lqu->front)
		lqu->front = lqu->rear = NULL;//队列只有一个结点的情况
	else
		lqu->front = lqu->front->next;

	x = Node->data;
	free(Node);
	return 1;
}

}

//C++ 中专门用于 C 语言与 C++ 混合编程的语法，主要解决的是链接阶段的函数名不一致问题
extern "C" void runLinearListDemo(void)
{
    // 在这里调用本节想复习的函数。
}
