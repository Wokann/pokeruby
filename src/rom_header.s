@ Note: ROM header data is populated by gbafix using the Makefile settings.

	.syntax unified
	.text
	.arm

	.global Start
Start: @ 8000000
	b Init

	# These will be set by gbafix

	.global RomHeaderNintendoLogo
RomHeaderNintendoLogo:
	.space 0x9c

RomHeaderGameTitle:
	.space 12

RomHeaderGameCode:
	.4byte 0

RomHeaderMakerCode:
	.2byte 0

RomHeaderMagic:
	.byte 0x96

RomHeaderMainUnitCode:
	.byte 0

RomHeaderDeviceType:
	.byte 0

RomHeaderReserved1:
	.space 7

RomHeaderSoftwareVersion:
	.byte 0

RomHeaderChecksum:
	.byte 0

RomHeaderReserved2:
	.space 2

@ 80000C0
	.word 0

	.global GPIOPortData
GPIOPortData: @ 80000C4
	.hword 0

	.global GPIOPortDirection
GPIOPortDirection: @ 80000C6
	.hword 0

	.global GPIOPortReadEnable
GPIOPortReadEnable: @ 80000C8
	.hword 0

	.space 6

@ German builds reserve 0x30 bytes before the GF ROM header.
	.ifdef GERMAN
	.4byte 0xFFFFFFFF
	.4byte 0xFFFFFFFF
	.4byte 0xFFFFFFFF
	.4byte 0xFFFFFFFF
	.4byte 0xFFFFFFFF
	.4byte 0xFFFFFFFF
	.4byte 0xFFFFFFFF
	.4byte 0xFFFFFFFF
	.4byte 0xFFFFFFFF
	.4byte 0xFFFFFFFF
	.4byte 0xFFFFFFFF
	.4byte 0xFFFFFFFF
	.endif
