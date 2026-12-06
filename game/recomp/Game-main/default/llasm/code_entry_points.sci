; the PE entry
loc_439480
; the window procedure, passed to RegisterClassExA (SR sees only the address)
loc_433ED0
; the thread procedure, passed to CreateThread on WM_CREATE
loc_404540
; the loading thread, passed to CreateThread by loc_404540
loc_438780
; the thread procedure, passed to CreateThread by loc_438780
loc_4284E3
; the threads of the menu/game code, passed to CreateThread there
loc_423C30
loc_423C90
; the intro/menu state handler, a function pointer reached by jmp at the end
; of the intro (SR sees only the address)
loc_413B50
; methods of the game's objects: their addresses are stored into the objects (mov [reg+N], loc_X)
; or compared, so SR sees no call to them (found by a scan of the code's operands)
loc_40F5B0
loc_411290
loc_412040
loc_412090
loc_4120C0
loc_412100
loc_413BA0
loc_413BC0
loc_413C20
loc_413DC0
loc_413F60
loc_414150
loc_414340
loc_414400
loc_414430
loc_41F7B0
loc_41F890
loc_41F8C0
loc_41F8F0
loc_41F990
loc_41F9B0
loc_433B30
loc_43C048
loc_43BF70
