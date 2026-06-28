import graphviz

def draw_rag(title, proc_edges, res_edges, deadlocked=False):
    dot = graphviz.Digraph(comment=title)
    dot.attr(rankdir='LR', label=title, fontsize='16')

    # Process nodes — circles
    processes = set()
    resources = set()
    for p, r in proc_edges: processes.add(p); resources.add(r)
    for r, p in res_edges: processes.add(p); resources.add(r)

    for p in processes:
        color = 'red' if deadlocked else 'lightblue'
        dot.node(p, p, shape='circle', style='filled', fillcolor=color)

    for r in resources:
        dot.node(r, r, shape='box', style='filled', fillcolor='lightyellow')

    # Request edges — process to resource
    for p, r in proc_edges:
        dot.edge(p, r, label='requests', color='red')

    # Assignment edges — resource to process
    for r, p in res_edges:
        dot.edge(r, p, label='assigned', color='green')

    dot.render(f'{title.replace(" ", "_")}', format='png', cleanup=True)
    print(f'Saved: {title}.png')

# SAFE STATE — no cycle
draw_rag(
    "Safe State RAG",
    proc_edges=[('P1', 'R1'), ('P3', 'R2')],
    res_edges=[('R1', 'P2'), ('R2', 'P1'), ('R2', 'P3')],
    deadlocked=False
)

# DEADLOCK STATE — circular wait
draw_rag(
    "Deadlock State RAG",
    proc_edges=[('P1', 'R1'), ('P2', 'R2'), ('P3', 'R1')],
    res_edges=[('R1', 'P2'), ('R2', 'P3')],
    deadlocked=True
)

print("\nBoth RAG graphs saved!")
