/*
串是由零个或多个字符组成的有限序列。
练习串的顺序存储、赋值、连接，以及朴素匹配和 KMP 匹配。
*/

#include <iostream>

namespace {

#define MAXSIZE 100
typedef struct
{
	char str[MAXSIZE + 1];//包含空字符'\0'
	int length;
}Str1;

typedef struct
{
	char* ch;
	int length;
}Str2;


//初始化串
void initString(Str2& str)
{
	if (str.ch)
	{
		free(str.ch);
		str.ch = NULL;
	}
	str.length = 0;
}


//串的赋值
int strassign(Str2& str, char* ches)
{
	if (str.ch)
	{
		free(str.ch);//释放原串空间
		str.ch = NULL;
	}
	int len = 0;
	char* c = ches;

	while (*c)
	{
		++len;//计算ch的长度
		++c;
	}

	if (len == 0)  //ches为空字符数组
	{
		str.ch = NULL;
		str.length = 0;
		return 1;
	}
	else
	{
		str.ch = (char*)malloc(sizeof(str.length + 1));//多一个空字符'\0'
		if (str.ch == NULL)
			return 0;//没有分配到空间的情况
		else
		{
			c = ches;//c的地址被覆盖，返回*ches的首地址
			for (int i = 0; i <= len; i++)
				str.ch[i] = *c;
			str.length = len;
			return 1;
		}
	}
}


//串连接
int concat(Str2& str, Str2 str1, Str2 str2)
{
	if (str.ch)
	{
		free(str.ch);
		str.ch = NULL;
	}

	str.ch = (char*)malloc(sizeof(str1.length + str2.length + 1));
	if (!str.ch)
		return 0;//没分配到空间

	int i, j;
	for (i = 0; i < str1.length; i++)
		str.ch[i] = str1.ch[i];
	for (j = 0; j < str2.length; j++)
		str.ch[i + j] = str2.ch[j];
	str.ch[i + j] = '\0';
	str.length = str1.length + str2.length;
	return 1;
}


//简单匹配模式串位置
int checkStr(Str2 str, Str2 substr)
{
	int i = 0;
	int j = 0;
	int k = 0;

	while (i < str.length && j < substr.length)
	{
		if (str.ch[i] == substr.ch[j])  //符合要求
		{
			i++;
			j++;
		}
		else							//不符合要求，从str.ch第二个元素重新查找
		{
			j = 0;
			i = ++k;
		}
	}

	if (j >= substr.length)  //防止未完全匹配
		return k;
	else
		return 0;
}


//KMP算法  
void getnext(Str2 substr, int next[])
{
	int i = 1; //(串元素下标从1 - length)
	int j = 0;
	next[1] = 0;

	while (i < substr.length)
	{
		if (j == 0 || substr.ch[i] == substr.ch[j])
			next[++i] = ++j;//前字串的前后缀相等的字符数+1
		else
			j = next[j];//
	}
}
int KMP(Str2 str, Str2 substr, int next[])
{
	int i = 1;
	int j = 1;

	while (i <= str.length || j <= substr.length)
	{
		if (j == 0 || str.ch[i] == substr.ch[j])
			next[++i] = ++j;
		else
			j = next[j];
	}

	if (j > substr.length)
		return i - substr.length;
	else
		return 0;
}

}

extern "C" void runStringMatchDemo(void)
{
    // 在这里调用本节想复习的函数。
}