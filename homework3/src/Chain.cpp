template <class T>
class Chain {
public:
    typedef ChainNode<T> Node;

    Node* head;
    Node* tail;

    Chain() {
        head = new Node();
        head->link = head;
        tail = head;
    }

    ~Chain() {
        Clear();
        delete head;
    }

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

    void InsertBack(const T& x) {
        Node* p = new Node(x, head);

        tail->link = p;
        tail = p;
    }
};
