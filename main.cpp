#include "InventoryManager.h"
#include <iostream>
#include <limits>
#include <string>

/* ------------------------------------------------------------------ */
/*  Input helpers                                                       */
/* ------------------------------------------------------------------ */

static void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int readPositiveInt(const std::string &prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val > 0) { clearInput(); return val; }
        std::cout << "  [!] Must be a positive integer. Try again.\n";
        clearInput();
    }
}

static int readNonNegativeInt(const std::string &prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= 0) { clearInput(); return val; }
        std::cout << "  [!] Must be 0 or greater. Try again.\n";
        clearInput();
    }
}

static float readNonNegativeFloat(const std::string &prompt) {
    float val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= 0.0f) { clearInput(); return val; }
        std::cout << "  [!] Must be 0.00 or greater. Try again.\n";
        clearInput();
    }
}

static std::string readNonEmptyString(const std::string &prompt) {
    std::string val;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, val);
        if (!val.empty()) return val;
        std::cout << "  [!] Name must not be empty. Try again.\n";
    }
}

/* ------------------------------------------------------------------ */
/*  Menu                                                                */
/* ------------------------------------------------------------------ */

static void printMenu() {
    std::cout << "\n  ╔══════════════════════════════════╗\n";
    std::cout <<   "  ║    Hybrid Inventory Manager      ║\n";
    std::cout <<   "  ╠══════════════════════════════════╣\n";
    std::cout <<   "  ║  1. Add Item                     ║\n";
    std::cout <<   "  ║  2. View Item                    ║\n";
    std::cout <<   "  ║  3. Update Item                  ║\n";
    std::cout <<   "  ║  4. Delete Item                  ║\n";
    std::cout <<   "  ║  5. List All Items               ║\n";
    std::cout <<   "  ║  6. Exit                         ║\n";
    std::cout <<   "  ╚══════════════════════════════════╝\n";
    std::cout <<   "  Choice: ";
}

/* ------------------------------------------------------------------ */
/*  main                                                                */
/* ------------------------------------------------------------------ */

int main() {
    InventoryManager mgr;
    int choice;

    std::cout << "\n  === Hybrid Inventory Manager ===\n";

    while (true) {
        printMenu();

        if (!(std::cin >> choice)) { clearInput(); continue; }
        clearInput();

        switch (choice) {
        /* ---- 1. Add ---- */
        case 1: {
            int id       = readPositiveInt("  Item ID (positive): ");
            std::string name = readNonEmptyString("  Name: ");
            int qty      = readNonNegativeInt("  Quantity (>=0): ");
            float price  = readNonNegativeFloat("  Price (>=0): ");

            if (mgr.addItem(id, name, qty, price))
                std::cout << "  [+] Item added successfully.\n";
            else
                std::cout << "  [!] Failed to add item. ID may already exist.\n";
            break;
        }

        /* ---- 2. View ---- */
        case 2: {
            int id = readPositiveInt("  Item ID: ");
            mgr.viewItem(id);
            break;
        }

        /* ---- 3. Update ---- */
        case 3: {
            int id       = readPositiveInt("  Item ID to update: ");
            std::string name = readNonEmptyString("  New Name: ");
            int qty      = readNonNegativeInt("  New Quantity (>=0): ");
            float price  = readNonNegativeFloat("  New Price (>=0): ");

            if (mgr.updateItem(id, name, qty, price))
                std::cout << "  [+] Item updated successfully.\n";
            else
                std::cout << "  [!] Failed to update. Item not found or deleted.\n";
            break;
        }

        /* ---- 4. Delete ---- */
        case 4: {
            int id = readPositiveInt("  Item ID to delete: ");
            if (mgr.deleteItem(id))
                std::cout << "  [+] Item soft-deleted successfully.\n";
            else
                std::cout << "  [!] Failed to delete. Item not found or already deleted.\n";
            break;
        }

        /* ---- 5. List ---- */
        case 5: {
            std::cout << "  Sort by: (1) ID  (2) Name  > ";
            int s;
            if (!(std::cin >> s)) { clearInput(); s = 1; } else clearInput();
            mgr.listAll(s == 2 ? SortBy::NAME : SortBy::ID);
            break;
        }

        /* ---- 6. Exit ---- */
        case 6:
            std::cout << "  Goodbye!\n\n";
            return 0;

        default:
            std::cout << "  [!] Invalid choice. Please enter 1-6.\n";
        }
    }
}
