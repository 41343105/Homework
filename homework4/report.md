# 41343105 

# 預期學習成果
## 學習成果具體說明

1.學會用共用標頭節點的環狀列／欄鏈結串列來存稀疏矩陣。

2.練習寫稀疏矩陣的加減法、乘法跟轉置。

3.搞懂 right（同列）跟 down（同欄）指標怎麼一起接起來，不會漏掉或斷掉。

4.比較各個運算的時間複雜度，知道哪裡慢、哪裡可以改。

5.練習 C++ 類別、運算子多載跟記憶體管理（複製建構子、賦值運算子、解構子）。

## 解題說明
這份作業是照 Exercise 6 跟 Exercise 8 的要求做稀疏矩陣運算。因為矩陣裡面可能有很多 0，所以 0 不需要建立節點，只需要儲存非零項目的 row、col 和 value。

每個非零節點會分別接進所屬列的環狀串列（right）跟所屬欄的環狀串列（down），並搭配共用標頭節點管理矩陣的維度與各列、欄的起點。

記憶體的部分使用 clear() 跟解構子處理節點；複製建構子跟 operator= 則使用深層複製，避免兩個矩陣共用同一批節點，也要注意自我賦值的問題。
### 解題策略
1.資料結構選擇
   
使用共用標頭節點的環狀列／欄串列，列照 col 排序，欄照 row 排序。這樣查詢列跟欄時，就不需要每次都重新掃描整張矩陣。

2.稀疏矩陣表示
 
維度節點記錄 rows 和 cols，各列、欄標頭串成環狀，只有非零項才配置 MatrixNode，減少不必要的記憶體使用。

3.加法與減法
   
先確認兩個矩陣的維度一樣，再逐列使用兩個指標合併。欄位比較小的先放入結果，欄位相同就把數值相加或相減。如果計算結果為 0，就不需要建立節點。

4.乘法

先檢查 A 的 cols 是否等於 B 的 rows。接著掃描 A 第 i 列的非零項 (i,k,value)，再到 B 的第 k 列尋找對應的資料，將兩個數值相乘後，累加到結果矩陣相同的位置。

最後將計算結果依照欄位順序建立節點，如果結果為 0 就不建立節點。

5.轉置（Transpose）
   
建立一個維度為 (cols, rows) 的新矩陣，把原本的 (r,c,v) 改成 (c,r,v)，再重新接回新的列和欄串列。

6.輸入輸出

operator>> 負責讀取矩陣維度、非零項數和三元組資料，再將資料接到對應的列和欄串列。

operator<< 則依照列和欄的順序印出三元組，方便檢查矩陣內容。

7.題目簽名調整

題目上的 operator= 如果使用 const Matrix& 作為回傳型態，就不能正常修改目前的物件，因此改成：Matrix& operator=(const Matrix& a)

Transpose() 則使用 const，表示轉置時不會修改原本的矩陣，因此寫成：Matrix Transpose() const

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
            h[i]->right = h[i];
            h[i]->down = h[i];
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

        for (int i = 0; i < numHeads; ++i) {
            delete h[i];
        }

        delete head;
        head = nullptr;
        rows = 0;
        cols = 0;
    }

    static void insertNode(MatrixNode* node,
                           MatrixNode*& lastInRow,
                           MatrixNode* rowHdr,
                           MatrixNode*& lastInCol,
                           MatrixNode* colHdr) {
        lastInRow->right = node;
        node->right = rowHdr;
        lastInRow = node;

        lastInCol->down = node;
        node->down = colHdr;
        lastInCol = node;
    }

    Matrix linearCombine(const Matrix& b, int alpha, int beta) const {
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
                if (p->col < q->col) {
                    int val = alpha * p->value;
                    if (val != 0) {
                        MatrixNode* node = new MatrixNode(false, i, p->col, val);
                        insertNode(node, lastRow, resHdr[i], lastCol[p->col], resHdr[p->col]);
                    }
                    p = p->right;
                } else if (p->col > q->col) {
                    int val = beta * q->value;
                    if (val != 0) {
                        MatrixNode* node = new MatrixNode(false, i, q->col, val);
                        insertNode(node, lastRow, resHdr[i], lastCol[q->col], resHdr[q->col]);
                    }
                    q = q->right;
                } else {
                    int val = alpha * p->value + beta * q->value;
                    if (val != 0) {
                        MatrixNode* node = new MatrixNode(false, i, p->col, val);
                        insertNode(node, lastRow, resHdr[i], lastCol[p->col], resHdr[p->col]);
                    }
                    p = p->right;
                    q = q->right;
                }
            }

            while (p != aHdr) {
                int val = alpha * p->value;
                if (val != 0) {
                    MatrixNode* node = new MatrixNode(false, i, p->col, val);
                    insertNode(node, lastRow, resHdr[i], lastCol[p->col], resHdr[p->col]);
                }
                p = p->right;
            }

            while (q != bHdr) {
                int val = beta * q->value;
                if (val != 0) {
                    MatrixNode* node = new MatrixNode(false, i, q->col, val);
                    insertNode(node, lastRow, resHdr[i], lastCol[q->col], resHdr[q->col]);
                }
                q = q->right;
            }

            if (aHdrCur != head) aHdrCur = aHdrCur->next;
            if (bHdrCur != b.head) bHdrCur = bHdrCur->next;
        }

        return result;
    }

public:
    Matrix() = default;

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
            for (MatrixNode* p = aHdrCur->right; p != aHdrCur; p = p->right) {
                MatrixNode* node = new MatrixNode(false, p->row, p->col, p->value);
                insertNode(node, lastRow, hdrs[i], lastCol[p->col], hdrs[p->col]);
            }
            if (aHdrCur != a.head) aHdrCur = aHdrCur->next;
        }
    }

    Matrix& operator=(const Matrix& a) {
        if (this == &a) return *this;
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

    ~Matrix() {
        clear();
    }

    Matrix operator+(const Matrix& b) const {
        return linearCombine(b, 1, 1);
    }

    Matrix operator-(const Matrix& b) const {
        return linearCombine(b, 1, -1);
    }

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
        for (int i = 0; i < numResHeads && cur != result.head; ++i) {
            resHdr[i] = cur;
            cur = cur->next;
        }
        for (int j = 0; j < result.cols; ++j) {
            lastCol[j] = resHdr[j];
        }

        vector<MatrixNode*> bColHdr(b.cols, nullptr);
        MatrixNode* bCur = b.head->right;
        for (int j = 0; j < b.cols && bCur != b.head; ++j) {
            bColHdr[j] = bCur;
            bCur = bCur->next;
        }

        MatrixNode* aHdrCur = head->right;
        for (int i = 0; i < rows; ++i) {
            MatrixNode* lastRow = resHdr[i];
            vector<int> acc(b.cols, 0);
            vector<bool> used(b.cols, false);

            for (MatrixNode* p = aHdrCur->right; p != aHdrCur; p = p->right) {
                int k = p->col;
                MatrixNode* bHdr = bColHdr[k];
                for (MatrixNode* q = bHdr->down; q != bHdr; q = q->down) {
                    int j = q->col;
                    acc[j] += p->value * q->value;
                    used[j] = true;
                }
            }

            for (int j = 0; j < b.cols; ++j) {
                if (used[j] && acc[j] != 0) {
                    MatrixNode* node = new MatrixNode(false, i, j, acc[j]);
                    insertNode(node, lastRow, resHdr[i], lastCol[j], resHdr[j]);
                }
            }

            if (aHdrCur != head) aHdrCur = aHdrCur->next;
        }

        return result;
    }

    Matrix Transpose() const {
        Matrix result;
        if (!head) return result;

        result.initHeaders(cols, rows);
        int numResHeads = max(result.rows, result.cols);
        vector<MatrixNode*> resHdr(numResHeads, nullptr);

        MatrixNode* cur = result.head->right;
        for (int i = 0; i < numResHeads && cur != result.head; ++i) {
            resHdr[i] = cur;
            cur = cur->next;
        }

        MatrixNode* aHdrCur = head->right;
        for (int i = 0; i < rows; ++i) {
            for (MatrixNode* p = aHdrCur->right; p != aHdrCur; p = p->right) {
                int newRow = p->col;
                int newCol = p->row;
                MatrixNode* node = new MatrixNode(false, newRow, newCol, p->value);

                MatrixNode* prev = resHdr[newRow];
                while (prev->right != resHdr[newRow] && prev->right->col < newCol) {
                    prev = prev->right;
                }
                node->right = prev->right;
                prev->right = node;

                node->down = resHdr[newCol]->down;
                resHdr[newCol]->down = node;
            }
            if (aHdrCur != head) aHdrCur = aHdrCur->next;
        }

        return result;
    }

    friend istream& operator>>(istream& is, Matrix& m) {
        m.clear();
        int r, c, numTerms;
        if (!(is >> r >> c >> numTerms)) return is;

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
        for (int i = 0; i < r; ++i) lastRow[i] = hdrs[i];
        for (int j = 0; j < c; ++j) lastCol[j] = hdrs[j];

        for (int t = 0; t < numTerms; ++t) {
            int row, col, val;
            is >> row >> col >> val;
            if (val == 0) continue;
            MatrixNode* node = new MatrixNode(false, row, col, val);
            insertNode(node, lastRow[row], hdrs[row], lastCol[col], hdrs[col]);
        }
        return is;
    }

    friend ostream& operator<<(ostream& os, const Matrix& m) {
        if (!m.head) {
            os << "0 0 0\n";
            return os;
        }

        int terms = 0;
        MatrixNode* hdrCur = m.head->right;
        for (int i = 0; i < m.rows; ++i) {
            for (MatrixNode* p = hdrCur->right; p != hdrCur; p = p->right) {
                ++terms;
            }
            if (hdrCur != m.head) hdrCur = hdrCur->next;
        }

        os << m.rows << " " << m.cols << " " << terms << "\n";
        hdrCur = m.head->right;
        for (int i = 0; i < m.rows; ++i) {
            for (MatrixNode* p = hdrCur->right; p != hdrCur; p = p->right) {
                os << p->row << " " << p->col << " " << p->value << "\n";
            }
            if (hdrCur != m.head) hdrCur = hdrCur->next;
        }
        return os;
    }
};

int main() {
    Matrix A, B;
    cout << "Enter Matrix A (rows cols numTerms, then row col val):\n";
    if (!(cin >> A)) return 1;
    cout << "Enter Matrix B (rows cols numTerms, then row col val):\n";
    if (!(cin >> B)) return 1;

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

| 測試案例 | 輸入  | 預期輸出 | 實際輸出 |
|----------|-------------|----------|----------|
| 測試一   | p1: 3x² + 5, p2: 2x² + 1   | p1+p2=5x²+6, p1-p2=x²+4, p1*p2=6x⁴+13x²+5, p1(2)=17 | 正確       |
| 測試二   | p1: x³ + 2x, p2: x² + 1| p1+p2=x³+x²+2x+1, p1-p2=x³-x²+2x-1, p1*p2=x⁵+3x³+2x, p1(1)=3 | 正確      |

### 編譯與執行指令

$ g++ -std=c++17 -o polynomial polynomial.cpp

$ ./polynomial

## 結論

這次作業我覺得比較需要花時間的是多項式的資料存放方式，以及乘法之後要怎麼合併相同指數的項目。

一開始要先把每一項的係數和指數分開存放，後來使用 Term 和 ChainNode 來處理，再利用 AddTerm 把相同指數的項目合併，讓後面的運算比較好處理。

另外，這次也有練習 Iterator 和運算子多載，讓我更了解 C++ 類別可以怎麼使用。透過這次作業，我也比較清楚 Circular Linked List 的運作方式，以及它在多項式運算中的應用。

## 申論及開發報告

這次寫程式時，我主要學到幾個部分：

1.Circular Linked List：學會使用節點存放資料，並讓最後一個節點連回 Header Node。

2.Iterator：可以利用 Iterator 依序讀取鏈結串列裡面的資料。

3.Polynomial ADT：練習使用 C++ 類別和運算子多載完成多項式運算。

4.Available-space list：了解刪除節點後，可以把節點空間留下來，之後新增節點時再拿來使用。


