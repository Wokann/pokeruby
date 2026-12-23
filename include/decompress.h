#ifndef GUARD_DECOMPRESS_H
#define GUARD_DECOMPRESS_H

#include "sprite.h"

#define DECOMPRESSION_BUFFER_OFFSET 0x1E000
#define gDecompressionBuffer (gSharedMem + DECOMPRESSION_BUFFER_OFFSET)

void LZDecompressWram(const u32 *src, void *dest);
void LZDecompressVram(const u32 *src, void *dest);

void LoadCompressedSpriteSheet(const struct CompressedSpriteSheet *src);
void LoadCompressedSpriteSheetOverrideBuffer(const struct CompressedSpriteSheet *src, void *buffer);

void LoadCompressedSpritePalette(const struct CompressedSpritePalette *src);
void LoadCompressedSpritePaletteOverrideBuffer(const struct CompressedSpritePalette *src, void *buffer);

void DecompressPicFromTable_2(const struct CompressedSpriteSheet *src, u8 picDimensions, u8 yOffset, void *unusedBuffer, void *dest, s32 species);

void HandleLoadSpecialPokePic(const struct CompressedSpriteSheet *src, u32 picDimensions, u32 yOffset,
    void *unusedBuffer, void *dest, s32 species, u32 personality);

void LoadSpecialPokePic(const struct CompressedSpriteSheet *src, u32 picDimensions, u32 yOffset,
    void *unusedBuffer, void *dest, s32 species, u32 personality, bool8 isFrontPic);

void Unused_LZDecompressWramIndirect(const void **src, void *dest);

#endif // GUARD_DECOMPRESS_H
