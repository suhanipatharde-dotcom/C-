#include "inventory.h"
#include <stdio.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/*  Internal helpers                                                    */
/* ------------------------------------------------------------------ */

/**
 * Find the file-position of the record whose id matches `id`.
 * Returns the byte offset on success, or -1 if not found.
 */
static long find_record_offset(FILE *fp, int id) {
    Item tmp;
    long pos = 0;
    fseek(fp, 0, SEEK_SET);
    while (fread(&tmp, sizeof(Item), 1, fp) == 1) {
        if (tmp.id == id) {
            return pos;
        }
        pos += (long)sizeof(Item);
    }
    return -1L;
}

/* ------------------------------------------------------------------ */
/*  Public API                                                          */
/* ------------------------------------------------------------------ */

int add_item(const Item *item) {
    if (!item) return 0;

    /* Check for duplicate ID */
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp) {
        long off = find_record_offset(fp, item->id);
        fclose(fp);
        if (off >= 0) return 0; /* ID already exists */
    }

    /* Append new record */
    fp = fopen(DATA_FILE, "ab");
    if (!fp) return 0;
    size_t written = fwrite(item, sizeof(Item), 1, fp);
    fclose(fp);
    return (written == 1) ? 1 : 0;
}

int get_item(int id, Item *out) {
    if (!out) return 0;
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return 0;

    long off = find_record_offset(fp, id);
    if (off < 0) { fclose(fp); return 0; }

    fseek(fp, off, SEEK_SET);
    size_t n = fread(out, sizeof(Item), 1, fp);
    fclose(fp);

    if (n != 1 || out->is_deleted) return 0;
    return 1;
}

int update_item(int id, const Item *updated) {
    if (!updated) return 0;
    FILE *fp = fopen(DATA_FILE, "r+b");
    if (!fp) return 0;

    long off = find_record_offset(fp, id);
    if (off < 0) { fclose(fp); return 0; }

    /* Verify the record isn't deleted */
    Item tmp;
    fseek(fp, off, SEEK_SET);
    if (fread(&tmp, sizeof(Item), 1, fp) != 1 || tmp.is_deleted) {
        fclose(fp);
        return 0;
    }

    /* Write updated record back at same position */
    fseek(fp, off, SEEK_SET);
    size_t n = fwrite(updated, sizeof(Item), 1, fp);
    fclose(fp);
    return (n == 1) ? 1 : 0;
}

int delete_item(int id) {
    FILE *fp = fopen(DATA_FILE, "r+b");
    if (!fp) return 0;

    long off = find_record_offset(fp, id);
    if (off < 0) { fclose(fp); return 0; }

    Item tmp;
    fseek(fp, off, SEEK_SET);
    if (fread(&tmp, sizeof(Item), 1, fp) != 1 || tmp.is_deleted) {
        fclose(fp);
        return 0;
    }

    tmp.is_deleted = 1;
    fseek(fp, off, SEEK_SET);
    size_t n = fwrite(&tmp, sizeof(Item), 1, fp);
    fclose(fp);
    return (n == 1) ? 1 : 0;
}

int list_items(Item *buffer, int max_items) {
    if (!buffer || max_items <= 0) return 0;
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return 0;

    int count = 0;
    Item tmp;
    while (count < max_items && fread(&tmp, sizeof(Item), 1, fp) == 1) {
        if (!tmp.is_deleted) {
            buffer[count++] = tmp;
        }
    }
    fclose(fp);
    return count;
}
