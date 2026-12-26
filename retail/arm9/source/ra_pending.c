#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <unistd.h>
#include "ra_pending.h"

#define MAX_PENDING 64
#define HASH_LENGTH 32
#define WARNING_ID 101000001 // server warning sent as an achievement

// Same record as ra_engine/ra_journal.h
#define RA_RECORD_MAGIC 0x4C554152
#define RA_RECORD_SENT 1

typedef struct {
	uint32_t magic;
	uint32_t id;
	uint32_t time;
	uint16_t flags;
	uint16_t checksum;
} ra_record_t;

static char hashes[MAX_PENDING][HASH_LENGTH + 1];

static uint16_t recordChecksum(const ra_record_t* record) {
	const uint8_t* bytes = (const uint8_t*)record;
	uint16_t sum = 0;

	for (uint32_t i = 0; i < offsetof(ra_record_t, checksum); i++) {
		sum = sum * 31 + bytes[i];
	}
	return sum;
}

static bool hasUnsent(const char* path) {
	bool unsent = false;
	ra_record_t record;
	FILE* file = fopen(path,"rb");
	if (file != NULL) {
		while (!unsent 
			&& fread(&record, sizeof(record), 1, file) == 1
			&& record.magic != 0){
			unsent = record.magic == RA_RECORD_MAGIC &&
				record.checksum == recordChecksum(&record) &&
				(record.flags & RA_RECORD_SENT) == 0 &&
				record.id != WARNING_ID;
		}
		fclose(file);
	}
	return unsent;
}

static int readList(const char* path) {
	int count = 0;
	char line[64];
	FILE* file = fopen(path,"rb");
	if (file != NULL) {
		while (count < MAX_PENDING && fgets(line, sizeof(line), file) != NULL) {
			line[strcspn(line, "\r\n")] = '\0';
			if (strlen(line) == HASH_LENGTH
				&& strspn(line, "0123456789abcdef") == HASH_LENGTH) {
				strcpy(hashes[count], line);
				count++;
			}
		}
		fclose(file);
	}
	return count;
}

static void writeList(const char* path, int count) {
	FILE* file = fopen(path,"wb");
	if (file != NULL) {
		for (int i = 0; i < count; i++) {
			fprintf(file, "%s\n", hashes[i]);
		} 
		fclose(file);
	}
}

bool raSyncNeeded(const char* setPath, const char* journalPath) {
	bool needed = access(setPath, F_OK) != 0; // the set is missing
	bool found = false;   // the game is already in the list
	bool changed = false; // the list must be written again
	int kept = 0;
	char listPath[128];
	char path[128];
	const char* name = strrchr(journalPath, '/') + 1;
	int folderLength = name - journalPath;

	snprintf(listPath, sizeof(listPath), "%.*spending.txt", folderLength, journalPath);
	int count = readList(listPath);

    for (int i = 0; i < count; i++) {
        snprintf(path, sizeof(path), "%.*s%.32s.bin", folderLength, journalPath, hashes[i]);
        bool current = strcmp(path, journalPath) == 0;
        bool unsent = hasUnsent(path);

        if (current) {
			found = true;
		}
        if (unsent) {
			needed = true;
		}
        if (current || unsent) {
            memmove(hashes[kept], hashes[i], sizeof(hashes[i]));
            kept++;
		} else {
            changed = true;
		}
	}
    if (!found) {
        if (hasUnsent(journalPath)) {
			needed = true;
		}
        if (kept < MAX_PENDING) {
            memcpy(hashes[kept], name, HASH_LENGTH);
            hashes[kept][HASH_LENGTH] = '\0';
            kept++;
            changed = true;
		}
	}
    if (changed) {
		writeList(listPath, kept);
	}
    return needed;
}