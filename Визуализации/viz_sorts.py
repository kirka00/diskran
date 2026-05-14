"""Visualizations for sorting algorithms (I)."""
import matplotlib.pyplot as plt
import matplotlib.patches as mpatches
from matplotlib.patches import FancyBboxPatch
import numpy as np
import os

OUT = "/Users/kirka/Documents/VUZ/[4 семестр]/Экзамены/Дискран/Визуализации/I_sorts"
os.makedirs(OUT, exist_ok=True)

plt.rcParams['font.family'] = 'DejaVu Sans'
plt.rcParams['axes.unicode_minus'] = False


def draw_array(ax, arr, y, label="", highlight=None, color_map=None, cell_size=0.8):
    """Draw a 1D array as boxes with values."""
    n = len(arr)
    for i, v in enumerate(arr):
        col = 'white'
        if highlight is not None and i in highlight:
            col = '#fff3a0'
        if color_map is not None and i < len(color_map):
            col = color_map[i]
        rect = plt.Rectangle((i, y), cell_size, cell_size, facecolor=col, edgecolor='black', lw=1.0)
        ax.add_patch(rect)
        ax.text(i + cell_size/2, y + cell_size/2, str(v),
                ha='center', va='center', fontsize=11, fontweight='bold')
        ax.text(i + cell_size/2, y - 0.18, f'{i}', ha='center', va='center', fontsize=8, color='gray')
    if label:
        ax.text(-0.5, y + cell_size/2, label, ha='right', va='center', fontsize=11)


def fig_counting_sort():
    """Counting sort step-by-step on A=[4,2,2,8,3,3,1]."""
    A = [4, 2, 2, 8, 3, 3, 1]
    k = 8
    n = len(A)

    # Phase 1: counting
    C1 = [0] * (k + 1)
    for x in A:
        C1[x] += 1

    # Phase 2: prefix sums
    C2 = list(C1)
    for i in range(1, k + 1):
        C2[i] += C2[i - 1]

    # Phase 3: placement (right to left)
    B = [0] * n
    C3 = list(C2)
    steps = []  # snapshots of (B, C3, j, A[j])
    for j in range(n - 1, -1, -1):
        B[C3[A[j]] - 1] = A[j]
        C3[A[j]] -= 1
        steps.append((list(B), list(C3), j, A[j]))

    fig, axes = plt.subplots(5, 1, figsize=(11, 13))
    fig.suptitle('Сортировка подсчётом (counting sort), k=8\nA = [4, 2, 2, 8, 3, 3, 1]',
                 fontsize=14, fontweight='bold')

    # Input
    ax = axes[0]
    ax.set_xlim(-2.5, 9.5)
    ax.set_ylim(-0.5, 1.2)
    draw_array(ax, A, 0, "A:")
    ax.set_title("1. Входной массив A", loc='left', fontsize=11)
    ax.axis('off')

    # C after counting
    ax = axes[1]
    ax.set_xlim(-2.5, 9.5)
    ax.set_ylim(-0.5, 1.2)
    draw_array(ax, C1, 0, "C[i]:")
    ax.set_title("2. C[i] = количество элементов = i (фаза подсчёта)", loc='left', fontsize=11)
    ax.axis('off')

    # C after prefix sum
    ax = axes[2]
    ax.set_xlim(-2.5, 9.5)
    ax.set_ylim(-0.5, 1.2)
    draw_array(ax, C2, 0, "C[i]:")
    ax.set_title("3. C[i] = количество элементов ≤ i (префиксные суммы)", loc='left', fontsize=11)
    ax.axis('off')

    # Placement
    ax = axes[3]
    ax.set_xlim(-2.5, 9.5)
    ax.set_ylim(-2.5, 1.2)
    snap_idx = 0
    B_snap, _, _, _ = steps[snap_idx]
    draw_array(ax, B_snap, 0, "B (после 1 шага):")
    # Show last step
    B_final, _, _, _ = steps[-1]
    draw_array(ax, B_final, -1.5, "B (после всех):")
    ax.set_title("4. Расстановка: справа налево, B[C[A[j]]-1] ← A[j], C[A[j]]--", loc='left', fontsize=11)
    ax.axis('off')

    # Sorted
    ax = axes[4]
    ax.set_xlim(-2.5, 9.5)
    ax.set_ylim(-0.5, 1.2)
    colors = ['#a8e6a3'] * n
    draw_array(ax, B_final, 0, "B:", color_map=colors)
    ax.set_title("5. Результат — отсортированный массив. Время: Θ(n+k)", loc='left', fontsize=11)
    ax.axis('off')

    plt.tight_layout(rect=[0, 0, 1, 0.96])
    plt.savefig(f"{OUT}/counting_sort.png", dpi=130, bbox_inches='tight')
    plt.close()


def fig_radix_sort():
    """LSD radix sort on [329, 457, 657, 839, 436, 720, 355]."""
    A = [329, 457, 657, 839, 436, 720, 355]

    # Sort by ones digit
    A1 = sorted(A, key=lambda x: x % 10)
    # Sort by tens digit (stable)
    A2 = sorted(A1, key=lambda x: (x // 10) % 10)
    # Sort by hundreds digit (stable)
    A3 = sorted(A2, key=lambda x: (x // 100) % 10)

    stages = [
        ("Исходный массив", A, None),
        ("По разряду единиц (×1)", A1, lambda x: x % 10),
        ("По разряду десятков (×10) — стабильно", A2, lambda x: (x // 10) % 10),
        ("По разряду сотен (×100) — стабильно", A3, lambda x: (x // 100) % 10),
    ]

    fig, axes = plt.subplots(4, 1, figsize=(11, 9))
    fig.suptitle('Поразрядная сортировка (LSD radix), b=10\nA = [329, 457, 657, 839, 436, 720, 355]',
                 fontsize=14, fontweight='bold')

    for ax, (title, arr, digit_fn) in zip(axes, stages):
        ax.set_xlim(-2.5, 8)
        ax.set_ylim(-1, 1.2)

        for i, v in enumerate(arr):
            rect = plt.Rectangle((i * 1.0, 0), 0.9, 0.85, facecolor='#cce0ff', edgecolor='black', lw=1.0)
            ax.add_patch(rect)
            ax.text(i * 1.0 + 0.45, 0.42, str(v), ha='center', va='center', fontsize=12, fontweight='bold')
            if digit_fn is not None:
                d = digit_fn(v)
                ax.text(i * 1.0 + 0.45, -0.25, f"({d})", ha='center', va='center', fontsize=10, color='red')

        ax.set_title(title, loc='left', fontsize=11)
        ax.axis('off')

    plt.tight_layout(rect=[0, 0, 1, 0.95])
    plt.savefig(f"{OUT}/radix_sort.png", dpi=130, bbox_inches='tight')
    plt.close()


def fig_bucket_sort():
    """Bucket sort on a uniform distribution example from Cormen."""
    A = [0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.21, 0.12, 0.23, 0.68]
    n = len(A)
    buckets = [[] for _ in range(n)]
    for v in A:
        idx = int(n * v)
        buckets[idx].append(v)
    sorted_buckets = [sorted(b) for b in buckets]
    sorted_A = [v for b in sorted_buckets for v in b]

    fig = plt.figure(figsize=(12, 8))
    gs = fig.add_gridspec(3, 1, height_ratios=[1, 3, 1], hspace=0.5)
    fig.suptitle('Карманная сортировка (bucket sort)\nA = [0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.21, 0.12, 0.23, 0.68]',
                 fontsize=14, fontweight='bold')

    # Input array
    ax1 = fig.add_subplot(gs[0])
    ax1.set_xlim(-1, 11)
    ax1.set_ylim(-0.5, 1.2)
    for i, v in enumerate(A):
        rect = plt.Rectangle((i, 0), 0.9, 0.7, facecolor='#cce0ff', edgecolor='black')
        ax1.add_patch(rect)
        ax1.text(i + 0.45, 0.35, f"{v:.2f}", ha='center', va='center', fontsize=10)
    ax1.set_title("1. Входной массив (10 чисел из [0,1))", loc='left', fontsize=11)
    ax1.axis('off')

    # Buckets
    ax2 = fig.add_subplot(gs[1])
    ax2.set_xlim(-0.5, 10.5)
    ax2.set_ylim(-0.5, 4.5)
    for i, b in enumerate(sorted_buckets):
        rect = plt.Rectangle((i, 0), 0.9, 4, facecolor='#fff3a0' if b else '#f0f0f0',
                              edgecolor='black', lw=1.2)
        ax2.add_patch(rect)
        ax2.text(i + 0.45, -0.25, f"B[{i}]", ha='center', va='center', fontsize=9)
        for k, v in enumerate(b):
            ax2.text(i + 0.45, 0.4 + k * 0.5, f"{v:.2f}", ha='center', va='center', fontsize=9, fontweight='bold')
    ax2.set_title("2. Распределение по карманам B[i] = ⌊n·A[j]⌋ + сортировка внутри", loc='left', fontsize=11)
    ax2.axis('off')

    # Result
    ax3 = fig.add_subplot(gs[2])
    ax3.set_xlim(-1, 11)
    ax3.set_ylim(-0.5, 1.2)
    for i, v in enumerate(sorted_A):
        rect = plt.Rectangle((i, 0), 0.9, 0.7, facecolor='#a8e6a3', edgecolor='black')
        ax3.add_patch(rect)
        ax3.text(i + 0.45, 0.35, f"{v:.2f}", ha='center', va='center', fontsize=10)
    ax3.set_title("3. Последовательная склейка карманов → отсортированный массив. E[T(n)] = Θ(n)", loc='left', fontsize=11)
    ax3.axis('off')

    plt.savefig(f"{OUT}/bucket_sort.png", dpi=130, bbox_inches='tight')
    plt.close()


def fig_decision_tree():
    """Decision tree for sorting 3 elements (theorem proof illustration)."""
    fig, ax = plt.subplots(figsize=(11, 7))
    ax.set_xlim(-0.5, 12)
    ax.set_ylim(-0.5, 7)
    ax.axis('off')
    ax.set_title('Дерево решений для сортировки 3 элементов (Кормен, рис. 8.1)\nГлубина = 3 = ⌈log₂ 3!⌉, листьев = 6 = 3!',
                 fontsize=13, fontweight='bold')

    nodes = {
        'r':  (6, 6, '1:2'),
        'l1': (3, 4.8, '2:3'),
        'r1': (9, 4.8, '1:3'),
        'll': (1.5, 3.6, '⟨1,2,3⟩'),
        'lr': (4.5, 3.6, '1:3'),
        'rl': (7.5, 3.6, '⟨2,1,3⟩'),  # actually 1:3 again
        'rr': (10.5, 3.6, '⟨3,1,2⟩'),  # leaf
        'lrl': (3.5, 2.4, '⟨1,3,2⟩'),
        'lrr': (5.5, 2.4, '⟨3,1,2⟩'),
        'rll': (6.5, 2.4, '⟨2,3,1⟩'),
        'rlr': (8.5, 2.4, '⟨3,2,1⟩'),
    }

    # corrected layout for sorting 3 elements
    # root 1:2
    # ≤: 2:3              >: 1:3
    #   ≤:⟨1,2,3⟩  >:1:3      ≤:⟨2,1,3⟩  >:2:3
    #                ≤:⟨1,3,2⟩ >:⟨3,1,2⟩       ≤:⟨2,3,1⟩ >:⟨3,2,1⟩

    nodes = {
        'r':   (6.0, 6, '1:2', 'inner'),
        'a':   (3.0, 4.8, '2:3', 'inner'),
        'b':   (9.0, 4.8, '1:3', 'inner'),
        'aL':  (1.5, 3.6, '⟨1,2,3⟩', 'leaf'),
        'aR':  (4.5, 3.6, '1:3', 'inner'),
        'bL':  (7.5, 3.6, '⟨2,1,3⟩', 'leaf'),
        'bR':  (10.5, 3.6, '2:3', 'inner'),
        'aRL': (3.5, 2.4, '⟨1,3,2⟩', 'leaf'),
        'aRR': (5.5, 2.4, '⟨3,1,2⟩', 'leaf'),
        'bRL': (9.5, 2.4, '⟨2,3,1⟩', 'leaf'),
        'bRR': (11.5, 2.4, '⟨3,2,1⟩', 'leaf'),
    }
    edges = [
        ('r', 'a', '≤'), ('r', 'b', '>'),
        ('a', 'aL', '≤'), ('a', 'aR', '>'),
        ('b', 'bL', '≤'), ('b', 'bR', '>'),
        ('aR', 'aRL', '≤'), ('aR', 'aRR', '>'),
        ('bR', 'bRL', '≤'), ('bR', 'bRR', '>'),
    ]

    # Draw edges
    for u, v, lbl in edges:
        x1, y1, _, _ = nodes[u]
        x2, y2, _, _ = nodes[v]
        ax.plot([x1, x2], [y1 - 0.2, y2 + 0.2], 'k-', lw=1.0)
        ax.text((x1 + x2) / 2 - 0.1, (y1 + y2) / 2, lbl, fontsize=10, color='blue', fontweight='bold')

    # Draw nodes
    for k, (x, y, label, kind) in nodes.items():
        if kind == 'leaf':
            rect = FancyBboxPatch((x - 0.55, y - 0.22), 1.1, 0.45,
                                  boxstyle="round,pad=0.02", facecolor='#a8e6a3', edgecolor='black')
            ax.add_patch(rect)
        else:
            circ = plt.Circle((x, y), 0.32, facecolor='#cce0ff', edgecolor='black')
            ax.add_patch(circ)
        ax.text(x, y, label, ha='center', va='center', fontsize=10, fontweight='bold')

    plt.tight_layout()
    plt.savefig(f"{OUT}/decision_tree_3.png", dpi=130, bbox_inches='tight')
    plt.close()


if __name__ == "__main__":
    fig_decision_tree()
    fig_counting_sort()
    fig_radix_sort()
    fig_bucket_sort()
    print("OK: sorts")
