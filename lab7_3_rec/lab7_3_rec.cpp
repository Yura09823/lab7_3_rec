#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

void CreateRow(int** a, int rowNo, int N, int Low, int High, int colNo);
void CreateRows(int** a, int K, int N, int Low, int High, int rowNo);

void PrintRow(int** a, int rowNo, int N, int colNo);
void PrintRows(int** a, int K, int N, int rowNo);

int  CalcCharacteristic(int* row, int N, int colNo);
void Exchange(int** a, int i, int j);

bool HasZeroInCol(int** a, int K, int colNo, int rowNo);
int  CountCols(int** a, int K, int N, int colNo);

void SortPass(int** a, int K, int N, int i);
void SortMatrix(int** a, int K, int N, int step);

int main()
{
    srand((unsigned)time(NULL));

    int k, n;
    cout << "k: "; cin >> k;
    cout << "n: "; cin >> n;

    
    int** a = new int* [k];
    for (int i = 0; i < k; i++)
        a[i] = new int[n];

   
    CreateRows(a, k, n, -10, 10, 0);

    cout << "start matrix:" << endl;
    PrintRows(a, k, n, 0);

    
    cout << "cols without zeros: " << CountCols(a, k, n, 0) << endl;

    
    SortMatrix(a, k, n, 0);

    cout << "sorted matrix:" << endl;
    PrintRows(a, k, n, 0);

    
    for (int i = 0; i < k; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

void CreateRow(int** a, int rowNo, int N, int min, int max, int colNo) {
    if (colNo < N) {
        a[rowNo][colNo] = min + rand() % (max - min + 1);
        CreateRow(a, rowNo, N, min, max, colNo + 1);
    }
}

void CreateRows(int** a, int K, int N, int min, int max, int rowNo) {
    if (rowNo < K) {
        CreateRow(a, rowNo, N, min, max, 0); 
        CreateRows(a, K, N, min, max, rowNo + 1); 
    }
}

void PrintRow(int** a, int rowNo, int N, int colNo) {
    if (colNo < N) {
        cout << setw(5) << a[rowNo][colNo];
        PrintRow(a, rowNo, N, colNo + 1);
    }
}
void PrintRows(int** a, int K, int N, int rowNo) {
    if (rowNo < K) {
        PrintRow(a, rowNo, N, 0);
        cout << endl;
        PrintRows(a, K, N, rowNo + 1);
    }
}


bool HasZeroInCol(int** a, int K, int colNo, int rowNo) {
    if (rowNo == K) return false; 
    if (a[rowNo][colNo] == 0) return true; 
    return HasZeroInCol(a, K, colNo, rowNo + 1); 
}

int CountCols(int** a, int K, int N, int colNo) {
    if (colNo == N) return 0; 

    int found;
    if (HasZeroInCol(a, K, colNo, 0) == true)
        found = 0; 
    else
        found = 1; 

    return found + CountCols(a, K, N, colNo + 1);
}



int CalcCharacteristic(int* row, int N, int colNo) {
    if (colNo == N) return 0;
    int val = 0;
    if (row[colNo] > 0 && row[colNo] % 2 == 0)
        val = row[colNo];
    return val + CalcCharacteristic(row, N, colNo + 1);
}

void Exchange(int** a, int i, int j) {
    int* temp = a[i];
    a[i] = a[j];
    a[j] = temp;
}

void SortPass(int** a, int K, int N, int i) {
    if (i < K - 1) {
        if (CalcCharacteristic(a[i], N, 0) > CalcCharacteristic(a[i + 1], N, 0))
            Exchange(a, i, i + 1);
        SortPass(a, K, N, i + 1);
    }
}


void SortMatrix(int** a, int K, int N, int step) {
    if (step < K - 1) {
        SortPass(a, K, N, 0);
        SortMatrix(a, K, N, step + 1);
    }
}