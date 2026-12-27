#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
using Mat = vector<vector<int>>;

Mat add(const Mat& A, const Mat& B, int s = 1) {
    int n = A.size();
    Mat C(n, vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = A[i][j] + s * B[i][j];
    return C;
}

Mat strassen(const Mat& A, const Mat& B) {
    int n = A.size();
    if (n <= 32) { // Base threshold for cache efficiency
        Mat C(n, vector<int>(n, 0));
        for (int i = 0; i < n; ++i)
            for (int k = 0; k < n; ++k)
                for (int j = 0; j < n; ++j)
                    C[i][j] += A[i][k] * B[k][j];
        return C;
    }
    int k = n / 2;
    Mat A11(k, vector<int>(k)), A12(k, vector<int>(k)),
        A21(k, vector<int>(k)), A22(k, vector<int>(k)),
        B11(k, vector<int>(k)), B12(k, vector<int>(k)),
        B21(k, vector<int>(k)), B22(k, vector<int>(k));
    for (int i = 0; i < k; ++i)
        for (int j = 0; j < k; ++j) {
            A11[i][j]=A[i][j];       A12[i][j]=A[i][j+k];
            A21[i][j]=A[i+k][j];     A22[i][j]=A[i+k][j+k];
            B11[i][j]=B[i][j];       B12[i][j]=B[i][j+k];
            B21[i][j]=B[i+k][j];     B22[i][j]=B[i+k][j+k];
        }
    Mat M1 = strassen(add(A11,A22), add(B11,B22));
    Mat M2 = strassen(add(A21,A22), B11);
    Mat M3 = strassen(A11, add(B12,B22,-1));
    Mat M4 = strassen(A22, add(B21,B11,-1));
    Mat M5 = strassen(add(A11,A12), B22);
    Mat M6 = strassen(add(A21,A11,-1), add(B11,B12));
    Mat M7 = strassen(add(A12,A22,-1), add(B21,B22));
    Mat C11 = add(add(add(M1,M4),M5,-1),M7);
    Mat C12 = add(M3,M5), C21 = add(M2,M4);
    Mat C22 = add(add(add(M1,M2,-1),M3),M6);
    Mat C(n, vector<int>(n));
    for (int i = 0; i < k; ++i)
        for (int j = 0; j < k; ++j) {
            C[i][j]=C11[i][j];       C[i][j+k]=C12[i][j];
            C[i+k][j]=C21[i][j];     C[i+k][j+k]=C22[i][j];
        }
    return C;
}

int main() {
    Mat A = {{1,2},{3,4}}, B = {{5,6},{7,8}};
    Mat C = strassen(A, B);
    for (auto& r : C) { for (int x : r) cout << x << " "; cout << "\n"; }
}