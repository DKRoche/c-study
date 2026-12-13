/*
 * 复习 C 的运算符、输入输出、数组、指针、字符串、动态内存和结构体。
 * 每个练习都写成 void 函数，在文件末尾的 main() 里选择要运行的练习。
 * 固定结果写在输出语句旁边，需要输入的练习附有一组示例。
 */

#define _CRT_SECURE_NO_WARNINGS
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 前置 ++ 先加再取值，后置 ++ 先取值再加。
void runIncrementDemo(void)
{
    int a = 1;
    int b = 1;
    int aPost = a++;
    int bPre = ++b;

    printf("a = %d\n", a);          // 2
    printf("aPost = %d\n", aPost);  // 1
    printf("b = %d\n", b);          // 2
    printf("bPre = %d\n", bPre);    // 2
}

// 用 for 循环累加 1 + 1/2 + 1/4 + …，示例输入 3。
void runSeriesDemo(void)
{
    int limit;
    printf("Enter the number of terms: ");
    if (scanf("%d", &limit) != 1) {
        return;
    }

    double time = 0;
    double power = 1;
    for (int i = 0; i < limit; i++, power *= 2.0) {
        time += 1.0 / power;
        printf("time = %f when terms = %d.\n", time, i + 1);  // 依次为 1.000000、1.500000、1.750000
    }
}

static double power(double x, int exp)
{
    double result = 1;
    for (int i = 0; i < exp; i++) {
        result *= x;
    }
    return result;
}

// 循环计算非负整数次幂，示例输入 2 3，输入 q 结束。
void runPowerDemo(void)
{
    double x;
    int exp;

    puts("Enter a number and a nonnegative integer exponent (q to quit):");
    while (scanf("%lf%d", &x, &exp) == 2) {
        if (exp < 0) {
            puts("The exponent must be nonnegative.");
        } else {
            printf("%.3g to the power %d is %.5g\n", x, exp, power(x, exp));  // 2 to the power 3 is 8
        }
        puts("Enter the next pair (q to quit):");
    }
}

// 逐个读取字符，空格原样输出，其余字符的编码加 1。示例输入 ab c。
void runCharShiftDemo(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        putchar(ch == ' ' ? ch : ch + 1);  // 依次输出 b、c、空格、d
    }
    putchar('\n');
}

static void skipLine(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        // 读到本行结束。
    }
}

// scanf 读完 abc 后，getchar 会先读到同一行剩下的换行符。
void runPasswordBufferDemo(void)
{
    char password[20];
    printf("请输入密码> ");
    if (scanf("%19s", password) != 1) {
        return;
    }

    puts("请确认密码(Y/N)> ");
    int ch = getchar();  // 输入 abc 并回车时，这里读到 '\n'。
    if (ch == 'Y') {
        puts("确认成功");
    } else {
        puts("确认失败");  // 示例输入 abc 后回车时的结果。
    }
}

// 丢掉密码所在行剩下的内容，再读确认键。示例分两行输入 abc、Y。
void runPasswordConfirmDemo(void)
{
    char password[20];
    printf("请输入密码> ");
    if (scanf("%19s", password) != 1) {
        return;
    }
    skipLine();

    printf("请确认密码(Y/N)> ");
    int ch = getchar();
    if (ch == 'Y') {
        puts("确认成功");  // 输入 Y
    } else {
        puts("确认失败");  // 输入 N
    }
}

// 辗转相除法求两个非负整数的最大公约数。示例输入 12 18。
void runGcdDemo(void)
{
    int m;
    int n;
    printf("请输入两个非负整数> ");
    if (scanf("%d%d", &m, &n) != 2 || m < 0 || n < 0) {
        return;
    }

    while (n != 0) {
        int t = m % n;
        m = n;
        n = t;
    }
    printf("最大公约数为 %d\n", m);  // 6
}

// 仅用于这个小整数示例。a、b 相加时可能溢出。
static void swapAdd(int* a, int* b)
{
    *a = *a + *b;
    *b = *a - *b;
    *a = *a - *b;
}

static void swapXor(int* a, int* b)
{
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// 传地址交换原变量，比较加减和异或两种方法。
void runSwapDemo(void)
{
    int a = 2;
    int b = 5;

    swapAdd(&a, &b);
    printf("%d %d\n", a, b);  // 5 2
    swapXor(&a, &b);
    printf("%d %d\n", a, b);  // 2 5
}

// 观察 signed char 和 short 提升到 int 后如何参与比较。
void runIntegerPromotionDemo(void)
{
    signed char a = -74;  // 在本项目中，二进制位对应 0xb6。
    short b = -18944;     // 对应 0xb600。
    unsigned int c = 0xb6000000u;

    printf("%d\n", a == 0xb6);        // 0，a 提升后仍是 -74
    printf("%d\n", b == 0xb600);      // 0，b 提升后仍是 -18944
    printf("%d\n", c == 0xb6000000u); // 1
}

// getchar 用 int 接收，才能同时表示字符和 EOF。Windows 控制台用 Ctrl+Z 后回车结束。
void runEchoDemo(void)
{
    int ch;
    while ((ch = getchar()) != EOF) {
        putchar(ch);  // 输入 abc 并回车，原样回显 abc 和换行。
    }
}

static int countOnes(unsigned int n)
{
    int count = 0;
    while (n != 0) {
        n &= n - 1;  // 每次清除最低位的一个 1。
        count++;
    }
    return count;
}

// 统计二进制里 1 的个数。示例输入 13（二进制 1101）。
void runBinaryOnesDemo(void)
{
    unsigned int n;
    if (scanf("%u", &n) == 1) {
        printf("%d\n", countOnes(n));  // 3
    }
}

static void put1(const char* str)
{
    while (*str != '\0') {
        putchar(*str++);
    }
}

static int put2(const char* str)
{
    int count = 0;
    while (*str != '\0') {
        putchar(*str++);
        count++;
    }
    putchar('\n');
    return count;
}

// 用指针遍历字符串，比较只输出和同时统计字符数的写法。
void runStringOutputDemo(void)
{
    put1("If I'd have much money, ");
    put1("as I could spend,\n");  // 两次 put1 拼成一行。
    int count = put2("I never would cry old chairs to mend.");
    printf("I counted %d characters.\n", count);  // I counted 37 characters.
}

static void fit(char* str, size_t length)
{
    if (strlen(str) > length) {
        str[length] = '\0';
    }
}

// 在指定位置写入 '\0'，观察字符串的可见范围。
void runStringTruncateDemo(void)
{
    char msg[] = "Things should be as simple as possible," "but not simpler";

    puts(msg);        // Things should be as simple as possible,but not simpler
    fit(msg, 38);
    puts(msg);        // Things should be as simple as possible
    puts(msg + 39);   // but not simpler
}

static int stringLength(const char* str)
{
    int count = 0;
    while (*str++ != '\0') {
        count++;
    }
    return count;
}

static void reverseString(char* str)
{
    int left = 0;
    int right = stringLength(str) - 1;
    while (left < right) {
        char temp = str[left];
        str[left] = str[right];
        str[right] = temp;
        left++;
        right--;
    }
}

// 从字符串两端向中间交换字符。
void runStringReverseDemo(void)
{
    char str[] = "abcdef";
    reverseString(str);
    printf("%s\n", str);                 // fedcba
    printf("%d\n", stringLength(str));   // 6
}

static double recursivePower(double x, int exp)
{
    if (exp == 0) {
        return 1;
    }

    double half = recursivePower(x, exp / 2);  // 每次把指数减半。
    double square = half * half;
    if (exp % 2 == 0) {
        return square;
    }
    return exp > 0 ? square * x : square / x;
}

// 用递归计算整数次幂，也可以计算负指数。示例输入 2 -3。
void runRecursivePowerDemo(void)
{
    double x;
    int exp;
    if (scanf("%lf%d", &x, &exp) != 2 || (x == 0 && exp < 0)) {
        return;
    }
    printf("%f\n", recursivePower(x, exp));  // 0.125000
}

enum { MATRIX_COLS = 4 };

static int sumArray(const int arr[], int length)
{
    int sum = 0;
    for (int i = 0; i < length; i++) {
        sum += arr[i];
    }
    return sum;
}

static void sumRows(const int arr[][MATRIX_COLS], int rows)
{
    for (int r = 0; r < rows; r++) {
        printf("row %d: sum = %d\n", r, sumArray(arr[r], MATRIX_COLS));  // 20、24、36
    }
}

static void sumColumns(const int arr[][MATRIX_COLS], int rows)
{
    for (int c = 0; c < MATRIX_COLS; c++) {
        int sum = 0;
        for (int r = 0; r < rows; r++) {
            sum += arr[r][c];
        }
        printf("col %d: sum = %d\n", c, sum);  // 17、19、21、23
    }
}

static int sumMatrix(const int (*arr)[MATRIX_COLS], int rows)
{
    int sum = 0;
    for (int r = 0; r < rows; r++) {
        sum += sumArray(arr[r], MATRIX_COLS);
    }
    return sum;
}

// 给函数传二维数组，分别求每行、每列和所有元素的和。
void runMatrixSumDemo(void)
{
    const int arr[3][MATRIX_COLS] = {
        { 2, 4, 6, 8 },
        { 3, 5, 7, 9 },
        { 12, 10, 8, 6 }
    };

    sumRows(arr, 3);
    sumColumns(arr, 3);
    printf("Sum of all elements = %d\n", sumMatrix(arr, 3));  // 80
}

// 指针数组可以存普通变量的地址，也可以存每个数组的首元素地址。
void runPointerArrayDemo(void)
{
    int a = 10;
    int b = 20;
    int c = 30;
    int* arr1[] = { &a, &b, &c };

    for (int i = 0; i < 3; i++) {
        printf("%d\n", *arr1[i]);  // 10、20、30
    }

    int a1[] = { 1, 2, 3, 4, 5 };
    int a2[] = { 2, 3, 4, 5, 6 };
    int a3[] = { 3, 4, 5, 6, 7 };
    int* arr2[] = { a1, a2, a3 };

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d%s", arr2[i][j], j == 4 ? "\n" : " ");  // 每行依次从 1、2、3 开始
        }
    }
}

// 根据运行时行数创建数组。支持 VLA 的编译器可以直接使用变量作为数组长度。
void runVariableArrayDemo(void)
{
    const int a1[][MATRIX_COLS] = {
        { 2, 4, 6, 8 },
        { 3, 5, 7, 9 },
        { 12, 10, 8, 6 }
    };
    const int a2[][6] = {
        { 20, 30, 40, 50, 60, 70 },
        { 5, 6, 7, 8, 9, 10 }
    };
    enum { COLS = 10 };
    int rows = 3;
    int cols = COLS;

#if defined(_MSC_VER) || defined(__STDC_NO_VLA__)
    // MSVC 用 malloc 分配 rows 行，arr[i][j] 的访问方式相同。
    int (*arr)[COLS] = malloc((size_t)rows * sizeof *arr);
    if (arr == NULL) {
        puts("Memory allocation failed.");
        return;
    }
#else
    int arr[rows][cols];
#endif

    int sum = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            arr[i][j] = i * j + j;
        }
        sum += sumArray(arr[i], cols);
    }

    printf("3x4 sum = %d\n", sumMatrix(a1, 3));                         // 80
    printf("2x6 sum = %d\n", sumArray(a2[0], 6) + sumArray(a2[1], 6));  // 315
    printf("3x10 sum = %d\n", sum);                                    // 270

#if defined(_MSC_VER) || defined(__STDC_NO_VLA__)
    free(arr);
#endif
}

// 用复合字面量在需要时创建临时数组。
void runCompoundLiteralDemo(void)
{
    const int* a = (const int[]){ 10, 20 };
    const int (*b)[MATRIX_COLS] = (const int[][MATRIX_COLS]){
        { 1, 2, 3, 4 },
        { -1, -2, -3, -4 }
    };

    printf("total1 = %d\n", sumArray(a, 2));                              // 30
    printf("total2 = %d\n", sumMatrix(b, 2));                             // 0
    printf("total3 = %d\n", sumArray((const int[]){ 4, 4, 4, 4 }, 4));    // 16
}

// 读取一行，去掉换行符，丢掉缓冲区装不下的剩余字符。
static char* readLine(char* str, int length)
{
    if (fgets(str, length, stdin) == NULL) {
        return NULL;
    }

    char* end = strchr(str, '\n');
    if (end != NULL) {
        *end = '\0';
    } else {
        skipLine();
    }
    return str;
}

// 对比字符串的读写方式。示例依次输入 Tom、Amy、Rob May，各占一行。
void runStringInputDemo(void)
{
    char words[5];

    puts("Enter a short string:");
    // 原练习的 gets 不限制长度，改用基于 fgets 的 readLine。
    if (readLine(words, sizeof words) == NULL) {
        return;
    }

    printf("%s\n", words);  // Tom
    puts(words);            // Tom，puts 会补一个换行符。

    puts("Enter another short string:");
    if (fgets(words, sizeof words, stdin) == NULL) {
        return;
    }

    puts(words);          // Amy，fgets 已保留输入的换行符，puts 再补一个。
    fputs(words, stdout); // Amy，fputs 只输出缓冲区里的内容。
    if (strchr(words, '\n') == NULL) {
        skipLine();
        putchar('\n');
    }

    char name1[4];
    char name2[4];
    puts("Enter two names:");
    int count = scanf("%3s %3s", name1, name2);  // 每个 %3s 最多读取三个字符。
    if (count == 2) {
        printf("read %d names %s and %s.\n", count, name1, name2);  // read 2 names Rob and May.
    }
}

// fgets 分段读取，fputs 原样回显。输入 hello，再输入空行。
void runEchoLinesDemo(void)
{
    char words[10];
    puts("Enter strings (empty line to quit):");
    int atLineStart = 1;
    while (fgets(words, sizeof words, stdin) != NULL) {
        if (atLineStart && words[0] == '\n') {
            break;
        }
        fputs(words, stdout);  // hello，输入比缓冲区长时分几次输出。
        atLineStart = strchr(words, '\n') != NULL;
    }
    puts("done.");
}

// 每行只保留前 9 个字符。输入 abcdefghijkl，再输入空行。
void runShortLineDemo(void)
{
    char words[10];
    puts("Enter strings (empty line to quit):");
    while (readLine(words, sizeof words) != NULL && words[0] != '\0') {
        printf("%s\n", words);  // abcdefghi
    }
    puts("Done.");
}

// 对比数组名、整个数组的地址和其中的元素地址。
void runArrayAddressDemo(void)
{
    int arr[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    int* p = arr;
    for (int i = 0; i < 10; i++, p++) {
        printf("arr[%d] = %d, &arr[%d] = %p\n", i, *p, i, (void*)p);  // 元素依次为 0 到 9
    }

    printf("%p  %p\n", (void*)arr, (void*)(arr + 1));    // 从第 1 个元素移到第 2 个元素。
    printf("%p  %p\n", (void*)&arr, (void*)(&arr + 1));  // 跨过整个数组。
    printf("&arr[4] - arr = %td\n", &arr[4] - arr);      // 4，指针相减以元素为单位。

    int arrs[][4] = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            printf("&arrs[%d][%d] = %p\n", i, j, (void*)&arrs[i][j]);  // 各元素地址
        }
    }
    printf("   arrs = %p,    arrs + 1 = %p\n", (void*)arrs, (void*)(arrs + 1));          // 跨过一行。
    printf("arrs[0] = %p, arrs[0] + 1 = %p\n", (void*)arrs[0], (void*)(arrs[0] + 1));  // 跨过一个 int。
    printf("  *arrs = %p,   *arrs + 1 = %p\n", (void*)*arrs, (void*)(*arrs + 1));      // 同上。
    printf("*(*(arrs + 2) + 1) = %d\n", *(*(arrs + 2) + 1));                          // 6
}

// 复制字符串指针，两个指针变量各有地址，保存的指针值相同。
void runStringPointerDemo(void)
{
    const char* msg = "Don't be a fool.";
    const char* copy = msg;

    printf("%s\n", copy);  // Don't be a fool.
    printf("msg = %s, &msg = %p, value = %p\n", msg, (void*)&msg, (void*)msg);
    printf("copy = %s, &copy = %p, value = %p\n", copy, (void*)&copy, (void*)copy);
    // 两行的 value 相同，&msg 和 &copy 是两个不同的地址。
}

// 对比自增作用在指针上和作用在指针指向的整数上。
void runPointerIncrementDemo(void)
{
    int data[] = { 100, 200 };
    int moreData[] = { 300, 400 };
    int* p1 = data;
    int* p2 = data;
    int* p3 = moreData;

    printf("%d %d %d\n", *p1, *p2, *p3);        // 100 100 300
    printf("%d %d %d\n", *p1++, *++p2, (*p3)++);  // 100 200 300
    printf("%d %d %d\n", *p1, *p2, *p3);        // 200 200 301，只有 moreData 的元素值变了。
}

// 对比指向一个元素的指针和指向整个数组的指针。
void runArrayPointerDemo(void)
{
    int arr[10] = { 0 };
    int* p1 = arr;
    int (*p2)[10] = &arr;

    printf("%p\n", (void*)p1);       // 数组首元素地址。
    printf("%p\n", (void*)p2);       // 整个数组的地址，起始位置与上面相同。
    printf("%p\n", (void*)(p1 + 1)); // 前进一个 int。
    printf("%p\n", (void*)(p2 + 1)); // 前进一个含 10 个 int 的数组。
}

// 练习字符串的复制、拼接、比较和格式化。示例输入 rose。
void runStringLibraryDemo(void)
{
    char name[32];
    char flower[80];
    char shortName[4];
    char formal[128];
    const char addon[] = "s are very good!";

    puts("Write a kind of flower you like:");
    if (readLine(name, sizeof name) == NULL) {
        return;
    }

    strcpy(flower, name);
    printf("%s\n", flower);  // rose
    strcat(flower, addon);
    printf("%s\n", flower);  // roses are very good!

    strcpy(flower, name);
    strncat(flower, addon, 1);
    printf("%s\n", flower);  // roses

    strncpy(shortName, name, sizeof shortName - 1);
    shortName[sizeof shortName - 1] = '\0';  // 达到截取长度时，手动补上终止符。
    printf("%s\n", shortName);                      // ros
    printf("%d\n", strcmp(name, "rose"));           // 0，两个字符串相同。
    printf("%d\n", strncmp(name, shortName, 3));     // 0，前 3 个字符相同。
    snprintf(formal, sizeof formal, "%s, %s", flower, shortName);
    puts(formal);  // roses, ros
}

int gi = 10;              // 外部链接。
static int stayHome = 20; // 内部链接。

static void tryStatic(void)
{
    int fade = 1;
    static int stay = 1;
    printf("fade = %d and stay = %d\n", fade++, stay++);  // 第一次演示时 fade 始终为 1，stay 依次为 1、2、3。
}

// 对比自动变量、register 变量、全局变量和局部静态变量。
void runStorageDemo(void)
{
    auto int a = 1;
    register int b = 2;  // register 变量不能使用 & 取址。
    extern int gi;

    printf("%d\n", a);         // 1
    printf("%d\n", b);         // 2
    printf("%d\n", gi);        // 10
    printf("%d\n", stayHome);  // 20
    for (int i = 0; i < 3; i++) {
        tryStatic();
    }
}

// 用 malloc 申请数组，用 free 释放。示例输入 3，再输入 1.5 2.5 3.5。
void runMallocDemo(void)
{
    int max;
    puts("What is the maximum number of entries?");
    if (scanf("%d", &max) != 1 || max <= 0 || (size_t)max > SIZE_MAX / sizeof(double)) {
        return;
    }

    double* values = malloc((size_t)max * sizeof *values);
    if (values == NULL) {
        puts("Memory allocation failed.");
        return;
    }

    puts("Enter the values (q to quit):");
    int count = 0;
    while (count < max && scanf("%lf", &values[count]) == 1) {
        count++;
    }

    printf("Here are your %d entries:\n", count);  // 3
    for (int i = 0; i < count; i++) {
        printf("%.2f\n", values[i]);  // 1.50、2.50、3.50
    }
    free(values);
}

// 用 .、(*指针). 和 -> 访问同一个结构体的成员。
void runBookDemo(void)
{
    struct Book {
        char name[20];
        char id[20];
        int price;
    };

    struct Book book = { "C语言", "cc202005011", 55 };

    printf("书名: %s\n", book.name);  // C语言
    printf("书号: %s\n", book.id);    // cc202005011
    printf("定价: %d\n", book.price); // 55

    struct Book* p = &book;
    printf("书名: %s\n", (*p).name);  // C语言
    printf("书号: %s\n", (*p).id);    // cc202005011
    printf("定价: %d\n", (*p).price); // 55

    printf("书名: %s\n", p->name);  // C语言
    printf("书号: %s\n", p->id);    // cc202005011
    printf("定价: %d\n", p->price); // 55
}

// 用结构体指针访问结构数组，以及其中嵌套的姓名成员。
void runStructPointerDemo(void)
{
    struct Name {
        char first[20];
        char last[20];
    };
    struct Person {
        struct Name name;
        char favFood[20];
        char job[20];
        float income;
    };

    struct Person people[] = {
        { { "Ewen", "Helov" }, "rice", "run", 10000.0f },
        { { "holly", "jot" }, "noodle", "swim", 20000.0f }
    };
    struct Person* p = people;

    printf("address #1: %p, #2: %p\n", (void*)&people[0], (void*)&people[1]);
    printf("pointer #1: %p, #2: %p\n", (void*)p, (void*)(p + 1));  // 分别对应上一行的两个地址。
    printf("%.2f %.2f\n", p->income, (*p).income);                // 10000.00 10000.00

    p++;
    printf("%s %s\n", p->favFood, p->name.last);  // noodle jot
}

static char* readName(const char* prompt)
{
    char text[80];
    puts(prompt);
    if (readLine(text, sizeof text) == NULL) {
        return NULL;
    }

    char* name = malloc(strlen(text) + 1);
    if (name != NULL) {
        strcpy(name, text);
    }
    return name;
}

// 读入姓名后按实际长度申请内存。示例分两行输入 Tom、Lee。
void runNameLengthDemo(void)
{
    struct NameCount {
        char* first;
        char* last;
        size_t letters;
    };

    struct NameCount person = { 0 };
    person.first = readName("Enter first name:");
    if (person.first == NULL) {
        return;
    }
    person.last = readName("Enter last name:");
    if (person.last != NULL) {
        person.letters = strlen(person.first) + strlen(person.last);  // strlen 数的是字节。
        printf("%s %s, your name contains %zu letters.\n",
            person.first, person.last, person.letters);  // Tom Lee, your name contains 6 letters.
    }

    free(person.first);
    free(person.last);
}

// 伸缩型数组成员放在结构体末尾，申请内存时为数组元素加上额外空间。
void runFlexibleArrayDemo(void)
{
    struct Scores {
        size_t count;
        double average;
        double score[];
    };

    const size_t count = 5;
    struct Scores* p = malloc(sizeof *p + count * sizeof p->score[0]);
    if (p == NULL) {
        puts("Memory allocation failed.");
        return;
    }

    p->count = count;
    double total = 0;
    for (size_t i = 0; i < p->count; i++) {
        p->score[i] = 20.0 - (double)i;
        total += p->score[i];
    }
    p->average = total / (double)p->count;

    printf("Score: ");
    for (size_t i = 0; i < p->count; i++) {
        printf("%g ", p->score[i]);  // 20 19 18 17 16
    }
    printf("\nAverage: %g\n", p->average);  // 18

    free(p);
}

// 用枚举和 switch 选择颜色。输入 red，再输入空行结束。
void runEnumDemo(void)
{
    enum Color { red, orange, yellow, green, blue, violet };
    const char* colors[] = { "red", "orange", "yellow", "green", "blue", "violet" };
    char choice[30];

    puts("Enter a color (empty line to quit):");
    while (readLine(choice, sizeof choice) != NULL && choice[0] != '\0') {
        enum Color color;
        for (color = red; color <= violet; color++) {
            if (strcmp(choice, colors[color]) == 0) {
                break;
            }
        }

        switch (color) {
        case red:    puts("Roses are red.");         break;  // 输入 red
        case orange: puts("Poppies are orange.");    break;  // 输入 orange
        case yellow: puts("Sunflowers are yellow."); break;  // 输入 yellow
        case green:  puts("Grass is green.");        break;  // 输入 green
        case blue:   puts("Bluebells are blue.");    break;  // 输入 blue
        case violet: puts("Violets are violet.");    break;  // 输入 violet
        default:     puts("Wrong input.");           break;
        }
        puts("Next color, please (empty line to quit):");
    }
    puts("Done.");
}

struct Film {
    char title[50];
    int rating;
};

static int readRating(void)
{
    int rating;
    puts("Enter your rating <0~10>:");
    int read = scanf("%d", &rating);
    skipLine();
    if (read != 1 || rating < 0 || rating > 10) {
        puts("Invalid rating.");
        return -1;
    }
    return rating;
}

// 用结构数组保存最多 5 部电影。依次输入 Toy Story、9 和空行。
void runMovieArrayDemo(void)
{
    enum { MAX_FILMS = 5 };
    struct Film movies[MAX_FILMS];
    int count = 0;

    while (count < MAX_FILMS) {
        puts("Enter a movie title (empty line to quit):");
        if (readLine(movies[count].title, sizeof movies[count].title) == NULL ||
            movies[count].title[0] == '\0') {
            break;
        }
        int rating = readRating();
        if (rating < 0) {
            break;
        }
        movies[count].rating = rating;
        count++;
    }

    if (count == 0) {
        puts("No data entered.");
    } else {
        puts("Here is the movies list:");
        for (int i = 0; i < count; i++) {
            printf("%s: rating %d\n", movies[i].title, movies[i].rating);  // Toy Story: rating 9
        }
    }
    puts("Done.");
}

struct FilmNode {
    struct Film film;
    struct FilmNode* next;
};

// 用链表给每部电影单独分配节点。依次输入 Toy Story、9 和空行。
void runMovieListDemo(void)
{
    struct FilmNode* head = NULL;
    struct FilmNode* tail = NULL;
    struct Film film = { 0 };

    puts("Enter a movie title (empty line to quit):");
    while (readLine(film.title, sizeof film.title) != NULL && film.title[0] != '\0') {
        film.rating = readRating();
        if (film.rating < 0) {
            break;
        }

        struct FilmNode* node = malloc(sizeof *node);
        if (node == NULL) {
            puts("Memory allocation failed.");
            break;
        }
        node->film = film;
        node->next = NULL;

        if (tail == NULL) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;

        puts("Enter a movie title (empty line to quit):");
    }

    puts(head == NULL ? "No data entered." : "Here is the movies list:");
    for (struct FilmNode* p = head; p != NULL; p = p->next) {
        printf("Movies: %s  rating: %d\n", p->film.title, p->film.rating);  // Movies: Toy Story  rating: 9
    }

    while (head != NULL) {
        struct FilmNode* next = head->next;
        free(head);
        head = next;
    }
    puts("Done.");
}

// 其他源文件的练习入口。
void runPolynomialDemo(void);
void runLinearListDemo(void);
void runStringMatchDemo(void);
void runMatrixDemo(void);
void runTreeDemo(void);
void runGraphDemo(void);
void runSortDemo(void);
void runSearchDemo(void);

// 在下面启用想复习的函数调用。需要键盘输入的练习适合一次运行一个。
int main(void)
{
    runIncrementDemo();               // 前置和后置自增
    // runSeriesDemo();               // for 循环累加
    // runPowerDemo();                // 循环求幂
    // runCharShiftDemo();            // getchar 和 putchar
    // runPasswordBufferDemo();       // scanf 留下换行符
    // runPasswordConfirmDemo();      // 清理输入缓冲区后读确认键
    // runGcdDemo();                  // 最大公约数
    // runSwapDemo();                 // 加减和异或交换
    // runIntegerPromotionDemo();     // 整型提升
    // runEchoDemo();                 // 读取到 EOF
    // runBinaryOnesDemo();           // 二进制中 1 的个数
    // runStringOutputDemo();         // 遍历字符串
    // runStringTruncateDemo();       // 给字符串写入终止符
    // runStringReverseDemo();        // 反转字符串
    // runRecursivePowerDemo();       // 递归求幂
    // runMatrixSumDemo();            // 传递二维数组
    // runPointerArrayDemo();         // 指针数组
    // runVariableArrayDemo();        // 变长数组
    // runCompoundLiteralDemo();      // 复合字面量
    // runStringInputDemo();          // fgets、scanf 和字符串输出
    // runEchoLinesDemo();            // 分段回显字符串
    // runShortLineDemo();            // 限制读取长度
    // runArrayAddressDemo();         // 数组和元素地址
    // runStringPointerDemo();        // 复制字符串指针
    // runPointerIncrementDemo();     // 指针运算的优先级
    // runArrayPointerDemo();         // 数组指针
    // runStringLibraryDemo();        // string.h 中的函数
    // runStorageDemo();              // 变量的存储类别
    // runMallocDemo();               // 动态分配数组
    // runBookDemo();                 // 访问结构体成员
    // runStructPointerDemo();        // 指向结构体的指针
    // runNameLengthDemo();           // 申请空间保存姓名
    // runFlexibleArrayDemo();        // 伸缩型数组成员
    // runEnumDemo();                 // 枚举和 switch
    // runMovieArrayDemo();           // 用结构数组保存电影
    // runMovieListDemo();            // 用链表保存电影

    // runPolynomialDemo();          // 多项式与秦九韶算法（Test_polynomial.c）
    // runLinearListDemo();          // 线性表（class_list.cpp）
    // runStringMatchDemo();         // 串与匹配（class_string.cpp）
    // runMatrixDemo();              // 矩阵（class_matrix.cpp）
    // runTreeDemo();                // 二叉树（class_tree.cpp）
    // runGraphDemo();               // 图（class_graph.cpp）
    // runSortDemo();                // 排序（class_sort.cpp）
    // runSearchDemo();              // 查找（class_search.cpp）

    return 0;
}
