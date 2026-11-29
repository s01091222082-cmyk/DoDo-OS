/*==================DODO OS========================
*This is made by L.Dohyeon
*All code are made with claude and me(almost me)
*Claude : Sonnet 5.5 FREE
*Only keymaps and str_to_int made with claude
*This is FIRST OS BY THIS PEOPLE
*==================================================
*/


#include "kernel.h"

int print(const char *str, int row, int col);
int strcmp2(const char *a, const char *b);
void clear_screen(void);
void outw(unsigned short port, unsigned short value);

const char keymap[128] = {
    // 숫자 줄
    [0x02] = '1', [0x03] = '2', [0x04] = '3', [0x05] = '4', [0x06] = '5',
    [0x07] = '6', [0x08] = '7', [0x09] = '8', [0x0A] = '9', [0x0B] = '0',
    [0x0C] = '-', [0x0D] = '=',

    // 윗줄
    [0x10] = 'q', [0x11] = 'w', [0x12] = 'e', [0x13] = 'r', [0x14] = 't',
    [0x15] = 'y', [0x16] = 'u', [0x17] = 'i', [0x18] = 'o', [0x19] = 'p',
    [0x1A] = '[', [0x1B] = ']',

    // 가운뎃줄
    [0x1E] = 'a', [0x1F] = 's', [0x20] = 'd', [0x21] = 'f', [0x22] = 'g',
    [0x23] = 'h', [0x24] = 'j', [0x25] = 'k', [0x26] = 'l',
    [0x27] = ';', [0x28] = '\'', [0x29] = '`', [0x2B] = '\\',

    // 아랫줄
    [0x2C] = 'z', [0x2D] = 'x', [0x2E] = 'c', [0x2F] = 'v', [0x30] = 'b',
    [0x31] = 'n', [0x32] = 'm',
    [0x33] = ',', [0x34] = '.', [0x35] = '/',

    // 스페이스
    [0x39] = ' ',
};

const char keymap_shift[128] = {
    [0x02] = '!', [0x03] = '@', [0x04] = '#', [0x05] = '$', [0x06] = '%',
    [0x07] = '^', [0x08] = '&', [0x09] = '*', [0x0A] = '(', [0x0B] = ')',
    [0x0C] = '_', [0x0D] = '+',

    [0x10] = 'Q', [0x11] = 'W', [0x12] = 'E', [0x13] = 'R', [0x14] = 'T',
    [0x15] = 'Y', [0x16] = 'U', [0x17] = 'I', [0x18] = 'O', [0x19] = 'P',
    [0x1A] = '{', [0x1B] = '}',

    [0x1E] = 'A', [0x1F] = 'S', [0x20] = 'D', [0x21] = 'F', [0x22] = 'G',
    [0x23] = 'H', [0x24] = 'J', [0x25] = 'K', [0x26] = 'L',
    [0x27] = ':', [0x28] = '"', [0x29] = '~', [0x2B] = '|',

    [0x2C] = 'Z', [0x2D] = 'X', [0x2E] = 'C', [0x2F] = 'V', [0x30] = 'B',
    [0x31] = 'N', [0x32] = 'M',
    [0x33] = '<', [0x34] = '>', [0x35] = '?',

    [0x39] = ' ',
};

unsigned char color = 0x1F;

void kernel_main(void) {
    unsigned char inb(unsigned short port);
    char *video = (char*) 0xb8000;
    const char *str = "Hello\nWorld";
    int col = 0;
    int row = 0;
    char buf[80];   // 글자 80칸짜리 상자
    int len = 0;    // 지금 몇 글자 들어 있는지
    int shift = 0;
    int was_do = 0;
    char file[80];
    file[0] = 0;



    clear_screen();

    print(" ____   ___  ____   ___", 8, 27);
    print("|  _ \\ / _ \\|  _ \\ / _ \\", 9, 27);
    print("| | | | | | | | | | | | |", 10, 27);
    print("| |_| | |_| | |_| | |_| |", 11, 27);
    print("|____/ \\___/|____/ \\___/", 12, 27);
    print("dodo OS v0.1", 14, 34);

    for (volatile int i = 0; i < 1000000000; i++) { }


    clear_screen();
    clear_idt();
    for(int i = 0; i < 32; i++)
        set_idt(i, (unsigned int) cpu_error);

    load_idt();

    col = print(">", row, col);

    while (1)
    {
    if (inb(0x64) & 1)              // 알림판(상태) 포트 번호는?
        {
            unsigned char sc = inb(0x60);   // 내용물(데이터) 포트 번호는?

            if (sc == 0x1C) // Enter
            {
                buf[len] = 0;
                len = 0;

                if (strcmp2(buf, "do"))
                {
                    /* code */
                    was_do = 1;
                }
                

                if (strcmp2(buf, "h") && was_do == 1) {
                    row++;
                    print("D'oh! You found the easter egg.", row, 0);
                    row += 5;
                    was_do = 0;
                } else {row = run_command(buf, row, file);}
                col = print(">", row, 0);
            }
            else if (sc == 0x0E) // Backspace
            {
                if (len > 0)
                {
                    col--;
                    len--;
                    print(" ", row, col);
                }
                
            }
            
            if (sc == 0x2A || sc == 0x36)          // Shift를 "누름" (왼쪽, 오른쪽 번호)
            {
                shift = 1;
            }
            else if (sc == 0xAA || sc == 0xB6)     // Shift를 "뗌" (왼쪽, 오른쪽 번호)
            {
                shift = 0;
            }

            //입력 print
            char c = 0;
            if (sc < 0x80)
            {
                c = shift ? keymap_shift[sc] : keymap[sc];
            }

            if (c != 0) 
            {
                char s[2] = { c, 0 };
                col = print(s, row, col);
                if (len <= 78) {
                    buf[len] = s[0];
                    len++;
                }
            }
        }
    }
}

unsigned char inb(unsigned short port) {
    unsigned char value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

int print(const char *str, int row, int col) {
    char *video = (char*) 0xb8000;

    for (int i = 0; str[i] != 0; i++)
    {
        if (str[i] == '\n'){
            row++; 
            col = 0;
        }
        else {
            video[(row * 80 + col) * 2] = str[i];
            video[(row * 80 + col) * 2 + 1] = color;
            col++;
        }
        
    }
    return col;
}


void clear_screen(void) {
    char *video = (char*) 0xb8000;

    for (int i = 0; i < 80 * 25; i++)
    {
        //clear
        video[i*2] = ' ';
        video[i*2+1] = color;
    }
   

}

void outw(unsigned short port, unsigned short value) {
    __asm__ volatile ("outw %0, %1" : : "a"(value), "Nd"(port));
}

void outb(unsigned short port, unsigned char value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

void beep_on(unsigned int freq) {
    unsigned int div = 1193180 / freq;
    outb(0x43, 0xB6);
    outb(0x42, div & 0xFF);          // 낮은 바이트
    outb(0x42, (div >> 8) & 0xFF);   // 높은 바이트
    outb(0x61, inb(0x61) | 3);       // 켜기
}

void beep_off(void) {
    outb(0x61, inb(0x61) & 0xFC);    // 끄기
}

void clear_idt(void) {
    char *idt = (char*) 0x20000;
    for (int i = 0; i < 256 * 8; i++) {
        idt[i] = 0;
    }
}



void set_idt(int n, unsigned int handler) {
    struct idt_entry *idt = (struct idt_entry*) 0x20000;
    idt[n].low   = handler & 0xFFFF;
    idt[n].sel   = 0x08;
    idt[n].zero  = 0;
    idt[n].flags = 0x8E;
    idt[n].high  = (handler >> 16) & 0xFFFF;
}

void cpu_error(void) {
    char *video = (char*) 0xb8000;

    for (int i = 0; i < 80 * 25; i++)
    {
        //clear
        video[i*2] = ' ';
        video[i*2+1] = 0x4F;
    }
    color = 0x4F;
    print("ERROR DETECTED", 0, 0);

    while (1) { }
}

void load_idt(void) {
    struct {
        unsigned short limit;
        unsigned int base;
    } __attribute__((packed)) idtr;

    idtr.limit = 256 * 8 - 1;
    idtr.base = 0x20000;
    __asm__ volatile ("lidt %0" : : "m"(idtr));
}