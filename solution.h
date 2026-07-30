#pragma once
#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

constexpr int s_prime = 31;

inline int log2(int x) {
	int ans = 0;
	while (x != 1) {
		x /= 2;
		++ans;
	}
	return ans;
}

template<typename T, int b_prime>
class SpeedCircularLinkedList {
public:
	struct SharedData;

	struct Node {
		std::map<std::string, T> kv_map;
		int bound = 0;
		Node* next = nullptr;
		Node** fast_search_list = nullptr;
		Node* prev = nullptr;
		SharedData* shared = nullptr;

		Node(int bound, int fast_search_list_size)
			: bound(bound), next(nullptr), fast_search_list(nullptr), prev(nullptr), shared(nullptr) {
			if (fast_search_list_size > 0) {
				fast_search_list = new Node*[fast_search_list_size];
				for (int i = 0; i < fast_search_list_size; ++i) {
					fast_search_list[i] = nullptr;
				}
			}
		}

		~Node() {
			delete[] fast_search_list;
			fast_search_list = nullptr;
		}
	};

	struct SharedData {
		std::vector<Node*> nodes;
		std::vector<int> bounds;
	};

private:
	Node* head = nullptr;
	int fast_search_list_size = 0;
	int list_size = 0;
	SharedData* shared = nullptr;

	static int GetHashCode(std::string str) {
		long long ans = 0;
		for (auto& ch : str) {
			ans = (ans * s_prime + ch) % b_prime;
		}
		return static_cast<int>((ans + b_prime) % b_prime);
	}

	void BuildFastSearchList() {
		if (!shared || shared->nodes.empty() || fast_search_list_size <= 0) {
			return;
		}
		const int n = static_cast<int>(shared->nodes.size());
		for (int i = 0; i < n; ++i) {
			Node* cur = shared->nodes[i];
			for (int k = 0; k < fast_search_list_size; ++k) {
				int step = 1 << k;
				cur->fast_search_list[k] = shared->nodes[(i + step) % n];
			}
		}
	}

	Node* locate_node(int code) const {
		if (!shared || shared->nodes.empty()) {
			return nullptr;
		}
		auto it = std::lower_bound(shared->bounds.begin(), shared->bounds.end(), code);
		if (it == shared->bounds.end()) {
			return shared->nodes.back();
		}
		return shared->nodes[static_cast<size_t>(it - shared->bounds.begin())];
	}

public:
	explicit SpeedCircularLinkedList(std::vector<int> node_bounds) {
		list_size = static_cast<int>(node_bounds.size());
		fast_search_list_size = log2(list_size <= 0 ? 1 : list_size);
		if (list_size <= 0) {
			return;
		}

		shared = new SharedData();
		shared->nodes.reserve(node_bounds.size());
		shared->bounds.reserve(node_bounds.size());

		std::vector<Node*> nodes;
		nodes.reserve(node_bounds.size());
		for (int bound : node_bounds) {
			Node* node = new Node(bound, fast_search_list_size);
			node->shared = shared;
			nodes.push_back(node);
			shared->nodes.push_back(node);
			shared->bounds.push_back(bound);
		}

		for (int i = 0; i < list_size; ++i) {
			nodes[i]->next = nodes[(i + 1) % list_size];
			nodes[i]->prev = nodes[(i - 1 + list_size) % list_size];
		}
		head = nodes.front();

		BuildFastSearchList();
	}

	~SpeedCircularLinkedList() {
		if (!head || list_size <= 0) {
			delete shared;
			shared = nullptr;
			return;
		}

		Node* cur = head;
		for (int i = 0; i < list_size; ++i) {
			Node* next = cur->next;
			delete cur;
			cur = next;
		}

		delete shared;
		shared = nullptr;
		head = nullptr;
		list_size = 0;
		fast_search_list_size = 0;
	}

	void put(std::string str, T value) {
		int code = GetHashCode(str);
		Node* target = locate_node(code);
		if (target != nullptr) {
			target->kv_map[str] = value;
		}
	}

	T get(std::string str) {
		int code = GetHashCode(str);
		Node* target = locate_node(code);
		if (target != nullptr) {
			auto it = target->kv_map.find(str);
			if (it != target->kv_map.end()) {
				return it->second;
			}
		}
		return T();
	}

	void print() {
		if (!head || list_size <= 0) {
			return;
		}
		Node* cur = head;
		for (int i = 0; i < list_size; ++i) {
			std::cout << "[Node] Bound = " << cur->bound
			          << ", kv_map_size = " << cur->kv_map.size() << '\n';
			cur = cur->next;
		}
	}

	int size() const {
		return list_size;
	}
};
