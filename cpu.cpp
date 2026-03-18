#include <cstdio>
#include <cstdlib>
#include <cmath>
#include "cpu.h"
#include "../asm/headers/command.h"
#include "../asm/headers/parser.h"
#include "../asm/headers/types.h"
#include "../asm/headers/file_proc.h"
#include "../Git_progects/stack/headers/stak_oper.h"

#include <string.h>

int get_str_funk(str_comand* command_str, char code, double a, double b);

int executeCALL(CPU *cpu) {
    Stack_push(cpu->stack_return, cpu->instructionPointer + 2);
    cpu->instructionPointer = (int)cpu->codeSegment.instructions[cpu->instructionPointer + 1] - 1;
    return 0;
}

int executeRET(CPU *cpu) {
    if (cpu->stack_return -> size == 0) {
        fprintf(stderr, "Ошибка: стек возврата пуст, возврат невозможен\n");
        return -1;
    }
    
    cpu->instructionPointer = (int)cpu->stack_return->data[cpu->stack_return->size - 1] - 1;
    Stack_pop(cpu->stack_return);
    return 0;
}

int executePush(CPU *cpu) {
    Stack_push(cpu->stack_main, getPushArgument(cpu));
    return 0;
}

int executePop(CPU *cpu) {
    double *address = getPopArgument(cpu);
    if (address == nullptr) {
        Stack_pop(cpu->stack_main);
        return 0;
    }
    *address = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);
    return 0;
}

int executeAdd(CPU *cpu) {
    cpu->registers[S1_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);
    cpu->registers[S2_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);

    Stack_push(cpu->stack_main, cpu->registers[S2_REGISTER_INDEX] + cpu->registers[S1_REGISTER_INDEX]);
    return 0;
}

int executeSub(CPU *cpu) {
    cpu->registers[S1_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);
    cpu->registers[S2_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);

    Stack_push(cpu->stack_main, cpu->registers[S1_REGISTER_INDEX] - cpu->registers[S2_REGISTER_INDEX]);
    return 0;
}

int executeMul(CPU *cpu) {
    cpu->registers[S1_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);
    cpu->registers[S2_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);

    Stack_push(cpu->stack_main, cpu->registers[S1_REGISTER_INDEX] * cpu->registers[S2_REGISTER_INDEX]);
    return 0;
}

int executeDiv(CPU *cpu) {
    cpu->registers[S1_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    cpu->registers[S2_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 2];
    Stack_pop(cpu->stack_main);
    Stack_pop(cpu->stack_main);

    if (cpu->registers[S2_REGISTER_INDEX] == 0) {
        fprintf(stderr, "Division by zero error, %d\n", cpu ->instructionPointer);
        return -1;
    }
    Stack_push(cpu->stack_main, cpu->registers[S1_REGISTER_INDEX] / cpu->registers[S2_REGISTER_INDEX]);
    return 0;
}

int executeSqr(CPU *cpu) {
    cpu->registers[S1_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);

    Stack_push(cpu->stack_main, cpu->registers[S1_REGISTER_INDEX] * cpu->registers[S1_REGISTER_INDEX]);
    return 0;
}

int executeSqrt(CPU *cpu) {
    cpu->registers[S1_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);

    if (cpu->registers[S1_REGISTER_INDEX] < 0) {
        fprintf(stderr, "Square root of negative number\n");
        return -1;
    }
    Stack_push(cpu->stack_main, sqrt(cpu->registers[S1_REGISTER_INDEX]));
    return 0;
}

int executeOut(CPU *cpu) {
    if (cpu->stack_main->size == 0) {
        fprintf(stderr, "Stack is empty\n");
        return -1;
    }
    double value = cpu->stack_main->data[cpu->stack_main->size - 1];
    printf("%lf\n", value);
    return 0;
}

int executeINRAM(CPU *cpu) {
    for (int row = 0; row < 10; ++row) {
        for (int col = 0; col < 10; ++col) {
            int index = row * 10 + col;
            printf("%c", (char) cpu->RAM[index]);
        }
        printf("\n");
    }
    return 0;
}

int executeINCIRC(CPU *cpu) {
    for (int i = 0; i < 100; ++i) {
        cpu->RAM[i] = 0;
    }

    int circle_indices[] = {
        13, 14, 15, 16,
        23 - 1, 26 + 1,
        32 - 1, 37 + 1,
        42 - 1, 47 + 1,
        52 - 1, 57 + 1,
        62 - 1, 67 + 1,
        73 - 1, 76 + 1,
        83, 84, 85, 86
    };

    int num_indices = sizeof(circle_indices) / sizeof(circle_indices[0]);

    for (int i = 0; i < num_indices; ++i) {
        int index = circle_indices[i];
        cpu->RAM[index] = 1;
    }

    return 0;
}

int executeJump(CPU *cpu) {
    cpu->instructionPointer = (int)cpu->codeSegment.instructions[cpu->instructionPointer + 1] - 1;
    return 0;
}

int executeJE(CPU *cpu) {
    cpu->registers[S1_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);
    cpu->registers[S2_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);

    Stack_push(cpu->stack_main, cpu->registers[S2_REGISTER_INDEX]);
    Stack_push(cpu->stack_main, cpu->registers[S1_REGISTER_INDEX]);

    if (cpu->registers[S1_REGISTER_INDEX] == cpu->registers[S2_REGISTER_INDEX]) {
        cpu->instructionPointer = (int)cpu->codeSegment.instructions[cpu->instructionPointer + 1] - 1;
    } else {
        cpu->instructionPointer += 1;
    }
    dumpCPU(*cpu);
    return 0;
}

int executeJNE(CPU *cpu) {
    cpu->registers[S1_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);
    cpu->registers[S2_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);

    Stack_push(cpu->stack_main, cpu->registers[S2_REGISTER_INDEX]);
    Stack_push(cpu->stack_main, cpu->registers[S1_REGISTER_INDEX]);

    if (cpu->registers[S1_REGISTER_INDEX] != cpu->registers[S2_REGISTER_INDEX]) {
        cpu->instructionPointer = (int)cpu->codeSegment.instructions[cpu->instructionPointer + 1] - 1;
    } else {
        cpu->instructionPointer += 1;
    }
    return 0;
}

int executeJA(CPU *cpu) {
    cpu->registers[S1_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);
    cpu->registers[S2_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);

    Stack_push(cpu->stack_main, cpu->registers[S2_REGISTER_INDEX]);
    Stack_push(cpu->stack_main, cpu->registers[S1_REGISTER_INDEX]);

    if (cpu->registers[S1_REGISTER_INDEX] > cpu->registers[S2_REGISTER_INDEX]) {
        cpu->instructionPointer = (int)cpu->codeSegment.instructions[cpu->instructionPointer + 1] - 1;
    } else {
        cpu->instructionPointer += 1;
    }
    return 0;
}

int executeJAE(CPU *cpu) {
    cpu->registers[S1_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);
    cpu->registers[S2_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);

    Stack_push(cpu->stack_main, cpu->registers[S2_REGISTER_INDEX]);
    Stack_push(cpu->stack_main, cpu->registers[S1_REGISTER_INDEX]);
    
    if (cpu->registers[S1_REGISTER_INDEX] >= cpu->registers[S2_REGISTER_INDEX]) {
        cpu->instructionPointer = (int)cpu->codeSegment.instructions[cpu->instructionPointer + 1] - 1;
    } else {
        cpu->instructionPointer += 1;
    }
    return 0;
}

int executeJB(CPU *cpu) {
    cpu->registers[S1_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);
    
    cpu->registers[S2_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);

    Stack_push(cpu->stack_main, cpu->registers[S2_REGISTER_INDEX]);
    Stack_push(cpu->stack_main, cpu->registers[S1_REGISTER_INDEX]);

    if (cpu->registers[S1_REGISTER_INDEX] < cpu->registers[S2_REGISTER_INDEX]) {
        cpu->instructionPointer = (int)cpu->codeSegment.instructions[cpu->instructionPointer + 1] - 1;
    } else {
        cpu->instructionPointer += 1;
    }
    return 0;
}

int executeJBE(CPU *cpu) {
    cpu->registers[S1_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);
    cpu->registers[S2_REGISTER_INDEX] = cpu->stack_main->data[cpu->stack_main->size - 1];
    Stack_pop(cpu->stack_main);

    Stack_push(cpu->stack_main, cpu->registers[S2_REGISTER_INDEX]);
    Stack_push(cpu->stack_main, cpu->registers[S1_REGISTER_INDEX]);

    if (cpu->registers[S1_REGISTER_INDEX] <= cpu->registers[S2_REGISTER_INDEX]) {
        cpu->instructionPointer = (int)cpu->codeSegment.instructions[cpu->instructionPointer + 1] - 1;
    } else {
        cpu->instructionPointer += 1;
    }
    return 0;
}

int executeHalt(CPU *cpu) {
    cpu->instructionPointer = cpu->codeSegment.instructionCount;
    return 0;
}

int readCodeFromFile(FILE *file, CPU *cpu) {
    int fileSize = 0;
    int index = 0;

    char **fileContent = run_write_file(file, &fileSize);
    printing(fileSize, fileContent);

    char commandLengthStr[MAX_COMMAND_LENGTH];
    read_el(fileContent[0], &index, commandLengthStr);

    cpu->codeSegment.instructionCount = atoi(commandLengthStr);
    cpu->codeSegment.instructions = (double *)calloc(cpu->codeSegment.instructionCount, sizeof(double));
    if (cpu->codeSegment.instructions == nullptr) {
        fprintf(stderr, "Failed to allocate memory for code instructions\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < cpu->codeSegment.instructionCount; i++) {
        read_el(fileContent[0], &index, commandLengthStr);
        cpu->codeSegment.instructions[i] = atof(commandLengthStr);
    }

    free(fileContent);

    return 0;
}

double getPushArgument(CPU *cpu) {
    char mask = (int)cpu->codeSegment.instructions[cpu->instructionPointer] & 0b11100000;
    double argumentValue = 0;

    if ((mask & REGISTER) == REGISTER) {
        cpu->instructionPointer += 1;
        argumentValue = cpu->registers[(int)cpu->codeSegment.instructions[cpu->instructionPointer] - 1];

        if ((mask & IMMEDIATE) == IMMEDIATE) {
            cpu->instructionPointer += 1;
            argumentValue += cpu->codeSegment.instructions[cpu->instructionPointer];
        }
    } else if ((mask & IMMEDIATE) == IMMEDIATE) {
        cpu->instructionPointer += 1;
        argumentValue += cpu->codeSegment.instructions[cpu->instructionPointer];
    }

    fprintf(cpu->stack_main->Logfile, "Value for push: %f\n", argumentValue);
    return argumentValue;
}

double *getPopArgument(CPU *cpu) {
    unsigned char mask = (int)cpu->codeSegment.instructions[cpu->instructionPointer] & 0b11100000;
    double *argumentAddress = nullptr;

    if ((mask & MEMORY) == MEMORY) {
        int memoryIndex = 0;

        if ((mask & REGISTER) == REGISTER) {
            cpu->instructionPointer += 1;
            memoryIndex = (int)cpu->registers[(int)cpu->codeSegment.instructions[cpu->instructionPointer] - 1];

            if ((mask & IMMEDIATE) == IMMEDIATE) {
                cpu->instructionPointer += 1;
                memoryIndex += (int)cpu->codeSegment.instructions[cpu->instructionPointer];
            }
        } else if ((mask & IMMEDIATE) == IMMEDIATE) {
            cpu->instructionPointer += 1;
            memoryIndex += (int)cpu->codeSegment.instructions[cpu->instructionPointer];
        }

        argumentAddress = &(cpu->RAM[memoryIndex]);
        return argumentAddress;
    }

    if ((mask & REGISTER) == REGISTER) {
        cpu->instructionPointer += 1;
        argumentAddress = &(cpu->registers[(int)cpu->codeSegment.instructions[cpu->instructionPointer] - 1]);

        if ((mask & IMMEDIATE) == IMMEDIATE) {
            return nullptr;
        }

        return argumentAddress;
    } else {
        return nullptr;
    }
}

int get_str_funk(str_command_v2* command_str, long long code, double a, double b) {
    for (int i = 0; i < HOW_MANY_COMMAND; i++) {
        if ((code & 0b00011111) == array_names_com[i].enum_command) {
            strcpy(command_str->name, array_names_com[i].str_name_command);
            
            if ((code & 0b00100000) == 0b00100000) {
                if ((code & 0b01000000) == 0b01000000) {
                    command_str->first_arg = b;
                    command_str->sec_arg = a;
                } else {
                    command_str->first_arg = a;
                    command_str->sec_arg = 0; // Если второй аргумент не используется
                }
            } else if ((code & 0b01000000) == 0b01000000) {
                command_str->first_arg = a;
                command_str->sec_arg = 0;
            }
        }
    }
    return 0;
}


void dumpCPU(CPU cpu) {
    str_command_v2 command = {};

    fprintf(cpu.stack_main->Logfile, "\n-----------------------------\n");
    fprintf(cpu.stack_main->Logfile, "\nCurrent ip: %d\n", cpu.instructionPointer);

    bool flag = true;
    int i = 0;
    int j = 0;
    while (i < cpu.codeSegment.instructionCount) {
        if (i + 2 < cpu.codeSegment.instructionCount) {
            get_str_funk(&command, cpu.codeSegment.instructions[i], 
                            cpu.codeSegment.instructions[i + 1], 
                            cpu.codeSegment.instructions[i + 2]);
        }
        if (flag == true)
        {
            if (i == cpu.instructionPointer) {
                fprintf(cpu.stack_main->Logfile, "|%lf.%s| ", cpu.codeSegment.instructions[i], command.name);
            } else {
                fprintf(cpu.stack_main->Logfile, "%lf.%s ", cpu.codeSegment.instructions[i], command.name);
            }
        } else {
            if (i == cpu.instructionPointer) {
                fprintf(cpu.stack_main->Logfile, "|%lf| ", cpu.codeSegment.instructions[i]);
            } else {
                fprintf(cpu.stack_main->Logfile, "%lf ", cpu.codeSegment.instructions[i]);
            }
        }

        if (i != j) {
            flag = false; 
        }

        else {
            flag = true;
            if (j + 2 < cpu.codeSegment.instructionCount) {
                j++;
                if (((int)cpu.codeSegment.instructions[j] & 0b00100000) == 0b00100000) j ++;
                if (((int)cpu.codeSegment.instructions[j] & 0b01000000) == 0b01000000) j ++;
            }
        }
        i++;
    }

    fprintf(cpu.stack_main->Logfile, "\n\n");
    fprintf(cpu.stack_main->Logfile, "Ax = %lf, Bx = %lf, Cx = %lf, Dx = %lf, S1 = %lf, S2 = %lf\n",
            cpu.registers[0], cpu.registers[1], cpu.registers[2], cpu.registers[3], cpu.registers[4], cpu.registers[5]);

    Dumper(*cpu.stack_main);
    Dumper(*cpu.stack_return);

    fprintf(cpu.stack_main->Logfile, "\n");

    for (int i = 0; i < 30; i++) {
        fprintf(cpu.stack_main->Logfile, "%lf ", cpu.RAM[i]);
    }

    fprintf(cpu.stack_main->Logfile, "\n-----------------------------\n");
}

int executeZEL(CPU *cpu) {
    // Приведение последнего элемента к целому числу
    cpu->stack_main->data[cpu->stack_main->size - 1] = (int)cpu->stack_main->data[cpu->stack_main->size - 1];
    return 0;
}

int executeMEOW (CPU *cpu) {
    printf("\n");

    cpu->instructionPointer += 1;

    for (int i = 0; i < (int)cpu->registers[(int)cpu->codeSegment.instructions[cpu->instructionPointer] - 1]; i++) {
        printf("MEOW\n");
    }

    return 0;
}

int executeIN (CPU *cpu) {
    double a = 0;

    scanf("%lf", &a);
    Stack_push(cpu->stack_main, a);
    
    return 0;
}

void executeProgram(CPU *cpu) {
    while (cpu->instructionPointer < cpu->codeSegment.instructionCount) {
        dumpCPU(*cpu);

        int commandCode = (int)cpu->codeSegment.instructions[cpu->instructionPointer] & 0b00011111;
        int commandFound = 0;

        for (int i = 0; i < HOW_MANY_COMMAND; i++) {
            if (array_names_com[i].enum_command == commandCode) {
                array_names_com[i].execute(cpu);
                commandFound = 1;
                break;
            }
        }

        if (!commandFound) {
            fprintf(stderr, "Unknown command code: %d\n", commandCode);
        }

        cpu->instructionPointer += 1;
    }

    dumpCPU(*cpu);
}


int factorial (int n)
{
    if (n == 1) return 1;

    return n * factorial (n - 1);
}