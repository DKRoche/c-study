/*
练习矩阵转置、加法和乘法。
稀疏矩阵用三元组或十字链表记录非零元素及其行列。
*/

#include <iostream>

namespace {

#define MAXSIZE 100
#define M 4
#define N 5
int A[M][N];
typedef struct QLNode
{
	int row, col;//行数列数
	struct QLNode* right, * down;//指向右结点，下结点的指针
	float data;//数据域分量
}QLNode;					//普通结点
typedef struct
{
	int m, n, k;//行数列数，非零结点数
	QLNode* rhead, * chead;//指向两头结点数组的指针
}CrossList;					//头结点


//矩阵转置
void trsmat(int A[][MAXSIZE], int B[][MAXSIZE], int m, int n)
{
	for (int i = 0; i < m; i++)
		for (int j = 0; j < n; n++)
			B[j][i] = A[i][j];
}

//矩阵相加
void addmat(int C[][MAXSIZE], int A[][MAXSIZE], int B[][MAXSIZE], int m, int n)
{
	for (int i = 0; i < m; i++)
		for (int j = 0; j < n; n++)
			C[i][j] = A[i][j] + B[i][j];
}

//矩阵相乘  C[m][k], A[m][n], B[n][k]
void mutmat(int C[][MAXSIZE], int A[][MAXSIZE], int B[][MAXSIZE], int m, int n, int k)
{
	for (int i = 0; i < m; i++)
		for (int j = 0; j < k; j++)
		{
			C[i][j] = 0;
			for (int h = 0; h < n; h++)
				C[i][j] += A[m][h] * B[n][h];
		}
}



//对一个稀疏矩阵A[m][n](float型)，1.建立其三元组B[][3]
//								 2.伪地址表示法：A[i][j]地址为n*(i-1)+j
void createtrimat(float A[][MAXSIZE], int m, int n, float B[][3])
{
	int k = 1;
	for (int i = 0; i < m; i++)
		for (int j = 0; j < n; j++)
			if (A[i][j] != 0)
			{
				B[k][0] = A[i][j];
				B[k][1] = i;
				B[k][2] = j;
				k++;
			}

	B[0][0] = k;
	B[0][1] = m;
	B[0][2] = n;
}

//通过三元组打印矩阵A
void print(float B[][3])
{
	int k = 1;
	for (int i = 0; i < B[0][1]; i++)
	{
		for (int j = 0; j < B[0][2]; j++)
			if (i == (int)B[k][1] && j == (int)B[k][2])
			{
				std::cout << B[k][0] << " ";
				k++;
			}
			else
				std::cout << "0 ";

		std::cout << "\n";
	}
}


//稀疏矩阵的链式存储：1.邻接表
//					 2.十字链表
int createCrossListmat(float A[][MAXSIZE], int m, int n, int k, CrossList& head)
{
	if (head.rhead)
		free(head.rhead);
	if (head.chead)
		free(head.chead);
	head.m = m;
	head.n = n;
	head.k = k;

	//申请头结点数组空间
	if (!(head.rhead = (QLNode*)malloc(sizeof(QLNode) * m)))
		return 0;
	if (!(head.chead = (QLNode*)malloc(sizeof(QLNode) * n)))
		return 0;
	//置空头结点数组空间的Down指针，right指针
	for (int i = 0; i < m; i++)
	{
		head.chead[i].down = NULL;
		head.chead[i].right = NULL;
	}
	for (int j = 0; j < n; j++)
	{
		head.rhead[j].down = NULL;
		head.rhead[j].right = NULL;
	}

	for (int i = 0; i < m; i++)
	{
		QLNode* now = &head.chead[i];//作为遍历的跟踪结点地址
		for (int j = 0; j < n; j++)
		{
			if (A[i][j] != 0)
			{
				QLNode* newNode = (QLNode*)malloc(sizeof(QLNode));
				newNode->row = i;
				newNode->col = j;
				newNode->data = A[i][j];
				newNode->down = NULL;
				newNode->right = NULL;

				now->right = newNode;//链接新结点
				now = newNode;//移动跟踪结点
				head.rhead[j].down = newNode;
				head.rhead[j] = *newNode;
			}
		}
	}
	return 1;
}

}

extern "C" void runMatrixDemo(void)
{
    // 在这里调用本节想复习的函数。
}
