/**********************************************************
                УМНОЖЕНИЕ МАТРИЦ
1) По определению
2) По алгоритму Штрассена
*********************************************************/

#include <iostream>
#include <locale.h>
#include <vector>
#include <stdlib.h>
#include <time.h>
#include <cassert>
#include <cinttypes>

using namespace std;

//******************ФУНКЦИИ, ИСПОЛЬЗУЮЩИЕСЯ ДЛЯ УМНОЖЕНИЯ ПО ОПРЕДЕЛЕНИЮ********************
void Manual_Input(int x, int y,vector <vector <int>>& X,char name);
void Random_Input(int x, int y, int c, vector <vector <int>>& X, vector <vector <int>>& G);
void Output(int x, int y, vector <vector <int>>& C, char name);
void Counter(int& n);
void Matrix_Multiplication_Res(vector <vector <int>>& A, vector <vector <int>>& B,
    int m, int p, int n, vector <vector <int>>& M, int& multipli, int& add);
void Output_Matrix_Result(int x, int y, vector <vector <int>>& B);
void Operation_Result(int a, int b);

//*******************************************************************************************
//******************ФУНКЦИИИ, ИСПОЛЬЗУЮЩИЕСЯ ДЛЯ УМНОЖЕНИЯ ПО АЛГОРИТМУ ШТРАССЕНА*************
void Find_Size(int k, int& new_size);
void Square_Matrix(vector <vector <int>>& A, int new_size);
void Matrix_Multiplication(vector <vector <int>>& A, vector<vector <int>>& B,
    vector<vector<int>>& C, int m, int p, int n, int& mult, int& add);
void Split_Matrix(vector <vector <int>>& A, vector <vector <int>>& B, int n, int m, int d);
void Join_Matrix(vector <vector <int>>& A, vector <vector <int>>& B, vector<vector <int>>& C, int d);
void Sum(vector <vector <int>>& A, vector <vector <int>>& B, vector <vector <int>>& C, int d);
void Difference(vector <vector <int>>& A, vector <vector <int>>& B,
    vector <vector <int>>& C, int d, int k, int& mult, int& add);
void Strassen(vector <vector <int>>& A, vector <vector <int>>& B, vector <vector <int>>& C,
    int d, int k, int& mult, int& add);
//*******************************************************************************************

int main()
{
    int m, n, n1, n2, p, k, s, multipli = 0, add = 0, new_size = 0;
    vector <vector <int>> A;
    vector <vector <int>> B;
    vector <vector <int>> Mult1;

    ios_base::sync_with_stdio(0);
    setlocale(0, "");

    cout << "Введите размер матрицы A (m x n):\n";
    cin >> m >> n1;

    cout << "Введите размер матрицы B (n x p):\n";
    cin >> n2 >> p;

    if (n1 != n2)
    {
        //(n1 != n2) ==> умножение невозможно (число строк матрицы A != числу столбцов матрицы B)
        cout << "Ошибка: пользователь ввёл размеры матриц некорректно";
        return 0;
    }

    n = n1 = n2;

    cout << "Введите значение параметра k:\n";
    cin >> k;

    cout << "Введите 0, если хотите ввести матрицу вручную, иначе 1\n";
    cin >> s;

    if (s == 0)
    {
        //Пользователь выбрал ввод вручную
        Manual_Input(m, n, A, 'A');
        Manual_Input(n, p, B, 'B');
    }
    else
    {
        //Пользователь выбрал случайную генерацию
        Random_Input(m, n, p, A, B);
    }

    //Вывод матриц A и B
    if ((m > 30 && n > 30) && (n > 30 && p > 30))
    {
        cout << "Размер матриц превосходит 30x30\n";
        cout << "Вывод матриц A и B отключен\n\n";
    }
    else
    {
        cout << "\n";
        Output(m, n, A, 'A'); //Вывод матрицы A
        cout << "\n";
        Output(n, p, B, 'B'); //Вывод матрицы B
        cout << "\n";
    }


    //Произведение матриц по определению
    Matrix_Multiplication_Res(A, B, m, p, n, Mult1, multipli, add);

    //Вывод получившейся матрицы
    if ((m > 30 && n > 30) && (n > 30 && p > 30))
        cout << "Вывод матриц произведения отключен\n";
    else
    {
        cout << "Произведение матриц по определению\n";
        Output_Matrix_Result(m, p, Mult1);
    }
    //Вывод количества арифметических операций
    Operation_Result(multipli, add);

    //Необходимо, чтобы матрицы A и B были квадратными
    //Найдём их минимальный размер
    new_size = max(max(n, p), max(n, p));
    new_size = max(max(p, m), new_size);
    Find_Size(k, new_size);
    if (new_size != n || new_size != m && new_size != p)
    {
        //В этом случае матрицы нужно достроить до квадратных размера (new_size x new_size)
        Square_Matrix(A, new_size);
        Square_Matrix(B, new_size);
    }

    vector <int> x(new_size);
    vector <vector <int>> C(new_size, x);
    multipli = add = 0; //количество арифметических операций
    Strassen(A, B, C, new_size, k, multipli, add); //произведение матриц по алгоритму Штрассена
    if (!((m > 30 && n > 30) && (n > 30 && p > 30)))
    {
        cout << "\nПроизведение матриц по алгоритму Штрассена\n";
        Output_Matrix_Result(new_size, new_size, C); //Выводим получившуюся матрицу
    }
    cout << "\nКоличество операций по алгоритму Штрассена\n";
    Operation_Result(multipli, add); //Выводим количество операций


    cout.tie(0);
    return 0;
}



//******************ФУНКЦИИ, ИСПОЛЬЗУЮЩИЕСЯ ДЛЯ УМНОЖЕНИЯ ПО ОПРЕДЕЛЕНИЮ********************

//Функция, реализующая ввод данных в матрицу вручную
void Manual_Input(int x, int y, vector <vector <int>>& X, char name)
{
    cout << "Введите элементы матрицы " << name << " (" << x << " x " << y << "):\n";
    vector <int> C(y);
    for (int i = 0; i < x; ++i)
    {
        for (int j = 0; j < y; j++)
        {
            cin >> C[j];
        }
        X.push_back(C);
    }
}
//Функция, реализующая заполнение матриц случайными элементами в диапазоне [-9..9]
void Random_Input(int x, int y, int c, vector <vector <int>>& X, vector <vector <int>>& G)
{
    srand(time(NULL));

    //Заполнение 1 матрицы случайными элементами
    vector <int> L(y);
    for (int i = 0; i < x; ++i)
    {
        for (int j = 0; j < y; ++j)
        {
            L[j] = -9 + rand() % (9 + 9 + 1);
        }
        X.push_back(L);
    }

    //Заполнение 2 матрицы случайными элементами
    vector <int> Z(c);
    for (int i = 0; i < y; ++i)
    {
        for (int j = 0; j < c; ++j)
        {
            Z[j] = -9 + rand() % (9 + 9 + 1);
        }
        G.push_back(Z);
    }
}
//Вывод матрицы
void Output(int x, int y, vector <vector <int>>& C, char name)
{
    cout << "Матрица " << name << "\n";
    for (int i = 0; i < x; ++i)
    {
        for (int j = 0; j < y; ++j)
        {
            cout << C[i][j] << " ";
        }
        cout << "\n";
    }
}
//Функция, которая подсчитывает количество операций
void Counter(int& n)
{
    //В случае передачи в эту функцию параметра multipli - количество
    //операций умножения, параметра add - количество операций сложения
    n++;
}
//Функция, создающая матрицу C (m x p), равную произведению матриц A и B.
void Matrix_Multiplication_Res(vector <vector <int>>& A, vector <vector <int>>& B, int m, int p, int n, vector <vector <int>>& M, int& multipli, int& add)
{
    int s = 0;
    vector <int> C;
    for (int i = 0; i < m; ++i)
    {
        for (int j = 0; j < p; ++j)
        {
            s = 0;
            for (int k = 0; k < n; ++k)
            {
                s += A[i][k] * B[k][j];
                Counter(multipli); //Подсчёт количества операций умножения
            }
            C.push_back(s);
            Counter(add); //Подсчёт количества операций сложения
        }
        M.push_back(C);
        C.clear();
    }
}
//Функция вывода матрицы C, равной произведению матриц A и B
void Output_Matrix_Result(int x, int y, vector <vector <int>>& C)
{
    for (int i = 0; i < x; ++i)
    {
        for (int j = 0; j < y; ++j)
        {
            cout << C[i][j] << " ";
        }
        cout << "\n\n";
    }
}
//Функция, выводящая количество операций (умножения и сложения)
void Operation_Result(int a, int b)
{
    cout << "Число элементарных операций умножения\n" << a << "\n";
    cout << "Число элементарных операций сложения\n" << b << "\n";

}
//*******************************************************************************************
//******************ФУНКЦИИИ, ИСПОЛЬЗУЮЩИЕСЯ ДЛЯ УМНОЖЕНИЯ ПО АЛГОРИТМУ ШТРАССЕНА************

//Функция, реализующая поиск минимального размера для построения
//квадратных матриц
void Find_Size(int k, int& new_size)
{
    for (int i = new_size + (new_size % 2); i <= 10000000; i += 2)
    {
        int d = i;
        while (d % 2 == 0)
        {
            d /= 2;
        }
        if (d <= k)
        {
            //Значит размер подходит
            new_size = i;
            break;
        }
    }
}
//Реализует достроение матрицы до квадратной размера (new_size x new_size)
void Square_Matrix(vector <vector <int>>& A, int new_size)
{
    A.resize(new_size);
    for (int i = 0; i < new_size; ++i)
    {
        A[i].resize(new_size);
    }
}
//Осуществляет умножение матриц по определению (для алгоритма Штрассена)
void Matrix_Multiplication(vector <vector <int>>& A, vector<vector <int>>& B, vector <vector <int>>& C, int m, int p, int n, int& mult, int& add)
{
    for (int i = 0; i < m; ++i)
    {
        for (int j = 0; j < p; ++j)
        {
            for (int k = 0; k < n; ++k)
            {
                C[i][j] += A[i][k] * B[k][j];
                mult++; //Подсчёт количества операций умножения
                add++; //Подсчёт количества операций сложения
            }
        }
    }
}
//Совершает разбиение матрицы A на подматрицу B (d x d)
void Split_Matrix(vector <vector <int>>& A, vector <vector <int>>& B, int n, int m, int d)
{
    for (int i1 = 0, i2 = n; i1 < d; ++i1, ++i2)
    {
        for (int j1 = 0, j2 = m; j1 < d; ++j1, ++j2)
        {
            B[i1][j1] = A[i2][j2];
        }
    }
}
//Объединение подматриц в результирующую матрицу
void Join_Matrix(vector <vector <int>>& A, vector<vector <int>>& B, int n, int m, int d)
{
    for (int i1 = 0, i2 = n; i1 < d; ++i1, ++i2)
    {
        for (int j1 = 0, j2 = m; j1 < d; ++j1, ++j2)
        {
            B[i2][j2] = A[i1][j1];
        }
    }
}
//Сумма двух матриц C = A + B
void Sum(vector <vector <int>>& A, vector <vector <int>>& B, vector <vector <int>>& C, int d)
{
    for (int i = 0; i < d; ++i)
    {
        for (int j = 0; j < d; ++j)
        {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}
//Разность двух матриц C = A - B
void Difference(vector <vector <int>>& A, vector<vector <int>>& B, vector <vector <int>>& C, int d)
{
    for (int i = 0; i < d; ++i)
    {
        for (int j = 0; j < d; ++j)
        {
            C[i][j] = A[i][j] - B[i][j];
        }
    }
}
//Алгоритм Штрассена
void Strassen(vector <vector <int>>& A, vector <vector <int>>& B, vector <vector <int>>& C, int d, int k, int& mult, int& add)
{
    if (d <= k)
    {
        //Размер не превосходит k ==> Совершаем умножение по определению
        Matrix_Multiplication(A, B, C, d, d, d, mult, add);
        return;
    }
    else
    {
        int new_size = d / 2; //новый размер подматриц

        vector <int> X(new_size);

        //Создаем 8 подматриц A и B размерами (new_size x new_size)
        vector <vector <int>> A11(new_size, X);
        vector <vector <int>> A12(new_size, X);
        vector <vector <int>> A21(new_size, X);
        vector <vector <int>> A22(new_size, X);
        vector <vector <int>> B11(new_size, X);
        vector <vector <int>> B12(new_size, X);
        vector <vector <int>> B21(new_size, X);
        vector <vector <int>> B22(new_size, X);

        //Разбиваем матрицы A и B на 8 подматриц размером (new_size x new_size)
        Split_Matrix(A, A11, 0, 0, new_size);
        Split_Matrix(A, A12, 0, new_size, new_size);
        Split_Matrix(A, A21, new_size, 0, new_size);
        Split_Matrix(A, A22, new_size, new_size, new_size);
        Split_Matrix(B, B11, 0, 0, new_size);
        Split_Matrix(B, B12, 0, new_size, new_size);
        Split_Matrix(B, B21, new_size, 0, new_size);
        Split_Matrix(B, B22, new_size, new_size, new_size);

        //Создаем две всопомогательные матрицы для вычислений
        vector <vector <int>> res_1(new_size, X);
        vector <vector <int>> res_2(new_size, X);

        //Создаём 7 вспомогательных матриц
        vector <vector <int>> M1(new_size, X);
        vector <vector <int>> M2(new_size, X);
        vector <vector <int>> M3(new_size, X);
        vector <vector <int>> M4(new_size, X);
        vector <vector <int>> M5(new_size, X);
        vector <vector <int>> M6(new_size, X);
        vector <vector <int>> M7(new_size, X);

        //M1 = (A11 + A22) * (B11 + B22)
        Sum(A11, A22, res_1, new_size);
        Sum(B11, B22, res_2, new_size);
        Strassen(res_1, res_2, M1, new_size, k, mult, add);
        add++;

        //M2 = (A21 + A22) * B11
        Sum(A21, A22, res_1, new_size);
        Strassen(res_1, B11, M2, new_size, k, mult, add);
        add++;

        //M3 = A11 * (B12 - B11)
        Difference(B12, B22, res_2, new_size);
        Strassen(A11, res_2, M3, new_size, k, mult, add);
        add++;

        //M4 = A22 * (B21 - B11)
        Difference(B21, B11, res_2, new_size);
        Strassen(A22, res_2, M4, new_size, k, mult, add);
        add++;

        //M5 = (A11 + A12) * B22
        Sum(A11, A12, res_1, new_size);
        Strassen(res_1, B22, M5, new_size, k, mult, add);
        add++;

        //M6 = (A21 - A11) * (B11 + B12)
        Difference(A21, A11, res_1, new_size);
        Sum(B11, B12, res_2, new_size);
        Strassen(res_1, res_2, M6, new_size, k, mult, add);
        add++;

        //M7 = (A12 - A22) * (B21 + B22)
        Difference(A12, A22, res_1, new_size);
        Sum(B21, B22, res_2, new_size);
        Strassen(res_1, res_2, M7, new_size, k, mult, add);
        add++;

        //Создаем результирующие подматрицы C
        vector <vector <int>> C11(new_size, X);
        vector <vector <int>> C12(new_size, X);
        vector <vector <int>> C21(new_size, X);
        vector <vector <int>> C22(new_size, X);

        //C11 = M1 + M4 - M5 + M7
        Sum(M1, M4, res_1, new_size);
        Sum(res_1, M7, res_2, new_size);
        Difference(res_2, M5, C11, new_size);
        add++;

        //C12 = M3 + M5
        Sum(M3, M5, C12, new_size);
        add++;

        //C21 = M2 + M4
        Sum(M2, M4, C21, new_size);
        add++;

        //C22 = M1 - M2 + M3 + M6
        Difference(M1, M2, res_1, new_size);
        Sum(M3, M6, res_2, new_size);
        Sum(res_1, res_2, C22, new_size);
        add++;

        //Добавляем эти 4 подматрицы С11, С12, С21, С22 в результирующую матрицу
        Join_Matrix(C11, C, 0, 0, new_size);
        Join_Matrix(C12, C, 0, new_size, new_size);
        Join_Matrix(C21, C, new_size, 0, new_size);
        Join_Matrix(C22, C, new_size, new_size, new_size);
    }
}
