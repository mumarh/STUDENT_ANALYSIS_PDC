# Parallel and Distributed Student Result Analysis System

**Course:** CS-401 – Parallel and Distributed Computing  
**Instructor:** Dr. Tariq Sadad  
**Language:** C  
**Technologies:** GCC, OpenMP, MPI, Open MPI  
**Group Members:**
- Muhammad Umar Hassan
- Anees Mahmood

---

## 1. Project Overview

This project implements a Student Result Analysis System using four different execution approaches:

1. Sequential Processing
2. OpenMP Parallel Processing
3. MPI Distributed Processing
4. Hybrid MPI + OpenMP Processing

The application analyzes student marks across five subjects and generates statistical results, including averages, pass/fail counts, subject pass rates, highest and lowest marks, and Top 10 students.

## 2. System Requirements

- Ubuntu Linux / WSL2
- GCC Compiler
- GNU Make
- OpenMP
- Open MPI
- Python 3
- Matplotlib

### Check Installed Versions

```bash
gcc --version
mpicc --version
mpirun --version
make --version
python3 --version
```

## 3. Project Directory

```text
SemesterProject/
│
├── src/
│   ├── gen_students.c
│   ├── common.h
│   ├── common.c
│   ├── sequential.c
│   ├── openmp.c
│   ├── mpi.c
│   └── hybrid.c
│
├── data/
│   ├── small.csv
│   ├── medium.csv
│   └── large.csv
│
├── results/
│   └── timings.csv
│
├── graphs/
│   ├── analysis_time.png
│   ├── efficiency.png
│   ├── read_vs_analysis.png
│   └── speedup.png
│
├── scripts/
│   ├── check_correctness.sh
│   ├── run_benchmarks.sh
│   └── plot_results.py
│
├── report/
├── Makefile
└── README.md
```

## 4. Open the Project in Ubuntu (WSL)

```bash
cd ~/SemesterProject
```

## 5. Compile the Project

Clean previous compiled files:

```bash
make clean
```

Compile all four implementations:

```bash
make
```

To check generated executables:

```bash
ls -l gen_students sequential openmp mpi hybrid
```

## 6. Dataset Information

Three datasets are used:

| Dataset | Students |
|---|---:|
| Small | 100,000 |
| Medium | 1,000,000 |
| Large | 10,000,000 |

The datasets are generated using the provided C dataset generator with a fixed seed of 2026.

Generated CSV datasets are excluded from the GitHub repository because they are experimental input files and the large dataset exceeds GitHub's normal file-size limit.

## 7. Run the Four Implementations

The project contains four implementations:

- `sequential` – Sequential version
- `openmp` – OpenMP version
- `mpi` – MPI version
- `hybrid` – Hybrid MPI + OpenMP version

The benchmark script executes these implementations across the available datasets and configurations.

## 8. Correctness Testing

Run the automated correctness testing script:

```bash
bash scripts/check_correctness.sh
```

This script compares the results of the four implementations against the sequential implementation for all three datasets.

Expected result:

```text
Starting correctness testing...

Testing dataset: small
PASS: small

Testing dataset: medium
PASS: medium

Testing dataset: large
PASS: large

All correctness comparisons passed.
```

## 9. Performance Benchmarking

Run the benchmarking script:

```bash
bash scripts/run_benchmarks.sh
```

The script performs five runs for each tested configuration and records the execution measurements.

Benchmark results are saved in:

```text
results/timings.csv
```

The CSV contains:

- Version
- Dataset
- Processes
- Threads
- Run number
- Read time
- Analysis time

## 10. Generate Performance Graphs

Run the Python graph-generation script:

```bash
python3 scripts/plot_results.py
```

The generated graphs are saved in the `graphs/` directory.

The project generates four graphs:

1. Analysis Time
2. Speedup
3. Efficiency
4. Read Time vs Analysis Time

## 11. Check Project Files

View source files:

```bash
ls src/
```

View datasets:

```bash
ls -lh data/
```

View benchmark results:

```bash
ls -lh results/
```

View generated graphs:

```bash
ls -lh graphs/
```

View scripts:

```bash
ls scripts/
```

## 12. GitHub Commands

Initialize Git:

```bash
git init
```

Configure Git identity:

```bash
git config --global user.name "Muhammad Umar Hassan"
git config --global user.email "YOUR_GITHUB_EMAIL"
```

Add project files:

```bash
git add .
```

Create a commit:

```bash
git commit -m "Initial project commit"
```

Set the main branch:

```bash
git branch -M main
```

Connect the GitHub repository:

```bash
git remote add origin https://github.com/mumarh/STUDENT_ANALYSIS_PDC.git
```

Push the project:

```bash
git push -u origin main
```

### If the Remote Already Exists

```bash
git remote -v
```

If necessary, update it:

```bash
git remote set-url origin https://github.com/mumarh/STUDENT_ANALYSIS_PDC.git
```

### Exclude Generated Datasets

Add CSV files to `.gitignore`:

```bash
printf "data/*.csv\n" >> .gitignore
```

Remove tracked datasets from Git's index without deleting local files:

```bash
git rm --cached data/*.csv
```

If a large CSV was already committed, remove it from the Git history before pushing. For example:

```bash
git filter-branch --force --index-filter 'git rm --cached --ignore-unmatch data/small.csv data/medium.csv data/large.csv' --prune-empty -- main
```

Then push the rewritten history:

```bash
git push -u origin main --force
```

**Warning:** Force push replaces the remote branch history. Use it only when you are sure no other collaborator's commits need to be preserved.

## 13. GitHub Repository

Repository:

https://github.com/mumarh/STUDENT_ANALYSIS_PDC

## 14. Conclusion

This project demonstrates the implementation and comparison of sequential, shared-memory parallel, distributed-memory parallel, and hybrid parallel processing techniques. Correctness testing and performance benchmarking are used to evaluate the implementations across different dataset sizes.

The project was developed collaboratively by both group members.