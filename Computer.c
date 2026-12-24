#include <stdio.h>

#define KB *1024
#define MB *1048576
#define GB *1073741824

#define MEM_BYTES 1 MB

// Instruction struct
typedef struct {
    __uint128_t data;
} Instruction;

// Fetched instruction struct
typedef struct {
    __uint8_t opcode;
    __uint8_t instType;
    __uint8_t mode;
    __uint8_t reg1;
    __uint8_t reg2;
    __uint8_t mem; // Points to a register which points to a memory address
    __uint64_t imm;
} FetchedInstruction;

// Memory
__uint64_t reg[8];
__uint8_t mem[MEM_BYTES];

int main() {
    return 0;
}
