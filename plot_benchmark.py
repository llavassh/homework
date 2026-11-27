import csv
import matplotlib.pyplot as plt

with open("benchmark.csv", newline="", encoding="utf-8") as source:
    rows = list(csv.DictReader(source))

for kind, title, time_unit in [
    ("pointer", "Raw pointers vs UnqPtr: execution time", "ns"),
    ("container", "DynamicArray vs Sequence: execution time", "us"),
]:
    data = [row for row in rows if row["type"] == kind]
    counts = [int(row["count"]) for row in data]
    raw_times = [int(row["raw_time"]) for row in data]
    smart_times = [int(row["smart_time"]) for row in data]
    plt.figure()
    plt.plot(counts, raw_times, marker="o", label="Raw / DynamicArray")
    plt.plot(counts, smart_times, marker="o", label="UnqPtr / Sequence")
    plt.xscale("log")
    plt.xlabel("Number of elements")
    plt.ylabel(f"Time ({time_unit})")
    plt.title(title)
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(f"benchmark_time_{kind}.png", dpi=160)
    plt.close()

for kind, title in [
    ("pointer", "Estimated memory: Raw pointers vs UnqPtr"),
    ("container", "Estimated memory: DynamicArray vs Sequence"),
]:
    data = [row for row in rows if row["type"] == kind]
    counts = [int(row["count"]) for row in data]
    raw_mem = [int(row["raw_memory_est_bytes"]) for row in data]
    smart_mem = [int(row["smart_memory_est_bytes"]) for row in data]
    plt.figure()
    plt.plot(counts, raw_mem, marker="o", label="Raw / DynamicArray")
    plt.plot(counts, smart_mem, marker="o", label="UnqPtr / Sequence")
    plt.xscale("log")
    plt.xlabel("Number of elements")
    plt.ylabel("Estimated memory (bytes)")
    plt.title(title)
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(f"benchmark_memory_{kind}.png", dpi=160)
    plt.close()

print("Saved 4 benchmark graphs.")
