extern malloc

section .text
	global ft_calloc

ft_calloc:
	mov rax, rdi
	mul rsi			; mul multiply rax with rsi and put a flag if there is an overflow
	jc .overflow	; we check the flag with jc to know if there is an 64 bits overflow
	mov rdi, rax	; the result of mult is stored in rax so we move it in rdi
	push rax		; store the total size
	call malloc wrt ..plt
	pop rdx
	cmp rax, 0		; check if malloc failed
	je .end
	xor rcx, rcx
.loop:
	cmp rcx, rdx	; check the counter
	jae .end		; jump if counter >= size
	mov byte [rax + rcx], 0	; put octet at 0
	inc rcx
	jmp .loop
.overflow:
	mov rax, 0
.end:
	ret
