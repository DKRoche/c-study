/*
练习二叉树的递归遍历、非递归遍历，以及中序线索化。
树：非线性
		存储结构：双亲存储结构，孩子存储结构，孩子兄弟存储结构
		1.满二叉树：分支结点都有左右子结点，叶子结点在最下一层
		2.完全二叉树：结点编号和满结点一样
*/

#include <iostream>

namespace {

#define MAXSIZE 100
typedef struct BTNode
{ 
	char data;
	struct BTNode* lchild;
	struct BTNode* rchild;
}BTNode;				//二叉树

typedef struct TBTNode
{
	char data;
	int ltag, rtag;
	struct TBTNode* lchild;
	struct TBTNode* rchild;
}TNTBode;				//线索二叉树


//二叉树的深度优先遍历算法的递归实现：
//		   1.先序遍历：访问根结点，先序遍历左子树，先序遍历右子树
//		   2.中序遍历：中序遍历左子树，访问根结点，中序遍历右子树
//		   3.后序遍历：后序遍历左子树，后序遍历右子树，访问根结点
//		   4.层次遍历：从左到右，从上到下
void preorder(BTNode* p)
{
	if (p != NULL)
	{
		std::cout << p->data;
		preorder(p->lchild);
		preorder(p->rchild);
	}
}

void inorder(BTNode* p)
{
	if (p != NULL)
	{
		inorder(p->lchild);
		std::cout << p->data;
		inorder(p->rchild);
	}
}

void postorder(BTNode* p)
{
	if (p != NULL)
	{
		postorder(p->lchild);
		postorder(p->rchild);
		std::cout << p->data;
	}
}

void level(BTNode* p)
{
	int front, rear;
	front = rear = 0;
	BTNode* que[MAXSIZE];
	BTNode* q;

	if (p != NULL)
	{
		rear = (rear + 1) % MAXSIZE;
		que[rear] = p;//根结点入队
		while (front != rear) //队列未满
		{
			front = (front + 1) % MAXSIZE;//出列
			q = que[front];
			std::cout << q->data;

			//存储左右子结点
			if (q->lchild != NULL)
			{
				rear = (rear + 1) % MAXSIZE;
				que[rear] = q->lchild;
			}
			if (q->rchild != NULL)
			{
				rear = (rear + 1) % MAXSIZE;
				que[rear] = q->rchild;
			}
		}
	}
}


//二叉树的深度优先遍历算法的非递归实现：自定义一个栈替代系统栈
//1.先序遍历非递归
void preorderNonrecursion(BTNode* bt)
{
	if (bt != NULL)
	{
		BTNode* Stack[MAXSIZE];
		int top = -1;
		BTNode* now;
		Stack[++top] = bt;//根结点入栈
		while (top != -1)  //栈没空
		{
			now = Stack[top--];//出栈
			std::cout << now->data;

			//分别入右左子结点
			if (now->rchild != NULL)
				Stack[++top] = now->rchild;
			if (now->lchild != NULL)
				Stack[++top] = now->lchild;
		}
	}
}

//2.中序遍历非递归
void inorderNonrecursion(BTNode* bt)
{
	if (bt != NULL)
	{
		BTNode* Stack[MAXSIZE];
		int top = -1;
		BTNode* now = bt;
		while (top != -1 || now != NULL)
		{
			while (now != NULL)
			{
				Stack[++top] = now;
				now = now->lchild;
			}
			if (top != -1)
			{
				now = Stack[top--];
				std::cout << now->data;
				now = now->rchild;
			}
		}
	}
}

//3.后序遍历非递归
void postorderNonrecursion(BTNode* bt)
{
	if (bt != NULL)
	{
		BTNode* Stack1[MAXSIZE];
		BTNode* Stack2[MAXSIZE];
		int top1 = -1;
		int top2= -1;
		BTNode* now;
		Stack1[++top1] = bt;//根结点入栈
		while (top1 != -1)  //栈没空
		{
			now = Stack1[top1--];//出栈
			Stack2[++top2] = now;//逆序且互倒存入第二个栈

			//分别入左右结点
			if (now->lchild != NULL)
				Stack1[++top1] = now->lchild; 
			if (now->rchild != NULL)
				Stack2[++top1] = now->rchild; 
		}

		while (top2 != -1)
		{
			now = Stack2[top2--];
			std::cout << now->data;
		}
	}
}


//线索二叉树：对一颗二叉树中所有结点的空指针域按照某种遍历方式 加线索
//中序遍历对二叉树线性化
void inTread(TBTNode* p, TBTNode*& pre)
{
	if (p != NULL)
	{
		inTread(p->lchild, pre);
		if (p->lchild == NULL)
		{
			p->lchild = pre;//pre为头结点
			p->ltag = 1;
		}
		if (pre->rchild == NULL)
		{
			pre->rchild = p;
			pre->rtag = 1;
		}

		pre = p;//移动前驱结点
		inTread(p->rchild, pre);
	}
}

//遍历中序线索二叉树
TBTNode* First(TBTNode* p)
{
	while (p->ltag == 0)
		p = p->lchild;
	return p;//最左下结点
}
TBTNode* Next(TBTNode* p)
{
	if (p->rtag == 0)
		return First(p->rchild);
	else
		return p->rchild;//rtag==1，直接返回后继线索
}
void inorder(TBTNode* root)
{
	for (TBTNode* p = First(root); p != NULL; p = Next(p))
		std::cout << p->data;
}

}

extern "C" void runTreeDemo(void)
{
    // 在这里调用本节想复习的函数。
}
