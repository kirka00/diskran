"""Visualizations for suffix structures (IV)."""
import matplotlib.pyplot as plt
import matplotlib.patches as mpatches
from matplotlib.patches import FancyBboxPatch
import os

OUT = "/Users/kirka/Documents/VUZ/[4 семестр]/Экзамены/Дискран/Визуализации/IV_suffix"
os.makedirs(OUT, exist_ok=True)

plt.rcParams['font.family'] = 'DejaVu Sans'
plt.rcParams['text.parse_math'] = False  # disable $...$ math interpretation


def fig_suffix_tree():
    """Suffix tree for 'banana$'."""
    fig, ax = plt.subplots(figsize=(13, 7))
    fig.suptitle('Суффиксное дерево строки S = "banana$" (классический пример)',
                 fontsize=14, fontweight='bold')

    # Suffix tree of banana$:
    # Suffixes: banana$(0), anana$(1), nana$(2), ana$(3), na$(4), a$(5), $(6)
    # Tree:
    # root --> $ (leaf 6)
    # root --> a --> $ (leaf 5)
    #             --> na --> $ (leaf 3)
    #                    --> na$ (leaf 1)
    # root --> na --> $ (leaf 4)
    #               --> na$ (leaf 2)
    # root --> banana$ (leaf 0)

    nodes = {
        'r':     (6, 5),
        'L6':    (1, 4),       # $ leaf, suf=6
        'a':     (4, 3.5),     # internal "a"
        'L5':    (3, 2),       # $ leaf, suf=5
        'na1':   (5, 2),       # internal "na" under a
        'L3':    (4.3, 0.5),   # $ leaf, suf=3
        'L1':    (5.7, 0.5),   # na$ leaf, suf=1
        'na2':   (8, 3.5),     # internal "na"
        'L4':    (7, 2),       # $ leaf, suf=4
        'L2':    (9, 2),       # na$ leaf, suf=2
        'L0':    (11, 4),      # banana$ leaf, suf=0
    }
    edges = [
        ('r', 'L6', '$', '6'),
        ('r', 'a', 'a', None),
        ('a', 'L5', '$', '5'),
        ('a', 'na1', 'na', None),
        ('na1', 'L3', '$', '3'),
        ('na1', 'L1', 'na$', '1'),
        ('r', 'na2', 'na', None),
        ('na2', 'L4', '$', '4'),
        ('na2', 'L2', 'na$', '2'),
        ('r', 'L0', 'banana$', '0'),
    ]

    for u, v, edge_lbl, suf in edges:
        x1, y1 = nodes[u]
        x2, y2 = nodes[v]
        ax.plot([x1, x2], [y1 - 0.25, y2 + 0.25], 'k-', lw=1.2)
        ax.text((x1 + x2) / 2 + 0.15, (y1 + y2) / 2, edge_lbl,
                fontsize=10, color='blue', fontweight='bold')

    for k, (x, y) in nodes.items():
        if k == 'r':
            col = '#666666'
            circ = plt.Circle((x, y), 0.25, facecolor=col, edgecolor='black', lw=1.5)
            ax.add_patch(circ)
            ax.text(x, y, 'root', ha='center', va='center', color='white', fontsize=9, fontweight='bold')
        elif k.startswith('L'):
            col = '#a8e6a3'
            rect = FancyBboxPatch((x - 0.3, y - 0.25), 0.6, 0.5,
                                  boxstyle="round,pad=0.02",
                                  facecolor=col, edgecolor='black', lw=1.2)
            ax.add_patch(rect)
            suf_num = k[1:]
            ax.text(x, y, suf_num, ha='center', va='center', fontsize=11, fontweight='bold')
        else:
            col = '#cce0ff'
            circ = plt.Circle((x, y), 0.22, facecolor=col, edgecolor='black', lw=1.5)
            ax.add_patch(circ)

    ax.set_xlim(-0.5, 13)
    ax.set_ylim(-0.5, 6)
    ax.set_aspect('equal')
    ax.axis('off')

    # Legend
    legend = [
        mpatches.Patch(facecolor='#a8e6a3', edgecolor='black', label='Лист: индекс суффикса'),
        mpatches.Patch(facecolor='#cce0ff', edgecolor='black', label='Внутренняя вершина'),
        plt.Line2D([0], [0], color='blue', lw=2, label='Метка ребра'),
    ]
    ax.legend(handles=legend, loc='upper right', fontsize=10)

    plt.tight_layout(rect=[0, 0, 1, 0.95])
    plt.savefig(f"{OUT}/suffix_tree_banana.png", dpi=130, bbox_inches='tight')
    plt.close()


def fig_ukkonen_phases():
    """Ukkonen's algorithm: phases building implicit suffix trees."""
    fig, axes = plt.subplots(2, 3, figsize=(15, 9))
    fig.suptitle('Алгоритм Укконена: построение неявных деревьев $T_1, T_2, \\ldots$\nСтрока: "abab"',
                 fontsize=14, fontweight='bold')

    def draw_implicit_tree(ax, edges, nodes_pos, title, current_letter=None):
        ax.set_title(title, fontsize=11, fontweight='bold')
        for (u, v), label in edges.items():
            x1, y1 = nodes_pos[u]
            x2, y2 = nodes_pos[v]
            ax.plot([x1, x2], [y1 - 0.25, y2 + 0.25], 'k-', lw=1.2)
            col = 'red' if current_letter and label.endswith(current_letter) else 'blue'
            ax.text((x1 + x2) / 2 + 0.1, (y1 + y2) / 2, label,
                    fontsize=11, color=col, fontweight='bold')
        for k, (x, y) in nodes_pos.items():
            if k == 'r':
                circ = plt.Circle((x, y), 0.22, facecolor='#666666', edgecolor='black', lw=1.5)
                ax.add_patch(circ)
            elif k.startswith('L'):
                rect = FancyBboxPatch((x - 0.22, y - 0.22), 0.44, 0.44,
                                      boxstyle="round,pad=0.02",
                                      facecolor='#a8e6a3', edgecolor='black', lw=1.2)
                ax.add_patch(rect)
                ax.text(x, y, k[1:], ha='center', va='center', fontsize=9, fontweight='bold')
            else:
                circ = plt.Circle((x, y), 0.2, facecolor='#cce0ff', edgecolor='black', lw=1.2)
                ax.add_patch(circ)
        ax.set_xlim(-1, 6)
        ax.set_ylim(-0.5, 4)
        ax.set_aspect('equal')
        ax.axis('off')

    # T_1: after "a"
    # Suffixes: a
    # Tree: root --a--> L0
    ax = axes[0, 0]
    draw_implicit_tree(ax,
        edges={('r', 'L0'): 'a'},
        nodes_pos={'r': (2.5, 3), 'L0': (2.5, 1)},
        title="T_1 после 'a'")

    # T_2: after "ab"
    # Suffixes: ab, b
    ax = axes[0, 1]
    draw_implicit_tree(ax,
        edges={('r', 'L0'): 'ab', ('r', 'L1'): 'b'},
        nodes_pos={'r': (2.5, 3), 'L0': (1.5, 1), 'L1': (3.5, 1)},
        title="T_2 после 'ab'")

    # T_3: after "aba"
    # Suffixes: aba, ba, a
    # Implicit tree (no $): two leaves only (a и aba внутри ребра)
    ax = axes[0, 2]
    draw_implicit_tree(ax,
        edges={('r', 'L0'): 'aba', ('r', 'L1'): 'ba'},
        nodes_pos={'r': (2.5, 3), 'L0': (1.5, 1), 'L1': (3.5, 1)},
        title="T_3 после 'aba' (a — неявно)")

    # T_4: after "abab"
    # Internal nodes appear
    ax = axes[1, 0]
    draw_implicit_tree(ax,
        edges={('r', 'A'): 'ab', ('A', 'L0'): 'ab',
               ('r', 'B'): 'b', ('B', 'L1'): 'ab',
               # also implicit a, b
               },
        nodes_pos={'r': (2.5, 3.5), 'A': (1, 2), 'B': (4, 2),
                   'L0': (0.5, 0.5), 'L1': (4.5, 0.5)},
        title="T_4 после 'abab' (внутренние вершины A, B)")

    # Suffix link visualization
    ax = axes[1, 1]
    ax.set_title("Суффиксная ссылка: A('ab') → B('b')", fontsize=11, fontweight='bold')
    nodes = {'r': (2.5, 3.5), 'A': (1, 2), 'B': (4, 2),
             'L0': (0.5, 0.5), 'L1': (4.5, 0.5), 'L0b': (1.5, 0.5),
             'L1b': (3.5, 0.5)}
    edges_t = {('r', 'A'): 'ab', ('A', 'L0'): 'ab', ('A', 'L0b'): 'b? no',
               ('r', 'B'): 'b', ('B', 'L1'): 'ab'}
    edges_use = {('r', 'A'): 'ab', ('A', 'L0'): 'ab',
                 ('r', 'B'): 'b', ('B', 'L1'): 'ab'}
    for (u, v), label in edges_use.items():
        x1, y1 = nodes[u]
        x2, y2 = nodes[v]
        ax.plot([x1, x2], [y1 - 0.25, y2 + 0.25], 'k-', lw=1.2)
        ax.text((x1 + x2) / 2 + 0.1, (y1 + y2) / 2, label,
                fontsize=11, color='blue', fontweight='bold')
    # Suffix link from A to B
    ax.annotate('', xy=(nodes['B'][0] - 0.2, nodes['B'][1]),
                xytext=(nodes['A'][0] + 0.2, nodes['A'][1]),
                arrowprops=dict(arrowstyle='->', color='red', lw=1.5,
                                linestyle='dashed', connectionstyle="arc3,rad=0.3"))
    ax.text(2.5, 2.5, "suffix link", ha='center', fontsize=9, color='red', style='italic')
    # Nodes
    for k in ['r', 'A', 'B', 'L0', 'L1']:
        x, y = nodes[k]
        if k == 'r':
            circ = plt.Circle((x, y), 0.22, facecolor='#666666', edgecolor='black', lw=1.5)
            ax.add_patch(circ)
        elif k.startswith('L'):
            rect = FancyBboxPatch((x - 0.22, y - 0.22), 0.44, 0.44,
                                  boxstyle="round,pad=0.02",
                                  facecolor='#a8e6a3', edgecolor='black', lw=1.2)
            ax.add_patch(rect)
            ax.text(x, y, k[1:], ha='center', va='center', fontsize=9, fontweight='bold')
        else:
            circ = plt.Circle((x, y), 0.2, facecolor='#cce0ff', edgecolor='black', lw=1.2)
            ax.add_patch(circ)
            ax.text(x + 0.35, y, k, fontsize=9, color='gray')
    ax.set_xlim(-1, 6)
    ax.set_ylim(-0.5, 4)
    ax.set_aspect('equal')
    ax.axis('off')

    # 3 правила
    ax = axes[1, 2]
    ax.set_title("Три правила расширения", fontsize=11, fontweight='bold')
    ax.set_xlim(0, 10)
    ax.set_ylim(0, 7)
    ax.axis('off')
    rules = [
        ("Правило 1", "Путь S[j..i] оканчивается\nв листе → просто\nпродлеваем метку листа", 5.5),
        ("Правило 2", "Путь оканчивается в\nсередине ребра, нет\nсимвола S[i+1] → создаём\nновый лист (+узел)", 3.0),
        ("Правило 3", "Символ S[i+1] уже\nпродолжает путь → ничего\nне делаем (show-stopper:\nзавершаем фазу)", 0.3),
    ]
    for title, desc, y in rules:
        rect = FancyBboxPatch((0.5, y), 9, 2, boxstyle="round,pad=0.05",
                              facecolor='#fff3a0', edgecolor='black', lw=1.2)
        ax.add_patch(rect)
        ax.text(0.8, y + 1.7, title, fontsize=11, fontweight='bold', color='darkred')
        ax.text(0.8, y + 0.7, desc, fontsize=10, va='center')

    plt.tight_layout(rect=[0, 0, 1, 0.95])
    plt.savefig(f"{OUT}/ukkonen_phases.png", dpi=130, bbox_inches='tight')
    plt.close()


def fig_suffix_array():
    """Suffix array for 'banana$'."""
    S = "banana$"
    suffixes = [(i, S[i:]) for i in range(len(S))]
    suffixes_sorted = sorted(suffixes, key=lambda x: x[1])

    fig, axes = plt.subplots(1, 2, figsize=(13, 6))
    fig.suptitle(f'Суффиксный массив строки S = "{S}"',
                 fontsize=14, fontweight='bold')

    # Left: all suffixes unsorted
    ax = axes[0]
    ax.set_title("Все суффиксы (в исходном порядке)", fontsize=11)
    ax.set_xlim(0, 5)
    ax.set_ylim(-0.5, len(S) + 0.5)
    ax.axis('off')
    for i, suf in suffixes:
        y = len(S) - i
        ax.text(0.5, y, f"{i}:", fontsize=11, fontweight='bold', color='gray')
        ax.text(1.2, y, suf, fontsize=11, family='monospace')

    # Right: sorted suffixes
    ax = axes[1]
    ax.set_title("Лексикографически отсортированные → SA", fontsize=11)
    ax.set_xlim(0, 5)
    ax.set_ylim(-0.5, len(S) + 0.5)
    ax.axis('off')
    for rank, (i, suf) in enumerate(suffixes_sorted):
        y = len(S) - rank
        # SA[rank] = i
        ax.text(0.5, y, f"SA[{rank}]={i}:", fontsize=11, fontweight='bold', color='blue')
        ax.text(2.0, y, suf, fontsize=11, family='monospace')

    plt.tight_layout(rect=[0, 0, 1, 0.94])
    plt.savefig(f"{OUT}/suffix_array.png", dpi=130, bbox_inches='tight')
    plt.close()


def fig_sa_doubling():
    """Suffix array construction via doubling (cyclic strings)."""
    S = "banana$"
    n = len(S)

    fig, axes = plt.subplots(4, 1, figsize=(13, 11))
    fig.suptitle('Построение SA через цифровую сортировку циклических подстрок\n'
                 f'S = "{S}" (терминатор $ — минимальный символ)',
                 fontsize=14, fontweight='bold')

    # Phase 0: sort single chars
    ax = axes[0]
    ax.set_title("Фаза 0: сортировка одиночных символов (длина 1)", fontsize=11, fontweight='bold')
    ax.set_xlim(0, 18)
    ax.set_ylim(-0.5, 3)
    ax.axis('off')
    ordered = sorted(range(n), key=lambda i: S[i])
    classes = {}
    cur_class = 0
    prev = None
    for idx in ordered:
        if S[idx] != prev:
            cur_class = idx if prev is None else cur_class + 1
        classes[idx] = (ord(S[idx]),)  # rank by char
        prev = S[idx]
    # Show pairs (pos, char, class)
    for col, idx in enumerate(ordered):
        x = col * 2 + 0.5
        ax.text(x, 2, f"pos={idx}", ha='center', fontsize=9)
        rect = plt.Rectangle((x - 0.3, 1.2), 0.6, 0.6, facecolor='#cce0ff', edgecolor='black')
        ax.add_patch(rect)
        ax.text(x, 1.5, S[idx], ha='center', va='center', fontsize=12, fontweight='bold')
        ax.text(x, 0.8, f"c={col if (col == 0 or S[ordered[col-1]] != S[idx]) else col - 1}",
                ha='center', fontsize=9, color='red')
    ax.text(0, 0.2, "p[i] — позиция i в отсортированном порядке; c[pos] — класс", fontsize=10, style='italic')

    # Phase k=0 → length 2 (k=0 means we double from length 1 to 2)
    # Use sorting by pairs (c[i], c[(i+1) mod n])
    ax = axes[1]
    ax.set_title("Фаза 1: длина 2 — сортируем пары (c[i], c[(i+1) mod n])", fontsize=11, fontweight='bold')
    ax.set_xlim(0, 18)
    ax.set_ylim(-0.5, 3)
    ax.axis('off')
    # Build pairs
    # First need correct c after phase 0
    c0 = [0] * n
    rank = 0
    sorted_idx = sorted(range(n), key=lambda i: S[i])
    c0[sorted_idx[0]] = 0
    for i in range(1, n):
        if S[sorted_idx[i]] != S[sorted_idx[i - 1]]:
            rank += 1
        c0[sorted_idx[i]] = rank
    pairs = [(c0[i], c0[(i + 1) % n]) for i in range(n)]
    pair_order = sorted(range(n), key=lambda i: pairs[i])
    for col, idx in enumerate(pair_order):
        x = col * 2 + 0.5
        ax.text(x, 2.3, f"pos={idx}", ha='center', fontsize=9)
        rect = plt.Rectangle((x - 0.35, 1.3), 0.7, 0.8, facecolor='#cce0ff', edgecolor='black')
        ax.add_patch(rect)
        # Substring of length 2 (cyclic)
        sub = S[idx] + S[(idx + 1) % n]
        ax.text(x, 1.7, sub, ha='center', va='center', fontsize=11, fontweight='bold')
        ax.text(x, 0.9, f"({pairs[idx][0]},{pairs[idx][1]})", ha='center', fontsize=9, color='red')
    ax.text(0, 0.2, "radix-сортировка пар → новый порядок и классы c1", fontsize=10, style='italic')

    # Phase 2 — длина 4
    ax = axes[2]
    ax.set_title("Фаза 2: длина 4 — пары (c1[i], c1[(i+2) mod n])", fontsize=11, fontweight='bold')
    ax.set_xlim(0, 18)
    ax.set_ylim(-0.5, 3)
    ax.axis('off')
    c1 = [0] * n
    rank = 0
    c1[pair_order[0]] = 0
    for i in range(1, n):
        if pairs[pair_order[i]] != pairs[pair_order[i - 1]]:
            rank += 1
        c1[pair_order[i]] = rank
    pairs2 = [(c1[i], c1[(i + 2) % n]) for i in range(n)]
    pair_order2 = sorted(range(n), key=lambda i: pairs2[i])
    for col, idx in enumerate(pair_order2):
        x = col * 2 + 0.5
        ax.text(x, 2.3, f"pos={idx}", ha='center', fontsize=9)
        rect = plt.Rectangle((x - 0.4, 1.3), 0.8, 0.8, facecolor='#cce0ff', edgecolor='black')
        ax.add_patch(rect)
        sub = "".join(S[(idx + k) % n] for k in range(4))
        ax.text(x, 1.7, sub, ha='center', va='center', fontsize=10, fontweight='bold')
        ax.text(x, 0.9, f"({pairs2[idx][0]},{pairs2[idx][1]})", ha='center', fontsize=9, color='red')

    # Final SA
    ax = axes[3]
    ax.set_title("Финальный SA после log n фаз", fontsize=11, fontweight='bold')
    ax.set_xlim(0, 18)
    ax.set_ylim(-0.5, 2.5)
    ax.axis('off')
    # Compute final SA
    final_sa = sorted(range(n), key=lambda i: S[i:])
    for col, idx in enumerate(final_sa):
        x = col * 2 + 0.5
        rect = plt.Rectangle((x - 0.3, 0.8), 0.6, 0.7, facecolor='#a8e6a3', edgecolor='black')
        ax.add_patch(rect)
        ax.text(x, 1.15, str(idx), ha='center', va='center', fontsize=11, fontweight='bold')
        ax.text(x, 0.35, S[idx:], ha='center', va='center', fontsize=9, family='monospace')
        ax.text(x, 1.85, f"[{col}]", ha='center', fontsize=8, color='gray')
    ax.text(0, 0, f"SA = [{', '.join(str(i) for i in final_sa)}]", fontsize=11, fontweight='bold')

    plt.tight_layout(rect=[0, 0, 1, 0.95])
    plt.savefig(f"{OUT}/sa_doubling.png", dpi=130, bbox_inches='tight')
    plt.close()


def fig_lcs_suffix():
    """Generalized suffix tree for LCS of two strings."""
    fig, ax = plt.subplots(figsize=(13, 7))
    fig.suptitle('Поиск наибольшей общей подстроки (LCS) для S₁="cat#" и S₂="cab$"\n'
                 'через обобщённое суффиксное дерево',
                 fontsize=13, fontweight='bold')

    # Suffix tree of cat#cab$
    # Common substring: "ca" (length 2)
    # Tree structure simplified:
    # root --> # (leaf)
    # root --> $ (leaf)
    # root --> b$ (leaf from S2)
    # root --> ca --> t# (leaf S1) / b$ (leaf S2)
    # root --> t# (leaf S1)
    # root --> ab$ (leaf S2)

    nodes = {
        'r':    (5, 4.5),
        'L1':   (1, 3.5),     # # (suf 3 of S1)
        'L2':   (2.5, 3.5),   # $ (suf 3 of S2)
        'ca':   (5, 3),       # internal — LCS!
        'L3':   (4, 1.5),     # t# (suf 0 of S1)
        'L4':   (6, 1.5),     # b$ (suf 0 of S2)
        'L5':   (8, 3.5),     # t# (suf 1 of S1)
        'L6':   (9.5, 3.5),   # ab$ (suf 1 of S2)
    }
    edges = [
        ('r', 'L1', '#'),
        ('r', 'L2', '$'),
        ('r', 'ca', 'ca'),
        ('ca', 'L3', 't#'),
        ('ca', 'L4', 'b$'),
        ('r', 'L5', 't#'),
        ('r', 'L6', 'ab$'),
    ]
    for u, v, lbl in edges:
        x1, y1 = nodes[u]
        x2, y2 = nodes[v]
        ax.plot([x1, x2], [y1 - 0.25, y2 + 0.25], 'k-', lw=1.2)
        ax.text((x1 + x2) / 2 + 0.15, (y1 + y2) / 2, lbl, fontsize=10, color='blue', fontweight='bold')

    leaf_origin = {'L1': 'S₁', 'L2': 'S₂', 'L3': 'S₁', 'L4': 'S₂', 'L5': 'S₁', 'L6': 'S₂'}
    for k, (x, y) in nodes.items():
        if k == 'r':
            circ = plt.Circle((x, y), 0.25, facecolor='#666666', edgecolor='black', lw=1.5)
            ax.add_patch(circ)
            ax.text(x, y, 'root', ha='center', va='center', color='white', fontsize=9, fontweight='bold')
        elif k.startswith('L'):
            col = '#ffd6a8' if leaf_origin[k] == 'S₁' else '#a8d6ff'
            rect = FancyBboxPatch((x - 0.3, y - 0.3), 0.6, 0.6,
                                  boxstyle="round,pad=0.02",
                                  facecolor=col, edgecolor='black', lw=1.2)
            ax.add_patch(rect)
            ax.text(x, y, leaf_origin[k], ha='center', va='center', fontsize=10, fontweight='bold')
        else:
            # Internal node — highlight as LCS!
            col = '#ffff00'  # bright yellow for LCS!
            circ = plt.Circle((x, y), 0.27, facecolor=col, edgecolor='black', lw=2.0)
            ax.add_patch(circ)
            ax.text(x + 0.5, y, "LCS = 'ca' (длина 2)", fontsize=10, color='darkred',
                    fontweight='bold', va='center')

    ax.set_xlim(0, 12)
    ax.set_ylim(0.5, 5.5)
    ax.set_aspect('equal')
    ax.axis('off')

    # Legend
    legend = [
        mpatches.Patch(facecolor='#ffd6a8', edgecolor='black', label='Лист из S₁'),
        mpatches.Patch(facecolor='#a8d6ff', edgecolor='black', label='Лист из S₂'),
        mpatches.Patch(facecolor='#ffff00', edgecolor='black', label='LCS-вершина'),
    ]
    ax.legend(handles=legend, loc='lower right')

    plt.tight_layout(rect=[0, 0, 1, 0.92])
    plt.savefig(f"{OUT}/lcs_suffix_tree.png", dpi=130, bbox_inches='tight')
    plt.close()


if __name__ == "__main__":
    fig_suffix_tree()
    fig_ukkonen_phases()
    fig_suffix_array()
    fig_sa_doubling()
    fig_lcs_suffix()
    print("OK: suffix")
