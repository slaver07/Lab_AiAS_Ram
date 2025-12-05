import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

FILE_PATH = 'analysis_data.csv'
OUTPUT_DIR = 'graphs/'
TIME_UNIT = 'мс'

os.makedirs(OUTPUT_DIR, exist_ok=True)
print(f"Папка для графиков: '{OUTPUT_DIR}' готова.")

# --- Функция для чтения CSV с несколькими заголовками (УПРОЩЕННАЯ) ---
def read_csv_with_multiple_headers(file_path):
    """Читает CSV-файл, содержащий разные блоки данных с разными заголовками."""
    
    # Определяем основные имена колонок
    base_cols = ['Tag', 'N', 'M', 'TimeA_s', 'TimeB_s']
    connectivity_cols = ['Tag', 'N', 'Edges_Needed']
    
    data = []
    current_columns = None
    
    with open(file_path, 'r') as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith('#'):
                continue
            
            parts = line.split(',')
            
            # Проверка, является ли строка заголовком
            # Заголовок для 3.1 (7 колонок) и 3.2/3.3 (5 колонок)
            if line.startswith('Tag,N,M,TimeA_s,TimeB_s'):
                current_columns = base_cols
                continue
            # Заголовок для 3.4 (3 колонки)
            elif line == 'Tag,N,Edges_Needed':
                current_columns = connectivity_cols
                continue
            
            # Если это строка с данными
            if current_columns:
                try:
                    # Обработка данных 3.1, 3.2, 3.3 (5 или более колонок)
                    if len(parts) >= 5:
                        row_data = {col: float(parts[i]) if i > 0 else parts[i] for i, col in enumerate(base_cols)}
                        row_data['Edges_Needed'] = np.nan
                    
                    # Обработка данных 3.4 (3 колонки)
                    elif len(parts) == 3 and current_columns == connectivity_cols:
                        row_data = {
                            connectivity_cols[0]: parts[0],
                            connectivity_cols[1]: float(parts[1]),
                            connectivity_cols[2]: float(parts[2])
                        }
                        row_data['M'] = np.nan
                        row_data['TimeA_s'] = np.nan
                        row_data['TimeB_s'] = np.nan

                    else:
                        continue # Пропустить неопознанную строку
                    
                    data.append(row_data)
                except (ValueError, IndexError) as e:
                    continue # Пропустить строку с ошибкой парсинга
                    
    df_raw = pd.DataFrame(data)
    if 'Tag' in df_raw.columns:
        df_raw['Tag'] = pd.to_numeric(df_raw['Tag'], errors='coerce')

    return df_raw


# Загрузка данных
try:
    df = read_csv_with_multiple_headers(FILE_PATH)
    df = df.dropna(subset=['Tag'])
    print(f"Файл '{FILE_PATH}' успешно загружен. Общее число строк: {len(df)}")
    
except FileNotFoundError:
    print(f"Ошибка: Файл '{FILE_PATH}' не найден.")
    exit()
except Exception as e:
    print(f"Критическая ошибка при обработке файла: {e}")
    exit()


# --- Функция для построения графиков сравнения времени (3.1, 3.2, 3.3) ---
def plot_time_comparison(tag, title, filename):
    data = df[df['Tag'] == float(tag)].dropna(subset=['TimeA_s', 'TimeB_s'])
    if data.empty:
        print(f"Нет данных для эксперимента {tag}. Пропуск.")
        return

    # Перевод в мс
    data['TimeA_ms'] = data['TimeA_s'] * 1000
    data['TimeB_ms'] = data['TimeB_s'] * 1000

    plt.figure(figsize=(12, 7))
    
    plt.plot(data['N'], data['TimeA_ms'], label='Алгоритм А (Бесхитростный, O(N⋅M))', marker='o', markersize=4)
    plt.plot(data['N'], data['TimeB_ms'], label='Алгоритм B (DSU на дереве)', marker='s', markersize=4)
    
    plt.xlabel('Число вершин N')
    plt.ylabel(f'Время, {TIME_UNIT}')
    plt.title(f'{title} (Сравнение времени работы)')
    plt.grid(True, which='both', linestyle='--', linewidth=0.5)
    plt.legend()
    
    n_values = data['N'].unique()
    # показываем только каждое 10-е значение N
    plt.xticks(n_values[::10], rotation=45, ha='right')
    
    plt.tight_layout()
    plt.savefig(os.path.join(OUTPUT_DIR, filename))
    plt.close()
    print(f"График '{filename}' создан.")

# Выполнение построения для 3.1, 3.2, 3.3
plot_time_comparison(3.1, '3.1: Плотный граф (M ~ N²/10)', '3.1_dense_graph_time.png')
plot_time_comparison(3.2, '3.2: Линейный граф (M = N-1)', '3.2_linear_graph_time.png')
plot_time_comparison(3.3, '3.3: Редкий граф (M ~ log₂(N))', '3.3_sparse_graph_time.png')


# --- Построение графика связности (3.4) ---
def plot_connectivity(filename):
    data = df[df['Tag'] == 3.4].dropna(subset=['Edges_Needed'])
    
    if data.empty:
        print("Нет данных для эксперимента 3.4. Пропуск.")
        return

    plt.figure(figsize=(12, 7))
    
    plt.plot(data['N'], data['Edges_Needed'], label='Потребовавшееся число ребер M (Эксперимент)', marker='o', markersize=4)
    
    # Теоретический порог связности для случайного графа (M ≈ N * ln(N))
    # Игнорируем N=1, чтобы избежать np.log(1)=0 на графике.
    data['N_ln_N'] = data['N'].apply(lambda n: n * np.log(n) if n > 1 else np.nan) 
    plt.plot(data['N'], data['N_ln_N'], label='Теоретический порог связности (N⋅ln(N))', linestyle='--')
    
    plt.xlabel('Число вершин N')
    plt.ylabel('Число ребер M для достижения связности')
    plt.title('3.4: Зависимость числа ребер от N для достижения связности')
    plt.grid(True, which='both', linestyle='--', linewidth=0.5)
    plt.legend()
    
    n_values = data['N'].unique()
    plt.xticks(n_values[::10], rotation=45, ha='right')
    
    plt.tight_layout()
    plt.savefig(os.path.join(OUTPUT_DIR, filename))
    plt.close()
    print(f"График '{filename}' создан.")
    
plot_connectivity('3.4_connectivity.png')

print("Визуализация завершена. Все графики сохранены в папке 'graphs'.")