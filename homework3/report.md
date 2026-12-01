# 41343105 

# 預期學習成果
## 學習成果具體說明

1.學習使用 Circular Linked List 來存放多項式。

2.練習使用鏈結串列完成多項式的加法、減法和乘法。

3.學會使用 Iterator 讀取鏈結串列裡面的資料。

4.了解多項式運算需要花費多少時間，以及節點刪除和重複使用的方式。

5.學習使用 C++ 類別、運算子多載和動態記憶體管理來完成多項式運算。

## 解題說明
這次作業主要是使用 Circular Linked List 來完成多項式運算。一開始需要先思考多項式的資料要如何存放，因此我使用 Term 來記錄每一項的係數和指數，再利用 ChainNode 將每一項連接起來。

Chain 負責管理整個鏈結串列，並且使用 Header Node 當作開頭，讓最後一個節點可以連回 Header Node，形成循環鏈結串列。

接著使用 Polynomial 類別處理多項式的運算，包含加法、減法、乘法和代入 x 計算結果。程式中也使用 Iterator，讓我可以依序讀取每個節點，不需要每次都自己處理節點的位置。

另外，程式也使用 Available-space list 的概念，當節點被刪除時，可以將節點空間保留下來，之後新增節點時再重複使用，減少重新向系統申請記憶體的次數。

### 解題策略
1. 資料結構選擇
   這題使用 Circular Linked List 來存放多項式，每個節點都會記錄一項資料和下一個節點的位置。

   我另外使用 Header Node 當作鏈結串列的開頭，最後一個節點會連回 Header Node，這樣就能形成循環鏈結串列。

2. 多項式的資料表示
   每一項多項式都需要記錄係數和指數，所以我使用 Term 來存放這兩個資料。

   例如：

   3x^2 + 5

   可以拆成兩項：

   第一項的係數是 3，指數是 2。

   第二項的係數是 5，指數是 0。

   存放時會按照指數由大到小排列，這樣後面進行運算時比較方便。

3. 加法與減法
   
   加法主要是把兩個多項式的項目放到結果裡面，如果遇到指數一樣的項目，就把係數加起來。
   
   例如：

   (3x^2+5)+(2x^2+1)


   相同指數的項目合併後：

   5x^2+6

   如果係數相加後變成 0，就直接刪除該節點，避免留下不需要的項目。

   減法的處理方式和加法很接近，我的做法是先把第二個多項式的係數改成負數，再和第一個多項式相加。

4.乘法
   乘法的部分比較需要注意，因為兩個多項式的每一項都要互相相乘。

   我使用兩層迴圈來處理，係數相乘後，指數也要相加。

  例如：

  (3x^2+5)(2x^2+1)

  計算過程：

   3x^2*2x^2=6x^4

   3x^2*1=3x^2

   5*2x^2=10x^2

   5*1=5

最後將相同指數的項目合併：

6x^4+13x^2+5

5. Evaluate
Evaluate 是用來計算多項式代入 x 之後的結果。

例如：

P(x) = 3x^2 + 5

如果輸入 x = 2：

P(2) = 3 × 2^2 + 5

P(2) = 12 + 5 = 17

程式會把每一項計算完後加起來，最後得到多項式的結果。

6. Iterator 的使用
這次作業有使用 Iterator 來讀取 Circular Linked List 裡面的資料。

我在 Chain 類別中設計 iterator，並使用 operator* 取得目前節點的資料，使用 operator++ 移動到下一個節點。

另外，Begin() 代表第一個資料節點，End() 則代表 Header Node。

7. Available-space list
程式中使用 Available-space list 來管理已經刪除的節點。

當某個節點因為係數合併後變成 0 而被刪除時，會透過 operator delete 將節點放進 available list。

之後如果需要新增節點，operator new 會先檢查 available list 是否有可以使用的空間。

如果有，就直接取出來使用；如果沒有，才向系統申請新的記憶體。

這樣可以重複利用刪除後的節點空間。
## 程式實作
```cpp
#include <iostream>
#include <cmath>
#include <new>
using namespace std;

// ChainNode
template <class T>
class ChainNode {
public:
    T data;
    ChainNode<T>* link;

    static ChainNode<T>* available;

    ChainNode(const T& d = T(), ChainNode<T>* l = nullptr)
        : data(d), link(l) {}

    // 配置記憶體，優先使用 available
    void* operator new(size_t size) {
        if (available == nullptr)
            return ::operator new(size);

        ChainNode<T>* p = available;
        available = available->link;
        p->link = nullptr;

        return p;
    }

    // 刪除節點時放回 available
    void operator delete(void* ptr) {
        if (ptr == nullptr)
            return;

        ChainNode<T>* p = (ChainNode<T>*)ptr;
        p->link = available;
        available = p;
    }

    // 釋放 available 中保留的記憶體
    static void ReleaseAvailable() {
        while (available != nullptr) {
            ChainNode<T>* p = available;
            available = available->link;
            ::operator delete(p);
        }
    }
};

// 初始化 Available-space list
template <class T>
ChainNode<T>* ChainNode<T>::available = nullptr;


// Chain
template <class T>
class Chain {
public:
    typedef ChainNode<T> Node;

    Node* head;
    Node* tail;

    // 建立 Circular Linked List
    Chain() {
        head = new Node();
        head->link = head;
        tail = head;
    }

    // 解構子
    ~Chain() {
        Clear();
        delete head;
    }

    // 清除鏈結串列資料
    void Clear() {
        Node* p = head->link;

        while (p != head) {
            Node* temp = p;
            p = p->link;
            delete temp;
        }

        head->link = head;
        tail = head;
    }

    // 從尾端新增節點
    void InsertBack(const T& x) {
        Node* p = new Node(x, head);

        tail->link = p;
        tail = p;
    }

    // Iterator
    class iterator {
    public:
        Node* current;

        iterator(Node* p = nullptr) {
            current = p;
        }

        // 取得目前節點資料
        T& operator*() {
            return current->data;
        }

        // 移動到下一個節點
        iterator& operator++() {
            current = current->link;
            return *this;
        }

        bool operator!=(const iterator& rhs) const {
            return current != rhs.current;
        }

        bool operator==(const iterator& rhs) const {
            return current == rhs.current;
        }
    };

    // 取得第一個節點
    iterator Begin() const {
        return iterator(head->link);
    }

    // 取得結尾 Header Node
    iterator End() const {
        return iterator(head);
    }
};


// Term
struct Term {
    int coef;
    int exp;
};


// Polynomial
class Polynomial {
private:
    Chain<Term> poly;

    // 新增項目及合併相同指數
    void AddTerm(int coef, int exp) {

        // 排除係數為 0 或負數指數
        if (coef == 0 || exp < 0)
            return;

        Chain<Term>::Node* p = poly.head->link;
        Chain<Term>::Node* prev = poly.head;

        // 按照指數由大到小尋找位置
        while (p != poly.head && p->data.exp > exp) {
            prev = p;
            p = p->link;
        }

        // 如果指數相同，就合併係數
        if (p != poly.head && p->data.exp == exp) {

            p->data.coef += coef;

            // 如果係數變成 0，就刪除節點
            if (p->data.coef == 0) {
                prev->link = p->link;

                if (p == poly.tail)
                    poly.tail = prev;

                delete p;
            }
        }
        else {
            // 建立新節點
            Chain<Term>::Node* newNode =
                new Chain<Term>::Node(Term{coef, exp}, p);

            prev->link = newNode;

            if (p == poly.head)
                poly.tail = newNode;
        }
    }

public:

    Polynomial() {}

    // Copy Constructor
    Polynomial(const Polynomial& p) {

        for (auto i = p.poly.Begin();
             i != p.poly.End(); ++i) {

            AddTerm((*i).coef, (*i).exp);
        }
    }

    // Assignment Operator
    Polynomial& operator=(const Polynomial& p) {

        if (this != &p) {
            poly.Clear();

            for (auto i = p.poly.Begin();
                 i != p.poly.End(); ++i) {

                AddTerm((*i).coef, (*i).exp);
            }
        }

        return *this;
    }

    // Input
    friend istream& operator>>(istream& is, Polynomial& p) {

        p.poly.Clear();

        int n;
        is >> n;

        if (!is)
            return is;

        if (n < 0) {
            is.setstate(ios::failbit);
            return is;
        }

        for (int i = 0; i < n; i++) {

            Term t;
            is >> t.coef >> t.exp;

            if (!is)
                return is;

            if (t.exp < 0) {
                is.setstate(ios::failbit);
                return is;
            }

            p.AddTerm(t.coef, t.exp);
        }

        return is;
    }

    // Output
    friend ostream& operator<<(ostream& os,
                               const Polynomial& p) {

        bool first = true;

        for (auto i = p.poly.Begin();
             i != p.poly.End(); ++i) {

            int coef = (*i).coef;
            int exp = (*i).exp;

            if (!first && coef > 0)
                os << "+";

            os << coef << "x^" << exp;

            first = false;
        }

        if (first)
            os << "0";

        return os;
    }

    // Addition
    Polynomial operator+(const Polynomial& b) const {

        Polynomial c;

        for (auto i = poly.Begin();
             i != poly.End(); ++i) {

            c.AddTerm((*i).coef, (*i).exp);
        }

        for (auto i = b.poly.Begin();
             i != b.poly.End(); ++i) {

            c.AddTerm((*i).coef, (*i).exp);
        }

        return c;
    }

    // Subtraction
    Polynomial operator-(const Polynomial& b) const {

        Polynomial c;

        for (auto i = poly.Begin();
             i != poly.End(); ++i) {

            c.AddTerm((*i).coef, (*i).exp);
        }

        for (auto i = b.poly.Begin();
             i != b.poly.End(); ++i) {

            c.AddTerm(-(*i).coef, (*i).exp);
        }

        return c;
    }

    // Multiplication
    Polynomial operator*(const Polynomial& b) const {

        Polynomial c;

        for (auto i = poly.Begin();
             i != poly.End(); ++i) {

            for (auto j = b.poly.Begin();
                 j != b.poly.End(); ++j) {

                int coef = (*i).coef * (*j).coef;
                int exp = (*i).exp + (*j).exp;

                c.AddTerm(coef, exp);
            }
        }

        return c;
    }

    // Evaluate
    float Evaluate(float x) const {

        float result = 0;

        for (auto i = poly.Begin();
             i != poly.End(); ++i) {

            result += (*i).coef *
                      pow(x, (*i).exp);
        }

        return result;
    }
};


// Main
int main() {

    {
        Polynomial p1, p2;

        cout << "Enter polynomial 1 ";
        cout << "(number of terms, coef, exp): ";

        if (!(cin >> p1)) {
            cout << "Invalid input!" << endl;
            return 1;
        }

        cout << "Enter polynomial 2 ";
        cout << "(number of terms, coef, exp): ";

        if (!(cin >> p2)) {
            cout << "Invalid input!" << endl;
            return 1;
        }

        cout << "\nP1 = " << p1 << endl;
        cout << "P2 = " << p2 << endl;

        cout << "\nP1 + P2 = " << p1 + p2 << endl;
        cout << "P1 - P2 = " << p1 - p2 << endl;
        cout << "P1 * P2 = " << p1 * p2 << endl;

        float x;

        cout << "\nEnter x: ";
        cin >> x;

        if (!cin) {
            cout << "Invalid x!" << endl;
            return 1;
        }

        cout << "P1(" << x << ") = "
             << p1.Evaluate(x) << endl;
    }

    // 物件解構後，釋放 available 中的記憶體
    ChainNode<Term>::ReleaseAvailable();

    return 0;
}
```
## 效能分析
1.加法

加法需要把兩個多項式的項目放進結果裡面。

每次新增資料時，都需要從鏈結串列前面開始尋找適合的位置，如果遇到相同指數，就將係數加起來。

假設兩個多項式分別有 n 項和 m 項，因為每次新增資料都可能需要搜尋目前的節點，所以最壞情況的時間複雜度為：

O((n + m)^2)

2.減法

減法的做法和加法差不多，只是第二個多項式的係數需要先變成負數，再加入結果。

如果遇到相同指數，就將係數合併。如果合併後係數變成 0，就刪除該節點。

因此最壞情況的時間複雜度為： O((n + m)^2)

3.乘法

乘法使用兩層迴圈，第一個多項式的每一項都需要和第二個多項式的每一項相乘。

計算完之後，還需要檢查結果裡面有沒有相同指數的項目。

假設第一個多項式有 n 項，第二個多項式有 m 項，結果最多有 r 個不同指數，時間複雜度為：

O(n × m × r)

最壞情況下，r 可能接近 n × m，因此最壞時間複雜度為：

O(n^2 × m^2)

4.Evaluate

Evaluate 會將每個節點讀取一次，計算每一項的數值後再加起來。

假設多項式有 n 項，並且將 pow 的計算視為常數時間，則時間複雜度為：

O(n)

5.空間複雜度

每一項多項式都需要使用一個節點來存放，因此如果多項式有 n 項，空間複雜度就是：

O(n)

乘法的結果最多可能有 n × m 個不同項目，因此結果的空間複雜度最壞為：
O(n × m)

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

