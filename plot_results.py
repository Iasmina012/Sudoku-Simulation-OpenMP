import pandas as pd
import matplotlib.pyplot as plt
import os

#creates folder
os.makedirs('results', exist_ok=True)

#reads csv
df = pd.read_csv('results/measurements.csv')

#makes sure time is numeric type
df['Time'] = pd.to_numeric(df['Time'], errors='coerce')

#plot lists
versions = ['Tasks', 'Parallel-For']
puzzles = df['Puzzle'].unique() #difficulty
threads = [1, 2, 4, 8]

#creates one image with 2 subplots (execution + speedup) per puzzle difficulty
fig, axes = plt.subplots(len(puzzles), 2, figsize=(12, 4 * len(puzzles)))

for i, puzzle in enumerate(puzzles):
    data = df[df['Puzzle'] == puzzle]

    #extracts Serial Execution Time
    serial_row = data[data['Mode'] == 'Serial']
    if serial_row.empty:
        continue
    t_serial = serial_row['Time'].iloc[0]

    #subplots
    ax_time = axes[i, 0] if len(puzzles) > 1 else axes[0]
    ax_speed = axes[i, 1] if len(puzzles) > 1 else axes[1]

    #Execution Time Plot
    
    #serial comes first (only 1 thread)
    ax_time.plot(1, t_serial, marker='o', color='red', linestyle='dashed', label='Serial')
    all_times = [t_serial]

    for v in versions:
        subset = data[data['Mode'] == v]
        times = []
        for th in threads:
            row = subset[subset['Threads'] == th]
            t = row['Time'].iloc[0] if not row.empty else None
            times.append(t)
            if t is not None:
                all_times.append(t)
        ax_time.plot(threads, times, marker='o', label=v)

    #Y limits
    valid_times = [t for t in all_times if t is not None]
    if valid_times:
        ax_time.set_ylim(0, max(valid_times) * 1.1)

    ax_time.set_title(f"{puzzle} – Execution Time")
    ax_time.set_xlabel("Threads")
    ax_time.set_ylabel("Time (s)")
    ax_time.set_xticks(threads)
    ax_time.grid(True)
    ax_time.legend()

    #SpeedUp Plot
    for v in versions:
        subset = data[data['Mode'] == v]
        speedup_vals = []
        for th in threads:
            row = subset[subset['Threads'] == th]
            if not row.empty:
                speedup_vals.append(t_serial / row['Time'].iloc[0])
            else:
                speedup_vals.append(None)
        ax_speed.plot(threads, speedup_vals, marker='o', label=v)

    #speedup=1 for serial
    ax_speed.hlines(1, threads[0], threads[-1], colors='red', linestyles='dashed', label='Serial')

    ax_speed.set_title(f"{puzzle} – SpeedUp")
    ax_speed.set_xlabel("Threads")
    ax_speed.set_ylabel("SpeedUp (Serial_Time/Parallel_Time)")
    ax_speed.set_xticks(threads)
    ax_speed.grid(True)
    ax_speed.legend()

plt.tight_layout()
plt.savefig("results/big_plot.png")
plt.show()

print("Figure saved as: results/big_plot.png")