struct Term {
    int coef;
    int exp;
};

class Polynomial {
private:
    Chain<Term> poly;

    void AddTerm(int coef, int exp) {
        if (coef == 0 || exp < 0)
            return;

        Chain<Term>::Node* p = poly.head->link;
        Chain<Term>::Node* prev = poly.head;

        while (p != poly.head && p->data.exp > exp) {
            prev = p;
            p = p->link;
        }

        if (p != poly.head && p->data.exp == exp) {
            p->data.coef += coef;

            if (p->data.coef == 0) {
                prev->link = p->link;

                if (p == poly.tail)
                    poly.tail = prev;

                delete p;
            }
        }
        else {
            Chain<Term>::Node* newNode =
                new Chain<Term>::Node(Term{coef, exp}, p);

            prev->link = newNode;

            if (p == poly.head)
                poly.tail = newNode;
        }
    }

public:
    Polynomial() {}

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

    friend ostream& operator<<(ostream& os, const Polynomial& p) {
        bool first = true;

        for (ChainIterator<Term> i(p.poly.head->link);
             i.current != p.poly.head; ++i) {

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

    Polynomial operator+(const Polynomial& b) const {
        Polynomial c;

        for (ChainIterator<Term> i(poly.head->link);
             i.current != poly.head; ++i) {
            c.AddTerm((*i).coef, (*i).exp);
        }

        for (ChainIterator<Term> i(b.poly.head->link);
             i.current != b.poly.head; ++i) {
            c.AddTerm((*i).coef, (*i).exp);
        }

        return c;
    }

    Polynomial operator-(const Polynomial& b) const {
        Polynomial c;

        for (ChainIterator<Term> i(poly.head->link);
             i.current != poly.head; ++i) {
            c.AddTerm((*i).coef, (*i).exp);
        }

        for (ChainIterator<Term> i(b.poly.head->link);
             i.current != b.poly.head; ++i) {
            c.AddTerm(-(*i).coef, (*i).exp);
        }

        return c;
    }

    Polynomial operator*(const Polynomial& b) const {
        Polynomial c;

        for (ChainIterator<Term> i(poly.head->link);
             i.current != poly.head; ++i) {

            for (ChainIterator<Term> j(b.poly.head->link);
                 j.current != b.poly.head; ++j) {

                int coef = (*i).coef * (*j).coef;
                int exp = (*i).exp + (*j).exp;

                c.AddTerm(coef, exp);
            }
        }

        return c;
    }

    float Evaluate(float x) const {
        float result = 0;

        for (ChainIterator<Term> i(poly.head->link);
             i.current != poly.head; ++i) {

            result += (*i).coef * pow(x, (*i).exp);
        }

        return result;
    }
};
