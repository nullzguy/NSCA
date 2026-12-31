#include <stdio.h>

#define KB * (1024)
#define MB * (1048576)
#define GB * (1073741824)

#define MEM_BYTES 1 MB

#define DEBUG true

// Instruction types
enum InstType {
    NAO = (__uint8_t)0, // No argument operation
    OAO, // One arg operation
    TAO, // Two arg operation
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
    LDI,
    // Store. OO.
    STR,
    // LOD. OO.
    LOD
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

// Store in memory
int memStore(__uint64_t addr, __uint8_t bytes, __uint128_t data) {
    if (bytes > 16 || addr + bytes > MEM_BYTES) return 1;
    __uint8_t off = (bytes - 1) << 3;
    for (int i = 0; i < bytes; i++) {
        mem[addr + i] = (__uint8_t)((data >> off) & 0xff);
        off -= 8;
    }

    return 0;
}

// Fetch instruction
int fetchInst(Instruction *inst, FetchedInstruction *fetchedInst) {

    // OPCODE
    __uint8_t off = 122;
    fetchedInst->opcode = (__uint8_t)((inst->data >> off) & 0x3f);

    // INST TYPE
    if (
        fetchedInst->opcode == NOP ||
        fetchedInst->opcode == HLT
    ) {
        fetchedInst->instType = NAO;
        return 0;
    } else {
        fetchedInst->instType = OO;
    }

    // MODE
    if (fetchedInst->instType != OO) {
        off -= 2;
        fetchedInst->mode = (__uint8_t)((inst->data >> off) & 0x3);
    }

    // OPERANDS
    if (fetchedInst->opcode == LDI) {
        off -= 2;
        fetchedInst->mode = (__uint8_t)((inst->data >> off) & 0x3);

        off -= 3;
        fetchedInst->reg1 = (__uint8_t)((inst->data >> off) & 0x7);

        __uint8_t immBits = (0x1 << fetchedInst->mode)<<3;
        off -= immBits;
        fetchedInst->imm = (__uint64_t)((inst->data >> off) & (((__uint128_t)0x1 << immBits) - 1));
    } else if (fetchedInst->opcode == STR) {
        off -= 2;
        fetchedInst->mode = (__uint8_t)((inst->data >> off) & 0x3);

        off -= 3;
        fetchedInst->reg1 = (__uint8_t)((inst->data >> off) & 0x7);

        off -= 3;
        fetchedInst->mem = (__uint8_t)((inst->data >> off) & 0x7);
    } else if (fetchedInst->opcode == LOD) {
        off -= 2;
        fetchedInst->mode = (__uint8_t)((inst->data >> off) & 0x3);

        off -= 3;
        fetchedInst->reg1 = (__uint8_t)((inst->data >> off) & 0x7);

        off -= 3;
        fetchedInst->mem = (__uint8_t)((inst->data >> off) & 0x7);
    }

    if (DEBUG) printf(
        "Fetched instruction 0x%016llx%016llx:\n  Opcode: 0x%x,\n  InstType: %u,\n  Mode: 0b%02b,\n  Imm: %llu,\n  Reg1: 0b%03b,\n  Reg2: 0b%03b,\n  Mem: 0b%03b\n",
        (__uint64_t)(inst->data >> 64),
        (__uint64_t)inst->data,
        fetchedInst->opcode, fetchedInst->instType, fetchedInst->mode,
        (__uint64_t)fetchedInst->imm,
        fetchedInst->reg1,
        fetchedInst->reg2,
        fetchedInst->mem
    );

    return 0;
}

// Run instruction
int runInst(FetchedInstruction *fetchedInst) {
    if (fetchedInst->opcode == NOP) {
        if (DEBUG) printf("No op\n");
        return 0;
    } else if (fetchedInst->opcode == HLT) {
        if (DEBUG) printf("Halting...");
        return 1;
    } else if (fetchedInst->opcode == LDI) {
        __uint8_t immSize = (0x1 << fetchedInst->mode);
        reg[fetchedInst->reg1] = fetchedInst->imm;
        if (DEBUG) printf("Loaded %u-byte immediate %llu to reg 0b%03b\n", immSize, (__uint64_t)fetchedInst->imm, fetchedInst->reg1);
    } else if (fetchedInst->opcode == STR) {
        __uint8_t strBytes = (0x1 << fetchedInst->mode);
        memStore(reg[fetchedInst->mem], strBytes, (__uint128_t)reg[fetchedInst->reg1]);
        if (DEBUG) printf("Stored %u-byte register value %llu to memory address 0b%llu\n", strBytes, reg[fetchedInst->reg1], reg[fetchedInst->mem]);
    }

    return 0;
}

void printAllMemory() {
    printf("Regs:\n");
    for (int i = 0; i < 8; i++) {
        printf("  0b%03b: 0x%llx\n", i, reg[i]);
    }
    printf("Memory (ignoring zero cells):\n");
    for (int i = 0; i < MEM_BYTES; i++) {
        if (mem[i] != 0) printf("  0x%llx: 0x%02x\n", i, mem[i]);
    }
}

int main() {
    printf("\033c");
    Instruction inst1 = {
        (__uint128_t)LDI << 122 |
        (__uint128_t)1 << 120 |
        (__uint128_t)0b101 << 117 |
        (__uint128_t)1488 << 101
    };
    FetchedInstruction fetched1 = {0,0,0,0,0,0,0};
    fetchInst(&inst1, &fetched1);
    if (runInst(&fetched1) != 0) return 1;
    Instruction inst2 = {
        (__uint128_t)STR << 122 |
        (__uint128_t)1 << 120 |
        (__uint128_t)0b101 << 117 |
        (__uint128_t)0b101 << 114
    };
    FetchedInstruction fetched2 = {0,0,0,0,0,0,0};
    fetchInst(&inst2, &fetched2);
    if (runInst(&fetched2) != 0) return 1;
    printAllMemory();

    return 0;
}
