# **1. MPI_Send() — Blocking Send**

### **Function Prototype**

```c
int MPI_Send(
    const void *buf,
    int count,
    MPI_Datatype datatype,
    int dest,
    int tag,
    MPI_Comm comm
);
```

---

# **MPI_Send() Parameters Explained**

| Parameter    | Meaning                                                   |
| ------------ | --------------------------------------------------------- |
| **buf**      | Pointer to the data to send (send buffer).                |
| **count**    | Number of elements in the buffer to send.                 |
| **datatype** | MPI type of each element (e.g., `MPI_INT`, `MPI_FLOAT`).  |
| **dest**     | Rank of the destination process.                          |
| **tag**      | Message tag (integer label used to distinguish messages). |
| **comm**     | Communicator (usually `MPI_COMM_WORLD`).                  |

### Key Notes

* **Blocking:** MPI_Send waits until the data is safe to modify (not necessarily delivered, only "buffered").
* You cannot reuse `buf` until MPI_Send completes.

---

# **2. MPI_Recv() — Blocking Receive**

### **Function Prototype**

```c
int MPI_Recv(
    void *buf,
    int count,
    MPI_Datatype datatype,
    int source,
    int tag,
    MPI_Comm comm,
    MPI_Status *status
);
```

---

# **MPI_Recv() Parameters Explained**

| Parameter    | Meaning                                                                                     |
| ------------ | ------------------------------------------------------------------------------------------- |
| **buf**      | Pointer to the receive buffer where incoming data will be stored.                           |
| **count**    | Maximum number of elements that can be received.                                            |
| **datatype** | Type of the data to receive. Must match sender.                                             |
| **source**   | Rank of the sender (use `MPI_ANY_SOURCE` to receive from anyone).                           |
| **tag**      | Message tag to match (use `MPI_ANY_TAG` for any tag).                                       |
| **comm**     | Communicator (usually `MPI_COMM_WORLD`).                                                    |
| **status**   | Returns details about the received message (source, tag, size). Can be `MPI_STATUS_IGNORE`. |

---

# **What MPI_Status Contains**

After receiving:

```c
MPI_Status status;
```

Status contains:

* `status.MPI_SOURCE` → actual sending rank
* `status.MPI_TAG` → tag used
* `status._count` → number of received elements (obtained via `MPI_Get_count`)

---

# **Simplest Example — Process 0 sends to Process 1**

```c
#include <stdio.h>
#include <mpi.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (rank == 0) {
        int data = 100;
        MPI_Send(&data, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
        printf("Process 0 sent %d\n", data);
    }
    else if (rank == 1) {
        int data;
        MPI_Recv(&data, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Process 1 received %d\n", data);
    }

    MPI_Finalize();
    return 0;
}
```

---

# **3. Important Notes about MPI_Send/MPI_Recv**

### 1. Matching rules

A receive must match the exact:

* datatype
* tag (unless `MPI_ANY_TAG`)
* source (unless `MPI_ANY_SOURCE`)

### 2. Blocking nature

Both send and receive are **blocking**, meaning:

* MPI_Send returns only when send buffer is safe.
* MPI_Recv returns only when message is received.

### ✔ 3. Deadlock concern

This WILL deadlock:

```c
MPI_Send(..., dest=1)
MPI_Send(..., dest=0)
```

Both are waiting — no one calls recv.

---

# **4. Example with Tags**

```c
MPI_Send(&x, 1, MPI_INT, 1, 99, MPI_COMM_WORLD);
MPI_Recv(&x, 1, MPI_INT, 0, 99, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
```

Messages with tag 99 match only receives with tag 99.

---

# **5. Using MPI_Status to get message info**

```c
MPI_Status status;
MPI_Recv(&data, 100, MPI_INT, 0, MPI_ANY_TAG, MPI_COMM_WORLD, &status);

int actual_count;
MPI_Get_count(&status, MPI_INT, &actual_count);

printf("Received %d elements\n", actual_count);
```

---

# **6. Bidirectional Communication Example**

```c
if (rank == 0) {
    int x = 10, y;
    MPI_Send(&x, 1, MPI_INT, 1, 1, MPI_COMM_WORLD);
    MPI_Recv(&y, 1, MPI_INT, 1, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    printf("Process 0 received %d from 1\n", y);
}
else if (rank == 1) {
    int x = 20, y;
    MPI_Recv(&y, 1, MPI_INT, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    MPI_Send(&x, 1, MPI_INT, 0, 2, MPI_COMM_WORLD);
    printf("Process 1 received %d from 0\n", y);
}
```

✔ No deadlock because each process uses opposite order of send/recv.
