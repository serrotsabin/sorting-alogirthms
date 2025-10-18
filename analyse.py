import pandas as pd
import matplotlib.pyplot as plt
import os

input_csv = "benchmarks.csv"
excel_file = "benchmark_analysis.xlsx"
plot_folder = "plots"
os.makedirs(plot_folder, exist_ok=True)

df = pd.read_csv(input_csv)

df['threads'] = pd.to_numeric(df.get('threads', 1), errors='coerce').fillna(1).astype(int)

def generate_table(df, sort_name, parallel_only=False):
    algo_map = {
        'Bubble Sort': ('bss', 'bsp'),
        'Merge Sort': ('mss', 'msp'),
        'Quick Sort': ('qss', 'qsp')
    }
    serial_algo, parallel_algo = algo_map[sort_name]

    if parallel_only:
        df_par = df[df['algorithm'] == parallel_algo]
        df_par = df_par.groupby(['array_size', 'threads'], as_index=False).agg({'time_seconds': 'mean'})
        pivot = df_par.pivot(index='array_size', columns='threads', values='time_seconds')
        pivot.columns = pivot.columns.astype(int)
        if pivot.shape[1] < 2:
            print(f"Not enough thread variations for {sort_name}")
            return None
        normal_threads = pivot.columns.min()
        hyper_threads = pivot.columns.max()
        table = pd.DataFrame({
            'Array Size': pivot.index,
            f'Parallel ({normal_threads} threads)': pivot[normal_threads],
            f'Parallel ({hyper_threads} threads)': pivot[hyper_threads],
            'Speedup': pivot[normal_threads] / pivot[hyper_threads]
        })
        return table
    else:
        df_algos = df[df['algorithm'].isin([serial_algo, parallel_algo, 'reference'])]
        df_algos = df_algos.groupby(['array_size', 'algorithm'], as_index=False).agg({'time_seconds': 'mean'})
        pivot = df_algos.pivot(index='array_size', columns='algorithm', values='time_seconds')
        table = pd.DataFrame({
            'Array Size': pivot.index,
            'Serial': pivot.get(serial_algo, pd.Series([None]*len(pivot.index))),
            'Parallel': pivot.get(parallel_algo, pd.Series([None]*len(pivot.index))),
            'Reference': pivot.get('reference', pd.Series([None]*len(pivot.index))),
        })
        table['Speedup Parallel'] = table['Serial'] / table['Parallel']
        return table

with pd.ExcelWriter(excel_file, engine='openpyxl') as writer:
    for sort_name in ['Bubble Sort', 'Merge Sort', 'Quick Sort']:
        table = generate_table(df, sort_name, parallel_only=False)
        if table is not None:
            table.to_excel(writer, sheet_name=sort_name, index=False)

    for sort_name in ['Bubble Sort', 'Merge Sort', 'Quick Sort']:
        table = generate_table(df, sort_name, parallel_only=True)
        if table is not None:
            sheet_name = f"{sort_name}_HT"
            table.to_excel(writer, sheet_name=sheet_name, index=False)

print(f"Excel analysis saved to {excel_file}")

algo_groups = {
    "Bubble Sort": ["bss", "bsp", "reference"],
    "Merge Sort": ["mss", "msp", "reference"],
    "Quick Sort": ["qss", "qsp", "reference"]
}

for algo_name, algos in algo_groups.items():
    plt.figure(figsize=(8,5))
    for algo in algos:
        sub_df = df[df['algorithm'] == algo]
        sub_df = sub_df.groupby(['array_size', 'threads'], as_index=False).agg({'time_seconds': 'mean'})
        for thread in sorted(sub_df['threads'].unique()):
            thread_df = sub_df[sub_df['threads'] == thread]
            plt.plot(thread_df['array_size'], thread_df['time_seconds'], marker='o',
                     label=f"{algo} ({thread} threads)")
    plt.xscale('log')
    plt.yscale('log')
    plt.xlabel("Array Size")
    plt.ylabel("Time (seconds)")
    plt.title(f"{algo_name} Benchmark")
    plt.legend()
    plt.grid(True, which="both", ls="--", lw=0.5)
    plt.tight_layout()
    plt.savefig(os.path.join(plot_folder, f"{algo_name.replace(' ', '_').lower()}.png"))
    plt.close()

print(f"Plots saved in folder '{plot_folder}'")
