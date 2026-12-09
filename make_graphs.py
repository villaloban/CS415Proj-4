"""
Task 3 graph generator for CS415 Project 4 (Knapsack).

Inputs (CSV files, same folder by default):
  results.csv  - one row per test case
      case,ops_1a,ops_1b,ops_1c,ops_2a,ops_2b,value_dp,value_greedy
  k_sweep.csv  - one row per bucket count k tried for Task 1c
      k,ops_vanilla,ops_bitconcat

Outputs (PNG):
  graph_1a_vs_1b.png
  graph_1c_k_sweep.png
  graph_2a_vs_2b.png
  graph_task1_vs_task2.png

Usage:
  python3 make_graphs.py                     # CSVs in current folder
  python3 make_graphs.py --dir data/report   # CSVs somewhere else
  python3 make_graphs.py --dp 1b --greedy 2b # which algorithms for Task 1 vs 2
  python3 make_graphs.py --log               # log-scale y-axis on op-count graphs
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


def column(rows, name, cast=float):
    try:
        return [cast(r[name]) for r in rows]
    except KeyError:
        raise SystemExit(f"Missing column '{name}'. Found: {list(rows[0].keys())}")


def case_labels(rows):
    return [f"p{int(r['case']):02d}" for r in rows]


def grouped_bars(ax, labels, series, log):
    """series: list of (legend_label, values)."""
    count = len(series)
    width = 0.8 / count
    x = range(len(labels))
    for idx, (name, values) in enumerate(series):
        offset = (idx - (count - 1) / 2) * width
        ax.bar([i + offset for i in x], values, width, label=name)
    ax.set_xticks(list(x))
    ax.set_xticklabels(labels)
    ax.set_xlabel("Case ID")
    ax.set_ylabel("Number of basic operations")
    if log:
        ax.set_yscale("log")
    ax.grid(axis="y", alpha=0.3)
    ax.legend()


def save(fig, out_dir, name):
    path = os.path.join(out_dir, name)
    fig.tight_layout()
    fig.savefig(path, dpi=150)
    plt.close(fig)
    print("wrote", path)


def graph_compare(rows, out_dir, log, cols, names, title, filename):
    labels = case_labels(rows)
    fig, ax = plt.subplots(figsize=(9, 5))
    grouped_bars(ax, labels, [(n, column(rows, c)) for c, n in zip(cols, names)], log)
    ax.set_title(title)
    save(fig, out_dir, filename)


def graph_k_sweep(rows, out_dir, log):
    rows = sorted(rows, key=lambda r: float(r["k"]))
    k = column(rows, "k")

    def series(col):
        return {kv: float(r[col]) for kv, r in zip(k, rows) if (r.get(col) or "").strip()}

    van = series("ops_vanilla")
    bit = series("ops_bitconcat") if "ops_bitconcat" in rows[0] else {}
    both = sorted(set(van) & set(bit))

    if both:
        fig, (ax, ax_diff) = plt.subplots(2, 1, figsize=(9, 8), sharex=True,
                                          gridspec_kw={"height_ratios": [3, 2]})
    else:
        fig, ax = plt.subplots(figsize=(9, 5))

    # Vanilla: big solid circles, solid line, drawn underneath.
    if van:
        xs = sorted(van)
        ax.plot(xs, [van[x] for x in xs], color="tab:blue", linestyle="-",
                linewidth=2.5, marker="o", markersize=11, label="Vanilla hash", zorder=2)
    # Bit-concat: small hollow squares, dashed line, drawn on top so both show.
    if bit:
        xs = sorted(bit)
        ax.plot(xs, [bit[x] for x in xs], color="tab:orange", linestyle="--",
                linewidth=1.8, marker="s", markersize=6, markerfacecolor="white",
                markeredgewidth=1.8, label="Bit-concatenation hash", zorder=3)

    ax.set_xscale("log")
    if log:
        ax.set_yscale("log")
    ax.set_ylabel("Time: number of basic operations" + (" (log scale)" if log else ""))
    ax.set_title("Task 1c: time vs. space for different k")
    ax.grid(alpha=0.3, which="both" if log else "major")
    ax.legend()

    # Second panel: difference between the two hashes, so small gaps are visible.
    if both:
        diff = [(bit[x] - van[x]) / van[x] * 100 for x in both]
        ax_diff.axhline(0, color="gray", linewidth=1)
        ax_diff.plot(both, diff, color="tab:purple", marker="D", linewidth=1.8)
        ax_diff.set_xscale("log")
        ax_diff.set_ylabel("Bit-concat vs. vanilla\n(% difference in ops)")
        ax_diff.grid(alpha=0.3)
        ax_diff.set_xlabel("Space: number of buckets k (log scale)")
    else:
        ax.set_xlabel("Space: number of buckets k (log scale)")

    save(fig, out_dir, "graph_1c_k_sweep.png")


def graph_task1_vs_task2(rows, out_dir, dp, greedy, log):
    labels = case_labels(rows)
    fig, (ax_ops, ax_val) = plt.subplots(1, 2, figsize=(15, 5.5))

    grouped_bars(ax_ops, labels, [
        (f"Task {dp}", column(rows, f"ops_{dp}")),
        (f"Task {greedy}", column(rows, f"ops_{greedy}")),
    ], log)
    ax_ops.set_title("Basic operations")

    dp_vals = column(rows, "value_dp")
    gr_vals = column(rows, "value_greedy")
    # Always log scale here: values range from tens (p00) to millions (p08).
    grouped_bars(ax_val, labels, [
        ("DP (optimal value)", dp_vals),
        ("Greedy (best value found)", gr_vals),
    ], log=True)
    ax_val.set_ylabel("Knapsack value (log scale)")
    ax_val.set_title("Value found (label = greedy as % of optimal)")
    # Label each greedy bar with its percentage of the DP optimum.
    for idx, (d, g) in enumerate(zip(dp_vals, gr_vals)):
        pct = 100 * g / d if d else 0
        ax_val.annotate(f"{pct:.0f}%", (idx + 0.2, g), textcoords="offset points",
                        xytext=(0, 4), ha="center", fontsize=8)
    ax_val.set_ylim(top=max(dp_vals) * 4)   # headroom for labels and legend

    fig.suptitle(f"Task {dp} vs. Task {greedy}")
    save(fig, out_dir, "graph_task1_vs_task2.png")


def main():
    p = argparse.ArgumentParser(description=__doc__,
                                formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--dir", default=".", help="folder with the CSV files")
    p.add_argument("--out", default=None, help="folder for PNGs (default: --dir)")
    p.add_argument("--dp", default="1b", choices=["1a", "1b", "1c"])
    p.add_argument("--greedy", default="2b", choices=["2a", "2b"])
    p.add_argument("--log", action="store_true", help="log-scale y on op-count graphs")
    args = p.parse_args()
    out_dir = args.out or args.dir
    os.makedirs(out_dir, exist_ok=True)

    results_path = os.path.join(args.dir, "results.csv")
    if os.path.exists(results_path):
        rows = read_csv(results_path)
        graph_compare(rows, out_dir, args.log, ["ops_1a", "ops_1b"],
                      ["1a Traditional DP", "1b Memory-function DP"],
                      "Task 1a vs. 1b: basic operations", "graph_1a_vs_1b.png")
        graph_compare(rows, out_dir, args.log, ["ops_2a", "ops_2b"],
                      ["2a Greedy (sort)", "2b Greedy (heap)"],
                      "Task 2a vs. 2b: basic operations", "graph_2a_vs_2b.png")
        graph_task1_vs_task2(rows, out_dir, args.dp, args.greedy, args.log)
    else:
        print("skipped results.csv graphs (file not found)")

    k_path = os.path.join(args.dir, "k_sweep.csv")
    if os.path.exists(k_path) and len(open(k_path).read().strip().splitlines()) > 1:
        graph_k_sweep(read_csv(k_path), out_dir, args.log)
    else:
        print("skipped k_sweep.csv graph (file missing or empty)")


if __name__ == "__main__":
    main()