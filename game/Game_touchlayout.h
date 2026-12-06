/* The on-screen gamepad (see touchgamepad.c): the game's default controls —
 * the arrows steer, Ctrl runs, Alt jumps, Shift fires, D is the special; Enter
 * picks, Esc goes back, Y and N answer its questions.
 *
 * The left thumb steers (the D-pad at the bottom left), the right thumb acts
 * (a block at the bottom right as wide as the D-pad: fire and run below the
 * special and jump); the menus' Esc and Enter are at the top right, Y and N at the
 * top left. */

#define GP_NBUTTONS 12

static GPButton gp_buttons[GP_NBUTTONS] = {
    {0,0,0,0, SDLK_UP,     1, NULL,    GP_LIGHT,  -1},
    {0,0,0,0, SDLK_DOWN,   2, NULL,    GP_LIGHT,  -1},
    {0,0,0,0, SDLK_LEFT,   3, NULL,    GP_LIGHT,  -1},
    {0,0,0,0, SDLK_RIGHT,  4, NULL,    GP_LIGHT,  -1},
    {0,0,0,0, SDLK_LALT,   0, "JUMP",  GP_BLUE,   -1},
    {0,0,0,0, SDLK_LSHIFT, 0, "FIRE",  GP_RED,    -1},
    {0,0,0,0, SDLK_LCTRL,  0, "RUN",   GP_ORANGE, -1},
    {0,0,0,0, SDLK_d,      0, "SP",    GP_ORANGE, -1},
    {0,0,0,0, SDLK_ESCAPE, 0, "ESC",   GP_RED,    -1},
    {0,0,0,0, SDLK_RETURN, 0, "ENTER", GP_GREY,   -1},
    {0,0,0,0, SDLK_y,      0, "Y",     GP_GREY,   -1},
    {0,0,0,0, SDLK_n,      0, "N",     GP_GREY,   -1},
};

static void gp_place(int index, int x, int y, int w, int h)
{
    gp_buttons[index].x = x;
    gp_buttons[index].y = y;
    gp_buttons[index].w = w;
    gp_buttons[index].h = h;
}

static void gp_layout(int W, int H)
{
    /* the game's picture is 4:3, letterboxed: the buttons sit in the black bar
     * beside it, and a screen without a bar (4:3 or narrower) gets them over
     * the picture */
    int bar = (W > H * 4 / 3) ? (W - H * 4 / 3) / 2 : 0;
    int S = bar * 2 / 7;
    int gap, m, small, pw, aw, ah, x, y;

    if (bar == 0) S = H / 7;
    if (S < H / 10) S = H / 10;
    if (S > H / 5) S = H / 5;
    gap = S / 8;
    m = S / 4;
    small = S * 2 / 3;
    pw = 3 * S + 2 * gap;

    /* D-pad: a cross of four cells, centre cell empty, at the bottom left */
    x = m;
    y = H - m - pw;
    gp_place(0, x + S + gap, y, S, S);              /* up */
    gp_place(1, x + S + gap, y + 2 * (S + gap), S, S); /* down */
    gp_place(2, x, y + S + gap, S, S);              /* left */
    gp_place(3, x + 2 * (S + gap), y + S + gap, S, S); /* right */

    /* actions at the bottom right, a block as wide as the D-pad: fire and run
     * (run outermost) tall in the bottom row, the special above fire and jump
     * above run */
    x = W - m - pw;
    aw = (pw - gap) / 2;
    ah = S * 3 / 2;
    y = H - m - ah;
    gp_place(5, x, y, aw, ah);                      /* fire */
    gp_place(6, x + aw + gap, y, aw, ah);           /* run */
    y -= gap + S;
    gp_place(7, x, y, aw, S);                       /* special */
    gp_place(4, x + aw + gap, y, aw, S);            /* jump */

    /* Esc and Enter at the top right */
    gp_place(8, W - m - S, m, S, small);
    gp_place(9, W - m - S, m + small + gap, S, small);

    /* Y and N at the top left */
    gp_place(10, m, m, S, small);
    gp_place(11, m, m + small + gap, S, small);
}