#!/usr/bin/env python3
"""
Скрипт для визуализации результатов работы алгоритма HyperLogLog
Создает два графика:
1. Сравнение оценки N_t и точного значения F_0^t
2. Статистика оценок с областью неопределенности
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import sys
import os

def plot_comparison_graph(csv_file, output_file='graph1_comparison.png'):
    """График #1: Сравнение оценки N_t и точного значения F_0^t"""
    try:
        df = pd.read_csv(csv_file)
        
        plt.figure(figsize=(12, 6))
        plt.plot(df['Step'], df['ExactCount'], 'b-', label='Точное значение F₀ᵗ', linewidth=2)
        plt.plot(df['Step'], df['Estimate'], 'r--', label='Оценка Nₜ', linewidth=2)
        
        plt.xlabel('Номер шага (момент времени t)', fontsize=12)
        plt.ylabel('Количество уникальных элементов', fontsize=12)
        plt.title('Сравнение оценки Nₜ и точного значения F₀ᵗ', fontsize=14, fontweight='bold')
        plt.legend(fontsize=11)
        plt.grid(True, alpha=0.3)
        plt.tight_layout()
        plt.savefig(output_file, dpi=300, bbox_inches='tight')
        print(f"График #1 сохранен: {output_file}")
        plt.close()
    except Exception as e:
        print(f"Ошибка при создании графика #1: {e}")

def plot_statistics_graph(csv_file, output_file='graph2_statistics.png'):
    """График #2: Статистика оценок с областью неопределенности"""
    try:
        df = pd.read_csv(csv_file)
        
        plt.figure(figsize=(12, 6))
        
        # Линия среднего значения
        plt.plot(df['Step'], df['MeanEstimate'], 'b-', label='E(Nₜ)', linewidth=2)
        
        # Область неопределенности (E(Nₜ) ± σ_Nₜ)
        upper_bound = df['MeanEstimate'] + df['StdDev']
        lower_bound = df['MeanEstimate'] - df['StdDev']
        plt.fill_between(df['Step'], lower_bound, upper_bound, 
                        alpha=0.3, color='blue', label='Область неопределенности (E(Nₜ) ± σ_Nₜ)')
        
        # Точное значение для сравнения
        if 'MeanExact' in df.columns:
            plt.plot(df['Step'], df['MeanExact'], 'g--', label='Среднее точное значение', linewidth=2)
        
        plt.xlabel('Номер шага (момент времени t)', fontsize=12)
        plt.ylabel('Количество уникальных элементов', fontsize=12)
        plt.title('Статистика оценок с областью неопределенности', fontsize=14, fontweight='bold')
        plt.legend(fontsize=11)
        plt.grid(True, alpha=0.3)
        plt.tight_layout()
        plt.savefig(output_file, dpi=300, bbox_inches='tight')
        print(f"График #2 сохранен: {output_file}")
        plt.close()
    except Exception as e:
        print(f"Ошибка при создании графика #2: {e}")

def plot_all_streams_comparison(base_path='.'):
    """Создает график сравнения для всех потоков"""
    try:
        plt.figure(figsize=(14, 8))
        
        # Находим все файлы с результатами потоков
        stream_files = [f for f in os.listdir(base_path) if f.startswith('stream_') and f.endswith('_results.csv')]
        stream_files = [os.path.join(base_path, f) for f in stream_files]
        
        if not stream_files:
            print("Не найдены файлы с результатами потоков")
            return
        
        colors = plt.cm.tab10(np.linspace(0, 1, len(stream_files)))
        
        for idx, filename in enumerate(sorted(stream_files)):
            df = pd.read_csv(filename)
            # Извлекаем номер потока из имени файла
            basename = os.path.basename(filename)
            stream_num = basename.split('_')[1]
            plt.plot(df['Step'], df['ExactCount'], 
                    color=colors[idx], linestyle='-', linewidth=2, 
                    label=f'Точное значение (поток {stream_num})', alpha=0.7)
            plt.plot(df['Step'], df['Estimate'], 
                    color=colors[idx], linestyle='--', linewidth=1.5, 
                    label=f'Оценка (поток {stream_num})', alpha=0.7)
        
        plt.xlabel('Номер шага (момент времени t)', fontsize=12)
        plt.ylabel('Количество уникальных элементов', fontsize=12)
        plt.title('Сравнение оценок для всех потоков', fontsize=14, fontweight='bold')
        plt.legend(fontsize=9, ncol=2)
        plt.grid(True, alpha=0.3)
        plt.tight_layout()
        plt.savefig('graph_all_streams.png', dpi=300, bbox_inches='tight')
        print("График для всех потоков сохранен: graph_all_streams.png")
        plt.close()
    except Exception as e:
        print(f"Ошибка при создании графика для всех потоков: {e}")

def main():
    print("=== Визуализация результатов HyperLogLog ===\n")
    
    # Определяем путь к файлам (проверяем build и текущую директорию)
    base_path = '.'
    if os.path.exists('build/multi_stream_stats.csv'):
        base_path = 'build'
    elif not os.path.exists('multi_stream_stats.csv'):
        print("Ошибка: файл multi_stream_stats.csv не найден")
        print("Сначала запустите программу main для генерации данных")
        print("(из директории build: cd build && ./main)")
        return
    
    multi_stats_file = os.path.join(base_path, 'multi_stream_stats.csv')
    stream_0_file = os.path.join(base_path, 'stream_0_results.csv')
    
    # График #1: Сравнение для первого потока
    if os.path.exists(stream_0_file):
        plot_comparison_graph(stream_0_file, 'graph1_comparison.png')
    
    # График #2: Статистика оценок
    plot_statistics_graph(multi_stats_file, 'graph2_statistics.png')
    
    # Дополнительный график: сравнение всех потоков
    plot_all_streams_comparison(base_path)
    
    print("\nВизуализация завершена!")

if __name__ == '__main__':
    main()

