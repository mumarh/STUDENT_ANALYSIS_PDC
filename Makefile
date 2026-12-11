
.RECIPEPREFIX := >

CC = gcc
MPICC = mpicc

CFLAGS = -O2 -Wall -Wextra -std=c11
OMPFLAGS = -fopenmp

COMMON = src/common.c
HEADER = src/common.h

all: gen_students sequential openmp mpi hybrid

gen_students: src/gen_students.c
>$(CC) $(CFLAGS) src/gen_students.c -o gen_students

sequential: src/sequential.c $(COMMON) $(HEADER)
>$(CC) $(CFLAGS) $(OMPFLAGS) src/sequential.c $(COMMON) -o sequential

openmp: src/openmp.c $(COMMON) $(HEADER)
>$(CC) $(CFLAGS) $(OMPFLAGS) src/openmp.c $(COMMON) -o openmp

mpi: src/mpi.c $(COMMON) $(HEADER)
>$(MPICC) $(CFLAGS) src/mpi.c $(COMMON) -o mpi

hybrid: src/hybrid.c $(COMMON) $(HEADER)
>$(MPICC) $(CFLAGS) $(OMPFLAGS) src/hybrid.c $(COMMON) -o hybrid

clean:
>rm -f gen_students sequential openmp mpi hybrid

.PHONY: all clean
