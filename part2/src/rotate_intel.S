        .intel_syntax noprefix
        .text
        .global rotate_cw

rotate_cw:
#ifdef _WIN32
        push  rdi
        push  rsi
        mov   rdi, rcx
        mov   rsi, rdx
        mov   rdx, r8
#endif
        test  rdx, rdx
        jz    done

        lea   rax, [rdx*4]
        lea   rcx, [rdx - 1]
        imul  rcx, rax
        add   rdi, rcx
        mov   r9, rdx

col_loop:
        mov   r11, rdi
        mov   r10, rdx

row_loop:
        mov   ecx, dword ptr [r11]
        mov   dword ptr [rsi], ecx
        add   rsi, 4
        sub   r11, rax
        dec   r10
        jnz   row_loop

        add   rdi, 4
        dec   r9
        jnz   col_loop

done:
#ifdef _WIN32
        pop   rsi
        pop   rdi
#endif
        ret

#ifndef _WIN32
        .section .note.GNU-stack,"",@progbits
#endif
