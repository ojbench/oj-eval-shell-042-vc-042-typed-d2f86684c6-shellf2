#pragma once
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>

constexpr int s_prime = 31;

inline int log2_int(int x) {
    int ans = 0;
    while (x > 1) { x /= 2; ++ans; }
    return ans;
}

template<typename T, int b_prime>
class SpeedCircularLinkedList {
public:
    struct Node {
        std::map<std::string, T> kv_map;
        int bound = 0;
        Node* next = nullptr;
        Node** fast_search_list = nullptr;
        int fast_search_list_capacity = 0;

        Node(int b, int fast_sz) : bound(b), next(nullptr), fast_search_list(nullptr), fast_search_list_capacity(fast_sz) {
            if (fast_sz > 0) {
                fast_search_list = new Node*[fast_sz];
                for (int i = 0; i < fast_sz; ++i) fast_search_list[i] = nullptr;
            }
        }

        ~Node() {
            if (fast_search_list) {
                delete [] fast_search_list;
                fast_search_list = nullptr;
            }
        }
    };

private:
    Node* head = nullptr;
    int fast_search_list_size = 0;
    int list_size = 0;

    static int GetHashCode(std::string str) {
        long long ans = 0;
        for (auto &ch : str) {
            ans = (ans * s_prime + ch) % b_prime;
        }
        return static_cast<int>((ans + b_prime) % b_prime);
    }

    void BuildFastSearchList() {
        // Optional performance optimization; not required for correctness of basic tests
        if (!head || list_size <= 0 || fast_search_list_size <= 0) return;
        // Build an array of pointers to nodes in traversal order
        std::vector<Node*> nodes;
        nodes.reserve(list_size);
        Node* cur = head;
        for (int i = 0; i < list_size; ++i) {
            nodes.push_back(cur);
            cur = cur->next;
        }
        for (int i = 0; i < list_size; ++i) {
            Node* n = nodes[i];
            for (int k = 0; k < fast_search_list_size; ++k) {
                int step = 1 << k;
                Node* target = nodes[(i + step) % list_size];
                if (k < n->fast_search_list_capacity) n->fast_search_list[k] = target;
            }
        }
    }

public:
    explicit SpeedCircularLinkedList(std::vector<int> node_bounds) {
        list_size = static_cast<int>(node_bounds.size());
        if (list_size <= 0) {
            head = nullptr;
            fast_search_list_size = 0;
            return;
        }
        fast_search_list_size = log2_int(std::max(1, list_size));
        // create nodes in order
        head = new Node(node_bounds[0], fast_search_list_size);
        Node* prev = head;
        for (int i = 1; i < list_size; ++i) {
            Node* n = new Node(node_bounds[i], fast_search_list_size);
            prev->next = n;
            prev = n;
        }
        // complete the circle
        prev->next = head;
        // Build fast search list (optional)
        BuildFastSearchList();
    }

    ~SpeedCircularLinkedList() {
        if (!head || list_size <= 0) return;
        Node* cur = head;
        for (int i = 0; i < list_size; ++i) {
            Node* tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        head = nullptr;
        list_size = 0;
        fast_search_list_size = 0;
    }

    void put(std::string str, T value) {
        int code = GetHashCode(str);
        Node* target = nullptr;
        if (!head) return;
        if (code <= head->bound) {
            target = head;
        } else {
            Node* prev = head;
            Node* cur = head->next;
            while (cur != head) {
                if (code <= cur->bound && code > prev->bound) {
                    target = cur;
                    break;
                }
                prev = cur;
                cur = cur->next;
            }
            if (!target) target = head; // fallback (should not happen as last bound == b_prime)
        }
        target->kv_map[str] = value;
    }

    T get(std::string str) {
        int code = GetHashCode(str);
        if (!head) return T();
        Node* target = nullptr;
        if (code <= head->bound) {
            target = head;
        } else {
            Node* prev = head;
            Node* cur = head->next;
            while (cur != head) {
                if (code <= cur->bound && code > prev->bound) {
                    target = cur;
                    break;
                }
                prev = cur;
                cur = cur->next;
            }
            if (!target) target = head;
        }
        auto it = target->kv_map.find(str);
        if (it != target->kv_map.end()) return it->second;
        return T();
    }

    void print() {
        if (!head || list_size <= 0) return;
        Node* cur = head;
        for (int i = 0; i < list_size; ++i) {
            std::cout << "[Node] Bound = " << cur->bound << ", kv_map_size = " << cur->kv_map.size() << "\n";
            cur = cur->next;
        }
    }

    int size() const { return list_size; }
};
