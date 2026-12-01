template <class T>
class ChainNode {
public:
    T data;
    ChainNode<T>* link;

    ChainNode(const T& d = T(), ChainNode<T>* l = nullptr)
        : data(d), link(l) {}

    void* operator new(size_t size) {
        if (AvailableLists<T>::available == nullptr)
            return ::operator new(size);

        ChainNode<T>* p = AvailableLists<T>::available;
        AvailableLists<T>::available = p->link;
        p->link = nullptr;

        return p;
    }

    void operator delete(void* ptr) {
        if (ptr == nullptr)
            return;

        ChainNode<T>* p = (ChainNode<T>*)ptr;

        p->link = AvailableLists<T>::available;
        AvailableLists<T>::available = p;
    }
};
