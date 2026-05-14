#include "InventoryManager.h"
#include <algorithm>
#include <cstring>
#include <iomanip>
#include <iostream>

/* ------------------------------------------------------------------ */
/*  Add                                                                 */
/* ------------------------------------------------------------------ */

bool InventoryManager::addItem(int id, const std::string &name,
                               int quantity, float price) {
    Item item;
    item.id = id;
    item.quantity = quantity;
    item.price = price;
    item.is_deleted = 0;

    // Copy name safely
    strncpy(item.name, name.c_str(), MAX_NAME_LEN - 1);
    item.name[MAX_NAME_LEN - 1] = '\0';

    return add_item(&item) == 1;
}

/* ------------------------------------------------------------------ */
/*  View by ID                                                          */
/* ------------------------------------------------------------------ */

bool InventoryManager::viewItem(int id) const {
    Item out;
    if (!get_item(id, &out)) {
        std::cout << "  [!] Item with ID " << id << " not found or deleted.\n";
        return false;
    }
    printHeader();
    printRow(out);
    printSeparator();
    return true;
}

/* ------------------------------------------------------------------ */
/*  Update                                                              */
/* ------------------------------------------------------------------ */

bool InventoryManager::updateItem(int id, const std::string &name,
                                  int quantity, float price) {
    Item updated;
    updated.id = id;
    updated.quantity = quantity;
    updated.price = price;
    updated.is_deleted = 0;
    strncpy(updated.name, name.c_str(), MAX_NAME_LEN - 1);
    updated.name[MAX_NAME_LEN - 1] = '\0';

    return update_item(id, &updated) == 1;
}

/* ------------------------------------------------------------------ */
/*  Delete                                                              */
/* ------------------------------------------------------------------ */

bool InventoryManager::deleteItem(int id) {
    return delete_item(id) == 1;
}

/* ------------------------------------------------------------------ */
/*  List all                                                            */
/* ------------------------------------------------------------------ */

void InventoryManager::listAll(SortBy by) const {
    const int MAX = 1024;
    Item buffer[MAX];
    int n = list_items(buffer, MAX);

    if (n == 0) {
        std::cout << "  (no active items)\n";
        return;
    }

    // Copy into vector for sorting
    std::vector<Item> items(buffer, buffer + n);

    if (by == SortBy::NAME) {
        std::sort(items.begin(), items.end(),
                  [](const Item &a, const Item &b) {
                      return std::string(a.name) < std::string(b.name);
                  });
    } else {
        std::sort(items.begin(), items.end(),
                  [](const Item &a, const Item &b) { return a.id < b.id; });
    }

    printHeader();
    for (const auto &it : items) printRow(it);
    printSeparator();
    std::cout << "  Total: " << n << " item(s)\n";
}

/* ------------------------------------------------------------------ */
/*  Pretty-print helpers                                                */
/* ------------------------------------------------------------------ */

void InventoryManager::printSeparator() const {
    std::cout << "  +" << std::string(6, '-') << "+"
              << std::string(42, '-') << "+"
              << std::string(10, '-') << "+"
              << std::string(12, '-') << "+\n";
}

void InventoryManager::printHeader() const {
    printSeparator();
    std::cout << "  |" << std::left
              << std::setw(6)  << " ID"   << "|"
              << std::setw(42) << " Name" << "|"
              << std::setw(10) << " Qty"  << "|"
              << std::setw(12) << " Price"<< "|\n";
    printSeparator();
}

void InventoryManager::printRow(const Item &item) const {
    std::cout << "  |" << std::left
              << std::setw(6)  << (" " + std::to_string(item.id)) << "|"
              << std::setw(42) << (" " + std::string(item.name))   << "|"
              << std::setw(10) << (" " + std::to_string(item.quantity)) << "|";
    std::cout << std::right << std::setw(10) << std::fixed
              << std::setprecision(2) << item.price << "  |\n";
}
