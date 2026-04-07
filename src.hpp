#ifndef PYLIST_H
#define PYLIST_H

#include <iostream>
#include <vector>
#include <memory>

class pylist {
private:
    struct Node {
        bool is_int;
        int int_val;
        std::vector<pylist> list_val;
        
        Node() : is_int(false), int_val(0) {}
        Node(int v) : is_int(true), int_val(v) {}
    };
    std::shared_ptr<Node> ptr;

public:
    pylist() : ptr(std::make_shared<Node>()) {}
    pylist(int v) : ptr(std::make_shared<Node>(v)) {}

    void append(const pylist &x) {
        if (!ptr->is_int) {
            ptr->list_val.push_back(x);
        }
    }

    pylist pop() {
        if (!ptr->is_int && !ptr->list_val.empty()) {
            pylist back = ptr->list_val.back();
            ptr->list_val.pop_back();
            return back;
        }
        return pylist();
    }

    pylist &operator[](size_t i) {
        return ptr->list_val[i];
    }

    const pylist &operator[](size_t i) const {
        return ptr->list_val[i];
    }

    operator int() const {
        if (ptr && ptr->is_int) return ptr->int_val;
        return 0;
    }

    friend std::ostream &operator<<(std::ostream &os, const pylist &ls) {
        if (ls.ptr->is_int) {
            os << ls.ptr->int_val;
        } else {
            os << "[";
            for (size_t i = 0; i < ls.ptr->list_val.size(); ++i) {
                if (i > 0) os << ", ";
                os << ls.ptr->list_val[i];
            }
            os << "]";
        }
        return os;
    }
};

#endif //PYLIST_H
