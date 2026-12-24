	.file	"ex14.c"
	.intel_syntax noprefix
	.text
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC0:
	.string	"%d\n"
	.section	.text.startup,"ax",@progbits
	.p2align 4
	.globl	"main"
	.type	"main", @function
"main":
.LFB22:
	.cfi_startproc
	sub	rsp, 24
	.cfi_def_cfa_offset 32
	lea	rdi, .LC0[rip]
	xor	eax, eax
	mov	DWORD PTR 12[rsp], 10
	mov	DWORD PTR 12[rsp], 20
	mov	DWORD PTR 12[rsp], 30
	mov	DWORD PTR 12[rsp], 40
	mov	esi, DWORD PTR 12[rsp]
	call	"printf"@PLT
	xor	eax, eax
	add	rsp, 24
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE22:
	.size	"main", .-"main"
	.ident	"GCC: (GNU) 16.2.1 20260810"
	.section	.note.GNU-stack,"",@progbits
