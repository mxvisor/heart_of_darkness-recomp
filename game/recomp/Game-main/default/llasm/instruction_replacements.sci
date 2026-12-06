; The optimized memcpy/memmove of the C runtime: its jump tables lie between
; the code, and the first entry of two of them overlaps the instruction before
; it (the entry is never used: the code reaches the jump only when the low
; bits are not 0).  SR expresses that table base as `loc_X[N]`, which llasm
; does not take: the base is loaded as the absolute address of its first used
; entry minus its index.
loc_438C0D,7,;jmp dword [eax*4+0x438C20]: the 3-case jump table of the memcpy at loc_438BFC (index 0 is not used here: edi&3 != 0)|mov tmpadr, 0x438C20|shl tmp5, eax, 2|add tmpadr, tmpadr, tmp5|load tmp1, tmpadr, 4|tcall tmp1
loc_438D9D,7,;jmp dword [eax*4+0x438DA8]: the 3-case jump table of the memmove at loc_438D8C (index 0 is not used here: edi&3 != 0)|mov tmpadr, 0x438DA8|shl tmp5, eax, 2|add tmpadr, tmpadr, tmp5|load tmp1, tmpadr, 4|tcall tmp1
loc_426A1F,6,;mov dl, [esi+0x44390F]: a byte of the table at loc_44390C (SR writes the label's displacement as loc_44390C[3])|mov tmpadr, loc_44390C|add tmpadr, tmpadr, esi|add tmpadr, tmpadr, 3|load8z tmp0, tmpadr, 1|and edx, edx, 0xffffff00|or edx, edx, tmp0
loc_42D4CB,6,;mov dl, [edi+0x44390F]: a byte of the table at loc_44390C (SR writes the label's displacement as loc_44390C[3])|mov tmpadr, loc_44390C|add tmpadr, tmpadr, edi|add tmpadr, tmpadr, 3|load8z tmp0, tmpadr, 1|and edx, edx, 0xffffff00|or edx, edx, tmp0
loc_43493F,6,;call dword [loc_451A10]: the shading loop the game writes as code at run time (loc_434820, loc_4348F4) and calls; the same loop in C (Game_ShadeRows of game/WinApi-game-impl.c), the registers it leaves that the caller may see: esi, ecx 0|call Game_ShadeRows esi, ebx, edx, eax, ecx, edi|mov esi, tmp0|mov ecx, 0
