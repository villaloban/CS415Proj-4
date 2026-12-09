"""Draws the report graphs from cases.csv and hash_k.csv (made by ./report).

Run:  python3 plot_report.py
Needs matplotlib:  pip3 install --user matplotlib

Saves:
  task1a_vs_1b.png      basic ops per case, 1a vs 1b
  task1c_k.png          basic ops vs space k, vanilla vs bit hash
  task2a_vs_2b.png      basic ops per case, 2a vs 2b      (once greedy data exists)
  task1_vs_task2.png    optimal value and basic ops, DP vs greedy (once greedy data exists)
"""

import csv
import os

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

# Fixed color order, one per method, so a method keeps its color on every graph
COLORS = {
    "1a": "#257de0",       # blue
    "1b": "#f47230",       # orange
    "2a": "#00b894",       # aqua
    "2b": "#f2a600",       # yellow
    "vanilla": "#257de0",
    "bit": "#f47230",
}
TEXT = "#333333"
GRID = "#e0e0e0"


def style(ax, title, xlabel, ylabel):
    ax.set_title(title, color=TEXT, fontsize=13, loc="left")
    ax.set_xlabel(xlabel, color=TEXT)
    ax.set_ylabel(ylabel, color=TEXT)
    ax.grid(axis="y", color=GRID, linewidth=0.8)
    ax.set_axisbelow(True)
    for side in ("top", "right"):
        ax.spines[side].set_visible(False)
    for side in ("left", "bottom"):
        ax.spines[side].set_color("#999999")
    ax.tick_params(colors=TEXT)


def num(s):
    return int(s) if s not in ("", None) else None


def read_csv(path):
    if not os.path.exists(path):
        print(f"{path} not found - run ./report first")
        return []
    with open(path) as f:
        return list(csv.DictReader(f))


def grouped_bars(ax, case_ids, series):
    """series: list of (label, values, color). Bars side by side per case."""
    width = 0.8 / len(series)
    xs = range(len(case_ids))
    for idx, (label, values, color) in enumerate(series):
        offset = (idx - (len(series) - 1) / 2) * width
        ax.bar([x + offset for x in xs], values, width=width * 0.92,
               color=color, label=label, edgecolor="white", linewidth=1)
    ax.set_xticks(list(xs))
    ax.set_xticklabels([str(c) for c in case_ids])


def save(fig, name):
    fig.tight_layout()
    fig.savefig(name, dpi=200)
    plt.close(fig)
    print("saved", name)


def plot_cases(rows):
    case_ids = [num(r["case"]) for r in rows]

    # Task 1a vs 1b
    fig, ax = plt.subplots(figsize=(9, 5))
    grouped_bars(ax, case_ids, [
        ("1a Traditional DP", [num(r["ops_1a"]) for r in rows], COLORS["1a"]),
        ("1b Memory-function DP", [num(r["ops_1b"]) for r in rows], COLORS["1b"]),
    ])
    ax.set_yscale("log")
    style(ax, "Basic operations: 1a vs 1b", "Case ID", "Basic operations (log scale)")
    ax.legend(frameon=False)
    save(fig, "task1a_vs_1b.png")

    if any(r["ops_2a"] == "" for r in rows):
        print("No greedy data yet - skipping the Task 2 graphs")
        return

    # Task 2a vs 2b
    fig, ax = plt.subplots(figsize=(9, 5))
    grouped_bars(ax, case_ids, [
        ("2a Greedy (sort)", [num(r["ops_2a"]) for r in rows], COLORS["2a"]),
        ("2b Greedy (max-heap)", [num(r["ops_2b"]) for r in rows], COLORS["2b"]),
    ])
    style(ax, "Basic operations: 2a vs 2b", "Case ID", "Basic operations")
    ax.legend(frameon=False)
    save(fig, "task2a_vs_2b.png")

    # Task 1 vs Task 2: two separate charts, since value and ops have different scales
    fig, (top, bottom) = plt.subplots(2, 1, figsize=(9, 8))
    # Values differ by orders of magnitude between cases, so show greedy as % of the DP optimum
    def pct(col):
        return [100.0 * num(r[col]) / num(r["value_dp"]) for r in rows]

    grouped_bars(top, case_ids, [
        ("2a Greedy", pct("value_2a"), COLORS["2a"]),
        ("2b Greedy", pct("value_2b"), COLORS["2b"]),
    ])
    top.axhline(100, color="#666666", linewidth=1.5, linestyle="--", label="DP optimum (100%)")
    lowest = min(pct("value_2a") + pct("value_2b"))
    top.set_ylim(max(0, lowest - 10), 102)
    style(top, "Greedy value as a percentage of the DP optimum", "Case ID", "% of optimal value")
    top.legend(frameon=False, ncol=3, loc="upper center", bbox_to_anchor=(0.5, -0.2))

    grouped_bars(bottom, case_ids, [
        ("1a Traditional DP", [num(r["ops_1a"]) for r in rows], COLORS["1a"]),
        ("1b Memory-function DP", [num(r["ops_1b"]) for r in rows], COLORS["1b"]),
        ("2a Greedy", [num(r["ops_2a"]) for r in rows], COLORS["2a"]),
        ("2b Greedy", [num(r["ops_2b"]) for r in rows], COLORS["2b"]),
    ])
    bottom.set_yscale("log")
    style(bottom, "Basic operations", "Case ID", "Basic operations (log scale)")
    bottom.legend(frameon=False, ncol=2)
    save(fig, "task1_vs_task2.png")


def plot_k(rows):
    ks = [num(r["k"]) for r in rows]
    nW = num(rows[0]["nW"])

    fig, ax = plt.subplots(figsize=(9, 5))
    ax.plot(ks, [num(r["ops_vanilla"]) for r in rows], color=COLORS["vanilla"],
            linewidth=2, marker="o", markersize=5, label="Vanilla hash")
    ax.plot(ks, [num(r["ops_bit"]) for r in rows], color=COLORS["bit"],
            linewidth=2, marker="s", markersize=5, label="Bit-concatenation hash")
    ax.set_xscale("log")
    ax.set_yscale("log")
    style(ax, f"1c: basic operations vs space k   (nW = {nW:,})",
          "Space: number of buckets k (log scale)", "Basic operations (log scale)")
    ax.legend(frameon=False)
    save(fig, "task1c_k.png")


if __name__ == "__main__":
    cases = read_csv("cases.csv")
    if cases:
        plot_cases(cases)
    k_rows = read_csv("hash_k.csv")
    if k_rows:
        plot_k(k_rows)
