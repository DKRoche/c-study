/*
练习图的邻接矩阵、邻接表，以及深度优先和广度优先遍历。
图G = (V, E)
		存储方式：1.邻接矩阵(顺序)
				 2.邻接表(链式)
*/

#include <iostream>

namespace {

#define MAXSIZE 100
typedef struct
{
	int no;//顶点编号
	char info;//顶点其他信息
}VertexType;			//顶点类型
typedef struct
{
	int edges[MAXSIZE][MAXSIZE];
	int n, e;//顶点数，边数
	VertexType vex[MAXSIZE];
}MGraph;				//图的邻接矩阵类型


typedef struct node {
	int adjvex; //与顶点相连的邻接点下标(adjoin：邻接)
	struct node* nextNode;
	int info;
} EdgeNode;		//边表节点

typedef struct vnode {
	char vex;       //存储顶点名
	EdgeNode* firstedge; //边表头指针，指向顶点第一个邻接点
} vnode;	    //顶点结构

typedef struct {
	vnode adjlist[MAXSIZE]; //描述图结构的邻接表
	int vexnum;      //结点的数目
	int edgenum;     //边的数目
} AGraph;           //图的邻接表类型


//邻接表图的深度优先搜索遍历(同先序遍历)
int visit[MAXSIZE];//存储已访问顶点的数组
void DFS(AGraph* G, int v)
{
	EdgeNode* now;
	visit[v] = 1;//置已访问
	std::cout << v;
	now = G->adjlist[v].firstedge;//该顶点的第一个结点
	while (now != NULL)
	{
		if (visit[now->adjvex] == 0)
			DFS(G, now->adjvex);
		now = now->nextNode;
	}
}

//图的广度优先搜索遍历(同层次遍历)
void BFS(AGraph* G, int v, int visit[MAXSIZE])
{
	EdgeNode* now;
	int que[MAXSIZE + 1], front = 0, rear = 0;
	int j;
	std::cout << v;
	visit[v] = 1;
	rear = (rear + 1) % (MAXSIZE + 1);
	que[rear] = v;//顶点入队
	while (front != rear)
	{
		front = (front + 1) % (MAXSIZE + 1);//顶点出队
		j = que[front];
		now = G->adjlist[j].firstedge;//该顶点的第一个结点
		while (now != NULL)
		{
			if (visit[now->adjvex] == 0)
			{
				std::cout << now->adjvex;
				visit[now->adjvex] = 1;
				rear = (rear + 1) % (MAXSIZE + 1);
				que[rear] = now->adjvex;
			}
			now = now->nextNode;
		}
	}
}

}

extern "C" void runGraphDemo(void)
{
    // 在这里调用本节想复习的函数。
}
