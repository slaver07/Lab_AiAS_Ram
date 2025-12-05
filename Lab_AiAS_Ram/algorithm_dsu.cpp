#include "algorithm_dsu.h"
#include <algorithm>

// Реализация ComponentFinder_Massive (Алгоритм А) 
ComponentFinder_Massive::ComponentFinder_Massive(int n) {
    components.resize(n);
    std::iota(components.begin(), components.end(), 0);
    component_count = n;
}

void ComponentFinder_Massive::Unite(int u, int v) {
    int q = std::min(components[u], components[v]);
    components[u] = q;
    components[v] = q;
}

int ComponentFinder_Massive::Find(int v) const {
    return components[v];
}

void ComponentFinder_Massive::PrintComponents(std::ostream& os) const {
    for (size_t i = 0; i < components.size(); ++i) {
        os << "Вершина " << i + 1 << " в компоненте " << Find(i) + 1 << "\n";
    }
}

// Реализация ComponentFinder_Tree (Алгоритм B)
ComponentFinder_Tree::ComponentFinder_Tree(int n) {
    parent.resize(n);
    std::iota(parent.begin(), parent.end(), 0);
    component_count = n;
}

void ComponentFinder_Tree::Unite(int u, int v) {
    int root_u = Find(u);
    int root_v = Find(v);
    if (root_v != root_u) {
        parent[root_v] = root_u;
        component_count--;
    }
}

int ComponentFinder_Tree::Find(int v) const {
    int current = v;
    while (parent[current] != current) {
        current = parent[current];
    }
    return current;
}

void ComponentFinder_Tree::PrintComponents(std::ostream& os) const {
    for (size_t i = 0; i < parent.size(); ++i) {
        os << "Вершина " << i + 1 << " в компоненте " << Find(i) + 1 << "\n";
    }
}
