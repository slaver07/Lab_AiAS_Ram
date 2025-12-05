#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <string>
#include <iomanip> 
#include "algorithm_dsu.h"

void run_file_processor()
{
	const std::string INPUT_FILE = "graph_data.txt";
	std::ifstream inputFile(INPUT_FILE);

	if (!inputFile.is_open())
	{
		std::cerr << "Ошибка: не удалось открыть файл " << INPUT_FILE << std::endl;
		return;
	}

	int n, m;
	inputFile >> n >> m;

	std::vector<std::pair<int, int>> edges;
	edges.reserve(m);
	for (int i = 0; i < m; ++i)
	{
		int u, v;
		inputFile >> u >> v;
		edges.push_back({ u - 1, v - 1 }); // Преобразование 1-индексации в 0-индексацию
	}
	inputFile.close();


	// Запуск Алгоритма А
	ComponentFinder_Massive dsu_a(n);
	auto start_a = std::chrono::high_resolution_clock::now();
	for (const auto& edge : edges)
	{
		dsu_a.Unite(edge.first, edge.second);
	}
	auto end_a = std::chrono::high_resolution_clock::now();
	auto duration_a = std::chrono::duration_cast<std::chrono::nanoseconds>(end_a - start_a);

	std::ofstream outputFileA("output_A_massive.txt");
	outputFileA << "Алгоритм А (Бесхитростный):\n";

	if (n <= 10) {
		outputFileA << "Компоненты связности (Вершина: Представитель):\n";
		dsu_a.PrintComponents(outputFileA);
	}

	outputFileA << "\nОбщее количество компонент: " << dsu_a.GetComponentCount() << "\n";
	outputFileA << "Время выполнения: " << duration_a.count() << " наносекунд\n";
	outputFileA.close();
	std::cout << "Результаты Алгоритма А сохранены в output_A_massive.txt" << std::endl;


	// Запуск Алгоритма В
	ComponentFinder_Tree dsu_b(n);
	auto start_b = std::chrono::high_resolution_clock::now();
	for (const auto& edge : edges)
	{
		dsu_b.Unite(edge.first, edge.second);
	}
	auto end_b = std::chrono::high_resolution_clock::now();
	auto duration_b = std::chrono::duration_cast<std::chrono::nanoseconds>(end_b - start_b);

	std::ofstream outputFileB("output_B_tree.txt");
	outputFileB << "Алгоритм B (DSU на дереве без рангов):\n";

	if (n <= 10) {
		outputFileB << "Компоненты связности (Вершина: Представитель):\n";
		dsu_b.PrintComponents(outputFileB);
	}

	outputFileB << "\nОбщее количество компонент: " << dsu_b.GetComponentCount() << "\n";
	outputFileB << "Время выполнения: " << duration_b.count() << " наносекунд\n";
	outputFileB.close();
	std::cout << "Результаты Алгоритма B сохранены в output_B_tree.txt" << std::endl;
}


int main()
{
	setlocale(LC_ALL, "Russian");
	run_file_processor(); // Программа 1 запускается напрямую
	return 0;
}
