#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <stdbool.h>

#define SIZE 1024

bool is_started = false;
int instruction_count = 0;

typedef struct memory
{
    int registers[6];
    int memory[64];
} memory;
int main()
{
    int fd = open("out.txt", O_TRUNC);
    close(fd);
    char regs[6][3] = {
        {"r0"},
        {"r1"},
        {"r2"},
        {"r3"},
        {"r4"},
        {"r5"}};
    memory memory = {0};
    while (1)
    {
        char command[SIZE] = {0};
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0';
        char **arr = malloc(sizeof(char *) * 5);
        if (arr == NULL)
        {
            perror("malloc failed");
            exit(EXIT_FAILURE);
        }
        arr[0] = strtok(command, " ");
        int i = 1;
        while ((arr[i++] = strtok(NULL, " ")) != NULL)
            ;
        if (strcmp(arr[0], "start") == 0)
        {
            if (is_started)
            {
                printf("Already started\n");
                continue;
            }
            is_started = true;
            printf("Started\n");
            continue;
        }
        else if (strcmp(arr[0], "exit") == 0)
        {
            if (!is_started)
            {
                printf("Exiting...\n");
                free(arr);
                break;
            }
            is_started = false;
            printf("Exiting...\n");
            for (int j = 0; j < 64; ++j)
            {
                memory.memory[j] = 0;
            }
            for (int j = 0; j < 6; ++j)
            {
                memory.registers[j] = 0;
            }
            continue;
        }
        else if (strcmp(arr[0], "add") == 0)
        {
            arr[1][2] = '\0';
            if (!is_started)
            {
                printf("Not started\n");
                continue;
            }
            if (i != 4)
            {
                printf("Invalid number of arguments for ADD\n");
                continue;
            }
            bool first_arguments = false;
            bool second_arguments = false;
            bool flag = false;
            bool is_number = true;
            for (int j = 0; j < 6; j++)
            {
                if (strcmp(arr[1], regs[j]) == 0)
                {
                    first_arguments = true;
                    for (int k = 0; k < 6; k++)
                    {
                        if (strcmp(arr[2], regs[k]) == 0)
                        {
                            memory.registers[j] += memory.registers[k];
                            second_arguments = true;
                            break;
                        }
                    }
                    if (!second_arguments)
                    {
                        for (int i = 0; i < strlen(arr[2]); ++i)
                        {
                            if (arr[2][i] < '0' || arr[2][i] > '9')
                            {
                                is_number = false;
                                break;
                            }
                        }
                        if (is_number)
                        {
                            memory.registers[j] += atoi(arr[2]);
                            break;
                        }
                        else
                        {
                            break;
                        }
                    }
                }
            }
            if (first_arguments && (second_arguments || is_number))
            {
                int fd = open("out.txt", O_APPEND | O_RDWR);
                write(fd, &memory, sizeof(memory));
                close(fd);
                printf("Instruction %d: ADD %s, %s\n", ++instruction_count, arr[1], arr[2]);
                continue;
            }
            printf("Invalid arguments for ADD\n");
            continue;
        }
        else if (strcmp(arr[0], "sub") == 0)
        {
            arr[1][2] = '\0';
            if (!is_started)
            {
                printf("Not started\n");
                continue;
            }
            if (i != 4)
            {
                printf("Invalid number of arguments for ADD\n");
                continue;
            }
            bool first_arguments = false;
            bool second_arguments = false;
            bool flag = false;
            bool is_number = true;
            for (int j = 0; j < 6; j++)
            {
                if (strcmp(arr[1], regs[j]) == 0)
                {
                    first_arguments = true;
                    for (int k = 0; k < 6; k++)
                    {
                        if (strcmp(arr[2], regs[k]) == 0)
                        {
                            memory.registers[j] -= memory.registers[k];
                            second_arguments = true;
                            break;
                        }
                    }
                    if (!second_arguments)
                    {
                        for (int i = 0; i < strlen(arr[2]); ++i)
                        {
                            if (arr[2][i] < '0' || arr[2][i] > '9')
                            {
                                is_number = false;
                                break;
                            }
                        }
                        if (is_number)
                        {
                            memory.registers[j] -= atoi(arr[2]);
                            break;
                        }
                        else
                        {
                            break;
                        }
                    }
                }
            }
            if (first_arguments && (second_arguments || is_number))
            {
                int fd = open("out.txt", O_APPEND | O_RDWR);
                write(fd, &memory, sizeof(memory));
                close(fd);
                printf("Instruction %d: SUB %s, %s\n", ++instruction_count, arr[1], arr[2]);
                continue;
            }
            printf("Invalid arguments for SUB\n");
            continue;
        }
        else if (strcmp(arr[0], "mov") == 0)
        {
            arr[1][2] = '\0';
            if (!is_started)
            {
                printf("Not started\n");
                continue;
            }
            if (i != 4)
            {
                printf("Invalid number of arguments for MOV\n");
                continue;
            }
            bool first_arguments = false;
            bool second_arguments = false;
            bool flag = false;
            bool is_number = true;
            for (int j = 0; j < 6; j++)
            {
                if (strcmp(arr[1], regs[j]) == 0)
                {
                    first_arguments = true;
                    for (int k = 0; k < 6; k++)
                    {
                        if (strcmp(arr[2], regs[k]) == 0)
                        {
                            memory.registers[j] = memory.registers[k];
                            second_arguments = true;
                            break;
                        }
                    }
                    if (!second_arguments)
                    {
                        for (int i = 0; i < strlen(arr[2]); ++i)
                        {
                            if (arr[2][i] < '0' || arr[2][i] > '9')
                            {
                                is_number = false;
                                break;
                            }
                        }
                        if (is_number)
                        {
                            memory.registers[j] = atoi(arr[2]);
                            break;
                        }
                        else
                        {
                            break;
                        }
                    }
                }
            }
            if (first_arguments && (second_arguments || is_number))
            {
                int fd = open("out.txt", O_APPEND | O_RDWR);
                write(fd, &memory, sizeof(memory));
                struct stat ob;
                stat("out.txt", &ob);
                printf("File size: %ld bytes\n", ob.st_size);
                close(fd);
                printf("Instruction %d: MOV %s, %s\n", ++instruction_count, arr[1], arr[2]);
                continue;
            }
            printf("Invalid arguments for MOV\n");
            continue;
        }
        else if (strcmp(arr[0], "layo") == 0)
        {
            if (!is_started)
            {
                printf("Not started\n");
                continue;
            }
            if (i != 2)
            {
                printf("Invalid number of arguments for LAYO\n");
                continue;
            }
            for (int i = 0; i < 6; ++i)
            {
                printf("%s: %d\n", regs[i], memory.registers[i]);
            }
            for (int i = 0; i < 64; ++i)
            {
                printf("%d: %d\n", i, memory.memory[i]);
            }
        }
        else if (strcmp(arr[0], "load") == 0)
        {
            arr[1][2] = '\0';
            if (!is_started)
            {
                printf("Not started\n");
                continue;
            }
            if (i != 4)
            {
                printf("Invalid number of arguments for LOAD\n");
                continue;
            }
            bool is_number = true;
            for (int j = 0; j < strlen(arr[2]); ++j)
            {
                if (arr[2][j] < '0' || arr[2][j] > '9')
                {
                    is_number = false;
                    break;
                }
            }
            if (!is_number)
            {
                printf("Invalid address for LOAD\n");
                continue;
            }
            int num = atoi(arr[2]);
            if (num < 0 || num > 63)
            {
                printf("Invalid address for LOAD\n");
                continue;
            }
            bool first_argument = false;
            for (int j = 0; j < 6; ++j)
            {
                if (strcmp(arr[1], regs[j]) == 0)
                {
                    first_argument = true;
                    memory.memory[num] = memory.registers[j];
                    int fd = open("out.txt", O_APPEND | O_RDWR);
                    write(fd, &memory, sizeof(memory));
                    close(fd);
                    printf("Instruction %d: LOAD %s, %s\n", ++instruction_count, arr[1], arr[2]);
                    break;
                }
            }
            if (!first_argument)
            {
                printf("Invalid register for LOAD\n");
                continue;
            }
        }
        else if (strcmp(arr[0], "store") == 0)
        {
            arr[1][2] = '\0';
            if (!is_started)
            {
                printf("Not started\n");
                continue;
            }
            if (i != 4)
            {
                printf("Invalid number of arguments for STORE\n");
                continue;
            }
            bool is_number = true;
            for (int j = 0; j < strlen(arr[2]); ++j)
            {
                if (arr[2][j] < '0' || arr[2][j] > '9')
                {
                    is_number = false;
                    break;
                }
            }
            if (!is_number)
            {
                printf("Invalid address for STORE\n");
                continue;
            }
            int num = atoi(arr[2]);
            if (num < 0 || num > 63)
            {
                printf("Invalid address for STORE\n");
                continue;
            }
            bool first_argument = false;
            for (int j = 0; j < 6; ++j)
            {
                if (strcmp(arr[1], regs[j]) == 0)
                {
                    first_argument = true;
                    memory.registers[j] = memory.memory[num];
                    int fd = open("out.txt", O_APPEND | O_RDWR);
                    write(fd, &memory, sizeof(memory));
                    close(fd);
                    printf("Instruction %d: STORE %s, %s\n", ++instruction_count, arr[1], arr[2]);
                    break;
                }
            }
            if (!first_argument)
            {
                printf("Invalid register for STORE\n");
                continue;
            }
        }
        else if (strcmp(arr[0], "disk") == 0)
        {
            if (!is_started)
            {
                printf("Not started\n");
                continue;
            }
            if (i != 3)
            {
                printf("Invalid number of arguments for DISK\n");
                continue;
            }
            bool is_number = false;
            for (int j = 0; j < strlen(arr[1]); ++j)
            {
                if (arr[1][j] > '9' || arr[1][j] < '0')
                {
                    is_number = true;
                    break;
                }
            }
            if (is_number)
            {
                printf("Invalid argument for DISK\n");
                continue;
            }
            int num = atoi(arr[1]);
            if (num > instruction_count)
            {
                printf("Instruction number out of range\n");
                continue;
            }
            if (instruction_count == 0)
            {
                printf("no instruction\n");
                continue;
            }
            if (instruction_count - num == 0)
            {
                for (int j = 0; j < 64; ++j)
                {
                    memory.memory[j] = 0;
                }
                for (int j = 0; j < 6; ++j)
                {
                    memory.registers[j] = 0;
                }
                instruction_count = 0;
                printf("Instruction %d: DISK %d\n", instruction_count, num);
                continue;
            }
            num += 1;
            int fd = open("out.txt", O_APPEND | O_RDWR);
            int pos = num * sizeof(memory);
            lseek(fd, -pos, SEEK_END);
            read(fd, &memory, sizeof(memory));
            struct stat st;
            fstat(fd, &st);
            int size = st.st_size;
            num -= 1;
            int tmp = num * sizeof(memory);
            ftruncate(fd, size - tmp);
            close(fd);
            instruction_count -= num;
            printf("Instruction %d: DISK %d\n", instruction_count, num);
        }
        else
        {
            printf("Invalid instruction\n");
            continue;
        }
    }
}
