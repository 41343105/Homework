#include <algorithm>
#include <iostream>

using namespace std;

struct MatrixNode {
    bool isHead;
    int row;
    int col;
    int value;

    MatrixNode* right;
    MatrixNode* down;
    MatrixNode* next;

    MatrixNode(bool h = false, int r = 0,
               int c = 0, int v = 0)
        : isHead(h), row(r), col(c), value(v),
          right(this), down(this), next(nullptr) {}
};

class Matrix {
private:
    int rows;
    int cols;
    MatrixNode* head;

    void initHeaders(int r, int c) {
        rows = r;
        cols = c;

        head = new MatrixNode(true, r, c, 0);

        int n = max(rows, cols);

        if (n == 0) {
            head->right = head;
            head->down = head;
            return;
        }

        MatrixNode** h = new MatrixNode*[n];

        for (int i = 0; i < n; ++i) {
            h[i] = new MatrixNode(true, i, i, 0);
        }

        for (int i = 0; i < n - 1; ++i) {
            h[i]->next = h[i + 1];
        }

        h[n - 1]->next = head;
        head->right = h[0];
        head->down = head;

        delete[] h;
    }

    MatrixNode** getHeaders(int n) const {
        MatrixNode** h = new MatrixNode*[n];

        MatrixNode* cur = head->right;

        for (int i = 0; i < n; ++i) {
            h[i] = cur;
            cur = cur->next;
        }

        return h;
    }

    void clear() {
        if (head == nullptr) {
            return;
        }

        int n = max(rows, cols);

        MatrixNode** h = getHeaders(n);

        for (int i = 0; i < rows; ++i) {
            MatrixNode* p = h[i]->right;

            while (p != h[i]) {
                MatrixNode* temp = p->right;
                delete p;
                p = temp;
            }

            h[i]->right = h[i];
            h[i]->down = h[i];
        }

        for (int i = 0; i < n; ++i) {
            delete h[i];
        }

        delete[] h;
        delete head;

        head = nullptr;
        rows = 0;
        cols = 0;
    }

    static void insertNode(
        MatrixNode* node,
        MatrixNode*& lastRow,
        MatrixNode* rowHdr,
        MatrixNode*& lastCol,
        MatrixNode* colHdr
    ) {
        lastRow->right = node;
        node->right = rowHdr;
        lastRow = node;

        lastCol->down = node;
        node->down = colHdr;
        lastCol = node;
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

        int n = max(rows, cols);

        MatrixNode** resHdr = result.getHeaders(n);
        MatrixNode** lastCol = new MatrixNode*[cols];

        for (int j = 0; j < cols; ++j) {
            lastCol[j] = resHdr[j];
        }

        MatrixNode** aHdr = getHeaders(max(rows, cols));
        MatrixNode** bHdr = b.getHeaders(max(b.rows, b.cols));

        for (int i = 0; i < rows; ++i) {
            MatrixNode* p = aHdr[i]->right;
            MatrixNode* q = bHdr[i]->right;

            MatrixNode* lastRow = resHdr[i];

            while (p != aHdr[i] && q != bHdr[i]) {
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

            while (p != aHdr[i]) {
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

            while (q != bHdr[i]) {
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
        }

        delete[] aHdr;
        delete[] bHdr;
        delete[] resHdr;
        delete[] lastCol;

        return result;
    }

public:
    Matrix() : rows(0), cols(0), head(nullptr) {}

    Matrix(const Matrix& a)
        : rows(0), cols(0), head(nullptr) {

        if (a.head == nullptr) {
            return;
        }

        initHeaders(a.rows, a.cols);

        int n = max(rows, cols);

        MatrixNode** hdrs = getHeaders(n);
        MatrixNode** lastCol = new MatrixNode*[cols];
        MatrixNode** aHdr = a.getHeaders(n);

        for (int j = 0; j < cols; ++j) {
            lastCol[j] = hdrs[j];
        }

        for (int i = 0; i < rows; ++i) {
            MatrixNode* lastRow = hdrs[i];

            for (MatrixNode* p = aHdr[i]->right;
                 p != aHdr[i];
                 p = p->right) {

                MatrixNode* node =
                    new MatrixNode(
                        false, p->row, p->col, p->value
                    );

                insertNode(
                    node,
                    lastRow,
                    hdrs[i],
                    lastCol[p->col],
                    hdrs[p->col]
                );
            }
        }

        delete[] hdrs;
        delete[] lastCol;
        delete[] aHdr;
    }

    Matrix& operator=(const Matrix& a) {
        if (this == &a) {
            return *this;
        }

        Matrix temp(a);

        clear();

        rows = temp.rows;
        cols = temp.cols;
        head = temp.head;

        temp.rows = 0;
        temp.cols = 0;
        temp.head = nullptr;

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
            cerr << "Error: Incompatible dimensions.\n";
            return result;
        }

        result.initHeaders(rows, b.cols);

        int n = max(result.rows, result.cols);

        MatrixNode** resHdr = result.getHeaders(n);
        MatrixNode** lastCol =
            new MatrixNode*[result.cols];

        MatrixNode** aHdr =
            getHeaders(max(rows, cols));

        MatrixNode** bHdr =
            b.getHeaders(max(b.rows, b.cols));

        for (int j = 0; j < result.cols; ++j) {
            lastCol[j] = resHdr[j];
        }

        for (int i = 0; i < rows; ++i) {
            int* acc = new int[b.cols];
            bool* used = new bool[b.cols];

            for (int j = 0; j < b.cols; ++j) {
                acc[j] = 0;
                used[j] = false;
            }

            MatrixNode* lastRow = resHdr[i];

            for (MatrixNode* p = aHdr[i]->right;
                 p != aHdr[i];
                 p = p->right) {

                int k = p->col;
                MatrixNode* bHead = bHdr[k];

                for (MatrixNode* q = bHead->right;
                     q != bHead;
                     q = q->right) {

                    int j = q->col;

                    acc[j] += p->value * q->value;
                    used[j] = true;
                }
            }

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

            delete[] acc;
            delete[] used;
        }

        delete[] resHdr;
        delete[] lastCol;
        delete[] aHdr;
        delete[] bHdr;

        return result;
    }

    Matrix Transpose() const {
        Matrix result;

        if (head == nullptr) {
            return result;
        }

        result.initHeaders(cols, rows);

        int n = max(result.rows, result.cols);

        MatrixNode** resHdr = result.getHeaders(n);

        MatrixNode** lastRow =
            new MatrixNode*[result.rows];

        MatrixNode** lastCol =
            new MatrixNode*[result.cols];

        MatrixNode** aHdr =
            getHeaders(max(rows, cols));

        for (int i = 0; i < result.rows; ++i) {
            lastRow[i] = resHdr[i];
        }

        for (int j = 0; j < result.cols; ++j) {
            lastCol[j] = resHdr[j];
        }

        for (int i = 0; i < rows; ++i) {
            for (MatrixNode* p = aHdr[i]->right;
                 p != aHdr[i];
                 p = p->right) {

                int newRow = p->col;
                int newCol = p->row;

                MatrixNode* node =
                    new MatrixNode(
                        false, newRow, newCol, p->value
                    );

                insertNode(
                    node,
                    lastRow[newRow],
                    resHdr[newRow],
                    lastCol[newCol],
                    resHdr[newCol]
                );
            }
        }

        delete[] resHdr;
        delete[] lastRow;
        delete[] lastCol;
        delete[] aHdr;

        return result;
    }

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

        int n = max(r, c);

        MatrixNode** hdrs = m.getHeaders(n);

        MatrixNode** lastRow = new MatrixNode*[r];
        MatrixNode** lastCol = new MatrixNode*[c];

        for (int i = 0; i < r; ++i) {
            lastRow[i] = hdrs[i];
        }

        for (int j = 0; j < c; ++j) {
            lastCol[j] = hdrs[j];
        }

        int previousRow = -1;
        int previousCol = -1;

        for (int t = 0; t < numTerms; ++t) {
            int row, col, val;

            if (!(is >> row >> col >> val)) {
                m.clear();

                delete[] hdrs;
                delete[] lastRow;
                delete[] lastCol;

                return is;
            }

            if (row < 0 || row >= r ||
                col < 0 || col >= c) {

                m.clear();
                is.setstate(ios::failbit);

                delete[] hdrs;
                delete[] lastRow;
                delete[] lastCol;

                return is;
            }

            if (row < previousRow ||
                (row == previousRow && col <= previousCol)) {

                m.clear();
                is.setstate(ios::failbit);

                delete[] hdrs;
                delete[] lastRow;
                delete[] lastCol;

                return is;
            }

            previousRow = row;
            previousCol = col;

            if (val == 0) {
                continue;
            }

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

        delete[] hdrs;
        delete[] lastRow;
        delete[] lastCol;

        return is;
    }

    friend ostream& operator<<(ostream& os, const Matrix& m) {
        if (m.head == nullptr) {
            os << "0 0 0\n";
            return os;
        }

        int terms = 0;

        MatrixNode** hdrs =
            m.getHeaders(max(m.rows, m.cols));

        for (int i = 0; i < m.rows; ++i) {
            for (MatrixNode* p = hdrs[i]->right;
                 p != hdrs[i];
                 p = p->right) {

                ++terms;
            }
        }

        os << m.rows << " "
           << m.cols << " "
           << terms << "\n";

        for (int i = 0; i < m.rows; ++i) {
            for (MatrixNode* p = hdrs[i]->right;
                 p != hdrs[i];
                 p = p->right) {

                os << p->row << " "
                   << p->col << " "
                   << p->value << "\n";
            }
        }

        delete[] hdrs;

        return os;
    }
};

int main() {
    Matrix A, B;

    cout << "Enter Matrix A "
         << "(rows cols numTerms, then row col val):\n";

    if (!(cin >> A)) {
        cerr << "Invalid Matrix A input.\n";
        return 1;
    }

    cout << "Enter Matrix B "
         << "(rows cols numTerms, then row col val):\n";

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
