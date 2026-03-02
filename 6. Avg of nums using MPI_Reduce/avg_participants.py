
from mpi4py import MPI
import csv

comm = MPI.COMM_WORLD
rank = comm.Get_rank()
size = comm.Get_size()

file_name = "club_events_2025.csv"

rows = []

if rank == 0:
    with open(file_name, "r") as file:
        reader = csv.reader(file)
        next(reader)
        rows = list(reader)

total_rows = len(rows) if rank == 0 else 0
total_rows = comm.bcast(total_rows, root=0)

base = total_rows // size
rem = total_rows % size

start = rank * base + min(rank, rem)
end = start + base + (1 if rank < rem else 0)

local_rows = rows[start:end] if rank == 0 else None
local_rows = comm.scatter(
    [rows[start:end] for start, end in
     [(i * base + min(i, rem),
       i * base + min(i, rem) + base + (1 if i < rem else 0))
      for i in range(size)]]
    if rank == 0 else None,
    root=0
)

local_sum = 0
local_count = 0

for row in local_rows:
    participants = int(row[3])
    local_sum += participants
    local_count += 1

global_sum = comm.reduce(local_sum, op=MPI.SUM, root=0)
global_count = comm.reduce(local_count, op=MPI.SUM, root=0)

if rank == 0:
    average = global_sum / global_count if global_count != 0 else 0
    print(f"Average number of participants in 2025: {average:.2f}")

