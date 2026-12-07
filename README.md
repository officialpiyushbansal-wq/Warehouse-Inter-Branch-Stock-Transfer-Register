# Warehouse Inter-Branch Stock Transfer Register (Project P35)

A console-based **C++ OOP** project that manages stock transfers between two warehouse branches (**Branch A** and **Branch B**), logs all transfers, and handles invalid inputs using exception handling.

## OOP Concepts Used
* **Friend Function (`transferStock`):** Accesses private stock arrays of both `BranchA` and `BranchB` to transfer items.
* **Static Members (`TransferManager`):** Tracks total transfers, total quantity moved, and the transfer log across the entire program without creating objects.
* **Classes & Objects:** `BranchA`, `BranchB`, `TransferRecord`, and `TransferManager`.
* **Constructors & Array of Objects:** Initializes branch stock and stores up to 50 `TransferRecord` objects in `log[50]`.
* **Exception Handling (`try-throw-catch`):** Validates item codes, quantity limits (max 100), and stock availability.

## Features
* View current stock of **Branch A** and **Branch B** (Item codes `101` to `105`).
* Transfer stock from **Branch A → Branch B** or **Branch B → Branch A**.
* View complete **Transfer Log** and **Transfer Statistics**.
* Prevents invalid transfers (unknown item code, negative/zero quantity, exceeding 100 units, or insufficient stock).

## How to Run
```bash
g++ P35_Warehouse_Stock_Transfer.cpp -o warehouse
./warehouse
```

## Author
**Piyush Bansal** (`25EACCA081`) — B.Tech (CS-AI), Arya College of Engineering Main Campus, Jaipur
