#include <nds.h>
#include <string.h>
#include <sys/stat.h>
#include "ra_chain.h"

// TWiLight Menu++ leaves a small loader in RAM before it starts a program.
// When the program exits, the loader starts BOOT.NDS, or the file chosen here.
#define STUB_ADDRESS 0x02FF4000
#define STUB_END     0x02FFA000

typedef struct {
	u64 signature;   // BOOTSIG
	u32 arm9Reboot;
	u32 arm7Reboot;
	u32* loader;
	u32 loaderSize;
} ra_stub_t;

// Positions in the header of the loader
#define LOADER_CLUSTER   1
#define LOADER_ARG_START 4
#define LOADER_ARG_SIZE  5
#define LOADER_LANGUAGE  12

bool raChainPrepare(const char* program, const char* argument){
	bool ready = false;
    ra_stub_t* stub = (ra_stub_t*)STUB_ADDRESS;
    struct stat st;
    if (stub->signature == BOOTSIG && stat(program, &st) == 0){
        u32* loader = stub->loader;
        u32 program_size = strlen(program) + 1;
        u32 argument_size = strlen(argument) + 1;
        u32 arg_start = (loader[LOADER_ARG_START] + 3) & ~3;
        char* args = (char*)loader + arg_start;
        if (args + program_size + argument_size < (char*)STUB_END) {
            memcpy(args, program, program_size);
            memcpy(args + program_size, argument, argument_size);
            loader[LOADER_CLUSTER]   = st.st_ino;
            loader[LOADER_ARG_START] = arg_start;
            loader[LOADER_ARG_SIZE]  = program_size + argument_size;
            loader[LOADER_LANGUAGE]  = -1;
            stub->loaderSize = (arg_start + program_size + argument_size + 3) & ~3;
            DC_FlushAll();
            ready = true;
        }
    }
    return ready;
}