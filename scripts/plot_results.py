
import csv
import statistics
from collections import defaultdict
import matplotlib.pyplot as plt

INPUT = "results/timings.csv"
OUTPUT = "graphs"

# Keep process and thread configurations separate
measurements = defaultdict(lambda: {"read": [], "analysis": []})

with open(INPUT, newline="") as file:
    reader = csv.DictReader(file)

    for row in reader:
        key = (
            row["version"],
            row["dataset"],
            int(row["processes"]),
            int(row["threads"])
        )

        measurements[key]["read"].append(float(row["read_seconds"]))
        measurements[key]["analysis"].append(float(row["analysis_seconds"]))

# Calculate median timings
medians = {}

for key, values in measurements.items():
    medians[key] = {
        "read": statistics.median(values["read"]),
        "analysis": statistics.median(values["analysis"])
    }

versions = ["sequential", "openmp", "mpi", "hybrid"]
datasets = ["small", "medium", "large"]
sizes = {"small": 100_000, "medium": 1_000_000, "large": 10_000_000}


def best_config(version, dataset):
    choices = [
        (key, value)
        for key, value in medians.items()
        if key[0] == version and key[1] == dataset
    ]

    if not choices:
        return None

    return min(choices, key=lambda item: item[1]["analysis"])


# 1. Speedup vs workers for large dataset
baseline_result = best_config("sequential", "large")

if baseline_result is None:
    raise RuntimeError("Sequential large benchmark is missing.")

baseline = baseline_result[1]["analysis"]

plt.figure()

for version in ["openmp", "mpi", "hybrid"]:
    points = []

    for key, value in medians.items():
        if key[0] == version and key[1] == "large":
            workers = key[2] * key[3]
            speedup = baseline / value["analysis"]
            points.append((workers, speedup))

    points.sort()

    if points:
        x, y = zip(*points)
        plt.plot(x, y, marker="o", label=version)

plt.plot([1, 8], [1, 8], linestyle="--", label="Ideal speedup")
plt.xlabel("Workers (processes x threads)")
plt.ylabel("Speedup")
plt.title("Speedup vs Workers - Large Dataset")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(f"{OUTPUT}/speedup.png", dpi=200)
plt.close()


# 2. Parallel efficiency
plt.figure()

for version in ["openmp", "mpi", "hybrid"]:
    points = []

    for key, value in medians.items():
        if key[0] == version and key[1] == "large":
            workers = key[2] * key[3]
            speedup = baseline / value["analysis"]
            efficiency = speedup / workers * 100
            points.append((workers, efficiency))

    points.sort()

    if points:
        x, y = zip(*points)
        plt.plot(x, y, marker="o", label=version)

plt.xlabel("Workers (processes x threads)")
plt.ylabel("Efficiency (%)")
plt.title("Parallel Efficiency - Large Dataset")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(f"{OUTPUT}/efficiency.png", dpi=200)
plt.close()


# 3. Analysis time vs dataset size
plt.figure()

for version in versions:
    points = []

    for dataset in datasets:
        result = best_config(version, dataset)

        if result:
            points.append((sizes[dataset], result[1]["analysis"]))

    points.sort()

    if points:
        x, y = zip(*points)
        plt.plot(x, y, marker="o", label=version)

plt.xlabel("Number of Students")
plt.ylabel("Median Analysis Time (seconds)")
plt.title("Analysis Time vs Dataset Size")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(f"{OUTPUT}/analysis_time.png", dpi=200)
plt.close()


# 4. Read time vs analysis time
labels = []
read_times = []
analysis_times = []

for version in versions:
    for dataset in datasets:
        result = best_config(version, dataset)

        if result:
            labels.append(f"{version}\n{dataset}")
            read_times.append(result[1]["read"])
            analysis_times.append(result[1]["analysis"])

x = list(range(len(labels)))

plt.figure(figsize=(12, 6))
plt.bar(x, read_times, label="Read time")
plt.bar(x, analysis_times, bottom=read_times, label="Analysis time")
plt.xticks(x, labels, rotation=45, ha="right")
plt.ylabel("Median Time (seconds)")
plt.title("Read Time vs Analysis Time")
plt.legend()
plt.tight_layout()
plt.savefig(f"{OUTPUT}/read_vs_analysis.png", dpi=200)
plt.close()

print("All four graphs generated successfully.")
