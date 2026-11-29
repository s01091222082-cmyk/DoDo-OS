
// kernel.h
#ifndef KERNEL_H
#define KERNEL_H
// kernel.h
int print(const char *str, int row, int col);
int strcmp2(const char *a, const char *b);
int run_command(char *buf, int row, char *file);
void clear_screen(void);
void outw(unsigned short port, unsigned short value);
void outb(unsigned short port, unsigned char value);
void beep_on(unsigned int freq);
void beep_off(void);
int str_to_int(char *s);
#pragma pack(push, 1)
struct idt_entry {
    unsigned short low;
    unsigned short sel;
    unsigned char zero;
    unsigned char flags;
    unsigned short high;
};
#pragma pack(pop)

void set_idt(int n, unsigned int handler);
void cpu_error(void);
void load_idt(void);
void clear_idt(void);
extern unsigned char color;
#endif