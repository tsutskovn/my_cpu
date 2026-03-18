#ifndef CPU_H
#define CPU_H

#include <cstdio>
#include "../Git_progects/stack/headers/stak_oper.h"

#define MAX_COMMAND_LENGTH 100
#define S1_REGISTER_INDEX 4
#define S2_REGISTER_INDEX 5

struct CodeSegment {
    double *instructions;
    int instructionCount;
};

struct CPU {
    int instructionPointer;
    CodeSegment codeSegment;
    stack *stack_main;
    stack *stack_return;
    double *RAM;
    double *registers;
};

int executeAdd(CPU *cpu);
int executeSub(CPU *cpu);
int executeMul(CPU *cpu);
int executeDiv(CPU *cpu);
int executeSqr(CPU *cpu);
int executeSqrt(CPU *cpu);
int executeOut(CPU *cpu);
int executeINRAM(CPU *cpu);
int executeINCIRC(CPU *cpu);
int executePop(CPU *cpu);
int executePush(CPU *cpu);
int executeJump(CPU *cpu);
int executeJE(CPU *cpu);
int executeJNE(CPU *cpu);
int executeJA(CPU *cpu);
int executeJAE(CPU *cpu);
int executeJB(CPU *cpu);
int executeJBE(CPU *cpu);
int executeHalt(CPU *cpu);
int executeCALL(CPU *cpu);
int executeRET(CPU *cpu);
int executeZEL(CPU *cpu);
int executeMEOW (CPU *cpu);
int executeIN (CPU *cpu);

int readCodeFromFile(FILE *file, CPU *cpu);
void dumpCPU(CPU cpu);
double *getPopArgument(CPU *cpu);
double getPushArgument(CPU *cpu);
void executeProgram(CPU *cpu);

int factorial (int n);

#endif // CPU_H
