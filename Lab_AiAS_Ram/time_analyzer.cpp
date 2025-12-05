#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <random>
#include <string>
#include <cmath>
#include <set>
#include <algorithm>
#include "algorithm_dsu.h"

// Глобальный объект для записи в файл CSV
std::ofstream results_file;

std::vector<std::pair<int, int>> generate_random_edges(int n, int m)
{
    std::vector<std::pair<int, int>> edges;
    edges.reserve(m);
    // std::set может быть медленным для больших M, но для N=1000 допустимо
    std::set<std::pair<int, int>> unique_edges;

    // Использование случайного зерна для генератора
    std::mt19937_64 generator(std::chrono::steady_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<int> distribution(0, n - 1);

    while (edges.size() < m)
    {
        int u = distribution(generator);
        int v = distribution(generator);
        if (u == v) continue;
        if (u > v) std::swap(u, v); // Нормализация для set

        if (unique_edges.find({ u, v }) == unique_edges.end()) {
            edges.push_back({ u, v });
            unique_edges.insert({ u, v });
        }
    }
    return edges;
}

// Выполнение одного теста для 3.1, 3.2, 3.3
void run_single_test(int n, int m, const std::string& tag, bool include_constants)
{
    if (m == 0) {
        // Базовый вывод для M=0
        results_file << tag << "," << n << "," << m << ",0,0";
        if (include_constants) {
            results_file << ",0,0";
        }
        results_file << "\n";
        return;
    }

    std::vector<std::pair<int, int>> edges = generate_random_edges(n, m);

    // Алгоритм А(Massive)
    ComponentFinder_Massive dsu_a(n);
    auto start_a = std::chrono::high_resolution_clock::now();
    for (int i = 1; i < n; ++i) { // O(N)
        for (const auto& edge : edges) { // O(M)
            dsu_a.Unite(edge.first, edge.second);
        }
    }
    auto end_a = std::chrono::high_resolution_clock::now();
    auto time_a_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end_a - start_a).count();


    // --- Алгоритм B (Tree) ---
    ComponentFinder_Tree dsu_b(n);
    auto start_b = std::chrono::high_resolution_clock::now();
    for (const auto& edge : edges)
        dsu_b.Unite(edge.first, edge.second);
    auto end_b = std::chrono::high_resolution_clock::now();
    auto time_b_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end_b - start_b).count();

    // Перевод в секунды
    double timeA_s = static_cast<double>(time_a_ns) / 1e9;
    double timeB_s = static_cast<double>(time_b_ns) / 1e9;

    results_file << tag << "," << n << "," << m << ","
        << timeA_s << ","
        << timeB_s;

    // УСЛОВНЫЙ ВЫВОД: Только если include_constants == true
    if (include_constants) {
        // Вычисление констант
        double constA = timeA_s / (double(n) * m);
        double constB = timeB_s / (double(n) * m);

        // Добавление колонок констант
        results_file << "," << constA
            << "," << constB;
    }
    results_file << "\n";
}

// Тест для связности 3.4
void run_connectivity_test(int n)
{
    ComponentFinder_Tree dsu(n);
    std::mt19937_64 generator(std::chrono::steady_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<int> distribution(0, n - 1);
    int edges_needed = 0;

    // Добавляем ребра, пока не останется связный граф
    while (dsu.GetComponentCount() > 1) {
        int u = distribution(generator);
        int v = distribution(generator);
        if (u == v) continue;

        edges_needed++;

        if (dsu.Find(u) != dsu.Find(v)) {
            dsu.Unite(u, v);
        }
    }
    // Вывод для 3.4
    results_file << "3.4," << n << "," << edges_needed << "\n";
}


void run_all_experiments()
{
    results_file << "Tag,N,M,TimeA_s,TimeB_s,TimeA_s/(N*M),TimeB_s/(N*M)\n";

    // 3.1: Плотный граф (M ~ N^2/10) - ВКЛЮЧАЕМ константы
    for (int n = 1; n <= 1001; n += 10) {
        int m = static_cast<int>(std::pow(n, 2) / 10.0);
        run_single_test(n, m, "3.1", true); // true = включить константы
    }

    results_file << "\n";

    // 3.2: Линейный граф (M = N-1) - отключаем константы
    results_file << "Tag,N,M,TimeA_s,TimeB_s\n";
    for (int n = 1; n <= 1001; n += 10) {
        int m = n - 1;
        run_single_test(n, m, "3.2", true);
    }

    results_file << "\n";

    // 3.3: Редкий граф (M ~ log(N)) - отключаем константы
    for (int n = 1; n <= 1001; n += 10) {
        int m = static_cast<int>(std::log2(n));
        run_single_test(n, m, "3.3", true);
    }

    results_file << "\n";

    // 3.4: Тест на связность
    results_file << "Tag,N,Edges_Needed\n";
    for (int n = 1; n <= 1001; n += 10) {
        run_connectivity_test(n);
    }
}

int main()
{
    setlocale(LC_ALL, "Russian");
    std::cout << "Начало экспериментов...\n";

    results_file.open("analysis_data.csv");
    if (!results_file.is_open()) {
        std::cerr << "Ошибка открытия файла!\n";
        return 1;
    }

    run_all_experiments();
    results_file.close();

    std::cout << "Данные записаны в файл analysis_data.csv.\n";
    return 0;
}
