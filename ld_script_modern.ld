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
        *(.bss);

        src/m4a.o(.bss.code);

        src/*.o(common_data);
        *(COMMON);
        end = .;
        . = 0x8000;
    } > IWRAM

    /* BEGIN ROM DATA */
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

    /* DWARF debug sections.
       Symbols in the DWARF debugging sections are relative to the beginning
       of the section so we begin them at 0.  */

    /* DWARF 1 */
    .debug          0 : { *(.debug) }
    .line           0 : { *(.line) }

    /* GNU DWARF 1 extensions */
    .debug_srcinfo  0 : { *(.debug_srcinfo) }
    .debug_sfnames  0 : { *(.debug_sfnames) }

    /* DWARF 1.1 and DWARF 2 */
    .debug_aranges  0 : { *(.debug_aranges) }
    .debug_pubnames 0 : { *(.debug_pubnames) }

    /* DWARF 2 */
    .debug_info     0 : { *(.debug_info .gnu.linkonce.wi.*) }
    .debug_abbrev   0 : { *(.debug_abbrev) }
    .debug_line     0 : { *(.debug_line) }
    .debug_frame    0 : { *(.debug_frame) }
    .debug_str      0 : { *(.debug_str) }
    .debug_loc      0 : { *(.debug_loc) }
    .debug_macinfo  0 : { *(.debug_macinfo) }

    /* DWARF 5*/
    .debug_line_str     0 : { *(.debug_line_str) }

    /* Discard everything not specifically mentioned above. */
    /DISCARD/ :
    {
        *(*);
    }
}
