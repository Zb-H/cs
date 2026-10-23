"""Create linear and log-log charts from the timing CSV.

Usage: python plot_results.py [results/timing_results.csv]
Produces two PNG files next to the CSV.
"""

import csv
from pathlib import Path
import sys

import matplotlib.pyplot as plt


CSV_FIELDS = (
    "n",
    "linear sum",
    "linear time (ns)",
    "quadratic sum",
    "quadratic time (ns)",
    "constant sum",
    "constant time (ns)",
)


def read_timings(path):
    with path.open(newline="", encoding="utf-8") as file:
        reader = csv.DictReader(file)
        if reader.fieldnames != list(CSV_FIELDS):
            raise ValueError(f"Unexpected CSV header: {reader.fieldnames}")
        data = list(reader)
    if not data:
        raise ValueError("CSV file contains no data rows")
    return {
        name: [int(row[name]) for row in data]
        for name in ("n", "linear time (ns)", "quadratic time (ns)",
                     "constant time (ns)")
    }


def main():
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("results/timing_results.csv")
    if not path.is_file():
        raise FileNotFoundError(f"CSV file not found: {path}")
    data = read_timings(path)
    n_values = data["n"]
    series = (
        ("O(n) — Linear", data["linear time (ns)"], "#1873AD"),
        ("O(n²) — Quadratic", data["quadratic time (ns)"], "#D97732"),
        ("O(1) — Constant", data["constant time (ns)"], "#248E77"),
    )

    for log_log, file_name in (
        (False, "timing_linear.png"), (True, "timing_loglog.png")
    ):
        fig, ax = plt.subplots(figsize=(9, 5.5))
        for label, times, color in series:
            if log_log:
                # A measured zero (below clock resolution) cannot be
                # plotted on a log scale: clamp only its plotted value.
                plotted = [max(time, 1) for time in times]
                ax.loglog(n_values, plotted, marker="o", markersize=3.5,
                          linewidth=1.6, label=label, color=color)
            else:
                ax.plot(n_values, times, marker="o", markersize=3.5,
                        linewidth=1.6, label=label, color=color)
        ax.set_title("Summation Algorithms: Median of 5 Runs (Debug Build)")
        ax.set_xlabel("Input size n")
        ax.set_ylabel("Elapsed time (nanoseconds)")
        ax.legend(loc="best")
        ax.grid(True, which="both", alpha=0.25)
        fig.tight_layout()
        destination = path.with_name(file_name)
        fig.savefig(destination, dpi=190)
        plt.close(fig)
        print(f"Saved {destination}")


if __name__ == "__main__":
    main()
