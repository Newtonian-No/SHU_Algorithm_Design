#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>
#include <ctime>
#include <iomanip>
using namespace std;
using SubMatrix = vector<vector<int>>;

vector<vector<int>> matrixAdd(const vector<vector<int>>& A, const vector<vector<int>>& B) {
    int n = A.size();
    vector<vector<int>> C(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
    return C;
}

vector<vector<int>> matrixSubtract(const vector<vector<int>>& A, const vector<vector<int>>& B) {
    int n = A.size();
    vector<vector<int>> C(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            C[i][j] = A[i][j] - B[i][j];
        }
    }
    return C;
}

void splitMatrix(const vector<vector<int>>& M, 
                 vector<vector<int>>& M11, vector<vector<int>>& M12,
                 vector<vector<int>>& M21, vector<vector<int>>& M22, 
                 int halfSize) {
    for (int i = 0; i < halfSize; ++i) {
        for (int j = 0; j < halfSize; ++j) {
            M11[i][j] = M[i][j];
            M12[i][j] = M[i][j + halfSize];
            M21[i][j] = M[i + halfSize][j];
            M22[i][j] = M[i + halfSize][j + halfSize];
        }
    }
}

void joinMatrix(vector<vector<int>>& C, 
                const vector<vector<int>>& M11, const vector<vector<int>>& M12,
                const vector<vector<int>>& M21, const vector<vector<int>>& M22, 
                int halfSize) {
    for (int i = 0; i < halfSize; ++i) {
        for (int j = 0; j < halfSize; ++j) {
            C[i][j] = M11[i][j];
            C[i][j + halfSize] = M12[i][j];
            C[i + halfSize][j] = M21[i][j];
            C[i + halfSize][j + halfSize] = M22[i][j];
        }
    }
}

vector<vector<int>> Strassen(const vector<vector<int>>& A, const vector<vector<int>>& B) {
    int n = A.size();
    
    if (n <= 16) { 
        vector<vector<int>> C(n, vector<int>(n, 0));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                for (int k = 0; k < n; ++k) {
                    C[i][j] += A[i][k] * B[k][j];
                }
            }
        }
        return C;
    }

    int halfSize = n / 2;
    vector<vector<int>> 
        A11(halfSize, vector<int>(halfSize)), A12(halfSize, vector<int>(halfSize)),
        A21(halfSize, vector<int>(halfSize)), A22(halfSize, vector<int>(halfSize)),
        B11(halfSize, vector<int>(halfSize)), B12(halfSize, vector<int>(halfSize)),
        B21(halfSize, vector<int>(halfSize)), B22(halfSize, vector<int>(halfSize));

    splitMatrix(A, A11, A12, A21, A22, halfSize);
    splitMatrix(B, B11, B12, B21, B22, halfSize);

    vector<vector<int>> S1 = matrixSubtract(B12, B22);
    vector<vector<int>> P1 = Strassen(A11, S1);

    vector<vector<int>> S2 = matrixAdd(A11, A12);
    vector<vector<int>> P2 = Strassen(S2, B22);

    vector<vector<int>> S3 = matrixAdd(A21, A22);
    vector<vector<int>> P3 = Strassen(S3, B11);

    vector<vector<int>> S4 = matrixSubtract(B21, B11);
    vector<vector<int>> P4 = Strassen(A22, S4);

    vector<vector<int>> S5 = matrixAdd(A11, A22);
    vector<vector<int>> T5 = matrixAdd(B11, B22);
    vector<vector<int>> P5 = Strassen(S5, T5);

    vector<vector<int>> S6 = matrixSubtract(A12, A22);
    vector<vector<int>> T6 = matrixAdd(B21, B22);
    vector<vector<int>> P6 = Strassen(S6, T6);

    vector<vector<int>> S7 = matrixSubtract(A11, A21);
    vector<vector<int>> T7 = matrixAdd(B11, B12);
    vector<vector<int>> P7 = Strassen(S7, T7);

    vector<vector<int>> C11, C12, C21, C22;

    C11 = matrixAdd(matrixSubtract(matrixAdd(P5, P4), P2), P6);

    C12 = matrixAdd(P1, P2);

    C21 = matrixAdd(P3, P4);

    C22 = matrixSubtract(matrixSubtract(matrixAdd(P5, P1), P3), P7);

    vector<vector<int>> C(n, vector<int>(n));
    joinMatrix(C, C11, C12, C21, C22, halfSize);
    
    return C;
}

vector<vector<int>> generateMatrix(int n) {
    if (n <= 0 || n % 2 != 0) {
        throw invalid_argument("Matrix dimension n must be a positive even number.");
    }
    vector<vector<int>> matrix(n, vector<int>(n));
    mt19937 generator(static_cast<unsigned int>(time(0)));

    uniform_int_distribution<int> distribution(0, 99);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            matrix[i][j] = distribution(generator);
        }
    }
    
    return matrix;
}

void displayMatrix(const vector<vector<int>>& matrix) {
    if (matrix.empty()) {
        cout << "The matrix is empty." << endl;
        return;
    }

    int n = matrix.size();
    cout << "Matrix (" << n << "x" << n << "):" << endl;
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << setw(4) << matrix[i][j];
        }
        cout << endl;
    }
}

void displayMatrix(const vector<vector<int>>& matrix, int w) {
    if (matrix.empty()) {
        cout << "The matrix is empty." << endl;
        return;
    }

    int n = matrix.size();
    cout << "Matrix (" << n << "x" << n << "):" << endl;
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << setw(w) << matrix[i][j];
        }
        cout << endl;
    }
}

int find_k(int n){
    int k=0;
    while(n>1){
        n /=2;
        k++;
    }
    return k;
}


vector<SubMatrix>divideMatrix(const SubMatrix& M, int m){
    int N = M.size();
    int k = N / m;
    vector<SubMatrix> subMatrices;
    subMatrices.reserve(m * m);

    for (int blockRow = 0; blockRow < m; ++blockRow) {
        for (int blockCol = 0; blockCol < m; ++blockCol) {

            SubMatrix currentSubMatrix(k, vector<int>(k));

            int startRow = blockRow * k;
            int startCol = blockCol * k;

            for (int i = 0; i < k; ++i) {
                for (int j = 0; j < k; ++j) {
                    currentSubMatrix[i][j] = M[startRow + i][startCol + j];
                }
            }
            subMatrices.push_back(currentSubMatrix);
        }
    }

    return subMatrices;
}

SubMatrix joinMatrix(const vector<SubMatrix>& subMatrices, int m) {
    if (m <= 0) {
        throw invalid_argument("Division factor 'm' must be positive.");
    }
    
    if (subMatrices.size() != m * m) {
        throw invalid_argument("The number of sub-matrices must be m*m.");
    }

    int k = subMatrices[0].size();
    if (k == 0) {
        return {}; 
    }
    
    for (const auto& sub : subMatrices) {
        if (sub.size() != k || sub[0].size() != k) {
            throw invalid_argument("All sub-matrices must be the same size (k x k).");
        }
    }

    int N = m * k;
    
    SubMatrix M(N, vector<int>(N));
    
    for (int blockRow = 0; blockRow < m; ++blockRow) {
        for (int blockCol = 0; blockCol < m; ++blockCol) {
            
            int index = blockRow * m + blockCol;
            const SubMatrix& currentSubMatrix = subMatrices[index];

            int startRow = blockRow * k;
            int startCol = blockCol * k;

            for (int i = 0; i < k; ++i) {
                for (int j = 0; j < k; ++j) {
                    M[startRow + i][startCol + j] = currentSubMatrix[i][j];
                }
            }
        }
    }

    return M;
}

int main(){
    cout << "输入矩阵大小" << endl;
    int n;
    cin >> n;
    vector<vector<int>> A = generateMatrix(n);
    vector<vector<int>> B = generateMatrix(n);
    cout << "矩阵A:" << endl;
    displayMatrix(A);
    cout << "矩阵B:" << endl;
    displayMatrix(B);

    vector<vector<int>> C = Strassen(A, B);
    int k = find_k(n);
    int m = n/(1 << k);
    vector<SubMatrix> subMatricesA = divideMatrix(A, m);
    vector<SubMatrix> subMatricesB = divideMatrix(B, m);

    vector<SubMatrix> subMatricesC(m * m);
    //vector<vector<int>> B = vector<vector<int>>(n, vector<int>(n));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < m; ++j) {
            subMatricesC[i * m + j] = Strassen(subMatricesA[i * m + j], subMatricesB[i * m + j]);
        }
    }
    vector<vector<int>> D = joinMatrix(subMatricesC, m);
    cout << "矩阵D:" << endl;
    displayMatrix(D, n+5);
    
}
/*
时间复杂度：
已知Strassen算法时间复杂度为O(n^log2(7))，约为O(n^2.81)。
本方法中，假设矩阵大小为n x n，划分为m x m个子矩阵，每个子矩阵大小为k x k，其中k = n/m。
矩阵拆分与合并都为O(n^2)
所以最终时间复杂度为O(n^2) + m^2 * O(k^log2(7)) + O(n^2)
= O(n^2) + m^2 * O((n/m)^log2(7)) + O(n^2)
= O(n^2) + m^2 * O(n^log2(7))
= O(n^2) + m^2 * O(n^2.81)
*/