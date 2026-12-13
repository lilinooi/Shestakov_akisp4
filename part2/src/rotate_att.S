        .text
        .global rotate_cw

rotate_cw:
#ifdef _WIN32
        pushq %rdi
        pushq %rsi
        movq  %rcx, %rdi
        movq  %rdx, %rsi
        movq  %r8, %rdx
#endif
        testq %rdx, %rdx
        jz    done

        leaq  0(,%rdx,4), %rax
        leaq  -1(%rdx), %rcx
        imulq %rax, %rcx
        addq  %rcx, %rdi
        movq  %rdx, %r9

col_loop:
        movq  %rdi, %r11
        movq  %rdx, %r10

row_loop:
        movl  (%r11), %ecx
        movl  %ecx, (%rsi)
        addq  $4, %rsi
        subq  %rax, %r11
        decq  %r10
        jnz   row_loop

        addq  $4, %rdi
        decq  %r9
        jnz   col_loop

done:
#ifdef _WIN32
        popq  %rsi
        popq  %rdi
#endif
        ret

#ifndef _WIN32
        .section .note.GNU-stack,"",@progbits
#endif
