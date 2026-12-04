BITS 32

mov ebx,0x2
mul ebx
mov DWORD [esi+0x8],eax
mov eax,DWORD [esi+0xc]
mov ebx,0x7428b6
jmp ebx