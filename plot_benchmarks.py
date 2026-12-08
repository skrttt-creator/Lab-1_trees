import csv
import math
import os
import sys
import matplotlib.pyplot as plt


def main():
    csv_path = "benchmark_results.csv"
    if not os.path.exists(csv_path):
        print(f"File not found: {csv_path}")
        sys.exit(1)

    elements = []
    insert_ms = []
    search_ms = []
    remove_ms = []
    heights = []

    with open(csv_path, mode="r", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for row in reader:
            elements.append(int(row["Elements"]))
            insert_ms.append(float(row["Insert_ms"]))
            search_ms.append(float(row["Search_ms"]))
            remove_ms.append(float(row["Remove_ms"]))
            heights.append(int(row["Height"]))

    if not elements:
        print("CSV file is empty.")
        sys.exit(1)

    avl_bound = [1.44 * math.log2(n + 2) for n in elements]
    ideal_log = [math.ceil(math.log2(n + 1)) for n in elements]

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13, 5))

    ax1.plot(elements, insert_ms, marker="o", linewidth=2, label="Insert")
    ax1.plot(elements, search_ms, marker="s", linewidth=2, label="Search")
    ax1.plot(elements, remove_ms, marker="^", linewidth=2, label="Remove")
    ax1.set_title("AVLTree Operations Time (Sorted Input)")
    ax1.set_xlabel("Number of Elements (N)")
    ax1.set_ylabel("Time (ms)")
    ax1.grid(True, linestyle="--", alpha=0.6)
    ax1.legend()

    ax2.plot(elements, heights, marker="o", linewidth=2, label="Measured AVL Height")
    ax2.plot(elements, avl_bound, linestyle="--", linewidth=2, label="1.44 * log2(N + 2)")
    ax2.plot(elements, ideal_log, linestyle=":", linewidth=2, label="ceil(log2(N + 1))")
    ax2.set_title("AVLTree Height vs Theoretical Bounds")
    ax2.set_xlabel("Number of Elements (N)")
    ax2.set_ylabel("Tree Height")
    ax2.grid(True, linestyle="--", alpha=0.6)
    ax2.legend()

    plt.tight_layout()
    output_path = "benchmark_charts.png"
    plt.savefig(output_path, dpi=150)
    print(f"Saved chart to {output_path}")
    plt.show()


if __name__ == "__main__":
    main()