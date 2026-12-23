#include "global.h"
#include "decompress.h"
#include "palette.h"

struct UnusedTileDescriptor
{
    void *tileData;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u16 compressionOrTileOffset; // Nonzero for compressed input, tile offset after loading.
};

struct UnusedPaletteDescriptor
{
    u16 *paletteData;
    u8 unk4;
    u8 paletteCountOrIndex; // Input count or compression flag, palette index after loading.
};

struct UnusedTilePaletteLoader
{
    u8 paletteCount;
    u8 tileDescriptorCount;
    u16 nextTileOffset;
    u8 *tileVram;
    struct UnusedPaletteDescriptor palettes[16];
    struct UnusedTileDescriptor tiles[32];
};

void UnusedTilePaletteLoader_Reset(struct UnusedTilePaletteLoader *loader)
{
    loader->tileDescriptorCount = 0;
    loader->paletteCount = 0;
    loader->nextTileOffset = 0;
    loader->tileVram = (void *)VRAM;
    DmaFill16(3, 0, loader->palettes, sizeof(loader->palettes));
    DmaFill16(3, 0, loader->tiles, sizeof(loader->tiles));
}

u8 UnusedTilePaletteLoader_LoadTiles(struct UnusedTilePaletteLoader *loader, const struct UnusedTileDescriptor *descriptors)
{
    while (TRUE)
    {
        s32 tileCount;
        s32 nextTileOffset;

        // The repeated bound lets AGBCC share one capacity check at the end of the loop.
        if (loader->tileDescriptorCount < ARRAY_COUNT(loader->tiles) && descriptors->tileData == NULL)
            return 0;
        if (loader->tileDescriptorCount >= ARRAY_COUNT(loader->tiles))
            break;

        loader->tiles[loader->tileDescriptorCount].tileData = descriptors->tileData;
        loader->tiles[loader->tileDescriptorCount].unk6 = descriptors->unk6;
        loader->tiles[loader->tileDescriptorCount].unk4 = descriptors->unk4;
        loader->tiles[loader->tileDescriptorCount].unk5 = descriptors->unk5;
        tileCount = descriptors->unk4 * descriptors->unk5;
        if (loader->nextTileOffset + tileCount > 0x400)
            return 2;
        if (descriptors->compressionOrTileOffset == 0)
        {
            DmaCopy16(3, descriptors->tileData, loader->tileVram + loader->nextTileOffset * 64, tileCount * 32);
        }
        else
        {
            LZDecompressWram(descriptors->tileData, loader->tileVram + loader->nextTileOffset * 64);
        }
        loader->tiles[loader->tileDescriptorCount].compressionOrTileOffset = loader->nextTileOffset;
        nextTileOffset = tileCount + loader->nextTileOffset;
        loader->nextTileOffset = nextTileOffset;
        loader->tileDescriptorCount++;
        descriptors++;
    }
    return 1;
}

u8 UnusedTilePaletteLoader_LoadPalettes(struct UnusedTilePaletteLoader *loader, struct UnusedPaletteDescriptor *descriptors)
{
    while (TRUE)
    {
        // The repeated bound lets AGBCC share one capacity check at the end of the loop.
        if (loader->paletteCount < ARRAY_COUNT(loader->palettes) && descriptors->paletteData == NULL)
            return 0;
        if (loader->paletteCount >= ARRAY_COUNT(loader->palettes))
            break;

        loader->palettes[loader->paletteCount].paletteData = descriptors->paletteData;
        loader->palettes[loader->paletteCount].unk4 = descriptors->unk4;
        if (descriptors->paletteCountOrIndex == 0)
        {
            LoadPalette(descriptors->paletteData, PLTT_ID(loader->paletteCount), PLTT_SIZE_4BPP);
        }
        else
        {
            u16 palette[16];

            LZDecompressWram((const u32 *)descriptors->paletteData, palette);
            LoadPalette(palette, PLTT_ID(loader->paletteCount), PLTT_SIZE_4BPP);
        }
        loader->palettes[loader->paletteCount].paletteCountOrIndex = loader->paletteCount;
        loader->paletteCount = loader->paletteCount + 1;
        descriptors++;
    }
    return 1;
}

u8 UnusedTilePaletteLoader_LoadMultiplePalettes(struct UnusedTilePaletteLoader *loader, struct UnusedPaletteDescriptor *descriptor)
{
    u16 palettes[16][16] = {0};
    u8 paletteLimit = descriptor->paletteCountOrIndex;
    u8 paletteIndex;

    LZDecompressWram((const u32 *)descriptor->paletteData, palettes);
    for (paletteIndex = loader->paletteCount; paletteIndex < paletteLimit; paletteIndex++)
    {
        if (loader->paletteCount + paletteIndex >= (s32)ARRAY_COUNT(loader->palettes))
            return 1;
        loader->palettes[paletteIndex].paletteData = descriptor->paletteData;
        loader->palettes[paletteIndex].unk4 = descriptor->unk4 + paletteIndex;
        loader->palettes[paletteIndex].paletteCountOrIndex = loader->paletteCount;
        LoadPalette(palettes[paletteIndex], PLTT_ID(loader->paletteCount), sizeof(palettes[paletteIndex]));
        loader->paletteCount++;
    }
    return 0;
}
