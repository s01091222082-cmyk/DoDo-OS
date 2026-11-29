#include "kernel.h"

int strcmp2(const char *a, const char *b) {
    for (int i = 0; a[i] != '\0' || b[i] != '\0'; i++) {
        if (a[i] != b[i]) {
            return 0;    // 다른 글자 발견! 바로 끝내요
        }
    }
    return 1;            // 끝까지 다 같았어요
}

int run_command(char *buf, int row, char *file) {
    int sp = 0; 
    int i = 0;   

    while (buf[sp] != 0 && buf[sp] != ' ') {  // ① 끝 표시도 아니고 ② 공백도 아닐 동안
        sp++;
    }

    char *arg = buf + sp;                      // 일단 끝 표시를 가리킴

    if (buf[sp] == ' ') {                      // 공백에서 멈췄다면
        buf[sp] = 0;                            // 공백을 0으로 바꿔서 가위질!
        arg = buf + sp + 1;                     // 공백 다음 칸부터가 뒷부분
    }

    if(row >= 23) {
        clear_screen();
        row = 0;
    }



    // 여기서부터는 buf = 명령, arg = 뒷부분
    if (strcmp2(buf, "echo")) {                // 같을 때 참이 되게 조건을 맞춰요
        row++;
        print(arg, row, 0);
        row++;
    } else if(strcmp2(buf, "ver")) {
        row++;
        print("dodo OS v0.1", row, 0);
        row++;
    } else if(strcmp2(buf, "help")) {
        row++;
        print("echo : say the text back of the echo\nver : say version and name of OS\npowerdown : power down your computer\nclear : clear the screen\nsound 'arg' : you con hear 'arg'Hz sound\nmake 'arg' : you make a file(only one) with 'arg'\nshow : show the text of file", row, 0);
        row++;
        row++;
        row++;
        row++;
        row++;
        row++;
        row++;
    }
    else if(strcmp2(buf, "clear")) {
        clear_screen();
        return 0;
    }
    else if(strcmp2(buf, "powerdown")) {
        clear_screen();
        print(" ____   ___  ____   ___", 8, 27);
        print("|  _ \\ / _ \\|  _ \\ / _ \\", 9, 27);
        print("| | | | | | | | | | | | |", 10, 27);
        print("| |_| | |_| | |_| | |_| |", 11, 27);
        print("|____/ \\___/|____/ \\___/", 12, 27);
        print("dodo OS v0.1", 14, 34);
        print("computer is going to sleep", 15, 24);
        for (volatile int i = 0; i < 1000000000; i++) { }
        outw(0x604, 0x2000);    // QEMU
        outw(0x4004, 0x3400);   // VirtualBox
        outw(0xB004, 0x2000);   // 옛날 Bochs/QEMU
    }
    else if(strcmp2(buf, "make")) {
        if (strcmp2(arg, "") && arg[0] == 0)
        {
            /* code */
            row++;
            print("no content", row, 0);
            row++;
        }
        
        for(i = 0; arg[i] != 0 && i < 79; i++) {
            file[i] = arg[i];
        }
        row++;
    }
    else if(strcmp2(buf, "show")) {
        row++;
        print(file, row, 0);
        row++;
    }
    else if(strcmp2(buf, "sound")) {
        row++;
        print("if you did 0, computer will restart", row, 0);
        row++;
        print("loading...", row, 0);
        for (volatile int i = 0; i < 300000000; i++) { }
        row++;
        beep_on(str_to_int(arg));
        for (volatile int i = 0; i < 30000000; i++) { }
        beep_off();
    } else if(strcmp2(buf, "stopsound")) {
        beep_off();
        row++;
    }else if(strcmp2(buf, "crash")) {
        __asm__ volatile ("ud2");
    }
    else if(strcmp2(buf, "color")) {
    int n = str_to_int(arg);
    if (n < 0 || n > 7) {
        row++;
        print("color 0~7", row, 0);
        row++;
    } else {
        color = (n << 4) | 0x0F;
        clear_screen();
        return 0;
    }
}
    else {
        row++;
        print("Unknown command", row, 0);
        row++;
    }

    return row;      // 맨 끝에 새 row를 돌려줘요!
}

int str_to_int(char *s) {
    int num = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        num = num * 10 + (s[i] - '0');
    }
    return num;
}