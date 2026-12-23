CASTFORMGFXDIR := graphics/pokemon/castform
INTERFACEGFXDIR := graphics/interface
BTLANMSPRGFXDIR := graphics/battle_anims/sprites
UNUSEDGFXDIR := graphics/unused
BATINTGFXDIR := graphics/battle_interface
TYPESGFXDIR := graphics/types
ROULETTEGFXDIR := graphics/roulette
SLOTMACHINEGFXDIR := graphics/slot_machine
PKNAVOPTIONSGFXDIR := graphics/pokenav/options
PKNAVHEADERGFXDIR := graphics/pokenav/left_headers
WALLPAPERGFXDIR := graphics/pokemon_storage/wallpapers
JPCONTESTGFXDIR := graphics/contest/japanese
INTROGFXDIR := graphics/intro
TILESETDIR := data/tilesets

types := normal fight flying poison ground rock bug ghost steel mystery fire water grass electric psychic ice dragon dark
contest_types := cool beauty cute smart tough



### Castform ###

$(CASTFORMGFXDIR)/front.4bpp: $(CASTFORMGFXDIR)/normal/front.4bpp \
                              $(CASTFORMGFXDIR)/sunny/front.4bpp \
                              $(CASTFORMGFXDIR)/rainy/front.4bpp \
                              $(CASTFORMGFXDIR)/snowy/front.4bpp
	@cat $^ >$@

$(CASTFORMGFXDIR)/back.4bpp: $(CASTFORMGFXDIR)/normal/back.4bpp \
                             $(CASTFORMGFXDIR)/sunny/back.4bpp \
                             $(CASTFORMGFXDIR)/rainy/back.4bpp \
                             $(CASTFORMGFXDIR)/snowy/back.4bpp
	@cat $^ >$@

$(CASTFORMGFXDIR)/normal.gbapal: $(CASTFORMGFXDIR)/normal/normal.gbapal \
                                 $(CASTFORMGFXDIR)/sunny/normal.gbapal \
                                 $(CASTFORMGFXDIR)/rainy/normal.gbapal \
                                 $(CASTFORMGFXDIR)/snowy/normal.gbapal
	@cat $^ >$@

$(CASTFORMGFXDIR)/shiny.gbapal: $(CASTFORMGFXDIR)/normal/shiny.gbapal \
                                $(CASTFORMGFXDIR)/sunny/shiny.gbapal \
                                $(CASTFORMGFXDIR)/rainy/shiny.gbapal \
                                $(CASTFORMGFXDIR)/snowy/shiny.gbapal
	@cat $^ >$@



### Miscellaneous ###

$(BATINTGFXDIR)/textbox.gbapal: $(BATINTGFXDIR)/textbox_0.gbapal \
                                $(BATINTGFXDIR)/textbox_1.gbapal
	@cat $^ >$@

$(BTLANMSPRGFXDIR)/ice_cube.4bpp: $(BTLANMSPRGFXDIR)/ice_cube_0.4bpp \
                                  $(BTLANMSPRGFXDIR)/ice_cube_1.4bpp \
                                  $(BTLANMSPRGFXDIR)/ice_cube_2.4bpp \
                                  $(BTLANMSPRGFXDIR)/ice_cube_3.4bpp
	@cat $^ >$@

$(UNUSEDGFXDIR)/obi_palpak1.gbapal: $(UNUSEDGFXDIR)/old_pal1.gbapal \
                                    $(UNUSEDGFXDIR)/old_pal2.gbapal \
                                    $(UNUSEDGFXDIR)/old_pal3.gbapal
	@cat $^ >$@

$(UNUSEDGFXDIR)/obi_palpak3.gbapal: $(UNUSEDGFXDIR)/old_pal5.gbapal \
                                    $(UNUSEDGFXDIR)/old_pal6.gbapal \
                                    $(UNUSEDGFXDIR)/old_pal7.gbapal
	@cat $^ >$@

$(UNUSEDGFXDIR)/obi1.4bpp: $(UNUSEDGFXDIR)/old_bulbasaur.4bpp \
                           $(UNUSEDGFXDIR)/old_charizard.4bpp
	@cat $^ >$@

$(UNUSEDGFXDIR)/obi2.4bpp: $(UNUSEDGFXDIR)/old_bulbasaur2.4bpp \
                           $(UNUSEDGFXDIR)/old_battle_interface_1.4bpp \
                           $(UNUSEDGFXDIR)/old_battle_interface_2.4bpp \
                           $(UNUSEDGFXDIR)/old_battle_interface_3.4bpp
	@cat $^ >$@

$(BATINTGFXDIR)/battle_bar.4bpp: $(BATINTGFXDIR)/hpbar_anim_unused.4bpp \
                                 $(BATINTGFXDIR)/numbers1.4bpp \
                                 $(BATINTGFXDIR)/numbers2.4bpp
	@cat $^ >$@

$(UNUSEDGFXDIR)/redyellowgreen_frame.bin: $(UNUSEDGFXDIR)/red_frame.bin \
                                          $(UNUSEDGFXDIR)/yellow_frame.bin \
                                          $(UNUSEDGFXDIR)/green_frame.bin \
                                          $(UNUSEDGFXDIR)/blank_frame.bin
	@cat $^ >$@

$(JPCONTESTGFXDIR)/composite_1.4bpp: $(JPCONTESTGFXDIR)/frame_1.4bpp \
                                     $(JPCONTESTGFXDIR)/floor.4bpp \
                                     $(JPCONTESTGFXDIR)/frame_2.4bpp \
                                     $(JPCONTESTGFXDIR)/symbols.4bpp \
                                     $(JPCONTESTGFXDIR)/meter.4bpp \
                                     $(JPCONTESTGFXDIR)/letters.4bpp \
                                     $(JPCONTESTGFXDIR)/numbers.4bpp
	@cat $^ >$@

$(JPCONTESTGFXDIR)/composite_2.4bpp: $(JPCONTESTGFXDIR)/interface.4bpp \
                                     $(JPCONTESTGFXDIR)/audience.4bpp
	@cat $^ >$@

$(BTLANMSPRGFXDIR)/ice_crystals.4bpp: $(BTLANMSPRGFXDIR)/ice_crystals_0.4bpp \
                                      $(BTLANMSPRGFXDIR)/ice_crystals_1.4bpp \
                                      $(BTLANMSPRGFXDIR)/ice_crystals_2.4bpp \
                                      $(BTLANMSPRGFXDIR)/ice_crystals_3.4bpp \
                                      $(BTLANMSPRGFXDIR)/ice_crystals_4.4bpp
	@cat $^ >$@

$(BTLANMSPRGFXDIR)/mud_sand.4bpp: $(BTLANMSPRGFXDIR)/mud_sand_0.4bpp \
                                  $(BTLANMSPRGFXDIR)/mud_sand_1.4bpp
	@cat $^ >$@

$(BTLANMSPRGFXDIR)/flower.4bpp: $(BTLANMSPRGFXDIR)/flower_0.4bpp \
                                $(BTLANMSPRGFXDIR)/flower_1.4bpp
	@cat $^ >$@

$(BTLANMSPRGFXDIR)/spark.4bpp: $(BTLANMSPRGFXDIR)/spark_0.4bpp \
                               $(BTLANMSPRGFXDIR)/spark_1.4bpp
	@cat $^ >$@

$(TYPESGFXDIR)/move_types.4bpp: $(types:%=$(TYPESGFXDIR)/%.4bpp) $(contest_types:%=$(TYPESGFXDIR)/contest_%.4bpp)
	@cat $^ >$@

$(TYPESGFXDIR)/german/move_types.4bpp: $(foreach type,$(types),$(TYPESGFXDIR)/$(if $(filter normal mystery,$(type)),,german/)$(type).4bpp) $(contest_types:%=$(TYPESGFXDIR)/german/contest_%.4bpp)
	@cat $^ >$@

$(TYPESGFXDIR)/italian/move_types.4bpp: $(types:%=$(TYPESGFXDIR)/italian/%.4bpp) $(contest_types:%=$(TYPESGFXDIR)/italian/contest_%.4bpp)
	@cat $^ >$@

$(TYPESGFXDIR)/french/move_types.4bpp: $(foreach type,$(types),$(TYPESGFXDIR)/$(if $(filter normal poison mystery electric dragon,$(type)),,french/)$(type).4bpp) $(contest_types:%=$(TYPESGFXDIR)/french/contest_%.4bpp)
	@cat $^ >$@

$(TYPESGFXDIR)/spanish/move_types.4bpp: $(foreach type,$(types),$(TYPESGFXDIR)/$(if $(filter normal,$(type)),,spanish/)$(type).4bpp) $(contest_types:%=$(TYPESGFXDIR)/spanish/contest_%.4bpp)
	@cat $^ >$@

$(TYPESGFXDIR)/move_types.gbapal: $(TYPESGFXDIR)/move_types_1.gbapal \
                                  $(TYPESGFXDIR)/move_types_2.gbapal \
                                  $(TYPESGFXDIR)/move_types_3.gbapal
	@cat $^ >$@

$(ROULETTEGFXDIR)/roulette_tilt.4bpp: $(ROULETTEGFXDIR)/shroomish.4bpp \
                                      $(ROULETTEGFXDIR)/tailow.4bpp
	@cat $^ >$@

$(ROULETTEGFXDIR)/wheel_icons.4bpp: $(ROULETTEGFXDIR)/wynaut.4bpp \
                                    $(ROULETTEGFXDIR)/azurill.4bpp \
                                    $(ROULETTEGFXDIR)/skitty.4bpp \
                                    $(ROULETTEGFXDIR)/makuhita.4bpp
	@cat $^ >$@

$(SLOTMACHINEGFXDIR)/reel_time_gfx.4bpp: $(SLOTMACHINEGFXDIR)/reel_time_pikachu.4bpp \
                                         $(SLOTMACHINEGFXDIR)/reel_time_machine.4bpp
	@cat $^ >$@

$(INTROGFXDIR)/scene_3/battle_effects.4bpp: $(INTROGFXDIR)/scene_3/battle_star.4bpp \
                                            $(INTROGFXDIR)/scene_3/battle_attack.4bpp \
                                            $(INTROGFXDIR)/scene_3/battle_explosion.4bpp
	@cat $^ >$@

### Pokémon Storage System ###

$(WALLPAPERGFXDIR)/forest/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 49 -Wnum_tiles

$(WALLPAPERGFXDIR)/forest/tiles.4bpp: $(WALLPAPERGFXDIR)/forest/frame.4bpp $(WALLPAPERGFXDIR)/forest/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/city/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 37 -Wnum_tiles

$(WALLPAPERGFXDIR)/city/tiles.4bpp: $(WALLPAPERGFXDIR)/city/frame.4bpp $(WALLPAPERGFXDIR)/city/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/desert/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 48 -Wnum_tiles

$(WALLPAPERGFXDIR)/desert/tiles.4bpp: $(WALLPAPERGFXDIR)/desert/frame.4bpp $(WALLPAPERGFXDIR)/desert/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/savanna/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 40 -Wnum_tiles

$(WALLPAPERGFXDIR)/savanna/tiles.4bpp: $(WALLPAPERGFXDIR)/savanna/frame.4bpp $(WALLPAPERGFXDIR)/savanna/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/crag/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 46 -Wnum_tiles

$(WALLPAPERGFXDIR)/crag/tiles.4bpp: $(WALLPAPERGFXDIR)/crag/frame.4bpp $(WALLPAPERGFXDIR)/crag/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/volcano/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 49 -Wnum_tiles

$(WALLPAPERGFXDIR)/volcano/tiles.4bpp: $(WALLPAPERGFXDIR)/volcano/frame.4bpp $(WALLPAPERGFXDIR)/volcano/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/snow/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 46 -Wnum_tiles

$(WALLPAPERGFXDIR)/snow/tiles.4bpp: $(WALLPAPERGFXDIR)/snow/frame.4bpp $(WALLPAPERGFXDIR)/snow/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/cave/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 57 -Wnum_tiles

$(WALLPAPERGFXDIR)/cave/tiles.4bpp: $(WALLPAPERGFXDIR)/cave/frame.4bpp $(WALLPAPERGFXDIR)/cave/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/beach/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 48 -Wnum_tiles

$(WALLPAPERGFXDIR)/beach/tiles.4bpp: $(WALLPAPERGFXDIR)/beach/frame.4bpp $(WALLPAPERGFXDIR)/beach/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/seafloor/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 45 -Wnum_tiles

$(WALLPAPERGFXDIR)/seafloor/tiles.4bpp: $(WALLPAPERGFXDIR)/seafloor/frame.4bpp $(WALLPAPERGFXDIR)/seafloor/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/river/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 57 -Wnum_tiles

$(WALLPAPERGFXDIR)/river/tiles.4bpp: $(WALLPAPERGFXDIR)/river/frame.4bpp $(WALLPAPERGFXDIR)/river/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/sky/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 45 -Wnum_tiles

$(WALLPAPERGFXDIR)/sky/tiles.4bpp: $(WALLPAPERGFXDIR)/sky/frame.4bpp $(WALLPAPERGFXDIR)/sky/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/polkadot/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 34 -Wnum_tiles

$(WALLPAPERGFXDIR)/polkadot/tiles.4bpp: $(WALLPAPERGFXDIR)/polkadot/frame.4bpp $(WALLPAPERGFXDIR)/polkadot/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/pokecenter/bg.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 38 -Wnum_tiles

$(WALLPAPERGFXDIR)/pokecenter/tiles.4bpp: $(WALLPAPERGFXDIR)/pokecenter/frame.4bpp $(WALLPAPERGFXDIR)/pokecenter/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/machine/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 46 -Wnum_tiles

$(WALLPAPERGFXDIR)/machine/tiles.4bpp: $(WALLPAPERGFXDIR)/machine/frame.4bpp $(WALLPAPERGFXDIR)/machine/bg.4bpp
	@cat $^ >$@

$(WALLPAPERGFXDIR)/plain/frame.4bpp: %.4bpp: %.png
	$(GFX) $< $@ -num_tiles 18 -Wnum_tiles

$(WALLPAPERGFXDIR)/plain/tiles.4bpp: $(WALLPAPERGFXDIR)/plain/frame.4bpp $(WALLPAPERGFXDIR)/plain/bg.4bpp
	@cat $^ >$@


### Pokenav ###

$(PKNAVHEADERGFXDIR)/search_to_cute.4bpp: $(PKNAVHEADERGFXDIR)/search.4bpp \
                                          $(PKNAVHEADERGFXDIR)/party.4bpp \
                                          $(PKNAVHEADERGFXDIR)/beauty.4bpp \
                                          $(PKNAVHEADERGFXDIR)/cute.4bpp
	@cat $^ >$@

$(PKNAVHEADERGFXDIR)/smart_to_cool.4bpp: $(PKNAVHEADERGFXDIR)/smart.4bpp \
                                         $(PKNAVHEADERGFXDIR)/tough.4bpp \
                                         $(PKNAVHEADERGFXDIR)/cool.4bpp
	@cat $^ >$@

$(PKNAVHEADERGFXDIR)/%/search_to_cute.4bpp: $(PKNAVHEADERGFXDIR)/%/search.4bpp \
                                            $(PKNAVHEADERGFXDIR)/%/party.4bpp \
                                            $(PKNAVHEADERGFXDIR)/%/beauty.4bpp \
                                            $(PKNAVHEADERGFXDIR)/%/cute.4bpp
	@cat $^ >$@

$(PKNAVHEADERGFXDIR)/%/smart_to_cool.4bpp: $(PKNAVHEADERGFXDIR)/%/smart.4bpp \
                                           $(PKNAVHEADERGFXDIR)/%/tough.4bpp \
                                           $(PKNAVHEADERGFXDIR)/%/cool.4bpp
	@cat $^ >$@

$(PKNAVOPTIONSGFXDIR)/options.4bpp: $(PKNAVOPTIONSGFXDIR)/hoenn_map.4bpp \
                                    $(PKNAVOPTIONSGFXDIR)/condition.4bpp \
                                    $(PKNAVOPTIONSGFXDIR)/trainers_eyes.4bpp \
                                    $(PKNAVOPTIONSGFXDIR)/ribbons.4bpp \
                                    $(PKNAVOPTIONSGFXDIR)/switch_off.4bpp
	@cat $^ >$@

$(PKNAVOPTIONSGFXDIR)/german/options.4bpp: $(PKNAVOPTIONSGFXDIR)/german/hoenn_map.4bpp \
                                           $(PKNAVOPTIONSGFXDIR)/german/condition.4bpp \
                                           $(PKNAVOPTIONSGFXDIR)/german/trainers_eyes.4bpp \
                                           $(PKNAVOPTIONSGFXDIR)/german/ribbons.4bpp \
                                           $(PKNAVOPTIONSGFXDIR)/german/switch_off.4bpp
	@cat $^ >$@

$(PKNAVOPTIONSGFXDIR)/condition_menu.4bpp: $(PKNAVOPTIONSGFXDIR)/party.4bpp \
                                           $(PKNAVOPTIONSGFXDIR)/search.4bpp \
                                           $(PKNAVOPTIONSGFXDIR)/condition_cancel.4bpp
	@cat $^ >$@

$(PKNAVOPTIONSGFXDIR)/condition_search.4bpp: $(PKNAVOPTIONSGFXDIR)/cool.4bpp \
                                             $(PKNAVOPTIONSGFXDIR)/beauty.4bpp \
                                             $(PKNAVOPTIONSGFXDIR)/cute.4bpp \
                                             $(PKNAVOPTIONSGFXDIR)/smart.4bpp \
                                             $(PKNAVOPTIONSGFXDIR)/tough.4bpp \
                                             $(PKNAVOPTIONSGFXDIR)/cancel.4bpp
	@cat $^ >$@

$(PKNAVOPTIONSGFXDIR)/german/condition_search.4bpp: $(PKNAVOPTIONSGFXDIR)/german/cool.4bpp \
                                                    $(PKNAVOPTIONSGFXDIR)/german/beauty.4bpp \
                                                    $(PKNAVOPTIONSGFXDIR)/german/cute.4bpp \
                                                    $(PKNAVOPTIONSGFXDIR)/german/smart.4bpp \
                                                    $(PKNAVOPTIONSGFXDIR)/german/tough.4bpp \
                                                    $(PKNAVOPTIONSGFXDIR)/german/cancel.4bpp
	@cat $^ >$@

$(PKNAVOPTIONSGFXDIR)/%/options.4bpp: $(PKNAVOPTIONSGFXDIR)/%/hoenn_map.4bpp \
                                      $(PKNAVOPTIONSGFXDIR)/%/condition.4bpp \
                                      $(PKNAVOPTIONSGFXDIR)/%/trainers_eyes.4bpp \
                                      $(PKNAVOPTIONSGFXDIR)/%/ribbons.4bpp \
                                      $(PKNAVOPTIONSGFXDIR)/%/switch_off.4bpp
	@cat $^ >$@

$(PKNAVOPTIONSGFXDIR)/%/condition_menu.4bpp: $(PKNAVOPTIONSGFXDIR)/%/party.4bpp \
                                             $(PKNAVOPTIONSGFXDIR)/%/search.4bpp \
                                             $(PKNAVOPTIONSGFXDIR)/%/condition_cancel.4bpp
	@cat $^ >$@

$(PKNAVOPTIONSGFXDIR)/%/condition_search.4bpp: $(PKNAVOPTIONSGFXDIR)/%/cool.4bpp \
                                               $(PKNAVOPTIONSGFXDIR)/%/beauty.4bpp \
                                               $(PKNAVOPTIONSGFXDIR)/%/cute.4bpp \
                                               $(PKNAVOPTIONSGFXDIR)/%/smart.4bpp \
                                               $(PKNAVOPTIONSGFXDIR)/%/tough.4bpp \
                                               $(PKNAVOPTIONSGFXDIR)/%/cancel.4bpp
	@cat $^ >$@


### Fonts ###

graphics/fonts/font0_jpn.1bpp: graphics/fonts/font0_jpn.png $(RSFONT)
	$(RSFONT) $< $@ 240 1

graphics/fonts/font1_jpn.1bpp: graphics/fonts/font1_jpn.png $(RSFONT)
	$(RSFONT) $< $@ 256 0

graphics/fonts/font3_jpn.4bpp: graphics/fonts/font3_jpn.png $(RSFONT)
	$(RSFONT) $< $@ 252 2

graphics/fonts/font4_jpn.4bpp: graphics/fonts/font4_jpn.png $(RSFONT)
	$(RSFONT) $< $@ 220 0

graphics/fonts/font0_lat.1bpp: graphics/fonts/font0_lat.png $(RSFONT)
	$(RSFONT) $< $@ 256 1

graphics/fonts/font1_lat.1bpp: graphics/fonts/font1_lat.png $(RSFONT)
	$(RSFONT) $< $@ 256 0

graphics/fonts/font3_lat.4bpp: graphics/fonts/font3_lat.png $(RSFONT)
	$(RSFONT) $< $@ 254 1

graphics/fonts/%/font3_lat.4bpp: graphics/fonts/%/font3_lat.png $(RSFONT)
	$(RSFONT) $< $@ 254 1

graphics/fonts/font3_lat_rev1.4bpp: graphics/fonts/font3_lat_rev1.png $(RSFONT)
	$(RSFONT) $< $@ 254 1

graphics/fonts/font4_lat.4bpp: graphics/fonts/font4_lat.png $(RSFONT)
	$(RSFONT) $< $@ 220 0

graphics/fonts/font4_lat_rev1.4bpp: graphics/fonts/font4_lat_rev1.png $(RSFONT)
	$(RSFONT) $< $@ 220 0

graphics/fonts/braille.1bpp: graphics/fonts/braille.png $(RSFONT)
	$(RSFONT) $< $@ 192 0


### Tilesets ###

# Preserve the native compression overflow for cached INCGFX outputs.
$(ASSETS_DIR_NAME)/$(TILESETDIR)/secondary/pokemon_school/tiles.png%.lz: GFX_OPTS := -overflow 10
$(ASSETS_DIR_NAME)/$(TILESETDIR)/secondary/pokemon_fan_club/tiles.png%.lz: GFX_OPTS := -overflow 12
$(ASSETS_DIR_NAME)/$(TILESETDIR)/secondary/pretty_petal_flower_shop/tiles.png%.lz: GFX_OPTS := -overflow 8
$(ASSETS_DIR_NAME)/$(TILESETDIR)/secondary/pokemon_day_care/tiles.png%.lz: GFX_OPTS := -overflow 14
$(ASSETS_DIR_NAME)/$(TILESETDIR)/secondary/inside_of_truck/tiles.png%.lz: GFX_OPTS := -overflow 10
$(ASSETS_DIR_NAME)/$(TILESETDIR)/secondary/battle_tower/tiles.png%.lz: GFX_OPTS := -overflow 16
