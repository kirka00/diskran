# Визуализации алгоритмов

Иллюстрации работы всех алгоритмов из курса «Дискретный анализ», структурированные по 4 разделам экзамена.

## I. Сортировки за линейное время

| Файл | Описание |
|---|---|
| [decision_tree_3.png](I_sorts/decision_tree_3.png) | Дерево решений для сортировки 3 элементов (доказательство $\Omega(n\log n)$) |
| [counting_sort.png](I_sorts/counting_sort.png) | Counting sort: 5 фаз пошагово на $A=[4,2,2,8,3,3,1]$ |
| [radix_sort.png](I_sorts/radix_sort.png) | LSD radix sort: проходы по разрядам единиц/десятков/сотен |
| [bucket_sort.png](I_sorts/bucket_sort.png) | Bucket sort: распределение по карманам и склейка |

## II. Сбалансированные и сильноветвящиеся деревья поиска

| Файл | Описание |
|---|---|
| [bst.png](II_trees/bst.png) | BST: дерево после вставок + операция левого поворота |
| [avl_fibonacci.png](II_trees/avl_fibonacci.png) | AVL: «худшие» деревья (Фибоначчи) высот 1–4 |
| [avl_rotations.png](II_trees/avl_rotations.png) | AVL: 4 случая нарушения баланса (LL/LR/RR/RL) до и после поворотов |
| [rb_tree.png](II_trees/rb_tree.png) | Красно-чёрное дерево после серии вставок |
| [treap.png](II_trees/treap.png) | Декартово дерево: BST по ключу + max-куча по приоритету |
| [trie_compact.png](II_trees/trie_compact.png) | Trie vs compact trie на словах cat, car, card, dog |
| [patricia.png](II_trees/patricia.png) | PATRICIA: бинарный trie по битам с skip-counter |
| [btree.png](II_trees/btree.png) | B-дерево ($t=2$ — 2-3-4): дерево после 12 вставок |
| [234_rb_mapping.png](II_trees/234_rb_mapping.png) | Соответствие 2/3/4-узлов и красно-чёрного представления |

## III. Поиск образца в тексте

| Файл | Описание |
|---|---|
| [naive_match.png](III_strings/naive_match.png) | Наивный поиск: все сдвиги пошагово на $T$="abracadabra", $P$="abra" |
| [z_function.png](III_strings/z_function.png) | Z-функция: вычисленные значения для строки "aabcaabxaaaz" |
| [z_block.png](III_strings/z_block.png) | Z-блок $[l, r]$ — идея ускорения построения |
| [kmp_prefix.png](III_strings/kmp_prefix.png) | Префикс-функция $\pi$ для $P$="abracadabra" |
| [bm_rules.png](III_strings/bm_rules.png) | Бойер-Мур: правила плохого символа и хорошего суффикса |
| [aho_corasick.png](III_strings/aho_corasick.png) | Ахо-Корасик: бор {he, she, his, hers} + fail-ссылки |

## IV. Суффиксные деревья

| Файл | Описание |
|---|---|
| [suffix_tree_banana.png](IV_suffix/suffix_tree_banana.png) | Суффиксное дерево "banana\$" — классический пример |
| [ukkonen_phases.png](IV_suffix/ukkonen_phases.png) | Алгоритм Укконена: фазы построения, суффиксные ссылки, 3 правила |
| [suffix_array.png](IV_suffix/suffix_array.png) | Суффиксный массив "banana\$": все суффиксы → SA |
| [sa_doubling.png](IV_suffix/sa_doubling.png) | Построение SA методом удвоения: фазы 0, 1, 2 и финал |
| [lcs_suffix_tree.png](IV_suffix/lcs_suffix_tree.png) | LCS двух строк через обобщённое суффиксное дерево |

---

## Технические детали

Все изображения — PNG, 130 DPI, шрифт DejaVu Sans (поддерживает кириллицу).
Сгенерированы скриптами matplotlib. Исходники скриптов: `/tmp/viz_sorts.py`, `/tmp/viz_trees.py`, `/tmp/viz_strings.py`, `/tmp/viz_suffix.py`.

Условные обозначения:
- **зелёные** прямоугольники/круги — листья / финальные состояния / результат;
- **голубые** круги — внутренние вершины / промежуточные узлы;
- **тёмно-серые** круги — корень / служебные узлы;
- **красные** круги — красные вершины в RB-деревьях;
- **жёлтые** — текущая активная позиция / LCS-вершина;
- **синие** надписи — метки рёбер / значения функций;
- **красные пунктирные** стрелки — суффиксные / fail ссылки.
