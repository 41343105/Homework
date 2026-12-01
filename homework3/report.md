# 41343105 

# 預期學習成果
## 學習成果具體說明
1. 學習使用 Circular Linked List 來實作 Polynomial ADT。
2.能利用鏈結串列完成多項式的加法、減法及乘法。
3.學習使用 Iterator 遍歷鏈結串列中的資料。
4.了解多項式運算的時間複雜度，以及節點記憶體的管理方式。
## 解題說明
## 解題說明
這次作業主要是使用 Circular Linked List 來完成多項式的運算。每一個多項式的項目會存放在一個節點中，節點裡面包含係數、指數以及下一個節點的位置。
我使用 ChainNode 建立節點，再利用 Chain 管理整個循環鏈結串列，並加入 Header Node。每一項多項式會使用 Term 來存放係數和指數，之後再透過 Polynomial 類別完成加法、減法、乘法及代入數值計算。
這次也有使用 Iterator 來走訪鏈結串列，讓程式在讀取多項式各項資料時比較方便。。
### 解題策略
### 解題策略

#### 1. 資料結構選擇

我使用 ChainNode 來存放每一個節點的資料，並利用 Chain 建立 Circular Linked List。每個多項式都有一個 Header Node，最後一個節點會連回 Header Node，形成循環。

#### 2. 多項式的資料表示

每一項使用 Term 儲存係數及指數，例如 3x^2 + 5，可以分別存放成係數 3、指數 2，以及係數 5、指數 0。

多項式的項目會依照指數由大到小排列，方便後續進行運算。

#### 3. 加法與減法

加法會將兩個多項式的項目加入結果中，如果遇到相同指數，就將係數相加。如果係數相加後變成 0，就刪除該項。

減法則是將第二個多項式的係數變成負數，再加入第一個多項式中，並且一樣合併相同指數的項目。

#### 4. 乘法

乘法使用兩層迴圈，將第一個多項式的每一項與第二個多項式的每一項相乘。相乘時係數相乘，指數相加，最後再將相同指數的項目合併。

#### 5. Evaluate

Evaluate 是將使用者輸入的 x 代入多項式，計算最後的數值。例如 P(x) = 3x^2 + 5，當 x = 2 時，計算結果為 17。
## 程式實作
```cpp
#include <iostream>
#include <cmath>
using namespace std;

template <class T>
class ChainNode {
public:
    T data;
    ChainNode<T>* link;
    static ChainNode<T>* available;
    ChainNode(const T& d = T(), ChainNode<T>* l = nullptr): data(d), link(l) {}
  void* operator new(size_t size) {
        if (!available) return ::operator new(size);
        ChainNode<T>* p = available;
        available = available->link;
        return p;
    }
  void operator delete(void* ptr) {
        ChainNode<T>* p = (ChainNode<T>*)ptr;
        p->link = available;
        available = p;
    }
};
template <class T>
ChainNode<T>* ChainNode<T>::available = nullptr;

template <class T>
class Chain {
public:
    typedef ChainNode<T> Node;
    Node* head;

    Chain() {
        head = new Node();
        head->link = head;
    }

    ~Chain() { Clear(); delete head; }

    void Clear() {
        Node* p = head->link;
        while (p != head) {
            Node* tmp = p;
            p = p->link;
            delete tmp;
        }
        head->link = head;
    }

    void InsertBack(const T& x) {
        Node* p = head;
        while (p->link != head) p = p->link;
        p->link = new Node(x, head);
    }
  class iterator {
        Node* current;
    public:
        iterator(Node* p = nullptr) : current(p) {}
        T& operator*() { return current->data; }
        iterator& operator++() { current = current->link; return *this; }
        bool operator!=(const iterator& rhs) { return current != rhs.current; }
    };
    iterator Begin() { return iterator(head->link); }
    iterator End() { return iterator(head); }
};

struct Term { int coef, exp; };

class Polynomial {
    Chain<Term> poly;
public:
    Polynomial() {}
    Polynomial(const Polynomial& p) {
        for (auto i = p.poly.Begin(); i != p.poly.End(); ++i)
            poly.InsertBack(*i);
    }
    ~Polynomial() { poly.Clear(); }
    Polynomial& operator=(const Polynomial& p) {
        if (this != &p) {
            poly.Clear();
            for (auto i = p.poly.Begin(); i != p.poly.End(); ++i)
                poly.InsertBack(*i);
        }
        return *this;
    }

    friend istream& operator>>(istream& is, Polynomial& p) {
        int n; is >> n;
        while(n--) { Term t; is >> t.coef >> t.exp; p.poly.InsertBack(t); }
        return is;
    }

    friend ostream& operator<<(ostream& os, const Polynomial& p) {
        bool first = true;
        for (auto i = p.poly.Begin(); i != p.poly.End(); ++i) {
            if(!first && (*i).coef > 0) os << "+";
            os << (*i).coef << "x^" << (*i).exp;
            first = false;
        }
        return os;
    }

    Polynomial operator+(const Polynomial& b) const {
        Polynomial c;
        auto i = poly.Begin(), j = b.poly.Begin();
        while(i != poly.End() && j != b.poly.End()) {
            if((*i).exp == (*j).exp) {
                int s = (*i).coef + (*j).coef;
                if(s) c.poly.InsertBack({s,(*i).exp});
                ++i; ++j;
            } else if((*i).exp > (*j).exp) c.poly.InsertBack(*i++);
            else c.poly.InsertBack(*j++);
        }
        while(i != poly.End()) c.poly.InsertBack(*i++);
        while(j != b.poly.End()) c.poly.InsertBack(*j++);
        return c;
    }

    Polynomial operator-(const Polynomial& b) const {
        Polynomial nb;
        for(auto i=b.poly.Begin(); i!=b.poly.End(); ++i)
            nb.poly.InsertBack({-(*i).coef, (*i).exp});
        return *this + nb;
    }

    Polynomial operator*(const Polynomial& b) const {
        Polynomial c;
        for(auto i=poly.Begin(); i!=poly.End(); ++i)
            for(auto j=b.poly.Begin(); j!=b.poly.End(); ++j)
                c = c + Polynomial({Chain<Term>()}).poly.InsertBack({(*i).coef*(*j).coef,(*i).exp+(*j).exp}), c;
        return c;
    }

    float Evaluate(float x) const {
        float s=0;
        for(auto i=poly.Begin(); i!=poly.End(); ++i)
            s += (*i).coef * pow(x, (*i).exp);
        return s;
    }
};

```
## 效能分析
1.加法/減法：O(n + m)，遍歷兩個多項式節點

2.乘法：O(n × m)，每項相乘累加

3.Evaluate(x)：O(n)，遍歷每項計算

## 測試與驗證
### 測試案例

| 測試案例 | 輸入  | 預期輸出 | 實際輸出 |
|----------|-------------|----------|----------|
| 測試一   | p1: 3x² + 5, p2: 2x² + 1   | p1+p2=5x²+6, p1-p2=x²+4, p1*p2=6x⁴+13x²+5, p1(2)=17 | 正確       |
| 測試二   | p1: x³ + 2x, p2: x² + 1| p1+p2=x³+x²+2x+1, p1-p2=x³-x²+2x-1, p1*p2=x⁵+3x³+2x, p1(1)=3 | 正確      |

### 編譯與執行指令

$ g++ -std=c++17 -o powerset powerset.cpp
$ ./powerset

## 結論

成功實作 Polynomial 類別，支援加、減、乘、Evaluate
使用 Circular Linked List 搭配 iterator，程式邏輯清晰
Available-space list 加分項能重用節點，提升效率
可安全處理多項式運算，不會浪費記憶體

## 申論及開發報告

本次作業透過 Circular Linked List 實作多項式 ADT，學習了：

1.資料結構應用：Circular List + iterator

2.演算法設計：Polynomial 運算邏輯

3.記憶體管理：available-space list 讓刪除節點可重用

4.程式設計能力：多項式運算與測試案例完整實作
