#include <stdio.h>

#define KB * (1024)
#define MB * (1048576)
#define GB * (1073741824)

#define MEM_BYTES 1 MB

#define DEBUG_MODE true

// Instruction types
enum InstType {
    NAO = (__uint8_t)0, // No argument operation
    OAO, // One arg operation
    TAO, // Two arg operation
    MO, // Memory operation
    OO // Other operation
};

// Opcodes
enum Opcode {
    // No operation, NAO.
    NOP = (__uint8_t)0,
    // Halt, NAO.
    HLT,
    // Load Immediate. OO.
    // (2b size)(1/2/4/8B imm)(3b reg)
    LDI
};

// Instruction struct
typedef struct {
    __uint128_t data;
} Instruction;

// Fetched instruction struct
typedef struct {
    __uint8_t opcode; // 6 bits
    __uint8_t instType;
    __uint8_t mode; // 2 bits
    __uint8_t reg1; // 3 bits
    __uint8_t reg2; // 3 bits
    // Points to a register which points to a memory address
    __uint8_t mem; // 3 bits
    __uint64_t imm; // 64 bits
} FetchedInstruction;

// Memory
__uint64_t reg[8];
__uint8_t mem[MEM_BYTES];

// Fetch instruction
int fetchInst(Instruction *inst, FetchedInstruction *fetchedInst) {
// OPCODE
    __uint8_t off = 122;
    fetchedInst->opcode = (__uint8_t)((inst->data >> off) & 0x3f);

// INST TYPE
    // If instruction has no arguments (NAO)
    if (
        fetchedInst->opcode == NOP ||
        fetchedInst->opcode == HLT
    ) {
        fetchedInst->instType = NAO;
        return 1;
    }

    // If instruction has some other arguments (OO)
    if (
        fetchedInst->opcode == LDI
    ) {
        fetchedInst->instType = OO;
    }

// MODE
    off -= 2;
    fetchedInst->mode = (__uint8_t)((inst->data >> off) & 0x3);

// OPERANDS
    if (fetchedInst->instType == OO) {
        if (fetchedInst->opcode == LDI) {
            __uint8_t immSize = (0x1 << fetchedInst->mode)<<3;
            off -= immSize;
            fetchedInst->imm = (__uint64_t)((inst->data >> off) & (((__uint128_t)0x1 << immSize) - 1));
        }
    }

    return 0;
}

int main() {
    Instruction test = {
        (__uint128_t)LDI << 122 |
        (__uint128_t)2 << 120 |
        (__uint128_t)1488 << 88
    };
    FetchedInstruction result = {-1,-1,-1,-1,-1,-1,-1};
    fetchInst(&test, &result);

    if (DEBUG_MODE) printf(
        "Instruction: 0x%016llx%016llx,\nOpcode: 0x%x,\nInstType: %u,\nMode: 0b%02b,\nImm: %llu",
        (unsigned long long)(test.data >> 64),
        (unsigned long long)test.data,
        result.opcode, result.instType, result.mode,
        (unsigned long long)result.imm
    );

    return 0;
}
