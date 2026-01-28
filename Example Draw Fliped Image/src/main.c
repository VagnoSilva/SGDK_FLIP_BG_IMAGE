#include "genesis.h"
#include "gfx.h"
#include "flip_h_bg.h"


int main(bool hardReset){


    PAL_setPalette(PAL0, bga_krillin_vs_screen.palette->data, DMA);

    VDP_drawImageEx(BG_A, &bga_krillin_vs_screen, TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, 1), 0, 0, FALSE, TRUE);

    drawImageFlippedH(BG_A, &bga_krillin_vs_screen , 1, 20, 0, PAL0, 0);





    while(TRUE) { SYS_doVBlankProcess(); }
    return 0;
}
