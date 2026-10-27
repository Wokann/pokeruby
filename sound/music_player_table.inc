	.equiv NUM_TRACKS_BGM, 10
	.equiv NUM_TRACKS_SE1, 3
	.equiv NUM_TRACKS_SE2, 9
	.equiv NUM_TRACKS_SE3, 1

	.align 2
gMPlayTable:: @ 845545C
	music_player gMPlayInfo_BGM, gUnknown_030007B8 + 0x40,  NUM_TRACKS_BGM, 0
	music_player gMPlayInfo_SE1, gUnknown_030007B8 + 0x360,  NUM_TRACKS_SE1, 1
	music_player gMPlayInfo_SE2, gUnknown_030007B8 + 0x450,  NUM_TRACKS_SE2, 1
	music_player gMPlayInfo_SE3, gUnknown_030007B8 + 0x720,  NUM_TRACKS_SE3, 0
