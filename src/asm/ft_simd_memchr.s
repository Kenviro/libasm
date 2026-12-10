section .text
	global ft_simd_memchr

ft_simd_memchr:
	cmp rdi, 0
	je .not_found		; check valid ptr

	test rdx, rdx
	jz .not_found

	; recopie l'octet c dans les 16 lanes de xmm0
	movd xmm0, esi
	punpcklbw xmm0, xmm0
	punpcklwd xmm0, xmm0
	pshufd xmm0, xmm0, 0

	; le bloc aligne qui contient s
	mov rax, rdi
	and rax, -16		; rax = debut du bloc aligne
	mov ecx, edi
	and ecx, 15			; ecx = decalage de s dans le bloc (0..15)
	movdqa xmm1, [rax]
	pcmpeqb xmm1, xmm0		; 0xFF dans chaque lane egale a c
	pmovmskb r8d, xmm1	; masque de 16 bits
	mov r9d, 16
	sub r9d, ecx		; r9 = octets utiles dans ce bloc
	shr r8d, cl			; bit 0 du masque = octet s[0]
	cmp r9, rdx
	cmova r9, rdx			; r9 = min(r9, n)
	mov ecx, r9d
	mov r10d, 1
	shl r10d, cl
	dec r10d			; r10 = (1 << r9) - 1
	and r8d, r10d		; ignore les bits au-dela de n
	jz .next_blocks
	mov rax, rdi		; l'indice du masque est relatif a s
	jmp .found

.next_blocks:
	sub rdx, r9			; octets restants a examiner
	jz .not_found
	add rax, 16			; bloc aligne suivant

	; blocs complets de 16 octets
.loop:
	cmp rdx, 16
	jb .tail
	movdqa xmm1, [rax]
	pcmpeqb xmm1, xmm0
	pmovmskb r8d, xmm1
	test r8d, r8d
	jnz .found
	add rax, 16
	sub rdx, 16
	jmp .loop

	; analye les 0 a 15 octets restants
.tail:
	test rdx, rdx		; indispensable : le bloc suivant pourrait
	jz .not_found		; etre dans une page non mappee
	movdqa xmm1, [rax]
	pcmpeqb xmm1, xmm0
	pmovmskb r8d, xmm1
	mov ecx, edx
	mov r10d, 1
	shl r10d, cl
	dec r10d			; masque des rdx octets valides
	and r8d, r10d
	jz .not_found

	; rax = base du bloc, r8d = masque non nul
.found:
	bsf r8d, r8d		; indice du premier bit a 1
	add rax, r8
	ret

.not_found:
	xor eax, eax
	ret
