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
; Frame crop mod: the game draws its picture at 512x384 (the origin in the
; 640x480 frame is computed in the DirectDraw init at loc_437289 as
; ((height-384)/2)*pitch + (width-512)/2 and stored at [0x476B30]; every
; screen draws at that origin).  The pushes of the 640/480 mode before the
; call of loc_436FA0 (the display init at loc_433DC6: 8, then loc_433DCD:
; 480 and loc_433DD2: 640) call Game_DisplayWidth/Game_DisplayHeight
; (game/WinApi-game-impl.c) instead: with the mod on the game asks for the
; 512x384 mode the picture already has, its own computation makes the origin
; (0,0) and the black border is gone in the surface itself.  Frame_Crop of
; heart-of-darkness.cfg (on/off, off by default) or the panel's "Frame crop
; (next start)" turns the mod on; $HOD_FRAME_CROP overrides both.
loc_433DCD,5,;push 0x1e0: the display height, 480 (with the width below)|call Game_DisplayHeight|PUSH tmp0
loc_433DD2,5,;push 0x280: the display width, 640|call Game_DisplayWidth|PUSH tmp0
; The doubling blit of the 256x192 picture into the locked surface
; (loc_437870, called only from the present at loc_4375B4 with the destination
; in edx = surface + origin [0x476B30], the source in ecx, the pitch pushed).
; The game adds a random shake offset to the origin each frame while the shake
; flag [0x4513A4] is set (earthquakes); the black margins of the 640x480 frame
; absorb it, but with the mod on the picture fills the 512x384 surface, so the
; shake writes outside it (before the surface, over the DD object right before
; it -- the crash on the first gameplay screen).  Game_DoubleBlit writes
; exactly as the original blit with the mod off and shifts the picture
; geometrically by the shake components with it on (the uncovered strips stay
; black); the add esp, 4 is the pitch argument the original callee removes
; with ret 4.
loc_4375C6,5,;call loc_437870: the doubling blit of the picture into the locked surface|call Game_DoubleBlit edx, ecx|add esp, esp, 4
; The shake components, captured where they are still separate: at the imul
; of loc_40D3D9 eax holds the y shake offset and esi the x one, just before
; the game folds them into the linear origin [0x476B30].  Game_DoubleBlit
; clips the shifted picture geometrically with the mod on -- from the linear
; origin alone the components cannot be recovered when their signs differ,
; and the original linear stream wraps a shifted row into the next row,
; which only the 640x480 margins hide.
loc_40D3D9,7,;imul eax, [loc_476B28]: the y shake offset in eax, the x shake offset in esi|call Game_SetShake esi, eax|load tmp1, loc_476B28, 4|mul eax, eax, tmp1
