#include "global.h"
#include "text.h"
#include "string_util.h"

// static types

// static declarations

// rodata

extern const u32 gFont3LatinGlyphs[];

// text
void sub_8095904(const u8 *src, u8 *dest, u8 bgOverride, u16 width, u8 bg, u8 *buffer)
{
    const u8 *glyphs;
    u16 i, strlen = StringLength(src);

    if (bgOverride == 0)
    {
        for (i = 0; i < strlen; i++)
        {
            glyphs = (const u8 *)((u32)(gFont3LatinGlyphs) +
                                  (u32)((src[i] & 0xfff0) * TILE_OFFSET_4BPP(2) + (src[i] & 0xf) * TILE_SIZE_4BPP));
            CpuCopy16(glyphs, dest, TILE_SIZE_4BPP);
            CpuCopy16(glyphs + TILE_OFFSET_4BPP(16), dest + width, TILE_SIZE_4BPP);
            dest += TILE_SIZE_4BPP;
        }
    }
    else
    {
        u8 bgHi, r3, r2;
        u16 size, j, r9, k;
        k = 0;
        bgHi = bg << 4;
        size = strlen * TILE_SIZE_4BPP;
        for (j = 0; j < 2; j++)
        {
            for (i = 0; i < strlen; i++) // r5
            {
                glyphs = (const u8 *)((u32)(gFont3LatinGlyphs) +
                                      (u32)((src[i] & 0xfff0) * TILE_OFFSET_4BPP(2) + (src[i] & 0xf) * TILE_SIZE_4BPP)) +
                         (j * TILE_OFFSET_4BPP(16));

                for (r9 = 0; r9 < TILE_SIZE_4BPP; r9++)
                {
                    r3 = *glyphs & 0xf0;
                    r2 = *glyphs & 0x0f;
                    if (r3 == TEXT_COLOR_TRANSPARENT)
                    {
                        r3 = bgHi;
                    }
                    if (r2 == TEXT_COLOR_TRANSPARENT)
                    {
                        r2 = bg;
                    }
                    buffer[k++] = r3 | r2;
                    glyphs++;
                }
            }
            CpuCopy16(buffer, dest, size);
            dest += width;
            k = 0;
        }
    }
}

void unref_sub_8095A48(const u8 *src, u8 *dest, u8 bgOverride, u8 width, u8 *buffer)
{
    u8 tmpBuffer[5];
    bool8 r6 = FALSE;
    while (!r6)
    {
        u16 i;
        for (i = 0; i < 4; i++)
        {
            if (*src == EOS)
            {
                if (i == 0)
                {
                    return;
                }
                r6 = TRUE;
                break;
            }
            else
            {
                tmpBuffer[i] = *src++;
            }
        }
        while (i < 4)
        {
            tmpBuffer[i++] = CHAR_SPACE;
        }
        tmpBuffer[i] = EOS;
        sub_8095904(tmpBuffer, dest, bgOverride, TILE_OFFSET_4BPP(4), width, buffer);
        dest += TILE_OFFSET_4BPP(2 * 4);
    }
}
