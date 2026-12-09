"""
Signature task graph generator (grocery budget recipes).
Same style as make_graphs.py, but the x-axis is the grocery budget.

Input (from ./recipes <recipes.csv> <output.csv>):
  budget,ops_1a,ops_1b,ops_1c,ops_2a,ops_2b,value_dp,value_greedy,leftover_dp,leftover_greedy

Outputs (PNG, named after the CSV):
  graph_<csv>_1a_vs_1b.png
  graph_<csv>_2a_vs_2b.png
  graph_<csv>_task1_vs_task2.png
  graph_<csv>_leftover.png

Usage:
  python3 make_recipe_graphs.py recipe_results.csv
  python3 make_recipe_graphs.py recipe_results.csv recipe_results_100.csv --log
"""

import argparse
import csv
import os

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt


def read_csv(path):
    with open(path, newline="") as f:
        rows = list(csv.DictReader(f))
    if not rows:
        raise SystemExit(f"{path} has no data rows")
    return rows


def column(rows, name):
    return [float(r[name]) for r in rows]


def budget_labels(rows):
    return [f"${int(float(r['budget']))}" for r in rows]


def grouped_bars(ax, labels, series, log, ylabel="Number of basic operations"):
    """series: list of (legend_label, values)."""
    count = len(series)
    width = 0.8 / count
    x = range(len(labels))
    for idx, (name, values) in enumerate(series):
        offset = (idx - (count - 1) / 2) * width
        ax.bar([i + offset for i in x], values, width, label=name)
    ax.set_xticks(list(x))
    ax.set_xticklabels(labels)
    ax.set_xlabel("Grocery budget")
    ax.set_ylabel(ylabel)
    if log:
        ax.set_yscale("log")
    ax.grid(axis="y", alpha=0.3)
    ax.legend()


def save(fig, name):
    fig.tight_layout()
    fig.savefig(name, dpi=150)
    plt.close(fig)
    print("wrote", name)


def graph_compare(rows, stem, log, cols, names, title, suffix):
    fig, ax = plt.subplots(figsize=(11, 5))
    grouped_bars(ax, budget_labels(rows), [(n, column(rows, c)) for c, n in zip(cols, names)], log)
    ax.set_title(f"{title} ({stem})")
    save(fig, f"graph_{stem}_{suffix}.png")


def graph_task1_vs_task2(rows, stem, dp, greedy, log):
    labels = budget_labels(rows)
    fig, (ax_ops, ax_val) = plt.subplots(1, 2, figsize=(17, 5.5))

    grouped_bars(ax_ops, labels, [
        (f"Task {dp}", column(rows, f"ops_{dp}")),
        (f"Task {greedy}", column(rows, f"ops_{greedy}")),
    ], log)
    ax_ops.set_title("Basic operations")

    dp_vals = column(rows, "value_dp")
    gr_vals = column(rows, "value_greedy")
    grouped_bars(ax_val, labels, [
        ("DP (optimal value)", dp_vals),
        ("Greedy (best value found)", gr_vals),
    ], log=False, ylabel="Value (servings x nutrition score)")
    ax_val.set_title("Value found (label = greedy as % of optimal)")
    for idx, (d, g) in enumerate(zip(dp_vals, gr_vals)):
        pct = 100 * g / d if d else 0
        ax_val.annotate(f"{pct:.0f}%", (idx + 0.2, g), textcoords="offset points",
                        xytext=(0, 4), ha="center", fontsize=7)
    ax_val.set_ylim(top=max(dp_vals) * 1.15)

    fig.suptitle(f"Task {dp} vs. Task {greedy} on recipes ({stem})")
    save(fig, f"graph_{stem}_task1_vs_task2.png")


def graph_leftover(rows, stem):
    fig, ax = plt.subplots(figsize=(11, 5))
    grouped_bars(ax, budget_labels(rows), [
        ("DP (optimal)", [v / 100 for v in column(rows, "leftover_dp")]),
        ("Greedy", [v / 100 for v in column(rows, "leftover_greedy")]),
    ], log=False, ylabel="Money left unspent ($)")
    ax.set_title(f"Money left over at checkout ({stem})")
    save(fig, f"graph_{stem}_leftover.png")


def main():
    p = argparse.ArgumentParser(description=__doc__,
                                formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("csvs", nargs="+", help="recipe result CSVs from ./recipes")
    p.add_argument("--dp", default="1b", choices=["1a", "1b", "1c"])
    p.add_argument("--greedy", default="2b", choices=["2a", "2b"])
    p.add_argument("--log", action="store_true", help="log-scale y on op-count graphs")
    args = p.parse_args()

    for path in args.csvs:
        rows = read_csv(path)
        stem = os.path.splitext(os.path.basename(path))[0]
        graph_compare(rows, stem, args.log, ["ops_1a", "ops_1b"],
                      ["1a Traditional DP", "1b Memory-function DP"],
                      "Task 1a vs. 1b: basic operations", "1a_vs_1b")
        graph_compare(rows, stem, args.log, ["ops_2a", "ops_2b"],
                      ["2a Greedy (sort)", "2b Greedy (heap)"],
                      "Task 2a vs. 2b: basic operations", "2a_vs_2b")
        graph_task1_vs_task2(rows, stem, args.dp, args.greedy, args.log)
        graph_leftover(rows, stem)


if __name__ == "__main__":
    main()
