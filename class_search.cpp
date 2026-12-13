/*
查找：给定一个值k，在含有n个记录的表中找出关键字等于k的记录
		平均查找长度ASL = Σpc		查找成功ASL1=(n+1)/2，查找失败ASL2=n
		1.顺序查找
		2.折半查找(有序)
		3.分块查找
		4.二叉树查找
*/
#include <iostream>

namespace {

#define MAXSIZE 100
typedef struct
{
	int key;//最大关键字
	int low, high;
}indexElem;			//块

typedef struct BTNode
{
	int key;
	struct BTNode* lchild;
	struct BTNode* rchild;
}BTNode;			//二叉树结点


//1.顺序查找
int Search(int R[], int n, int k)
{
	int i;
	for (i = 0; i < n; i++)
	{
		if (R[i] == k)
			return i;
	}
	return 0;
}

//2.折半查找(有序)
int Halfsearch(int R[], int low, int high, int k)
{
	int mid;
	while (low <= high)
	{
		mid = (low + high) / 2;
		if (R[mid] == k)
			return k;
		if (R[mid] > k)
			high = mid - 1;
		if (R[mid] < k)
			low = mid + 1;
	}
	return 0;
}

//3.分块查找：分成若干块，块之间顺序排列，另建索引表存储每块的最大值
int BlockingSearch(int R[], indexElem indexlist[], int k)
{
	int i, j;
	i = 0;
	while (i < 3 && k > indexlist[i].key)  //分成3个块
		i++;
	if (i >= 3)
		return -1;

	j = indexlist[i].low;//块内查找
	while (j <= indexlist[i].high && R[j] != k)
		j++;
	if (j > indexlist[i].high)
		return -1;

	return j;
}

//4.二叉树查找
BTNode* BSTSearch(BTNode* bt, int k)
{
	if (bt == NULL)
		return NULL;
	else
	{
		if (bt->key == k)
			return bt;
		if (bt->key > k)
			return BSTSearch(bt->lchild, k);
		return BSTSearch(bt->rchild, k);
	}
}

}

extern "C" void runSearchDemo(void)
{
    // 在这里调用本节想复习的函数。
}
