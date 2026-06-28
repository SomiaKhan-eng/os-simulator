import matplotlib.pyplot as plt
import matplotlib.patches as mpatches

def draw_gantt(schedule, title):
    fig, ax = plt.subplots(figsize=(14, 3))
    colors = ['#4CAF50', '#2196F3', '#FF9800', '#E91E63']
    color_map = {}
    color_idx = 0

    for (pid, start, end) in schedule:
        if pid not in color_map:
            color_map[pid] = colors[color_idx % len(colors)]
            color_idx += 1
        ax.broken_barh([(start, end - start)], (10, 8),
                       facecolors=color_map[pid], edgecolors='black')
        ax.text((start + end) / 2, 14, f'P{pid}',
                ha='center', va='center', color='white', fontweight='bold', fontsize=9)

    ax.set_xlim(0, max(end for _, _, end in schedule) + 1)
    ax.set_ylim(0, 30)
    ax.set_xlabel('Time')
    ax.set_title(title)
    ax.set_yticks([])
    patches = [mpatches.Patch(color=color_map[p], label=f'P{p}') for p in color_map]
    ax.legend(handles=patches, loc='upper right')
    plt.tight_layout()
    plt.savefig(f'{title.replace(" ", "_")}.png')
    print(f'Saved: {title}.png')
    plt.close()

def draw_comparison():
    algorithms = ['FCFS', 'SJF', 'Round Robin', 'Priority NP', 'SRTN', 'Priority P']
    avg_waiting = [8.75, 7.75, 13.50, 7.75, 6.50, 6.50]
    avg_turnaround = [15.25, 14.25, 20.00, 14.25, 13.00, 13.00]

    x = range(len(algorithms))
    fig, ax = plt.subplots(figsize=(12, 6))
    bars1 = ax.bar([i - 0.2 for i in x], avg_waiting, 0.4, label='Avg Waiting Time', color='#2196F3')
    bars2 = ax.bar([i + 0.2 for i in x], avg_turnaround, 0.4, label='Avg Turnaround Time', color='#FF9800')

    ax.set_xlabel('Scheduling Algorithm')
    ax.set_ylabel('Time Units')
    ax.set_title('Scheduling Algorithm Comparison')
    ax.set_xticks(list(x))
    ax.set_xticklabels(algorithms, rotation=15, ha='right')
    ax.legend()

    for bar in bars1:
        ax.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 0.2,
                f'{bar.get_height():.1f}', ha='center', va='bottom', fontsize=9)
    for bar in bars2:
        ax.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 0.2,
                f'{bar.get_height():.1f}', ha='center', va='bottom', fontsize=9)

    plt.tight_layout()
    plt.savefig('Algorithm_Comparison.png')
    print('Saved: Algorithm_Comparison.png')
    plt.close()

# FCFS
fcfs = [(1,0,8),(2,8,12),(4,12,17),(3,17,26)]
draw_gantt(fcfs, "FCFS Gantt Chart")

# SJF Non-Preemptive
sjf = [(1,0,8),(2,8,12),(4,12,17),(3,17,26)]
draw_gantt(sjf, "SJF Gantt Chart")

# Round Robin quantum=3
rr = [(1,0,3),(2,3,6),(3,6,9),(4,9,12),(1,12,15),(2,15,16),(3,16,19),(4,19,22),(1,22,23),(3,23,26)]
draw_gantt(rr, "Round Robin Gantt Chart")

# Priority Non-Preemptive
priority_np = [(2,0,4),(4,4,9),(1,9,17),(3,17,26)]
draw_gantt(priority_np, "Priority NP Gantt Chart")

# SRTN Preemptive SJF
srtn = [(1,0,1),(2,1,4),(4,4,7),(1,7,13),(3,13,22),(1,22,23),(3,23,26)]
draw_gantt(srtn, "SRTN Gantt Chart")

# Priority Preemptive
priority_p = [(1,0,1),(2,1,4),(4,4,7),(1,7,13),(3,13,22),(1,22,23),(3,23,26)]
draw_gantt(priority_p, "Priority Preemptive Gantt Chart")

# Comparison chart
draw_comparison()

print("\nAll charts saved!")
