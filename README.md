# Capstone Project: Hybrid Inventory Manager

A console-based inventory manager with a **C data layer** (structs + binary file I/O) and a **C++ UI layer** (classes + STL). Data persists across restarts in `inventory.dat`.

---

## Project Structure

```
.
├── include/
│   ├── inventory.h          # C struct + function declarations
│   └── InventoryManager.h   # C++ class declaration
├── src/
│   ├── inventory.c          # C backend (fread/fwrite/fseek)
│   ├── InventoryManager.cpp # C++ wrapper using STL
│   └── main.cpp             # Menu loop + input validation
├── Makefile
├── CMakeLists.txt
└── README.md
```

---

## Build & Run

### Using Make (recommended)

```bash
make
./inventory_manager
```

### Using CMake

```bash
mkdir build && cd build
cmake ..
make
./inventory_manager
```

### Clean

```bash
make clean          # removes objects, binary, and inventory.dat
```

---

## Features

| # | Feature | Details |
|---|---------|---------|
| 1 | **Add Item** | Stores new item with unique ID; rejects duplicates |
| 2 | **View Item** | Finds and displays a single item by ID |
| 3 | **Update Item** | Overwrites an existing record in-place via `fseek` |
| 4 | **Delete Item** | Soft-delete: sets `is_deleted = 1`, never erased |
| 5 | **List All** | Shows only active items, sortable by ID or Name |
| 6 | **Exit** | Exits; data persists for next run |

---

## Short Test Cases

### Test 1 – Add 3 items, exit, rerun, list still shows them

```
Choice: 1  ID: 1  Name: Widget  Qty: 10  Price: 9.99   → added
Choice: 1  ID: 2  Name: Gadget  Qty: 5   Price: 24.50  → added
Choice: 1  ID: 3  Name: Doohickey  Qty: 2 Price: 4.00  → added
Choice: 6                                               → exit
(restart program)
Choice: 5                                               → all 3 items visible
```

### Test 2 – Update persists after restart

```
Choice: 3  ID: 1  Name: Widget Pro  Qty: 20  Price: 12.99  → updated
Choice: 6                                                   → exit
(restart)
Choice: 2  ID: 1                                           → shows "Widget Pro", qty 20
```

### Test 3 – Deleted item does not appear in list or view

```
Choice: 4  ID: 2         → soft-deleted
Choice: 5                → "Gadget" NOT shown
Choice: 2  ID: 2         → "[!] Item not found or deleted"
```

### Test 4 – Duplicate ID rejected

```
Choice: 1  ID: 1  Name: Duplicate  Qty: 1  Price: 1.00
→ "[!] Failed to add item. ID may already exist."
```

### Test 5 – Invalid input is re-asked (no crash)

```
Choice: 1
  Item ID: -5          → "[!] Must be a positive integer. Try again."
  Item ID: abc         → "[!] Must be a positive integer. Try again."
  Item ID: 10          → proceeds normally
  Quantity: -1         → "[!] Must be 0 or greater. Try again."
```

---

## Design Notes

- **C layer** (`inventory.c`): all file I/O uses `fread`/`fwrite`/`fseek` on a flat binary file of `Item` records. No dynamic memory allocation needed.
- **C++ layer** (`InventoryManager.cpp`): wraps C functions; uses `std::vector` for buffered listing and `std::sort` with lambdas for ordering by ID or name.
- **Linking**: C files compile with `gcc -std=c11`; C++ files with `g++ -std=c++17`; linked by `g++`. The `extern "C"` guards in `inventory.h` prevent name-mangling issues.
