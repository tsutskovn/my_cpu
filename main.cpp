#include <cstdio>
#include <cstdlib>
#include "cpu.h"
#include "../asm/headers/types.h"
#include "../asm/headers/file_proc.h"
#include "../Git_progects/stack/headers/stak_oper.h"

int initializeCPU(CPU *cpu);
void cleanupCPU(CPU *cpu);

int main() {
    CPU cpu = {0};

    if (initializeCPU(&cpu) != 0) {
        return EXIT_FAILURE;
    }

    executeProgram(&cpu);

    cleanupCPU(&cpu);

    return 0;
}

int initializeCPU(CPU *cpu) {
    const char *filename = "../asm/objects/comand_code.txt";
    FILE *file = open_file(filename, "r");
    if (file == nullptr) {
        perror("Error opening command code file");
        return -1;
    }

    if (readCodeFromFile(file, cpu) != 0) {
        fclose(file);
        return -1;
    }
    fclose(file);

    FILE *logFile = fopen("../Git_progects/stack/headers/report.txt", "w+");
    if (logFile == nullptr) {
        perror("Error opening logfile");
        return -1;
    }

    stack *stackMainInstance = (stack *)calloc(1, sizeof(stack));
    if (stackMainInstance == nullptr) {
        fprintf(stderr, "Failed to allocate memory for stack_main\n");
        fclose(logFile);
        return -1;
    }
    stackMainInstance->Logfile = logFile;
    if (Stack_ctor(stackMainInstance, "stack_main") != 0) {
        fprintf(stderr, "Failed to construct stack_main\n");
        free(stackMainInstance);
        fclose(logFile);
        return -1;
    }
    cpu->stack_main = stackMainInstance;

    stack *stackReturnInstance = (stack *)calloc(1, sizeof(stack));
    if (stackReturnInstance == nullptr) {
        fprintf(stderr, "Failed to allocate memory for stack_return\n");
        Stack_dtor(stackMainInstance);
        free(stackMainInstance);
        fclose(logFile);
        return -1;
    }
    stackReturnInstance->Logfile = logFile;
    if (Stack_ctor(stackReturnInstance, "stack_return") != 0) {
        fprintf(stderr, "Failed to construct stack_return\n");
        Stack_dtor(stackMainInstance);
        free(stackMainInstance);
        free(stackReturnInstance);
        fclose(logFile);
        return -1;
    }
    cpu->stack_return = stackReturnInstance;

    cpu->registers = (double *)calloc(HOW_MANY_REGISTERS + 2, sizeof(double));
    if (cpu->registers == nullptr) {
        fprintf(stderr, "Failed to allocate memory for registers\n");
        Stack_dtor(stackMainInstance);
        Stack_dtor(stackReturnInstance);
        free(stackMainInstance);
        free(stackReturnInstance);
        fclose(logFile);
        return -1;
    }
    
    cpu->RAM = (double *)calloc(SIZE_OF_RAM, sizeof(double));
    if (cpu->RAM == nullptr) {
        fprintf(stderr, "Failed to allocate RAM\n");
        free(cpu->registers);
        Stack_dtor(stackMainInstance);
        Stack_dtor(stackReturnInstance);
        free(stackMainInstance);
        free(stackReturnInstance);
        fclose(logFile);
        return -1;
    }

    return 0;
}


void cleanupCPU(CPU *cpu) {
    Stack_dtor(cpu->stack_main);
    Stack_dtor(cpu->stack_return);
    fclose(cpu->stack_main->Logfile);
    free(cpu->stack_main);
    free(cpu->stack_return);
    free(cpu->codeSegment.instructions);
    free(cpu->RAM);
    free(cpu->registers);
}
