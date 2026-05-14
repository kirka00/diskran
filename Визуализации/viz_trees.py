"""Visualizations for tree structures (II)."""
import matplotlib.pyplot as plt
import matplotlib.patches as mpatches
from matplotlib.patches import FancyBboxPatch
import os

OUT = "/Users/kirka/Documents/VUZ/[4 семестр]/Экзамены/Дискран/Визуализации/II_trees"
os.makedirs(OUT, exist_ok=True)

plt.rcParams['font.family'] = 'DejaVu Sans'


# ----- Generic tree drawing helpers -----

def layout_binary(root, x=0.0, y=0.0, dx=1.0, dy=1.0, pos=None):
    """Compute positions for a binary tree where node = (label, left, right, ...extra)."""
    if pos is None:
        pos = {}
    if root is None:
        return pos
    pos[id(root)] = (x, y)
    label, left, right, *rest = root
    n_left = count_leaves(left)
    n_right = count_leaves(right)
    if left is not None:
        layout_binary(left, x - dx * max(1, n_right), y - dy, dx / 1.6, dy, pos)
    if right is not None:
        layout_binary(right, x + dx * max(1, n_left), y - dy, dx / 1.6, dy, pos)
    return pos


def count_leaves(node):
    if node is None:
        return 0
    _, l, r, *_ = node
    return max(1, count_leaves(l) + count_leaves(r))


def draw_binary_tree(ax, root, title="", color_fn=None, label_fn=None,
                     radius=0.32, fontsize=11, dx=2.0, dy=1.0):
    """Draw a binary tree. node = (label, left_child, right_child, ...)."""
    pos = layout_binary(root, dx=dx, dy=dy)

    def _draw(node):
        if node is None:
            return
        label, left, right, *rest = node
        x, y = pos[id(node)]
        if left is not None:
            x1, y1 = pos[id(left)]
            ax.plot([x, x1], [y - radius, y1 + radius], 'k-', lw=1.0, zorder=1)
        if right is not None:
            x1, y1 = pos[id(right)]
            ax.plot([x, x1], [y - radius, y1 + radius], 'k-', lw=1.0, zorder=1)
        col = 'white'
        if color_fn is not None:
            col = color_fn(node)
        circ = plt.Circle((x, y), radius, facecolor=col, edgecolor='black', lw=1.5, zorder=2)
        ax.add_patch(circ)
        lbl = label_fn(node) if label_fn else str(label)
        ax.text(x, y, lbl, ha='center', va='center', fontsize=fontsize,
                fontweight='bold', zorder=3)
        _draw(left); _draw(right)

    _draw(root)

    xs = [p[0] for p in pos.values()] if pos else [0]
    ys = [p[1] for p in pos.values()] if pos else [0]
    margin = 1.5
    ax.set_xlim(min(xs) - margin, max(xs) + margin)
    ax.set_ylim(min(ys) - margin, max(ys) + margin)
    ax.set_aspect('equal')
    ax.axis('off')
    if title:
        ax.set_title(title, fontsize=11, fontweight='bold')


# ----- BST -----

def fig_bst():
    """BST operations: insertion sequence + rotation."""
    # Insert sequence 50,30,70,20,40,60,80
    fig, axes = plt.subplots(1, 3, figsize=(15, 5))
    fig.suptitle('Бинарное дерево поиска (BST): построение и поворот', fontsize=14, fontweight='bold')

    # After all inserts
    tree = ('50',
            ('30', ('20', None, None), ('40', None, None)),
            ('70', ('60', None, None), ('80', None, None)))
    draw_binary_tree(axes[0], tree, title="После вставок 50,30,70,20,40,60,80")

    # Left rotation around p, p has right child q
    before = ('p',
              ('A', None, None),
              ('q', ('B', None, None), ('C', None, None)))
    after = ('q',
             ('p', ('A', None, None), ('B', None, None)),
             ('C', None, None))
    draw_binary_tree(axes[1], before, title="До: левый поворот вокруг p")
    draw_binary_tree(axes[2], after, title="После: q стал корнем")

    plt.tight_layout(rect=[0, 0, 1, 0.95])
    plt.savefig(f"{OUT}/bst.png", dpi=130, bbox_inches='tight')
    plt.close()


# ----- AVL -----

def fig_avl():
    """AVL: cases of imbalance + corresponding rotations."""
    fig, axes = plt.subplots(2, 4, figsize=(17, 8))
    fig.suptitle('AVL-дерево: четыре случая нарушения баланса\n(bf = h(R) − h(L), нарушение при |bf|=2)',
                 fontsize=14, fontweight='bold')

    def label_h(node):
        return node[0]

    # LL case: bf(z) = -2, bf(y) <= 0
    LL_before = ('z',
                 ('y', ('x', ('A', None, None), ('B', None, None)),
                       ('C', None, None)),
                 ('D', None, None))
    LL_after = ('y',
                ('x', ('A', None, None), ('B', None, None)),
                ('z', ('C', None, None), ('D', None, None)))

    # RR case: mirror
    RR_before = ('z',
                 ('A', None, None),
                 ('y', ('B', None, None),
                       ('x', ('C', None, None), ('D', None, None))))
    RR_after = ('y',
                ('z', ('A', None, None), ('B', None, None)),
                ('x', ('C', None, None), ('D', None, None)))

    # LR case: bf(z) = -2, bf(y) > 0
    LR_before = ('z',
                 ('y', ('A', None, None),
                       ('x', ('B', None, None), ('C', None, None))),
                 ('D', None, None))
    LR_after = ('x',
                ('y', ('A', None, None), ('B', None, None)),
                ('z', ('C', None, None), ('D', None, None)))

    # RL case
    RL_before = ('z',
                 ('A', None, None),
                 ('y', ('x', ('B', None, None), ('C', None, None)),
                       ('D', None, None)))
    RL_after = ('x',
                ('z', ('A', None, None), ('B', None, None)),
                ('y', ('C', None, None), ('D', None, None)))

    cases = [
        (LL_before, LL_after, 'LL: правый поворот'),
        (LR_before, LR_after, 'LR: левый у сына, потом правый'),
        (RR_before, RR_after, 'RR: левый поворот'),
        (RL_before, RL_after, 'RL: правый у сына, потом левый'),
    ]

    for i, (before, after, title) in enumerate(cases):
        col = i % 2 * 2
        row = i // 2
        draw_binary_tree(axes[row, col], before, title=f"{title} — до")
        draw_binary_tree(axes[row, col + 1], after, title=f"{title} — после")

    plt.tight_layout(rect=[0, 0, 1, 0.94])
    plt.savefig(f"{OUT}/avl_rotations.png", dpi=130, bbox_inches='tight')
    plt.close()


# ----- AVL Fibonacci tree -----

def fig_avl_fib():
    """AVL Fibonacci tree (min number of nodes for height h)."""
    fig, axes = plt.subplots(1, 4, figsize=(16, 4.5))
    fig.suptitle('AVL: минимальное число вершин в дереве высоты h: N(h) = F_{h+2} - 1',
                 fontsize=14, fontweight='bold')

    # h=1: 1 vertex
    t1 = ('a', None, None)
    # h=2: 2 vertices
    t2 = ('a', ('b', None, None), None)
    # h=3: N(3) = N(2) + N(1) + 1 = 2 + 1 + 1 = 4
    t3 = ('a', ('b', ('c', None, None), None), ('d', None, None))
    # h=4: N(4) = N(3) + N(2) + 1 = 4 + 2 + 1 = 7
    t4 = ('a',
          ('b', ('c', ('d', None, None), None), ('e', None, None)),
          ('f', ('g', None, None), None))

    for ax, t, h, N in zip(axes, [t1, t2, t3, t4], [1, 2, 3, 4], [1, 2, 4, 7]):
        draw_binary_tree(ax, t, title=f"h={h}, N(h)={N}")

    plt.tight_layout(rect=[0, 0, 1, 0.92])
    plt.savefig(f"{OUT}/avl_fibonacci.png", dpi=130, bbox_inches='tight')
    plt.close()


# ----- RB tree -----

def fig_rb():
    """RB tree example with proper coloring."""
    # Standard RB example
    # Inserting 50, 30, 70, 20, 40, 60, 80, 10, 35
    # Use color: 'R' or 'B'
    tree = ('50,B',
            ('30,R',
             ('20,B', ('10,R', None, None), None),
             ('40,B', ('35,R', None, None), None)),
            ('70,R',
             ('60,B', None, None),
             ('80,B', None, None)))

    def color_rb(node):
        label = node[0]
        if ',R' in label:
            return '#ff9999'
        else:
            return '#666666'

    def label_rb(node):
        return node[0].split(',')[0]

    fig, ax = plt.subplots(figsize=(11, 7))
    fig.suptitle('Красно-чёрное дерево\nПример: вставки 50,30,70,20,40,60,80,10,35',
                 fontsize=13, fontweight='bold')

    # Draw with white text on black nodes
    pos = layout_binary(tree, dx=3.0, dy=1.2)

    def _draw(node):
        if node is None:
            return
        label, left, right, *rest = node
        x, y = pos[id(node)]
        if left is not None:
            x1, y1 = pos[id(left)]
            ax.plot([x, x1], [y - 0.32, y1 + 0.32], 'k-', lw=1.0, zorder=1)
        if right is not None:
            x1, y1 = pos[id(right)]
            ax.plot([x, x1], [y - 0.32, y1 + 0.32], 'k-', lw=1.0, zorder=1)
        col = color_rb(node)
        circ = plt.Circle((x, y), 0.32, facecolor=col, edgecolor='black', lw=1.5, zorder=2)
        ax.add_patch(circ)
        text_color = 'white' if col == '#666666' else 'black'
        ax.text(x, y, label_rb(node), ha='center', va='center',
                fontsize=12, fontweight='bold', color=text_color, zorder=3)
        _draw(left); _draw(right)

    _draw(tree)
    xs = [p[0] for p in pos.values()]
    ys = [p[1] for p in pos.values()]
    ax.set_xlim(min(xs) - 1.5, max(xs) + 1.5)
    ax.set_ylim(min(ys) - 1.5, max(ys) + 1.5)
    ax.set_aspect('equal')
    ax.axis('off')

    # Legend
    red_patch = mpatches.Patch(facecolor='#ff9999', edgecolor='black', label='Красная')
    black_patch = mpatches.Patch(facecolor='#666666', edgecolor='black', label='Чёрная')
    ax.legend(handles=[red_patch, black_patch], loc='upper right')

    plt.tight_layout(rect=[0, 0, 1, 0.94])
    plt.savefig(f"{OUT}/rb_tree.png", dpi=130, bbox_inches='tight')
    plt.close()


# ----- Treap -----

def fig_treap():
    """Treap: pairs (key, priority); BST by key, heap by priority."""
    # Example: keys 1..7 with priorities
    # Heap is max-heap
    tree = (('5', '95'),
            (('3', '80'),
             (('1', '40'), None, None),
             (('4', '60'), None, None)),
            (('7', '85'),
             (('6', '50'), None, None),
             None))

    fig, ax = plt.subplots(figsize=(11, 6))
    fig.suptitle('Декартово дерево (Treap): пары (ключ, приоритет)\n'
                 'BST по ключу + max-куча по приоритету',
                 fontsize=13, fontweight='bold')

    pos = layout_binary(tree, dx=2.5, dy=1.5)

    def _draw(node):
        if node is None:
            return
        label, left, right, *rest = node
        x, y = pos[id(node)]
        if left is not None:
            x1, y1 = pos[id(left)]
            ax.plot([x, x1], [y - 0.4, y1 + 0.4], 'k-', lw=1.0, zorder=1)
        if right is not None:
            x1, y1 = pos[id(right)]
            ax.plot([x, x1], [y - 0.4, y1 + 0.4], 'k-', lw=1.0, zorder=1)
        rect = FancyBboxPatch((x - 0.55, y - 0.4), 1.1, 0.8,
                              boxstyle="round,pad=0.05",
                              facecolor='#fff3a0', edgecolor='black', lw=1.5, zorder=2)
        ax.add_patch(rect)
        k, p = label
        ax.text(x, y + 0.12, f"key={k}", ha='center', va='center',
                fontsize=10, fontweight='bold', zorder=3)
        ax.text(x, y - 0.15, f"y={p}", ha='center', va='center',
                fontsize=9, color='blue', zorder=3)
        _draw(left); _draw(right)

    _draw(tree)
    xs = [p[0] for p in pos.values()]
    ys = [p[1] for p in pos.values()]
    ax.set_xlim(min(xs) - 1.5, max(xs) + 1.5)
    ax.set_ylim(min(ys) - 1.5, max(ys) + 1.5)
    ax.set_aspect('equal')
    ax.axis('off')

    plt.tight_layout(rect=[0, 0, 1, 0.93])
    plt.savefig(f"{OUT}/treap.png", dpi=130, bbox_inches='tight')
    plt.close()


# ----- Trie / Compact Trie -----

def fig_trie():
    """Standard trie vs compact trie."""
    fig, axes = plt.subplots(1, 2, figsize=(16, 8))
    fig.suptitle('Trie (бор) vs Compact trie (сжатый бор)\nСлова: cat, car, card, dog',
                 fontsize=14, fontweight='bold')

    # Standard trie
    ax = axes[0]
    ax.set_xlim(-1, 8)
    ax.set_ylim(-7, 1)
    ax.set_aspect('equal')
    ax.axis('off')
    ax.set_title("Обычный trie", fontsize=12, fontweight='bold')

    nodes = {
        'root': (3, 0, '', False),
        'c': (1.5, -1, 'c', False),
        'd': (5, -1, 'd', False),
        'ca': (1.5, -2, 'a', False),
        'do': (5, -2, 'o', False),
        'cat': (0.5, -3, 't', True),
        'car': (2.5, -3, 'r', True),
        'dog': (5, -3, 'g', True),
        'card': (2.5, -4, 'd', True),
    }
    edges = [('root', 'c'), ('root', 'd'), ('c', 'ca'), ('d', 'do'),
             ('ca', 'cat'), ('ca', 'car'), ('do', 'dog'), ('car', 'card')]
    for u, v in edges:
        x1, y1, _, _ = nodes[u]
        x2, y2, _, _ = nodes[v]
        ax.plot([x1, x2], [y1 - 0.25, y2 + 0.25], 'k-', lw=1.0)
        # Label edge with letter from v
        _, _, ch, _ = nodes[v]
        ax.text((x1 + x2) / 2 + 0.1, (y1 + y2) / 2, ch, fontsize=10, color='blue', fontweight='bold')
    for k, (x, y, ch, term) in nodes.items():
        col = '#a8e6a3' if term else '#cce0ff'
        if k == 'root':
            col = '#666666'
        circ = plt.Circle((x, y), 0.25, facecolor=col, edgecolor='black', lw=1.2)
        ax.add_patch(circ)
        if term:
            ax.plot(x, y, 'k*', markersize=8)

    # Compact trie
    ax = axes[1]
    ax.set_xlim(-1, 8)
    ax.set_ylim(-7, 1)
    ax.set_aspect('equal')
    ax.axis('off')
    ax.set_title("Compact trie (цепочки сжаты)", fontsize=12, fontweight='bold')

    nodes2 = {
        'root': (3.5, 0, ''),
        'ca': (2, -1.5, 'ca', False),    # internal (branches to cat/car)
        'dog': (5.5, -3, 'dog', True),
        't': (1, -3, 't', True),
        'rd?': (3, -3, 'r', False),       # internal (car/card)
        'card_end': (4, -4.5, 'd', True),
        'car_end': (2, -4.5, 'ε', True),  # ends "car"
    }
    # Simplified compact trie for cat, car, card, dog:
    # root -> "ca" -> internal -> "t" (cat, leaf) and "r" -> "(end car)" and "d" (card, leaf)
    # root -> "dog" (leaf)
    # Actually structurally:
    # root -- "ca" --> N1
    # N1 -- "t" --> leaf(cat)
    # N1 -- "r" --> N2 (also end of "car")
    # N2 -- "d" --> leaf(card)
    # root -- "dog" --> leaf
    nodes2 = {
        'root': (3.5, 0),
        'N1': (1.5, -1.5),
        'L_cat': (0.5, -3),
        'N2': (2.5, -3),
        'L_card': (2.5, -4.5),
        'L_dog': (5.5, -1.5),
    }
    edges2 = [
        ('root', 'N1', '"ca"'),
        ('N1', 'L_cat', '"t" ★'),
        ('N1', 'N2', '"r" ★'),
        ('N2', 'L_card', '"d" ★'),
        ('root', 'L_dog', '"dog" ★'),
    ]
    for u, v, lbl in edges2:
        x1, y1 = nodes2[u]
        x2, y2 = nodes2[v]
        ax.plot([x1, x2], [y1 - 0.25, y2 + 0.25], 'k-', lw=1.0)
        ax.text((x1 + x2) / 2 + 0.2, (y1 + y2) / 2, lbl, fontsize=9, color='blue')
    terminals = {'L_cat', 'L_card', 'L_dog', 'N2'}
    for k, (x, y) in nodes2.items():
        col = '#a8e6a3' if k in terminals else '#cce0ff'
        if k == 'root':
            col = '#666666'
        circ = plt.Circle((x, y), 0.25, facecolor=col, edgecolor='black', lw=1.2)
        ax.add_patch(circ)

    plt.tight_layout(rect=[0, 0, 1, 0.93])
    plt.savefig(f"{OUT}/trie_compact.png", dpi=130, bbox_inches='tight')
    plt.close()


# ----- B-tree / 2-3-4 -----

def fig_btree():
    """B-tree (t=2 = 2-3-4) example."""
    fig, ax = plt.subplots(figsize=(13, 6))
    fig.suptitle('B-дерево (t=2 — 2-3-4 дерево). Вставка 50,30,70,20,40,60,80,10,35,45,55,65',
                 fontsize=13, fontweight='bold')

    # After all inserts: root [50], children [30] and [70]; under those:
    # [10,20] [35,40,45] [55,60,65] [80]
    # Actually based on my Two34.cpp test, final state was:
    # [50] | [30] [70] | [10,20] [35,40,45] [55,60,65] [80]
    levels = [
        [(7.5, 4, "50")],
        [(4, 2.5, "30"), (11, 2.5, "70")],
        [(1, 1, "10,20"), (4, 1, "35,40,45"), (8.5, 1, "55,60,65"), (12, 1, "80")],
    ]
    edges = [
        ((7.5, 4), (4, 2.5)), ((7.5, 4), (11, 2.5)),
        ((4, 2.5), (1, 1)), ((4, 2.5), (4, 1)),
        ((11, 2.5), (8.5, 1)), ((11, 2.5), (12, 1)),
    ]

    for (x1, y1), (x2, y2) in edges:
        ax.plot([x1, x2], [y1 - 0.3, y2 + 0.3], 'k-', lw=1.0)

    for level in levels:
        for x, y, label in level:
            keys = label.split(',')
            w = max(0.7, 0.5 + 0.4 * len(keys))
            rect = FancyBboxPatch((x - w / 2, y - 0.3), w, 0.6,
                                  boxstyle="round,pad=0.02",
                                  facecolor='#cce0ff', edgecolor='black', lw=1.5)
            ax.add_patch(rect)
            ax.text(x, y, " | ".join(keys), ha='center', va='center',
                    fontsize=11, fontweight='bold')

    ax.set_xlim(-1, 14)
    ax.set_ylim(-0.5, 5)
    ax.set_aspect('equal')
    ax.axis('off')

    plt.tight_layout(rect=[0, 0, 1, 0.93])
    plt.savefig(f"{OUT}/btree.png", dpi=130, bbox_inches='tight')
    plt.close()


# ----- 2-3-4 -> RB mapping -----

def fig_234_rb():
    """2-3-4 node ↔ RB representation."""
    fig, axes = plt.subplots(1, 3, figsize=(15, 4.5))
    fig.suptitle('2-3-4 ↔ красно-чёрное: каждому типу узла соответствует своё представление',
                 fontsize=14, fontweight='bold')

    # 2-node ↔ black
    ax = axes[0]
    ax.set_title("2-узел [a]\n↔ один чёрный", fontsize=12)
    # Draw box [a]
    rect = FancyBboxPatch((0, 1), 1.5, 0.7, boxstyle="round,pad=0.02",
                          facecolor='#cce0ff', edgecolor='black', lw=1.5)
    ax.add_patch(rect)
    ax.text(0.75, 1.35, "a", ha='center', va='center', fontsize=13, fontweight='bold')
    ax.text(0.75, 0.5, "↕", ha='center', va='center', fontsize=18)
    circ = plt.Circle((0.75, -0.2), 0.27, facecolor='#666666', edgecolor='black', lw=1.5)
    ax.add_patch(circ)
    ax.text(0.75, -0.2, "a", ha='center', va='center', color='white', fontsize=12, fontweight='bold')
    ax.set_xlim(-0.5, 2)
    ax.set_ylim(-1, 2.5)
    ax.set_aspect('equal')
    ax.axis('off')

    # 3-node ↔ black with red child
    ax = axes[1]
    ax.set_title("3-узел [a, b]\n↔ чёрный с красным сыном", fontsize=12)
    rect = FancyBboxPatch((-0.5, 1), 2, 0.7, boxstyle="round,pad=0.02",
                          facecolor='#cce0ff', edgecolor='black', lw=1.5)
    ax.add_patch(rect)
    ax.text(0.5, 1.35, "a | b", ha='center', va='center', fontsize=13, fontweight='bold')
    ax.text(0.5, 0.5, "↕", ha='center', va='center', fontsize=18)
    # Black b with red a (left)
    circ_b = plt.Circle((0.8, -0.2), 0.27, facecolor='#666666', edgecolor='black', lw=1.5)
    ax.add_patch(circ_b)
    ax.text(0.8, -0.2, "b", ha='center', va='center', color='white', fontsize=11, fontweight='bold')
    circ_a = plt.Circle((0.1, -1.0), 0.27, facecolor='#ff9999', edgecolor='black', lw=1.5)
    ax.add_patch(circ_a)
    ax.text(0.1, -1.0, "a", ha='center', va='center', fontsize=11, fontweight='bold')
    ax.plot([0.8, 0.1], [-0.45, -0.75], 'k-', lw=1.0)
    ax.set_xlim(-0.7, 2)
    ax.set_ylim(-1.8, 2.5)
    ax.set_aspect('equal')
    ax.axis('off')

    # 4-node ↔ black with two red children
    ax = axes[2]
    ax.set_title("4-узел [a, b, c]\n↔ чёрный с двумя красными", fontsize=12)
    rect = FancyBboxPatch((-1, 1), 3, 0.7, boxstyle="round,pad=0.02",
                          facecolor='#cce0ff', edgecolor='black', lw=1.5)
    ax.add_patch(rect)
    ax.text(0.5, 1.35, "a | b | c", ha='center', va='center', fontsize=13, fontweight='bold')
    ax.text(0.5, 0.5, "↕", ha='center', va='center', fontsize=18)
    circ_b = plt.Circle((0.5, -0.2), 0.27, facecolor='#666666', edgecolor='black', lw=1.5)
    ax.add_patch(circ_b)
    ax.text(0.5, -0.2, "b", ha='center', va='center', color='white', fontsize=11, fontweight='bold')
    circ_a = plt.Circle((-0.3, -1.0), 0.27, facecolor='#ff9999', edgecolor='black', lw=1.5)
    ax.add_patch(circ_a)
    ax.text(-0.3, -1.0, "a", ha='center', va='center', fontsize=11, fontweight='bold')
    circ_c = plt.Circle((1.3, -1.0), 0.27, facecolor='#ff9999', edgecolor='black', lw=1.5)
    ax.add_patch(circ_c)
    ax.text(1.3, -1.0, "c", ha='center', va='center', fontsize=11, fontweight='bold')
    ax.plot([0.5, -0.3], [-0.45, -0.75], 'k-', lw=1.0)
    ax.plot([0.5, 1.3], [-0.45, -0.75], 'k-', lw=1.0)
    ax.set_xlim(-1.2, 2.2)
    ax.set_ylim(-1.8, 2.5)
    ax.set_aspect('equal')
    ax.axis('off')

    plt.tight_layout(rect=[0, 0, 1, 0.92])
    plt.savefig(f"{OUT}/234_rb_mapping.png", dpi=130, bbox_inches='tight')
    plt.close()


# ----- PATRICIA -----

def fig_patricia():
    """PATRICIA trie example."""
    fig, ax = plt.subplots(figsize=(11, 6))
    fig.suptitle('PATRICIA trie: бинарный сжатый бор по битам\nВ узле хранится номер бита для сравнения',
                 fontsize=13, fontweight='bold')

    # Simple example: keys with 4-bit prefixes
    # 0010 (=2), 0100 (=4), 0101 (=5), 1100 (=12)
    # Common bit positions where they diverge:
    # bits: 0123 (MSB→LSB)
    # 2 = 0010
    # 4 = 0100
    # 5 = 0101
    # 12 = 1100
    # diff bits: top-level bit 0: {2,4,5} vs {12}
    # under {2,4,5}: bit 1: {2} vs {4,5}
    # under {4,5}: bit 3: 4 vs 5
    nodes = {
        'r':  (4, 4, 'bit=0'),
        'A':  (2, 3, 'bit=1'),
        'k12': (6, 3, '12\n(0011)'),
        'k2': (1, 2, '2\n(0010)'),
        'B':  (3, 2, 'bit=3'),
        'k4': (2.3, 1, '4\n(0100)'),
        'k5': (3.7, 1, '5\n(0101)'),
    }
    edges = [
        ('r', 'A', '0'), ('r', 'k12', '1'),
        ('A', 'k2', '0'), ('A', 'B', '1'),
        ('B', 'k4', '0'), ('B', 'k5', '1'),
    ]
    for u, v, lbl in edges:
        x1, y1, _ = nodes[u]
        x2, y2, _ = nodes[v]
        ax.plot([x1, x2], [y1 - 0.25, y2 + 0.25], 'k-', lw=1.0)
        ax.text((x1 + x2) / 2 + 0.15, (y1 + y2) / 2, lbl, fontsize=10, color='blue', fontweight='bold')
    for k, (x, y, label) in nodes.items():
        if label.startswith('bit'):
            col = '#cce0ff'
            rect = FancyBboxPatch((x - 0.4, y - 0.25), 0.8, 0.5,
                                  boxstyle="round,pad=0.02",
                                  facecolor=col, edgecolor='black', lw=1.2)
            ax.add_patch(rect)
            ax.text(x, y, label, ha='center', va='center', fontsize=10, fontweight='bold')
        else:
            col = '#a8e6a3'
            rect = FancyBboxPatch((x - 0.4, y - 0.35), 0.8, 0.7,
                                  boxstyle="round,pad=0.02",
                                  facecolor=col, edgecolor='black', lw=1.2)
            ax.add_patch(rect)
            ax.text(x, y, label, ha='center', va='center', fontsize=9, fontweight='bold')

    ax.set_xlim(-0.5, 8)
    ax.set_ylim(0.2, 5)
    ax.set_aspect('equal')
    ax.axis('off')

    plt.tight_layout(rect=[0, 0, 1, 0.92])
    plt.savefig(f"{OUT}/patricia.png", dpi=130, bbox_inches='tight')
    plt.close()


if __name__ == "__main__":
    fig_bst()
    fig_avl()
    fig_avl_fib()
    fig_rb()
    fig_treap()
    fig_trie()
    fig_btree()
    fig_234_rb()
    fig_patricia()
    print("OK: trees")
