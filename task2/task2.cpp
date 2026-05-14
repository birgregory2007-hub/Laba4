#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <numeric>
#include <locale>

using namespace std;


void printVector(const vector<int>& arr)
{
    for (const int value : arr)
    {
        cout << value << " ";
    }

    cout << endl;
}

int main()
{
    setlocale(LC_ALL, "rus");
    int n;

    cout << "Введите размер массива: ";
    cin >> n;

    random_device rd;
    ranlux48 gen(rd());
    uniform_int_distribution<> dist(0, 100);

    vector<int> arr;

    for (int i = 0; i < n; ++i)
    {
        arr.push_back(dist(gen));
    }

    cout << "Исходный массив:\n";
    printVector(arr);

    int minIndex = 0;

    for (int i = 1; i < arr.size(); ++i)
    {
        if (arr[i] < arr[minIndex])
        {
            minIndex = i;
        }
    }

    vector<int> sorted = arr;
    sort(sorted.begin(), sorted.end(), greater<int>());

    int secondMax = sorted[1];

    int secondMaxIndex = 0;

    for (int i = 0; i < arr.size(); ++i)
    {
        if (arr[i] == secondMax)
        {
            secondMaxIndex = i;
            break;
        }
    }

    swap(arr[minIndex], arr[secondMaxIndex]);

    cout << "\nПосле обмена:\n";
    printVector(arr);

    rotate(arr.rbegin(), arr.rbegin() + 1, arr.rend());

    cout << "\nПосле модификации:\n";
    printVector(arr);

    int evenCount = 0;
    int oddSum = 0;

    for (const int value : arr)
    {
        if (value % 2 == 0)
        {
            evenCount++;
        }
        else
        {
            oddSum += value;
        }
    }

    cout << "\nКоличество четных: " << evenCount << endl;
    cout << "Сумма нечетных: " << oddSum << endl;

    cout << "\nЗмейка:\n";

    int N;

    cout << "Введите количество строк змейки: ";
    cin >> N;

    vector<int> snake;

    for (int i = 0; i < N * 10; ++i)
    {
        snake.push_back(10 + i);
    }

    for (int row = 0; row < N; ++row)
    {
        if (row % 2 == 0)
        {
            for (int col = 0; col < 10; ++col)
            {
                cout << snake[row * 10 + col] << "\t";
            }
        }
        else
        {
            for (int col = 9; col >= 0; --col)
            {
                cout << snake[row * 10 + col] << "\t";
            }
        }

        cout << endl;
    }

    return 0;
}
