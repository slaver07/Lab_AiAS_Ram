#pragma once
#include <vector>
#include <iostream>
#include <numeric>

// Алгоритм A: ComponentFinder_Massive (Бесхитростный алгоритм)
class ComponentFinder_Massive {
private:
    std::vector<int> components; // components[i] - представитель компоненты
    int component_count;

public:
    explicit ComponentFinder_Massive(int n);
    void Unite(int u, int v);
    int Find(int v) const;
    void PrintComponents(std::ostream& os) const;
    int GetComponentCount() const { return component_count; }

    //void RunNaive(const std::vector<std::pair<int, int>>& edges, int n);
};

// Алгоритм B: ComponentFinder_Tree (DSU на дереве без рангов)
class ComponentFinder_Tree {
private:
    std::vector<int> parent; // parent[i] - родитель i-ого элемента
    int component_count;

public:
    explicit ComponentFinder_Tree(int n);
    void Unite(int u, int v);
    int Find(int v) const;
    void PrintComponents(std::ostream& os) const;
    int GetComponentCount() const { return component_count; }
};
