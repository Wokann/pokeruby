const struct MonCoords gTrainerBackPicCoords[] = {
    [TRAINER_BACK_PIC_RUBY_SAPPHIRE_BRENDAN] = {8, 4},
    [TRAINER_BACK_PIC_RUBY_SAPPHIRE_MAY] = {8, 4},
    [TRAINER_BACK_PIC_WALLY] = {8, 4},
};

extern const u8 gTrainerBackPic_RubySapphireBrendan[];
extern const u8 gTrainerBackPic_RubySapphireMay[];
extern const u8 gTrainerBackPic_Wally[];

const struct CompressedSpriteSheet gTrainerBackPicTable[] = {
    [TRAINER_BACK_PIC_RUBY_SAPPHIRE_BRENDAN] = {(const u32 *)gTrainerBackPic_RubySapphireBrendan, TRAINER_PIC_SIZE * MAX_TRAINER_PIC_FRAMES, TRAINER_BACK_PIC_RUBY_SAPPHIRE_BRENDAN},
    [TRAINER_BACK_PIC_RUBY_SAPPHIRE_MAY] = {(const u32 *)gTrainerBackPic_RubySapphireMay, TRAINER_PIC_SIZE * MAX_TRAINER_PIC_FRAMES, TRAINER_BACK_PIC_RUBY_SAPPHIRE_MAY},
    [TRAINER_BACK_PIC_WALLY] = {(const u32 *)gTrainerBackPic_Wally, TRAINER_PIC_SIZE * MAX_TRAINER_PIC_FRAMES, TRAINER_BACK_PIC_WALLY}
};

extern const u8 gTrainerPalette_RubySapphireBrendan[];
extern const u8 gTrainerPalette_RubySapphireMay[];
extern const u8 gTrainerPalette_Wally[];

const struct CompressedSpritePalette gTrainerBackPicPaletteTable[] = {
    [TRAINER_BACK_PIC_RUBY_SAPPHIRE_BRENDAN] = {(const u32 *)gTrainerPalette_RubySapphireBrendan, TRAINER_BACK_PIC_RUBY_SAPPHIRE_BRENDAN},
    [TRAINER_BACK_PIC_RUBY_SAPPHIRE_MAY] = {(const u32 *)gTrainerPalette_RubySapphireMay, TRAINER_BACK_PIC_RUBY_SAPPHIRE_MAY},
    [TRAINER_BACK_PIC_WALLY] = {(const u32 *)gTrainerPalette_Wally, TRAINER_BACK_PIC_WALLY}
};
