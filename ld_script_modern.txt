ENTRY(Start)

gNumMusicPlayers = 4;
gMaxLines = 60;

INCLUDE "memory.ld"

SECTIONS {
    ewram 0x2000000 (NOLOAD) :
    ALIGN(4)
    {
        INCLUDE "sym_ewram.ld"
        *(ewram_data);

        . = 0x40000;
    } > EWRAM

    iwram 0x3000000 (NOLOAD) :
    ALIGN(4)
    {
        /* .bss starts at 0x3000000 */
        *(.bss);

        /* .bss.code starts at 0x3000F60 */
        src/m4a.o(.bss.code);

        /* COMMON starts at 0x3001760 */
        *(COMMON);
        end = .;
        . = 0x8000;
    } > IWRAM

    . = 0x8000000;

    .text :
    ALIGN(4)
    {
        src/rom_header.o(.text);
        src/rom_header_gf.o(.text.*);
        src/crt0.o(.text);
        *(.text*);
    } > ROM =0

    script_data :
    ALIGN(4)
    {
    	*(script_data);
    } > ROM =0

    .data :
    ALIGN(4)
    {
    	*(.data*);
    } > ROM =0

    .rodata :
    ALIGN(4)
    {
    	*(.rodata*);
    } > ROM =0

    /* DWARF 2 sections */
    .debug_aranges  0 : { *(.debug_aranges) }
    .debug_pubnames 0 : { *(.debug_pubnames) }
    .debug_info     0 : { *(.debug_info) }
    .debug_abbrev   0 : { *(.debug_abbrev) }
    .debug_line     0 : { *(.debug_line) }
    .debug_frame    0 : { *(.debug_frame) }
    .debug_str      0 : { *(.debug_str) }
    .debug_loc      0 : { *(.debug_loc) }
    .debug_macinfo  0 : { *(.debug_macinfo) }

    /* Discard everything not specifically mentioned above. */
    /DISCARD/ :
    {
        *(*);
    }
}
