template <class T>
class ChainIterator {
public:
    ChainNode<T>* current;

    ChainIterator(ChainNode<T>* p = nullptr) {
        current = p;
    }

    T& operator*() {
        return current->data;
    }

    ChainIterator& operator++() {
        current = current->link;
        return *this;
    }

    bool operator!=(const ChainIterator& rhs) const {
        return current != rhs.current;
    }

    bool operator==(const ChainIterator& rhs) const {
        return current == rhs.current;
    }
};
