#ifndef GUARD_WINDOW_H
#define GUARD_WINDOW_H

struct WindowTemplate
{
    u8 bg;
    u8 charBaseIndex;
    u8 mapBaseIndex;
    u8 priority;
    u8 paletteNum;
    u8 fgColor;
    u8 bgColor;
    u8 shadowColor;
    u8 fontId;
    u8 textMode;
    u8 spacing;
    u8 tilemapLeft;
    u8 tilemapTop;
    u8 width;
    u8 height;
    u8 *tileData;
    u16 *tilemap;
    u32 maybeUnused;
};

struct Window
{
    /*0x00*/ u8 textMode;
    /*0x01*/ u8 fontId;
    /*0x02*/ u8 language;
    /*0x03*/ u8 fgColor;
    /*0x04*/ u8 bgColor;
    /*0x05*/ u8 shadowColor;
    /*0x06*/ u8 paletteNum;
    /*0x07*/ u8 tilemapLeft;
    /*0x08*/ u8 tilemapTop;
    /*0x09*/ u8 width;
    /*0x0A*/ u8 height;
    /*0x0B*/ u8 clipRightAfterGlyph;
    /*0x0C*/ u8 scrollLineToggle;
    /*0x0D*/ u8 delayCounter;
    /*0x0E*/ u8 spacing;
    /*0x0F*/ u8 clipLeftAtLineStart;
    /*0x10*/ u8 cursorX;
    /*0x11*/ u8 cursorY;
    /*0x12*/ u8 left;
    /*0x14*/ u16 top; // padded to 0x14
    /*0x16*/ u16 state;
    /*0x18*/ u16 downArrowCounter;
    /*0x1A*/ u16 tileDataStartOffset;
    /*0x1C*/ u16 tileDataOffset;
    /*0x1E*/ u16 textIndex;
    /*0x20*/ const u8 *text;
    /*0x24*/ u8 *tileData;
    /*0x28*/ u16 *tilemap;
    /*0x2C*/ const struct WindowTemplate *template;
};

#endif // GUARD_WINDOW_H
