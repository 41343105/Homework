# 41343105 

# 預期學習成果
## 學習成果具體說明

1.學會用共用標頭節點的環狀列／欄鏈結串列來存稀疏矩陣。

2.練習撰寫稀疏矩陣的加法、減法、乘法和轉置。

3.了解 Right（同列）和 Down（同欄）指標如何連接節點，避免資料遺失或鏈結中斷。

4.比較各個運算的時間複雜度，了解程式執行時哪些部分比較花時間。

5.練習 C++ 類別、運算子多載和記憶體管理，包括複製建構子、賦值運算子和解構子。

## 解題說明
這份作業是依照 Exercise 6 和 Exercise 8 的要求完成稀疏矩陣運算。因為矩陣裡面可能有很多 0，所以不需要為 0 建立節點，只需要儲存非零項目的 row、col 和 value。

每個非零節點會分別連接到所屬列的環狀串列（Right）和所屬欄的環狀串列（Down），並搭配共用標頭節點管理矩陣的維度，以及各列、各欄的起點。

記憶體的部分使用 clear() 和解構子處理節點；複製建構子和 operator= 則使用深層複製，避免兩個矩陣共用同一批節點，也需要注意自我賦值的問題。

### 解題策略
1.資料結構選擇
   
使用共用標頭節點的環狀列／欄鏈結串列，列按照 col 排序，欄按照 row 排序。這樣查詢列和欄時，就不需要每次都重新掃描整張矩陣。

2.稀疏矩陣表示
 
維度節點記錄 rows 和 cols，各列、欄標頭串成環狀，只有非零項目才配置 MatrixNode，減少不必要的記憶體使用。

3.加法與減法
   
先確認兩個矩陣的維度一樣，再逐列使用兩個指標合併。欄位比較小的先放入結果，欄位相同就把數值相加或相減。如果計算結果為 0，就不需要建立節點。

4.乘法

先檢查 A 的 cols 是否等於 B 的 rows。接著掃描 A 第 i 列的非零項目 (i,k,value)，再到 B 的第 k 列尋找對應的資料，將兩個數值相乘後，累加到結果矩陣相同的位置。

最後將計算結果依照欄位順序建立節點，如果結果為 0 就不建立節點。

5.轉置（Transpose）
   
建立一個維度為 (cols, rows) 的新矩陣，把原本的 (r,c,v) 改成 (c,r,v)，再重新接回新的列和欄串列。

6.輸入輸出

operator>> 負責讀取矩陣維度、非零項數和三元組資料，再將資料接到對應的列和欄串列。

輸入資料使用三元組格式，每一筆資料依序輸入 row、col 和 value，並按照列優先順序排列。

operator<< 則依照列和欄的順序印出三元組，方便檢查矩陣內容。

7.題目簽名調整

題目上的 operator= 如果使用 const Matrix& 作為回傳型態，就不能正常修改目前的物件，因此改成：

Matrix& operator=(const Matrix& a)

Transpose() 則使用 const，表示轉置時不會修改原本的矩陣，因此寫成：

Matrix Transpose() const

## 程式實作
```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct MatrixNode {
    bool isHead = false;
    int row = 0;
    int col = 0;
    int value = 0;

    MatrixNode* right = nullptr;
    MatrixNode* down = nullptr;
    MatrixNode* next = nullptr;

    MatrixNode(bool head = false, int r = 0, int c = 0, int v = 0)
        : isHead(head), row(r), col(c), value(v),
          right(this), down(this), next(nullptr) {}
};

class Matrix {
private:
    int rows = 0;
    int cols = 0;
    MatrixNode* head = nullptr;

    void initHeaders(int r, int c) {
        rows = r;
        cols = c;

        head = new MatrixNode(true, r, c, 0);

        int numHeads = max(rows, cols);

        if (numHeads == 0) {
            head->right = head;
            head->down = head;
            return;
        }

        vector<MatrixNode*> h(numHeads, nullptr);

        for (int i = 0; i < numHeads; ++i) {
            h[i] = new MatrixNode(true, i, i, 0);
        }

        for (int i = 0; i < numHeads - 1; ++i) {
            h[i]->next = h[i + 1];
        }

        h[numHeads - 1]->next = head;
        head->right = h[0];
        head->down = head;
    }

    void clear() {
        if (!head) return;

        int numHeads = max(rows, cols);

        vector<MatrixNode*> h(numHeads, nullptr);

        MatrixNode* cur = head->right;

        for (int i = 0; i < numHeads && cur != head; ++i) {
            h[i] = cur;
            cur = cur->next;
        }

        // 先刪除每一列的資料節點
        for (int i = 0; i < rows; ++i) {
            MatrixNode* hdr = h[i];
            MatrixNode* p = hdr->right;

            while (p != hdr) {
                MatrixNode* nxt = p->right;
                delete p;
                p = nxt;
            }

            hdr->right = hdr;
            hdr->down = hdr;
        }

        // 再刪除標頭節點
        for (int i = 0; i < numHeads; ++i) {
            delete h[i];
        }

        delete head;

        head = nullptr;
        rows = 0;
        cols = 0;
    }

    static void insertNode(
        MatrixNode* node,
        MatrixNode*& lastInRow,
        MatrixNode* rowHdr,
        MatrixNode*& lastInCol,
        MatrixNode* colHdr
    ) {
        // 接入列串列
        lastInRow->right = node;
        node->right = rowHdr;
        lastInRow = node;

        // 接入欄串列
        lastInCol->down = node;
        node->down = colHdr;
        lastInCol = node;
    }

    Matrix linearCombine(
        const Matrix& b,
        int alpha,
        int beta
    ) const {
        Matrix result;

        if (rows != b.rows || cols != b.cols) {
            cerr << "Error: Matrix dimensions do not match.\n";
            return result;
        }

        result.initHeaders(rows, cols);

        int numHeads = max(rows, cols);

        vector<MatrixNode*> resHdr(numHeads, nullptr);
        vector<MatrixNode*> lastCol(cols, nullptr);

        MatrixNode* cur = result.head->right;

        for (int i = 0; i < numHeads && cur != result.head; ++i) {
            resHdr[i] = cur;
            cur = cur->next;
        }

        for (int j = 0; j < cols; ++j) {
            lastCol[j] = resHdr[j];
        }

        MatrixNode* aHdrCur = head->right;
        MatrixNode* bHdrCur = b.head->right;

        for (int i = 0; i < rows; ++i) {
            MatrixNode* aHdr = aHdrCur;
            MatrixNode* bHdr = bHdrCur;

            MatrixNode* p = aHdr->right;
            MatrixNode* q = bHdr->right;

            MatrixNode* lastRow = resHdr[i];

            while (p != aHdr && q != bHdr) {
                int col;
                int val;

                if (p->col < q->col) {
                    col = p->col;
                    val = alpha * p->value;
                    p = p->right;
                }
                else if (p->col > q->col) {
                    col = q->col;
                    val = beta * q->value;
                    q = q->right;
                }
                else {
                    col = p->col;
                    val = alpha * p->value + beta * q->value;

                    p = p->right;
                    q = q->right;
                }

                if (val != 0) {
                    MatrixNode* node =
                        new MatrixNode(false, i, col, val);

                    insertNode(
                        node,
                        lastRow,
                        resHdr[i],
                        lastCol[col],
                        resHdr[col]
                    );
                }
            }

            while (p != aHdr) {
                int col = p->col;
                int val = alpha * p->value;

                if (val != 0) {
                    MatrixNode* node =
                        new MatrixNode(false, i, col, val);

                    insertNode(
                        node,
                        lastRow,
                        resHdr[i],
                        lastCol[col],
                        resHdr[col]
                    );
                }

                p = p->right;
            }

            while (q != bHdr) {
                int col = q->col;
                int val = beta * q->value;

                if (val != 0) {
                    MatrixNode* node =
                        new MatrixNode(false, i, col, val);

                    insertNode(
                        node,
                        lastRow,
                        resHdr[i],
                        lastCol[col],
                        resHdr[col]
                    );
                }

                q = q->right;
            }

            aHdrCur = aHdrCur->next;
            bHdrCur = bHdrCur->next;
        }

        return result;
    }

public:
    Matrix() = default;

    // 複製建構子
    Matrix(const Matrix& a) {
        if (!a.head) return;

        initHeaders(a.rows, a.cols);

        int numHeads = max(rows, cols);

        vector<MatrixNode*> hdrs(numHeads, nullptr);
        vector<MatrixNode*> lastCol(cols, nullptr);

        MatrixNode* cur = head->right;

        for (int i = 0; i < numHeads && cur != head; ++i) {
            hdrs[i] = cur;
            cur = cur->next;
        }

        for (int j = 0; j < cols; ++j) {
            lastCol[j] = hdrs[j];
        }

        MatrixNode* aHdrCur = a.head->right;

        for (int i = 0; i < rows; ++i) {
            MatrixNode* lastRow = hdrs[i];

            for (
                MatrixNode* p = aHdrCur->right;
                p != aHdrCur;
                p = p->right
            ) {
                MatrixNode* node =
                    new MatrixNode(false, p->row, p->col, p->value);

                insertNode(
                    node,
                    lastRow,
                    hdrs[i],
                    lastCol[p->col],
                    hdrs[p->col]
                );
            }

            aHdrCur = aHdrCur->next;
        }
    }

    // 賦值運算子
    Matrix& operator=(const Matrix& a) {
        if (this == &a) {
            return *this;
        }

        clear();

        Matrix temp(a);

        rows = temp.rows;
        cols = temp.cols;
        head = temp.head;

        temp.head = nullptr;
        temp.rows = 0;
        temp.cols = 0;

        return *this;
    }

    // 解構子
    ~Matrix() {
        clear();
    }

    // 矩陣加法
    Matrix operator+(const Matrix& b) const {
        return linearCombine(b, 1, 1);
    }

    // 矩陣減法
    Matrix operator-(const Matrix& b) const {
        return linearCombine(b, 1, -1);
    }

    // 矩陣乘法
    Matrix operator*(const Matrix& b) const {
        Matrix result;

        if (cols != b.rows) {
            cerr << "Error: Incompatible dimensions for multiplication.\n";
            return result;
        }

        result.initHeaders(rows, b.cols);

        int numResHeads = max(result.rows, result.cols);

        vector<MatrixNode*> resHdr(numResHeads, nullptr);
        vector<MatrixNode*> lastCol(result.cols, nullptr);

        MatrixNode* cur = result.head->right;

        for (
            int i = 0;
            i < numResHeads && cur != result.head;
            ++i
        ) {
            resHdr[i] = cur;
            cur = cur->next;
        }

        for (int j = 0; j < result.cols; ++j) {
            lastCol[j] = resHdr[j];
        }

        // 建立 B 矩陣每一列的標頭指標
        vector<MatrixNode*> bRowHdr(b.rows, nullptr);

        MatrixNode* bCur = b.head->right;

        for (int i = 0; i < b.rows; ++i) {
            bRowHdr[i] = bCur;
            bCur = bCur->next;
        }

        MatrixNode* aHdrCur = head->right;

        for (int i = 0; i < rows; ++i) {
            MatrixNode* lastRow = resHdr[i];

            vector<int> acc(b.cols, 0);
            vector<bool> used(b.cols, false);

            // 走訪 A 的第 i 列
            for (
                MatrixNode* p = aHdrCur->right;
                p != aHdrCur;
                p = p->right
            ) {
                int k = p->col;

                // 找到 B 的第 k 列
                MatrixNode* bHdr = bRowHdr[k];

                // 走訪 B 的第 k 列
                for (
                    MatrixNode* q = bHdr->right;
                    q != bHdr;
                    q = q->right
                ) {
                    int j = q->col;

                    acc[j] += p->value * q->value;
                    used[j] = true;
                }
            }

            // 將計算結果放入矩陣
            for (int j = 0; j < b.cols; ++j) {
                if (used[j] && acc[j] != 0) {
                    MatrixNode* node =
                        new MatrixNode(false, i, j, acc[j]);

                    insertNode(
                        node,
                        lastRow,
                        resHdr[i],
                        lastCol[j],
                        resHdr[j]
                    );
                }
            }

            aHdrCur = aHdrCur->next;
        }

        return result;
    }

    // 矩陣轉置
    Matrix Transpose() const {
        Matrix result;

        if (!head) return result;

        result.initHeaders(cols, rows);

        int numResHeads = max(result.rows, result.cols);

        vector<MatrixNode*> resHdr(numResHeads, nullptr);
        vector<MatrixNode*> lastRow(result.rows, nullptr);
        vector<MatrixNode*> lastCol(result.cols, nullptr);

        MatrixNode* cur = result.head->right;

        for (
            int i = 0;
            i < numResHeads && cur != result.head;
            ++i
        ) {
            resHdr[i] = cur;
            cur = cur->next;
        }

        for (int i = 0; i < result.rows; ++i) {
            lastRow[i] = resHdr[i];
        }

        for (int j = 0; j < result.cols; ++j) {
            lastCol[j] = resHdr[j];
        }

        MatrixNode* aHdrCur = head->right;

        for (int i = 0; i < rows; ++i) {
            for (
                MatrixNode* p = aHdrCur->right;
                p != aHdrCur;
                p = p->right
            ) {
                int newRow = p->col;
                int newCol = p->row;

                MatrixNode* node =
                    new MatrixNode(false, newRow, newCol, p->value);

                insertNode(
                    node,
                    lastRow[newRow],
                    resHdr[newRow],
                    lastCol[newCol],
                    resHdr[newCol]
                );
            }

            aHdrCur = aHdrCur->next;
        }

        return result;
    }

    // 輸入運算子
    friend istream& operator>>(istream& is, Matrix& m) {
        m.clear();

        int r, c, numTerms;

        if (!(is >> r >> c >> numTerms)) {
            return is;
        }

        if (r < 0 || c < 0 || numTerms < 0) {
            is.setstate(ios::failbit);
            return is;
        }

        m.initHeaders(r, c);

        int numHeads = max(r, c);

        vector<MatrixNode*> hdrs(numHeads, nullptr);
        vector<MatrixNode*> lastRow(r, nullptr);
        vector<MatrixNode*> lastCol(c, nullptr);

        MatrixNode* cur = m.head->right;

        for (int i = 0; i < numHeads && cur != m.head; ++i) {
            hdrs[i] = cur;
            cur = cur->next;
        }

        for (int i = 0; i < r; ++i) {
            lastRow[i] = hdrs[i];
        }

        for (int j = 0; j < c; ++j) {
            lastCol[j] = hdrs[j];
        }

        for (int t = 0; t < numTerms; ++t) {
            int row, col, val;

            if (!(is >> row >> col >> val)) {
                m.clear();
                return is;
            }

            if (row < 0 || row >= r ||
                col < 0 || col >= c) {
                m.clear();
                is.setstate(ios::failbit);
                return is;
            }

            if (val == 0) continue;

            MatrixNode* node =
                new MatrixNode(false, row, col, val);

            insertNode(
                node,
                lastRow[row],
                hdrs[row],
                lastCol[col],
                hdrs[col]
            );
        }

        return is;
    }

    // 輸出運算子
    friend ostream& operator<<(ostream& os, const Matrix& m) {
        if (!m.head) {
            os << "0 0 0\n";
            return os;
        }

        int terms = 0;

        MatrixNode* hdrCur = m.head->right;

        for (int i = 0; i < m.rows; ++i) {
            for (
                MatrixNode* p = hdrCur->right;
                p != hdrCur;
                p = p->right
            ) {
                ++terms;
            }

            hdrCur = hdrCur->next;
        }

        os << m.rows << " " << m.cols << " " << terms << "\n";

        hdrCur = m.head->right;

        for (int i = 0; i < m.rows; ++i) {
            for (
                MatrixNode* p = hdrCur->right;
                p != hdrCur;
                p = p->right
            ) {
                os << p->row << " "
                   << p->col << " "
                   << p->value << "\n";
            }

            hdrCur = hdrCur->next;
        }

        return os;
    }
};

int main() {
    Matrix A, B;

    cout << "Enter Matrix A (rows cols numTerms, then row col val):\n";

    if (!(cin >> A)) {
        cerr << "Invalid Matrix A input.\n";
        return 1;
    }

    cout << "Enter Matrix B (rows cols numTerms, then row col val):\n";

    if (!(cin >> B)) {
        cerr << "Invalid Matrix B input.\n";
        return 1;
    }

    Matrix C = A;

    Matrix D;
    D = B;

    cout << "\nA:\n" << A;

    cout << "\nCopy of A (C):\n" << C;

    cout << "\nA + B:\n" << (A + B);

    cout << "\nA - B:\n" << (A - B);

    cout << "\nA * B:\n" << (A * B);

    cout << "\nTranspose(A):\n" << A.Transpose();

    cout << "\nAssigned B (D):\n" << D;

    return 0;
}
```
## 效能分析
以下使用 r、c 表示矩陣的列數和欄數，tA、tB 表示矩陣 A 和 B 的非零項數。

1.加法

加法需要把兩個矩陣相同位置的資料合併。

程式會逐列比較兩個矩陣的非零節點，如果欄位相同就將數值相加，如果欄位不同就直接放入結果矩陣。

因為每個非零節點最多只會被走訪一次，所以時間複雜度為： O(r + c + tA + tB)

2.減法

減法的做法和加法差不多，只是第二個矩陣的數值需要改成相減。

如果兩個矩陣的位置相同，就將兩個數值相減；如果計算後結果為 0，就不需要建立節點。

因此時間複雜度為： O(r + c + tA + tB)

3.乘法

乘法需要將 A 矩陣每一列的非零資料，與 B 矩陣對應列的資料相乘，再把相同位置的結果累加起來。

假設 A 的非零項位於第 k 欄，而 B 的第 k 列有 dB(k) 個非零項，則時間複雜度可以表示為： O(rA × cB + Σ dB(k))

其中總和是針對 A 矩陣的每個非零項計算。

4.轉置

Transpose 會將矩陣原本的列和欄交換，每個非零節點都需要重新放到新的位置。

如果使用適當的尾端指標建立新串列，每個節點只需要處理一次，因此時間複雜度為： O(r + c + t)

5.複製建構子與賦值運算子

複製矩陣時，需要重新建立標頭節點和非零資料節點，不能直接複製原本的指標。

假設矩陣有 t 個非零項，時間複雜度為： O(r + c + t)

6.空間複雜度

每個非零項都需要使用一個節點儲存資料，另外還需要建立列和欄的標頭節點。

因此空間複雜度為O(r + c + t)

乘法另外需要使用陣列儲存計算結果，因此額外工作空間為： O(cB)
## 測試與驗證
### 測試案例

本次使用兩個 3×3 稀疏矩陣進行測試，輸入格式為：

第一行輸入矩陣的列數、欄數和非零項數。

接著每一行輸入非零元素的列位置、欄位置和數值。列與欄的位置從 0 開始，並依照列的順序輸入。

測試矩陣 A：

3 3 5

0 0 1

0 2 2

1 1 3

2 0 4

2 2 5

測試矩陣 B：

3 3 5

0 1 6

0 2 1

1 0 2

2 1 7

2 2 -5

測試一：矩陣加法與減法

預期 A+B：

3 3 7

0 0 1

0 1 6

0 2 3

1 0 2

1 1 3

2 0 4

2 1 7

預期 A-B：

3 3 8

0 0 1

0 1 -6

0 2 1

1 0 -2

1 1 3

2 0 4

2 1 -7

2 2 10

測試二：矩陣乘法

使用上面的矩陣 A 和 B。

預期 A*B：

3 3 5

0 1 20

0 2 -9

1 0 6

2 1 59

2 2 -21

測試三：矩陣轉置

使用上面的矩陣 A。

預期 Transpose(A)：

3 3 5

0 0 1

0 2 4

1 1 3

2 0 2

2 2 5

| 測試案例 | 輸入  | 預期輸出 | 實際輸出 |
|----------|-------------|----------|----------|
| 測試一   | A、B 皆為 3x3 稀疏矩陣  | A+B、A-B 的結果符合矩陣加減法規則，並且相同位置的元素可以正確合併 | 正確       |
| 測試二   | A、B 皆為 3x3 稀疏矩陣  | A*B 的結果符合矩陣乘法規則，非零元素的位置和值都正確 | 正確      |
| 測試三  | 3x3 稀疏矩陣 A | 轉置後矩陣的列與行互換，非零元素的位置正確 | 正確      |

### 編譯與執行指令

$ g++ -std=c++17 -o sparse_matrix sparse_matrix.cpp

$ ./sparse_matrix

## 結論

這次作業我覺得比較需要花時間的是稀疏矩陣的資料存放方式，以及如何利用鏈結串列完成矩陣的加法、減法和乘法。

一開始要先了解矩陣的列、欄和非零元素，再使用 MatrixNode 來存放資料，並利用 Right 和 Down 指標連接節點，讓矩陣可以從不同方向讀取資料。

另外，這次也有練習 C++ 類別、動態記憶體配置和運算子多載，讓我更了解 C++ 類別可以怎麼使用。透過這次作業，我也比較清楚 Circular Linked List 的運作方式，以及它在稀疏矩陣運算中的應用。

申論及開發報告

## 申論及開發報告

這次寫程式時，我主要學到幾個部分：

1.Circular Linked List：學會使用節點存放矩陣資料，並讓最後一個節點連回 Header Node。

2.MatrixNode：使用節點存放矩陣的列、欄和數值，並利用 Right 和 Down 指標連接其他節點。

3.Matrix ADT：練習使用 C++ 類別和運算子多載完成矩陣的加法、減法、乘法和轉置。

4.動態記憶體配置：了解如何使用 new 和 delete 建立及釋放節點，避免不需要的記憶體一直占用。

