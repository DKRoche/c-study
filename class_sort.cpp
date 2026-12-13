/*
复习插入、交换、选择和归并排序，理解各类排序的过程与稳定性。
排序将无序的序列重新排列成有序序列的过程
		稳定性：当待排序序列中有两个及以上相同的关键字时，排序后这些关键字的相对位置没有发生改变就是稳定的
		1.插入类：直接插入，折半插入，希尔排序
		2.交换类：冒泡排序，快速排序
		3.选择类：简单选择，堆排序
		4.归并类：二路归并
		5.基数类：多关键字排序
*/

#include <iostream>
#include <vector>

namespace {



//1.1直接插入排序
void InsertSort(int R[], int n)
{
	int i, j;
	int temp;
	for (i = 1; i < n; i++)
	{
		temp = R[i];//待排元素
		j = i - 1;

		//待排元素已排好的数组比对
		while (j >= 0 && temp < R[j])
		{
			R[j + 1] = R[j];//已排好的数组后挪一位
			--j;
		}
		R[j + 1] = temp;//插入待排元素，若大于R[j]返回原处，若小于R[j]排前面
	}
}

//1.2折半插入排序
void halfInsertSort(int R[], int n)
{
	int temp;
	for (int i = 1; i < n; i++) 
	{
		int low = 0;
		int hight = i - 1;//已排序的数组最高下标
		temp = R[i];//待排元素

		while (hight >= low) 
		{
			int mid = (low + hight) / 2;//已排序的数组中间元素
			if (R[mid] > temp) 
				hight = mid - 1;
			else 
				low = mid + 1;
		}
		for (int j = i - 1; j > hight; j--) 
			R[j + 1] = R[j];

		R[hight + 1] = temp;
	}
}

//1.3希尔排序(缩小增量排序):1.增量 n / 2的k方	  时间复杂度O(n的2方)
//						  2.增量 2的k方 + 1    时间复杂度O(n的1.5次方)
void shellSort(int R[], int n)
{
	for (int gap = n / 2; gap > 0; gap /= 2)
	{
		for (int i = gap; i < n; i++)
		{
			int temp = R[i];
			int j = i;
			while (j >= gap && R[j - gap] > temp)
			{
				R[j] = R[j - gap];
				j -= gap;
			}
			R[j] = temp;
		}
	}
}


//2.1冒泡排序		
void BubbleSort(int R[], int n)
{
	int i, j;
	int temp;
	for (i = n - 1; i > 0; i--)
		for (j = 0; j < n; j++)
		{
			if (R[j + 1] > R[j])
			{
				temp = R[j + 1];
				R[j + 1] = R[j];
				R[j] = temp;
			}
		}
}

//2.2快速排序		时间复杂度O(n的2方)，空间复杂度O(logn)
void QuickSort(int R[], int low, int high)
{
	int i = low, j = high;
	int temp;
	if (i < j)
	{
		temp = R[i];//定点
		while (j > i && R[j] > temp)
			j--;
		if (j > i)
			R[i] = R[j];//右边找到比temp小的数，放在左边

		while (i < j && R[i] < temp)
			i++;
		if (i <j)
			R[j] = R[i];//左边找到比temp大的数，放在右边
	}
	R[i] = temp;//ij相遇，把temp放入

	QuickSort(R, low, i - 1);//递归定点左边的数
	QuickSort(R, i + 1, high);//递归定点右边的数
}


//3.1简单选择排序
void  SelectSort(int R[], int n)
{
	int i, j;
	int k;
	int temp;
	for (i = 0; i < n; i++)
	{
		k = i;//定点
		for (j = i + 1; j < n; j++)
		{
			if (R[j] < R[k])
				k = j;//找出最小的元素
		}

		temp = R[k];
		R[k] = R[i];
		R[i] = temp;
	}
}


void Sift(int R[], int low, int high)  //从数组下标1开始
{
	int i = low, j = 2 * i;//R[j]时R[i]的左孩子
	int temp = R[i];
	while (j <= high)
	{
		if (j < high && R[j] < R[j + 1])  //若右孩子较大，则把j指向右孩子
			j++;

		if (temp < R[j])  //进行交换，使父节点最大
		{
			R[i] = R[j];
			i = j;
			j = 2 * i;
		}
		else
			break;
	}

	R[i] = temp;//i此时指向最小的结点，放入原来的父节点
}

//4.1堆排序		时间复杂度O(nlogn)
void heapSort(int R[], int n)
{
	int i;
	int temp;
	for (i = n / 2; i >= 1; i--)  //建立初始堆，从倒数第二层最后一个递减排序
		Sift(R, i, n);
	for (i = n; i >= 2; i--)	  
	{
		temp = R[1];
		R[1] = R[i];
		R[i] = temp;	//把最大的数交换到最后
		Sift(R, 1, i - 1);//交换后再排序
	}
}


void merge(int R[], int low, int mid, int high)
{
	std::vector<int> temp;
	temp.reserve(high - low + 1);
	int left = low;
	int right = mid + 1;
	while (left <= mid && right <= high)
	{
		if (R[left] <= R[right])
			temp.push_back(R[left++]);
		else
			temp.push_back(R[right++]);
	}
	while (left <= mid)
		temp.push_back(R[left++]);
	while (right <= high)
		temp.push_back(R[right++]);

	for (int i = low; i <= high; i++)
		R[i] = temp[i - low];
}

//5.1二路归并排序			时间复杂度O(nlogn)，空间复杂度O(n)
void mergeSort(int R[], int low, int high)
{
	if (low < high)
	{
		int mid = (low + high) / 2;
		mergeSort(R, low, mid);
		mergeSort(R, mid + 1, high);
		merge(R, low, mid, high);
	}
}


//6.1多关键字排序		时间复杂度O(d(n+rd))，空间复杂度O(rd)

}

extern "C" void runSortDemo(void)
{
    // 在这里调用本节想复习的函数。
}
