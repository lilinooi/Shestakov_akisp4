        .intel_syntax noprefix
        .global _start

        .data
input:   .long 0xFFFF0000
result:  .long 0
s_in:    .ascii "Input : "
s_res:   .ascii "Result: "
hexdig:  .ascii "0123456789ABCDEF"

        .bss
        .lcomm buf, 45

        .text
_start:
        mov   eax, dword ptr [rip + input]
        xor   edx, edx
        mov   ecx, 32
rev_loop:
        shr   eax, 1
        rcl   edx, 1
        loop  rev_loop
rev_done:
        mov   dword ptr [rip + result], edx

        lea   rsi, [rip + s_in]
        mov   edx, 8
        call  print_str
        mov   edi, dword ptr [rip + input]
        call  print_num

        lea   rsi, [rip + s_res]
        mov   edx, 8
        call  print_str
        mov   edi, dword ptr [rip + result]
        call  print_num

        mov   eax, 60
        xor   edi, edi
        syscall

print_num:
        lea   r8, [rip + buf]
        mov   word ptr [r8], 0x7830

        mov   eax, edi
        lea   r9, [rip + hexdig]
        lea   r11, [r8 + 9]
        mov   r10d, 8
hex_loop:
        mov   edx, eax
        and   edx, 0xF
        mov   dl, byte ptr [r9 + rdx]
        mov   byte ptr [r11], dl
        dec   r11
        shr   eax, 4
        dec   r10d
        jnz   hex_loop

        mov   word ptr [r8 + 10], 0x2020

        mov   eax, edi
        lea   r11, [r8 + 43]
        mov   r10d, 32
bin_loop:
        mov   edx, eax
        and   edx, 1
        add   dl, 0x30
        mov   byte ptr [r11], dl
        dec   r11
        shr   eax, 1
        dec   r10d
        jnz   bin_loop

        mov   byte ptr [r8 + 44], 0x0A
        mov   rsi, r8
        mov   edx, 45
        call  print_str
        ret

print_str:
        mov   eax, 1
        mov   edi, 1
        syscall
        ret

        .section .note.GNU-stack,"",@progbits
