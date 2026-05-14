"""Visualizations for string matching algorithms (III)."""
import matplotlib.pyplot as plt
import matplotlib.patches as mpatches
from matplotlib.patches import FancyBboxPatch
import os

OUT = "/Users/kirka/Documents/VUZ/[4 семестр]/Экзамены/Дискран/Визуализации/III_strings"
os.makedirs(OUT, exist_ok=True)

plt.rcParams['font.family'] = 'DejaVu Sans'


def draw_char_row(ax, y, chars, x_start=0, cell_w=0.7, cell_h=0.7,
                  highlight=None, mismatch=None, match=None, label=None,
                  fontcolor='black', indices=True):
    """Draw a row of characters as boxes."""
    for i, c in enumerate(chars):
        x = x_start + i * cell_w
        col = 'white'
        if highlight and i in highlight:
            col = '#fff3a0'
        if mismatch and i in mismatch:
            col = '#ffaaaa'
        if match and i in match:
            col = '#a8e6a3'
        rect = plt.Rectangle((x, y), cell_w, cell_h, facecolor=col, edgecolor='black', lw=1.0)
        ax.add_patch(rect)
        ax.text(x + cell_w / 2, y + cell_h / 2, c, ha='center', va='center',
                fontsize=12, fontweight='bold', color=fontcolor)
        if indices:
            ax.text(x + cell_w / 2, y - 0.18, str(i), ha='center', va='center', fontsize=7, color='gray')
    if label:
        ax.text(x_start - 0.4, y + cell_h / 2, label, ha='right', va='center', fontsize=11)


def fig_naive():
    """Naive matching: shift the pattern and compare."""
    T = "abracadabra"
    P = "abra"
    n, m = len(T), len(P)

    fig, ax = plt.subplots(figsize=(11, 7))
    fig.suptitle('Наивный поиск: пробуем каждый сдвиг s = 0..n−m\nT="abracadabra", P="abra"',
                 fontsize=13, fontweight='bold')
    ax.set_xlim(-3, n + 1)
    ax.set_ylim(-1, n - m + 3)
    ax.set_aspect('equal')
    ax.axis('off')

    # Draw text once at top
    draw_char_row(ax, n - m + 1.5, list(T), x_start=0, label="T:")

    # Draw pattern at each shift
    for s in range(n - m + 1):
        y = n - m - s
        # check match
        match_set = set()
        mismatch_set = set()
        first_mismatch = None
        for j in range(m):
            if T[s + j] == P[j]:
                match_set.add(j)
            else:
                first_mismatch = j
                mismatch_set.add(j)
                break
        # If full match
        full = (first_mismatch is None)
        for j, c in enumerate(P):
            x = s + j
            if full:
                col = '#a8e6a3'
            elif first_mismatch is not None and j == first_mismatch:
                col = '#ffaaaa'
            elif first_mismatch is not None and j < first_mismatch:
                col = '#a8e6a3'
            else:
                col = 'white'  # not compared (after mismatch)
            rect = plt.Rectangle((x, y), 0.7, 0.7, facecolor=col, edgecolor='black', lw=1.0)
            ax.add_patch(rect)
            ax.text(x + 0.35, y + 0.35, c, ha='center', va='center',
                    fontsize=11, fontweight='bold')
        ax.text(-0.3, y + 0.35, f"s={s}:", ha='right', va='center', fontsize=10)

    # Legend
    legend_y = -0.7
    ax.add_patch(plt.Rectangle((0, legend_y), 0.5, 0.4, facecolor='#a8e6a3', edgecolor='black'))
    ax.text(0.7, legend_y + 0.2, "совпало", va='center', fontsize=9)
    ax.add_patch(plt.Rectangle((2.7, legend_y), 0.5, 0.4, facecolor='#ffaaaa', edgecolor='black'))
    ax.text(3.4, legend_y + 0.2, "не совпало", va='center', fontsize=9)

    plt.tight_layout(rect=[0, 0, 1, 0.94])
    plt.savefig(f"{OUT}/naive_match.png", dpi=130, bbox_inches='tight')
    plt.close()


def z_function(s):
    n = len(s)
    z = [0] * n
    l, r = 0, 0
    for i in range(1, n):
        if i < r:
            z[i] = min(r - i, z[i - l])
        while i + z[i] < n and s[z[i]] == s[i + z[i]]:
            z[i] += 1
        if i + z[i] > r:
            l, r = i, i + z[i]
    return z


def fig_zfunction():
    """Z-function visualization on a string."""
    S = "aabcaabxaaaz"
    z = z_function(S)

    fig, axes = plt.subplots(2, 1, figsize=(11, 6))
    fig.suptitle('Z-функция: z[i] = длина наибольшей подстроки от i, совпадающей с префиксом\n'
                 f'S = "{S}"', fontsize=13, fontweight='bold')

    ax = axes[0]
    ax.set_xlim(-1.5, len(S) + 0.5)
    ax.set_ylim(-0.6, 1.2)
    draw_char_row(ax, 0, list(S), x_start=0, label="S:")
    ax.set_title("Строка", loc='left', fontsize=11)
    ax.axis('off')

    ax = axes[1]
    ax.set_xlim(-1.5, len(S) + 0.5)
    ax.set_ylim(-0.6, 1.2)
    for i, v in enumerate(z):
        x = i * 0.7
        col = '#cce0ff' if v > 0 else 'white'
        if i == 0:
            col = '#f0f0f0'
        rect = plt.Rectangle((x, 0), 0.7, 0.7, facecolor=col, edgecolor='black', lw=1.0)
        ax.add_patch(rect)
        ax.text(x + 0.35, 0.35, str(v), ha='center', va='center', fontsize=12, fontweight='bold')
        ax.text(x + 0.35, -0.18, str(i), ha='center', va='center', fontsize=7, color='gray')
    ax.text(-0.4, 0.35, "z:", ha='right', va='center', fontsize=11)
    ax.set_title("Z-функция", loc='left', fontsize=11)
    ax.axis('off')

    plt.tight_layout(rect=[0, 0, 1, 0.93])
    plt.savefig(f"{OUT}/z_function.png", dpi=130, bbox_inches='tight')
    plt.close()


def prefix_function(p):
    m = len(p)
    pi = [0] * m
    k = 0
    for q in range(1, m):
        while k > 0 and p[k] != p[q]:
            k = pi[k - 1]
        if p[k] == p[q]:
            k += 1
        pi[q] = k
    return pi


def fig_kmp():
    """KMP: prefix-function and matching."""
    P = "abracadabra"
    pi = prefix_function(P)

    fig, axes = plt.subplots(2, 1, figsize=(11, 5))
    fig.suptitle(f'Алгоритм Кнута-Морриса-Пратта: префикс-функция π для P = "{P}"',
                 fontsize=13, fontweight='bold')

    ax = axes[0]
    ax.set_xlim(-1.5, len(P) + 0.5)
    ax.set_ylim(-0.6, 1.2)
    draw_char_row(ax, 0, list(P), x_start=0, label="P:")
    ax.set_title("Образец", loc='left', fontsize=11)
    ax.axis('off')

    ax = axes[1]
    ax.set_xlim(-1.5, len(P) + 0.5)
    ax.set_ylim(-0.6, 1.2)
    for i, v in enumerate(pi):
        x = i * 0.7
        col = '#cce0ff' if v > 0 else 'white'
        rect = plt.Rectangle((x, 0), 0.7, 0.7, facecolor=col, edgecolor='black', lw=1.0)
        ax.add_patch(rect)
        ax.text(x + 0.35, 0.35, str(v), ha='center', va='center', fontsize=12, fontweight='bold')
        ax.text(x + 0.35, -0.18, str(i), ha='center', va='center', fontsize=7, color='gray')
    ax.text(-0.4, 0.35, "π:", ha='right', va='center', fontsize=11)
    ax.set_title("Префикс-функция (длина наибольшего собственного префикса = суффиксу)", loc='left', fontsize=11)
    ax.axis('off')

    plt.tight_layout(rect=[0, 0, 1, 0.92])
    plt.savefig(f"{OUT}/kmp_prefix.png", dpi=130, bbox_inches='tight')
    plt.close()


def fig_bm():
    """Boyer-Moore: bad character and good suffix rules visualization."""
    fig, axes = plt.subplots(2, 1, figsize=(11, 7))
    fig.suptitle('Бойер-Мур: правила плохого символа (ППС) и хорошего суффикса (ПХС)',
                 fontsize=13, fontweight='bold')

    # Bad character rule example
    ax = axes[0]
    ax.set_xlim(-2, 13)
    ax.set_ylim(-2.5, 2)
    ax.set_aspect('equal')
    ax.axis('off')
    ax.set_title("Правило плохого символа: при несовпадении T[i]=c, сдвигаем так, чтобы\n"
                 "последнее вхождение c в P левее текущей позиции выровнялось с T[i]", fontsize=10)

    # T = G C A T C G C A T C
    # P =     T T A T (mismatch on left)
    T = "G C A T C G C A T C"
    P = "T T A T"
    T_chars = T.split()
    P_chars = P.split()
    # Shift s = 1; compare right-to-left, P[3]=T vs T[4]=C... let's place properly.
    # Just show conceptual layout

    draw_char_row(ax, 1, list("GCAGAGTATGCAG"), x_start=0, label="T:")
    # P at shift 0: "GCAGT" doesn't fit; use simpler example.

    # Simpler: T = "ABCXBABDA", P = "ABDA"
    T = "ABCXBABDA"
    P = "ABDA"
    draw_char_row(ax, 1, list(T), x_start=0, label="T:")
    # Align P at s=0
    for j, c in enumerate(P):
        x = j
        # P[3]='A' vs T[3]='X' — mismatch right-to-left at j=3
        col = '#ffaaaa' if j == 3 else 'white'
        rect = plt.Rectangle((x, 0), 0.7, 0.7, facecolor=col, edgecolor='black')
        ax.add_patch(rect)
        ax.text(x + 0.35, 0.35, c, ha='center', va='center', fontsize=11, fontweight='bold')
    ax.text(-0.4, 0.35, "P (s=0):", ha='right', va='center', fontsize=10)
    # Mismatch: T[3]='X', not in P → shift by 4 (past X)
    # New position s=4
    for j, c in enumerate(P):
        x = 4 + j
        rect = plt.Rectangle((x, -1.5), 0.7, 0.7, facecolor='white', edgecolor='black')
        ax.add_patch(rect)
        ax.text(x + 0.35, -1.5 + 0.35, c, ha='center', va='center', fontsize=11, fontweight='bold')
    ax.text(-0.4, -1.5 + 0.35, "P (s=4):", ha='right', va='center', fontsize=10)
    # Arrow showing shift
    ax.annotate('', xy=(4, -0.4), xytext=(3.5, 0.4),
                arrowprops=dict(arrowstyle='->', color='red', lw=1.5))
    ax.text(4.5, -0.2, "сдвиг по ППС: 'X' нет в P → +4", fontsize=9, color='red')

    # Good suffix rule
    ax = axes[1]
    ax.set_xlim(-2, 14)
    ax.set_ylim(-2.5, 2)
    ax.set_aspect('equal')
    ax.axis('off')
    ax.set_title("Правило хорошего суффикса: совпавший суффикс ищем как другое вхождение в P,\n"
                 "со скобочным условием — слева отличный символ", fontsize=10)

    T = "ATAGCCATGCCATGC"
    P = "CATGC"
    draw_char_row(ax, 1, list(T), x_start=0, label="T:")
    # First try at s=2: P="CATGC" matches T[2..6]="AGCCA"? doesn't match, but let's use a teaching example
    # P at s=5: align with T[5..9]
    # Let's just illustrate concept with abstract suffix
    P_pos = 5
    for j, c in enumerate(P):
        x = P_pos + j
        col = '#a8e6a3' if j >= 2 else '#ffaaaa' if j == 1 else 'white'
        rect = plt.Rectangle((x, 0), 0.7, 0.7, facecolor=col, edgecolor='black')
        ax.add_patch(rect)
        ax.text(x + 0.35, 0.35, c, ha='center', va='center', fontsize=11, fontweight='bold')
    ax.text(-0.4, 0.35, f"P (s={P_pos}):", ha='right', va='center', fontsize=10)
    # After shift by 5 (good suffix moves to next occurrence)
    P_pos2 = 10
    for j, c in enumerate(P):
        x = P_pos2 + j
        rect = plt.Rectangle((x, -1.5), 0.7, 0.7, facecolor='white', edgecolor='black')
        ax.add_patch(rect)
        ax.text(x + 0.35, -1.5 + 0.35, c, ha='center', va='center', fontsize=11, fontweight='bold')
    ax.text(-0.4, -1.5 + 0.35, f"P (сдвиг):", ha='right', va='center', fontsize=10)
    ax.annotate('', xy=(P_pos2, -0.4), xytext=(P_pos + 4, 0.4),
                arrowprops=dict(arrowstyle='->', color='red', lw=1.5))
    ax.text(7, -0.2, "сдвиг по ПХС: суффикс 'TGC' встречается ранее", fontsize=9, color='red')

    plt.tight_layout(rect=[0, 0, 1, 0.93])
    plt.savefig(f"{OUT}/bm_rules.png", dpi=130, bbox_inches='tight')
    plt.close()


def fig_aho_corasick():
    """Aho-Corasick trie with fail-links."""
    fig, ax = plt.subplots(figsize=(11, 7))
    fig.suptitle('Ахо-Корасик: бор образцов {he, she, his, hers} + суффиксные ссылки (fail-links)',
                 fontsize=13, fontweight='bold')

    # Standard AC example
    nodes = {
        'r':  (5, 5, ''),
        'h':  (3, 4, 'h'),
        's':  (7, 4, 's'),
        'he': (2, 3, 'e'),
        'hi': (4, 3, 'i'),
        'sh': (7, 3, 'h'),
        'her': (2, 2, 'r'),  # he ends here, but extends to hers
        'his': (4, 2, 's'),   # ends his
        'she': (7, 2, 'e'),   # ends she
        'hers': (2, 1, 's'),  # ends hers
    }
    # Mark terminals (pattern ends)
    terminals = {'he', 'his', 'she', 'hers'}
    # Trie edges
    trie_edges = [
        ('r', 'h'), ('r', 's'),
        ('h', 'he'), ('h', 'hi'),
        ('s', 'sh'),
        ('he', 'her'), ('hi', 'his'),
        ('sh', 'she'),
        ('her', 'hers'),
    ]
    # Fail links (dotted blue)
    fail_links = [
        ('he', 'r'), ('hi', 'r'),  # actually h's children fail to root
        ('she', 'he'),  # she's max suffix in trie is "he"
        ('sh', 'h'),
        ('his', 's'),
        ('hers', 's'),
        ('her', 'r'),  # actually fail("her") = e? but "e" not in trie. So root
    ]

    # Trie edges
    for u, v in trie_edges:
        x1, y1, _ = nodes[u]
        x2, y2, _ = nodes[v]
        ax.plot([x1, x2], [y1 - 0.25, y2 + 0.25], 'k-', lw=1.0, zorder=1)
        _, _, ch = nodes[v]
        ax.text((x1 + x2) / 2 + 0.15, (y1 + y2) / 2, ch, fontsize=10, color='blue', fontweight='bold')

    # Fail links
    for u, v in fail_links:
        x1, y1, _ = nodes[u]
        x2, y2, _ = nodes[v]
        ax.annotate('', xy=(x2, y2 - 0.05), xytext=(x1 + 0.05, y1 + 0.05),
                    arrowprops=dict(arrowstyle='->', color='red', lw=1.0,
                                    linestyle='dashed', connectionstyle="arc3,rad=0.3"),
                    zorder=0)

    # Nodes
    for k, (x, y, _) in nodes.items():
        if k == 'r':
            col = '#666666'
        elif k in terminals:
            col = '#a8e6a3'
        else:
            col = '#cce0ff'
        circ = plt.Circle((x, y), 0.27, facecolor=col, edgecolor='black', lw=1.5, zorder=2)
        ax.add_patch(circ)
        # Show path label
        ax.text(x, y, k if k != 'r' else 'r', ha='center', va='center', fontsize=9,
                fontweight='bold', color='white' if k == 'r' else 'black', zorder=3)

    ax.set_xlim(0, 10)
    ax.set_ylim(0, 6)
    ax.set_aspect('equal')
    ax.axis('off')

    # Legend
    legend_handles = [
        mpatches.Patch(facecolor='#a8e6a3', edgecolor='black', label='Конец образца'),
        mpatches.Patch(facecolor='#cce0ff', edgecolor='black', label='Внутренний узел'),
        plt.Line2D([0], [0], color='blue', lw=2, label='Ребро бора'),
        plt.Line2D([0], [0], color='red', lw=1.5, linestyle='dashed', label='fail-ссылка'),
    ]
    ax.legend(handles=legend_handles, loc='lower right', fontsize=9)

    plt.tight_layout(rect=[0, 0, 1, 0.94])
    plt.savefig(f"{OUT}/aho_corasick.png", dpi=130, bbox_inches='tight')
    plt.close()


def fig_z_block():
    """Z-function: visualization of [l, r] block trick."""
    fig, ax = plt.subplots(figsize=(11, 5))
    fig.suptitle('Z-функция: трюк с блоком [l, r] — самым правым Z-блоком',
                 fontsize=13, fontweight='bold')

    S = "aabcaabxaab"
    n = len(S)
    ax.set_xlim(-2, n + 1)
    ax.set_ylim(-1, 4)
    ax.set_aspect('equal')
    ax.axis('off')

    # Draw string
    for i, c in enumerate(S):
        rect = plt.Rectangle((i, 2), 0.9, 0.7, facecolor='white', edgecolor='black')
        ax.add_patch(rect)
        ax.text(i + 0.45, 2.35, c, ha='center', va='center', fontsize=12, fontweight='bold')
        ax.text(i + 0.45, 1.7, str(i), ha='center', va='center', fontsize=8, color='gray')

    # Show that S[0..2] = S[4..6] = "aab"
    # So at i=4, l=4, r=6, prefix copy starts at 0, length 3
    ax.annotate('', xy=(4, 1.8), xytext=(0, 1.8),
                arrowprops=dict(arrowstyle='-', color='blue', lw=2))
    ax.text(2, 1.5, 'префикс', ha='center', fontsize=10, color='blue')

    # Highlight [l, r]
    for i in range(0, 3):
        ax.add_patch(plt.Rectangle((i, 2.9), 0.9, 0.15, facecolor='#cce0ff'))
    for i in range(4, 7):
        ax.add_patch(plt.Rectangle((i, 2.9), 0.9, 0.15, facecolor='#fff3a0'))
    ax.text(1.4, 3.3, 'S[0..2] = "aab"', ha='center', fontsize=10)
    ax.text(5.4, 3.3, 'S[4..6] = "aab" (блок [l=4, r=6])', ha='center', fontsize=10)

    ax.text(-0.5, 0.5, 'Идея: при i ∈ [l,r], Z[i] инициализируется значением Z[i−l]\n'
                       'с обрезкой до r−i+1, потом досравниваем.',
            ha='left', va='top', fontsize=10, style='italic')

    plt.tight_layout(rect=[0, 0, 1, 0.94])
    plt.savefig(f"{OUT}/z_block.png", dpi=130, bbox_inches='tight')
    plt.close()


if __name__ == "__main__":
    fig_naive()
    fig_zfunction()
    fig_z_block()
    fig_kmp()
    fig_bm()
    fig_aho_corasick()
    print("OK: strings")
