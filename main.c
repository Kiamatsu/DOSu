#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/utsname.h>
#include <sys/sysinfo.h>
//system info of current system========================================================================================================================");
void SystemInfo(void){
    struct utsname sys;
    struct sysinfo mem;
    char hostname[256];
    char cpu[256] = "Unknown";
    char line[512];
    FILE *fp;
    uname(&sys);
    sysinfo(&mem);
    gethostname(hostname, sizeof(hostname));
    fp = fopen("/proc/cpuinfo", "r");
    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp)) {
            if (strstr(line, "model name") != NULL) {
                char *p = strchr(line, ':');
                if (p != NULL) {
                    snprintf(cpu,sizeof(cpu), "%s", p + 1);
                    cpu[strcspn(cpu, "\n")] = '\0';
                }
                break;
            }
        }
        fclose(fp);
    }
    printf("\033[47;30m");
    printf("\n===|DOSu SYSTEM INFO|===============================================\n");
    printf("\033[0m");
    printf("Hostname       : %s\n", hostname);
    printf("Operating Sys. : %s\n", sys.sysname);
    printf("Kernel         : %s\n", sys.release);
    printf("Architecture   : %s\n", sys.machine);
    printf("Processor      :%s\n", cpu);
    printf("RAM Total      : %.2f GB\n",
           (double)mem.totalram * mem.mem_unit / 1073741824.0);
    printf("RAM Free       : %.2f GB\n",
           (double)mem.freeram * mem.mem_unit / 1073741824.0);
    printf("\033[47;30m");
    printf("====================================================================");
    printf("\033[0m");
return;}
//key press check========================================================================================================================");
int CheckKey(void) {
    struct termios oldt, newt;
    int oldf;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if (ch == EOF) {
        clearerr(stdin);
        return 0;
    }
    return ch;
}
//shutdown ========================================================================================================================");
void Shutdown(void) {
    printf("\033[91m"); // Bright red
    printf("\nShutting down DOSu...");
    sleep(1);
    printf("\nSaving system state...");
    sleep(1);
    printf("\nGoodbye.\n");
    sleep(1);
    printf("\033[0m");
    exit(0);
    return;
}
//help command for the shell ========================================================================================================================");
void ShowHelp(){
    printf("\033[43m\033[30m");
    printf("\n===HELP LIST=========================");
    printf("\nHELP - Show this menu                ");
    printf("\nABOUT - About this system            ");
    printf("\nTIME - Show current time and date    ");
    printf("\nCALC - Execute calculator            ");
    printf("\nCLEAR - Clear Screen                 ");
    printf("\nSHUTDOWN - Shutown the system        ");
    printf("\n=====================================");
    printf("\033[0m");
    return;
}
//about page ========================================================================================================================"
void About(){
    printf("\033[44m");
    printf("|====|DOSU OS - 2.0.28 TLS|========================================|\n");
    printf("|  / _ \\/ __ \\/ __/ / / /   |   Copyright (C) 1997 Sony Corporation|\n");
    printf("| / // / /_/ /\\ \\/ /_/ /    |   All rights reserved.               |\n");
    printf("|/____/\\____/___/\\____/     |   DOSu System Software.              |\n");
    printf("|==========================================|Copyright 1997 JP|=====|");
    printf("\033[0m");
    SystemInfo();
    printf("\n");
    return;
}
//clear the screen ========================================================================================================================
void ClearScreen(){
   system("clear");
    return;
}
//calculator ========================================================================================================================");
void Calculator(){
    float a,b;
    int option;
    while(1){
    printf("\033[92m"); // Bright green
    printf("\nCalculator==================");
    printf("\n 1. Addition");
    printf("\n 2. Subtraction");
    printf("\n 3. Multiplication");
    printf("\n 4. Division");
    printf("\n 5. Power (x^y)");
    printf("\n 6. Square Root (sqrt(x))");
    printf("\n 7. Percentage (x%%)");
    printf("\n 0. Exit");
    printf("\n===========================");
    printf("\033[0m");
    printf("\n");
    printf("\nSelect: ");
    scanf("%i", &option);
//exit==============================
    if(option==0){
        printf("returning");
        printf(".");
        sleep(1);
        printf(".");
        sleep(1);
        printf(".");
        sleep(1);
        break;}
//for sqrt============================
    if(option==6){
        printf("enter a number: ");
        scanf("%f", &a);
        if (a>=0){
            printf("\nRESULT: %f\n", sqrt(a));
        }else{ printf("\ninvalid number!");}
    }else if (option >= 1 && option <= 5) {
        printf("First number: ");
        scanf("%f", &a);
        printf("Second number: ");
        scanf("%f", &b);
        switch (option) {
                case 1:
                    printf("RESULT: %d\n",(int)(a+b));
                    break;
                case 2:
                    printf("RESULT: %d\n",(int)(a-b));
                    break;
                case 3:
                    printf("RESULT: %d\n",(int)(a*b));
                    break;
                case 4:
                    if (b!=0)
                        printf("RESULT: %.2f\n",a/b);
                    else
                        printf("ERROR: Division by zero!\n");
                    break;
                case 5:
                    printf("RESULT: %d\n",(int)pow(a,b));
                    break;
                }
            }else if(option==7) {
                printf("Enter total value: ");
                scanf("%f",&a);
                printf("Enter percentage: ");
                scanf("%f",&b);
                printf("RESULT: %.2f\n", a*b/100);
            }else{printf("\nInvalid option!");}
         }
    return;
}
//clock and date========================================================================================================================");
void clockanddate(void){
    time_t now;
    struct tm *local;
    char date[50],clock[50],input[20];
    printf("Press Q + ENTER to exit.\n");
    while (1){
        now = time(NULL);
        local = localtime(&now);
        strftime(date, sizeof(date), "%d/%m/%Y", local);
        strftime(clock, sizeof(clock), "%H:%M:%S", local);
        printf("\rDATE: %s | TIME: %s   ", date, clock);
        fflush(stdout);
        sleep(1);
        if (CheckKey() == 'q' || CheckKey() == 'Q')
        break;
    }
    printf("\nClock closed.\n");
    return;
}
//the DOS program ========================================================================================================================
int main() {
    char command[30];
    About();
    while(1){
        printf("\nroot@DOSU:~$ ");
        scanf("%29s", command);
        if(strcmp(command,"help")==0){
            ShowHelp();
        }else if(strcmp(command,"about")==0){
            About();
        }else if(strcmp(command,"clear")==0){
            ClearScreen();
        }else if(strcmp(command,"calc")==0){
            Calculator();
        }else if(strcmp(command,"time")==0){
            clockanddate();
        }else if (strcmp(command,"shutdown")==0) {
            Shutdown();
        }else if (strcmp(command,"sysinfo")==0) {
            SystemInfo();
        }else{
            printf("\033[91m"); // Bright red
            printf("Unknown command: %s\n",command);
            printf("\033[0m");
        }
    }
    return 0;
}
