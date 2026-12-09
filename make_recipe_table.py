"""
Draws a knapsack DP table (like the lecture example) for a few recipes.
Prices are rounded UP to whole dollars so the table fits on a slide.

Usage:
  python3 make_recipe_table.py RecipeData/recipes.csv --items 5 --budget 20
Output: recipe_dp_table.png
"""
import argparse
import csv

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, Circle

HEADER = "#9e9e9e"
CELL_A, CELL_B = "#e6e6e6", "#f2f2f2"
PICK = "#cfe3f7"


def load(path, count):
    with open(path, newline="") as f:
        rows = list(csv.DictReader(f))
    rows.sort(key=lambda r: int(r["cost_cents"]))
    items = []
    for r in rows[:count]:
        dollars = -(-int(r["cost_cents"]) // 100)  # round up
        items.append((r["name"], dollars, int(r["value"])))
    return items


def build_table(items, W):
    n = len(items)
    F = [[0] * (W + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        _, w, v = items[i - 1]
        for j in range(1, W + 1):
            F[i][j] = F[i - 1][j]
            if w <= j:
                F[i][j] = max(F[i][j], F[i - 1][j - w] + v)
    # traceback: cells where the item was taken
    taken, j = [], W
    for i in range(n, 0, -1):
        if F[i][j] != F[i - 1][j]:
            taken.append((i, j))
            j -= items[i - 1][1]
    return F, taken


def draw(items, F, taken, W, out):
    n = len(items)
    cw, ch, lw = 0.62, 0.62, 5.6  # cell width, cell height, label column width
    fig_w = lw + (W + 1) * cw + 0.6
    fig_h = (n + 2) * ch + 1.4
    fig, ax = plt.subplots(figsize=(fig_w, fig_h))
    ax.set_xlim(-0.9, lw + (W + 1) * cw + 0.1)
    ax.set_ylim(-(n + 1) * ch - 0.2, ch + 0.9)
    ax.axis("off")
    taken_set = set(taken)

    def box(x, y, w, h, color, text, txtcolor="black", bold=False, size=11):
        ax.add_patch(Rectangle((x, y), w, h, facecolor=color, edgecolor="white", linewidth=2))
        ax.text(x + w / 2, y + h / 2, text, ha="center", va="center", color=txtcolor,
                fontsize=size, fontweight="bold" if bold else "normal")

    # header row
    box(0, 0, lw, ch, HEADER, "")
    for j in range(W + 1):
        box(lw + j * cw, 0, cw, ch, HEADER, str(j), "white", True)
    # body
    for i in range(n + 1):
        y = -(i + 1) * ch
        if i == 0:
            label = "0"
        else:
            name, w, v = items[i - 1]
            label = f"{i} ({w}, {v})  {name}"
        box(0, y, lw, ch, HEADER, label, "white", True, size=10)
        for j in range(W + 1):
            color = PICK if (i, j) in taken_set else (CELL_A if i % 2 else CELL_B)
            box(lw + j * cw, y, cw, ch, color, str(F[i][j]))

    # circle the answer
    cx, cy = lw + W * cw + cw / 2, -(n + 1) * ch + ch / 2
    ax.add_patch(Circle((cx, cy), ch * 0.42, fill=False, edgecolor="black", linewidth=1.6))

    ax.annotate("", xy=(lw + (W + 1) * cw - 0.2, ch + 0.45), xytext=(lw + 0.2, ch + 0.45),
                arrowprops=dict(arrowstyle="<->", lw=1.4))
    ax.text(lw + (W + 1) * cw / 2, ch + 0.45, "  Budget ($)  ", ha="center", va="center",
            fontsize=13, backgroundcolor="white")
    ax.text(-0.5, -(n + 1) * ch / 2, "Recipes (cost $, value)", rotation=90, ha="center",
            va="center", fontsize=13)
    save_note = "Blue cells = recipe bought (traceback).  Value = servings x nutrition score."
    ax.text(0, -(n + 1) * ch - 0.15, save_note, fontsize=9, va="top", color="#555555")

    fig.tight_layout()
    fig.savefig(out, dpi=170)
    plt.close(fig)
    print("wrote", out)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("csv")
    p.add_argument("--items", type=int, default=5, help="cheapest N recipes")
    p.add_argument("--budget", type=int, default=20, help="budget in whole dollars")
    p.add_argument("--out", default="recipe_dp_table.png")
    a = p.parse_args()
    items = load(a.csv, a.items)
    F, taken = build_table(items, a.budget)
    draw(items, F, taken, a.budget, a.out)
    print("optimal value", F[-1][-1], "buy:", [items[i - 1][0] for i, _ in sorted(taken)])


if __name__ == "__main__":
    main()
