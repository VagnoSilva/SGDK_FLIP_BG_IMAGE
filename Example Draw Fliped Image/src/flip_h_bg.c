#include <genesis.h>
#include "flip_h_bg.h"

/**
 * @brief Desenha uma imagem no plano de fundo (BG_A ou BG_B) com espelhamento horizontal (flip H).
 *
 * Esta função carrega os tiles da imagem na VRAM e depois os desenha invertidos horizontalmente,
 * sem modificar os dados originais da imagem na ROM. Ideal para reutilizar assets sem duplicar
 * tiles na VRAM.
 *
 * @param plan           Plano de fundo de destino (ex: BG_A, BG_B).
 * @param img            Ponteiro para a imagem a ser desenhada (não pode ser NULL).
 * @param baseTileIndex  Índice base na VRAM onde os tiles da imagem serão carregados.
 * @param x              Coordenada X (em tiles) do canto superior esquerdo no plano de fundo.
 * @param y              Coordenada Y (em tiles) do canto superior esquerdo no plano de fundo.
 * @param palette        Número da paleta (PAL0 a PAL3) a ser usada para os tiles.
 * @param priority       Prioridade do plano (0 = normal, 1 = acima dos sprites).
 *
 * @note Suporta imagens com compressão NONE, FAST (APLIB) e BEST (LZ4W).
 * @note O flip é feito lendo os tiles da imagem da direita para a esquerda, linha por linha.
 * @note Usa combinação de reordenação lógica + flag de flip hardware para máxima compatibilidade visual.
 */
void drawImageFlippedH(u16 plan, const Image *img,
                       u16 baseTileIndex, u16 x, u16 y,
                       u16 palette, u16 priority)
{
    // Validação de entrada: evita crash se img ou seus componentes forem NULL
    if (!img || !img->tileset || !img->tilemap) return;

    // 1. Carrega os tiles na VRAM (descompressão automática de tiles pelo SGDK)
    VDP_loadTileSet(img->tileset, baseTileIndex, DMA);

    // 2. Prepara o tilemap — descomprime se necessário (crucial para FAST/BEST!)
    TileMap *workingTileMap = (TileMap*)img->tilemap;
    TileMap *unpackedTileMap = NULL;

    if (img->tilemap->compression != COMPRESSION_NONE)
    {
        unpackedTileMap = unpackTileMap(img->tilemap, NULL);
        if (!unpackedTileMap) return; // Falha na alocação/descompressão
        workingTileMap = unpackedTileMap;
    }

    // 3. Acessa o tilemap (agora garantidamente descomprimido)
    u16 width  = workingTileMap->w;
    u16 height = workingTileMap->h;
    const u16 *src = workingTileMap->tilemap;

    // 4. Desenha com reordenação de colunas + flip hardware
    for (u16 row = 0; row < height; row++)
    {
        for (u16 col = 0; col < width; col++)
        {
            // Reordena colunas (flip lógico)
            u16 srcCol = width - 1 - col;
            u16 relIndex = src[row * width + srcCol];
            u16 tileIndex = baseTileIndex + relIndex;

            // Aplica flip hardware também (para compatibilidade máxima com assets)
            u16 attr = TILE_ATTR(palette, priority, FALSE, TRUE) | tileIndex;

            VDP_setTileMapXY(plan, attr, x + col, y + row);
        }
    }

    // 5. Libera memória do tilemap descomprimido (se foi alocado)
    if (unpackedTileMap) MEM_free(unpackedTileMap);
}






