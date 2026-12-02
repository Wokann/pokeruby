#include "global.h"
#include "text.h"
#include "string_util.h"

// static types

// static declarations

// rodata

extern const u32 gFont3LatinGlyphs[];

// text
void CopyFont3LatinGlyphs(const u8 *text, u8 *tileDest, u8 replaceTransparentPixels, u16 tileRowStride, u8 bgColor, u8 *tileBuffer)
{
    const u8 *glyphData;
    u16 textIndex, textLength = StringLength(text);

    if (replaceTransparentPixels == 0)
    {
        for (textIndex = 0; textIndex < textLength; textIndex++)
        {
            glyphData = (const u8 *)((u32)(gFont3LatinGlyphs) +
                                  (u32)((text[textIndex] & 0xfff0) * TILE_OFFSET_4BPP(2) + (text[textIndex] & 0xf) * TILE_SIZE_4BPP));
            CpuCopy16(glyphData, tileDest, TILE_SIZE_4BPP);
            CpuCopy16(glyphData + TILE_OFFSET_4BPP(16), tileDest + tileRowStride, TILE_SIZE_4BPP);
            tileDest += TILE_SIZE_4BPP;
        }
    }
    else
    {
        u8 bgColorHigh, highNibble, lowNibble;
        u16 rowCopySize, tileRow, glyphByteIndex, bufferIndex;
        bufferIndex = 0;
        bgColorHigh = bgColor << 4;
        rowCopySize = textLength * TILE_SIZE_4BPP;
        for (tileRow = 0; tileRow < 2; tileRow++)
        {
            for (textIndex = 0; textIndex < textLength; textIndex++) // r5
            {
                glyphData = (const u8 *)((u32)(gFont3LatinGlyphs) +
                                      (u32)((text[textIndex] & 0xfff0) * TILE_OFFSET_4BPP(2) + (text[textIndex] & 0xf) * TILE_SIZE_4BPP)) +
                         (tileRow * TILE_OFFSET_4BPP(16));

                for (glyphByteIndex = 0; glyphByteIndex < TILE_SIZE_4BPP; glyphByteIndex++)
                {
                    highNibble = *glyphData & 0xf0;
                    lowNibble = *glyphData & 0x0f;
                    if (highNibble == TEXT_COLOR_TRANSPARENT)
                    {
                        highNibble = bgColorHigh;
                    }
                    if (lowNibble == TEXT_COLOR_TRANSPARENT)
                    {
                        lowNibble = bgColor;
                    }
                    tileBuffer[bufferIndex++] = highNibble | lowNibble;
                    glyphData++;
                }
            }
            CpuCopy16(tileBuffer, tileDest, rowCopySize);
            tileDest += tileRowStride;
            bufferIndex = 0;
        }
    }
}

void CopyFont3LatinText(const u8 *text, u8 *tileDest, u8 replaceTransparentPixels, u8 bgColor, u8 *tileBuffer)
{
    u8 textBuffer[5];
    bool8 reachedEnd = FALSE;
    while (!reachedEnd)
    {
        u16 textBufferIndex;
        for (textBufferIndex = 0; textBufferIndex < 4; textBufferIndex++)
        {
            if (*text == EOS)
            {
                if (textBufferIndex == 0)
                {
                    return;
                }
                reachedEnd = TRUE;
                break;
            }
            else
            {
                textBuffer[textBufferIndex] = *text++;
            }
        }
        while (textBufferIndex < 4)
        {
            textBuffer[textBufferIndex++] = CHAR_SPACE;
        }
        textBuffer[textBufferIndex] = EOS;
        CopyFont3LatinGlyphs(textBuffer, tileDest, replaceTransparentPixels, TILE_OFFSET_4BPP(4), bgColor, tileBuffer);
        tileDest += TILE_OFFSET_4BPP(2 * 4);
    }
}
