template <class T>
class ChainNode;

template <class T>
class AvailableLists {
public:
    static ChainNode<T>* available;

    static void ReleaseAvailable() {
        while (available != nullptr) {
            ChainNode<T>* p = available;
            available = available->link;
            ::operator delete(p);
        }
    }
};

template <class T>
ChainNode<T>* AvailableLists<T>::available = nullptr;
