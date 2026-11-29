[org 0x7c00]
[bits 16]

cli
xor ax, ax
mov ds, ax
mov es, ax
mov [boot_drive], dl

; ---------- 0. 디스크에서 커널 읽기 (한 섹터씩) ----------
mov bx, 0x1000      ; 놓을 주소
mov cl, 2           ; 섹터 (1부터 시작)
mov ch, 0           ; 실린더
mov dh, 0           ; 헤드
mov si, 40          ; 읽을 섹터 수 (40개 = 20KB)

read_loop:
    mov ah, 0x02
    mov al, 1           ; 한 번에 1섹터만
    mov dl, [boot_drive]
    int 0x13
    jc disk_error

    add bx, 512         ; 다음 섹터 놓을 자리
    inc cl              ; 다음 섹터
    cmp cl, 19
    jne .next
    mov cl, 1           ; 섹터 1로 되돌리고
    inc dh              ; 헤드 +1
    cmp dh, 2
    jne .next
    mov dh, 0           ; 헤드 0으로 되돌리고
    inc ch              ; 실린더 +1
.next:
    dec si
    jnz read_loop
    
; ---------- 1. A20 ----------
in al, 0x92
or al, 2
out 0x92, al

; ---------- 2. GDT 등록 ----------
lgdt [gdt_descriptor]

; ---------- 3. 32비트 모드 켜기 ----------
mov eax, cr0
or eax, 1
mov cr0, eax

; ---------- 4. 멀리 점프 ----------
jmp 0x08:protected_mode_start

disk_error:
    mov ah, 0x0e
    mov al, 'D'
    int 0x10
    jmp $

boot_drive: db 0

gdt_start:
    dq 0
gdt_code:
    dw 0xFFFF
    dw 0
    db 0
    db 10011010b
    db 11001111b
    db 0
gdt_data:
    dw 0xFFFF
    dw 0
    db 0
    db 10010010b
    db 11001111b
    db 0
gdt_end:
gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

[bits 32]
protected_mode_start:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov esp, 0x90000

    jmp 0x08:0x1000

times 510-($-$$) db 0
dw 0xaa55