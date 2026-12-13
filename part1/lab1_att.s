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
        movl  input(%rip), %eax
        xorl  %edx, %edx
        movl  $32, %ecx
rev_loop:
        shrl  $1, %eax
        rcll  $1, %edx
        loop  rev_loop
rev_done:
        movl  %edx, result(%rip)

        leaq  s_in(%rip), %rsi
        movl  $8, %edx
        call  print_str
        movl  input(%rip), %edi
        call  print_num

        leaq  s_res(%rip), %rsi
        movl  $8, %edx
        call  print_str
        movl  result(%rip), %edi
        call  print_num

        movl  $60, %eax
        xorl  %edi, %edi
        syscall

print_num:
        leaq  buf(%rip), %r8
        movw  $0x7830, (%r8)

        movl  %edi, %eax
        leaq  hexdig(%rip), %r9
        leaq  9(%r8), %r11
        movl  $8, %r10d
hex_loop:
        movl  %eax, %edx
        andl  $0xF, %edx
        movb  (%r9,%rdx), %dl
        movb  %dl, (%r11)
        decq  %r11
        shrl  $4, %eax
        decl  %r10d
        jnz   hex_loop

        movw  $0x2020, 10(%r8)

        movl  %edi, %eax
        leaq  43(%r8), %r11
        movl  $32, %r10d
bin_loop:
        movl  %eax, %edx
        andl  $1, %edx
        addb  $0x30, %dl
        movb  %dl, (%r11)
        decq  %r11
        shrl  $1, %eax
        decl  %r10d
        jnz   bin_loop

        movb  $0x0A, 44(%r8)
        movq  %r8, %rsi
        movl  $45, %edx
        call  print_str
        ret

print_str:
        movl  $1, %eax
        movl  $1, %edi
        syscall
        ret

        .section .note.GNU-stack,"",@progbits
