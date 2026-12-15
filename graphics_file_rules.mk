CASTFORMGFXDIR := graphics/pokemon/castform

$(CASTFORMGFXDIR)/back.4bpp: $(CASTFORMGFXDIR)/normal/back.4bpp \
                             $(CASTFORMGFXDIR)/sunny/back.4bpp \
                             $(CASTFORMGFXDIR)/rainy/back.4bpp \
                             $(CASTFORMGFXDIR)/snowy/back.4bpp
	@cat $(CASTFORMGFXDIR)/normal/back.4bpp $(CASTFORMGFXDIR)/sunny/back.4bpp $(CASTFORMGFXDIR)/rainy/back.4bpp $(CASTFORMGFXDIR)/snowy/back.4bpp >$@

$(CASTFORMGFXDIR)/front.4bpp: $(CASTFORMGFXDIR)/normal/front.4bpp \
                              $(CASTFORMGFXDIR)/sunny/front.4bpp \
                              $(CASTFORMGFXDIR)/rainy/front.4bpp \
                              $(CASTFORMGFXDIR)/snowy/front.4bpp
	@cat $(CASTFORMGFXDIR)/normal/front.4bpp $(CASTFORMGFXDIR)/sunny/front.4bpp $(CASTFORMGFXDIR)/rainy/front.4bpp $(CASTFORMGFXDIR)/snowy/front.4bpp >$@

$(CASTFORMGFXDIR)/normal.gbapal: $(CASTFORMGFXDIR)/normal/normal.gbapal \
                                 $(CASTFORMGFXDIR)/sunny/normal.gbapal \
                                 $(CASTFORMGFXDIR)/rainy/normal.gbapal \
                                 $(CASTFORMGFXDIR)/snowy/normal.gbapal
	@cat $(CASTFORMGFXDIR)/normal/normal.gbapal $(CASTFORMGFXDIR)/sunny/normal.gbapal $(CASTFORMGFXDIR)/rainy/normal.gbapal $(CASTFORMGFXDIR)/snowy/normal.gbapal >$@

$(CASTFORMGFXDIR)/shiny.gbapal: $(CASTFORMGFXDIR)/normal/shiny.gbapal \
                                $(CASTFORMGFXDIR)/sunny/shiny.gbapal \
                                $(CASTFORMGFXDIR)/rainy/shiny.gbapal \
                                $(CASTFORMGFXDIR)/snowy/shiny.gbapal
	@cat $(CASTFORMGFXDIR)/normal/shiny.gbapal $(CASTFORMGFXDIR)/sunny/shiny.gbapal $(CASTFORMGFXDIR)/rainy/shiny.gbapal $(CASTFORMGFXDIR)/snowy/shiny.gbapal >$@

TILESETDIR := data/tilesets

$(TILESETDIR)/secondary/petalburg/tiles.4bpp: GFX_OPTS := -num_tiles 159
$(TILESETDIR)/secondary/rustboro/tiles.4bpp: GFX_OPTS := -num_tiles 498
$(TILESETDIR)/secondary/dewford/tiles.4bpp: GFX_OPTS := -num_tiles 343
$(TILESETDIR)/secondary/slateport/tiles.4bpp: GFX_OPTS := -num_tiles 504
$(TILESETDIR)/secondary/mauville/tiles.4bpp: GFX_OPTS := -num_tiles 450
$(TILESETDIR)/secondary/lavaridge/tiles.4bpp: GFX_OPTS := -num_tiles 348
$(TILESETDIR)/secondary/fallarbor/tiles.4bpp: GFX_OPTS := -num_tiles 374
$(TILESETDIR)/secondary/fortree/tiles.4bpp: GFX_OPTS := -num_tiles 493
$(TILESETDIR)/secondary/mossdeep/tiles.4bpp: GFX_OPTS := -num_tiles 499
$(TILESETDIR)/secondary/pacifidlog/tiles.4bpp: GFX_OPTS := -num_tiles 504
$(TILESETDIR)/secondary/sootopolis/tiles.4bpp: GFX_OPTS := -num_tiles 180
$(TILESETDIR)/primary/building/tiles.4bpp: GFX_OPTS := -num_tiles 502
$(TILESETDIR)/secondary/shop/tiles.4bpp: GFX_OPTS := -num_tiles 502
$(TILESETDIR)/secondary/shop/german/tiles.4bpp: GFX_OPTS := -num_tiles 503
$(TILESETDIR)/secondary/pokemon_center/tiles.4bpp: GFX_OPTS := -num_tiles 478
$(TILESETDIR)/secondary/cave/tiles.4bpp: GFX_OPTS := -num_tiles 420
$(TILESETDIR)/secondary/pokemon_school/tiles.4bpp: GFX_OPTS := -num_tiles 278
$(TILESETDIR)/secondary/pokemon_fan_club/tiles.4bpp: GFX_OPTS := -num_tiles 319
$(TILESETDIR)/secondary/unused_1/tiles.4bpp: GFX_OPTS := -num_tiles 17
$(TILESETDIR)/secondary/meteor_falls/tiles.4bpp: GFX_OPTS := -num_tiles 422
$(TILESETDIR)/secondary/oceanic_museum/tiles.4bpp: GFX_OPTS := -num_tiles 319
$(TILESETDIR)/secondary/cable_club/unknown_tiles.4bpp: GFX_OPTS := -num_tiles 120
$(TILESETDIR)/secondary/seashore_house/tiles.4bpp: GFX_OPTS := -num_tiles 312
$(TILESETDIR)/secondary/pretty_petal_flower_shop/tiles.4bpp: GFX_OPTS := -num_tiles 345
$(TILESETDIR)/secondary/pokemon_day_care/tiles.4bpp: GFX_OPTS := -num_tiles 355
$(TILESETDIR)/secondary/facility/tiles.4bpp: GFX_OPTS := -num_tiles 503
$(TILESETDIR)/secondary/secret_base/brown_cave/tiles.4bpp: GFX_OPTS := -num_tiles 83
$(TILESETDIR)/secondary/secret_base/tree/tiles.4bpp: GFX_OPTS := -num_tiles 83
$(TILESETDIR)/secondary/secret_base/shrub/tiles.4bpp: GFX_OPTS := -num_tiles 83
$(TILESETDIR)/secondary/secret_base/blue_cave/tiles.4bpp: GFX_OPTS := -num_tiles 83
$(TILESETDIR)/secondary/secret_base/yellow_cave/tiles.4bpp: GFX_OPTS := -num_tiles 83
$(TILESETDIR)/secondary/secret_base/red_cave/tiles.4bpp: GFX_OPTS := -num_tiles 83
$(TILESETDIR)/secondary/inside_of_truck/tiles.4bpp: GFX_OPTS := -num_tiles 62
$(TILESETDIR)/secondary/contest/tiles.4bpp: GFX_OPTS := -num_tiles 430
$(TILESETDIR)/secondary/lilycove_museum/tiles.4bpp: GFX_OPTS := -num_tiles 431
$(TILESETDIR)/secondary/lab/tiles.4bpp: GFX_OPTS := -num_tiles 500
$(TILESETDIR)/secondary/underwater/tiles.4bpp: GFX_OPTS := -num_tiles 500
$(TILESETDIR)/secondary/generic_building/tiles.4bpp: GFX_OPTS := -num_tiles 509
$(TILESETDIR)/secondary/mauville_game_corner/tiles.4bpp: GFX_OPTS := -num_tiles 469
$(TILESETDIR)/secondary/unused_2/tiles.4bpp: GFX_OPTS := -num_tiles 150
$(TILESETDIR)/secondary/rustboro_gym/tiles.4bpp: GFX_OPTS := -num_tiles 94
$(TILESETDIR)/secondary/dewford_gym/tiles.4bpp: GFX_OPTS := -num_tiles 88
$(TILESETDIR)/secondary/lavaridge_gym/tiles.4bpp: GFX_OPTS := -num_tiles 70
$(TILESETDIR)/secondary/fortree_gym/tiles.4bpp: GFX_OPTS := -num_tiles 84
$(TILESETDIR)/secondary/mossdeep_gym/tiles.4bpp: GFX_OPTS := -num_tiles 122
$(TILESETDIR)/secondary/sootopolis_gym/tiles.4bpp: GFX_OPTS := -num_tiles 484
$(TILESETDIR)/secondary/trick_house_puzzle/tiles.4bpp: GFX_OPTS := -num_tiles 255
$(TILESETDIR)/secondary/inside_ship/tiles.4bpp: GFX_OPTS := -num_tiles 342
$(TILESETDIR)/secondary/elite_four/tiles.4bpp: GFX_OPTS := -num_tiles 505

# reproduce overflow quirk
$(TILESETDIR)/secondary/pokemon_school/tiles.4bpp.lz: $(TILESETDIR)/secondary/pokemon_school/tiles.4bpp
	$(GBAGFX) $< $@ -overflow 10

$(TILESETDIR)/secondary/pokemon_fan_club/tiles.4bpp.lz: $(TILESETDIR)/secondary/pokemon_fan_club/tiles.4bpp
	$(GBAGFX) $< $@ -overflow 12

$(TILESETDIR)/secondary/pretty_petal_flower_shop/tiles.4bpp.lz: $(TILESETDIR)/secondary/pretty_petal_flower_shop/tiles.4bpp
	$(GBAGFX) $< $@ -overflow 8

$(TILESETDIR)/secondary/pokemon_day_care/tiles.4bpp.lz: $(TILESETDIR)/secondary/pokemon_day_care/tiles.4bpp
	$(GBAGFX) $< $@ -overflow 14

$(TILESETDIR)/secondary/inside_of_truck/tiles.4bpp.lz: $(TILESETDIR)/secondary/inside_of_truck/tiles.4bpp
	$(GBAGFX) $< $@ -overflow 10

$(TILESETDIR)/secondary/battle_tower/tiles.4bpp.lz: $(TILESETDIR)/secondary/battle_tower/tiles.4bpp
	$(GBAGFX) $< $@ -overflow 16

# unused copies of secret base tiles

$(TILESETDIR)/secondary/secret_base/brown_cave/unused_tiles.4bpp: $(TILESETDIR)/secondary/secret_base/brown_cave/tiles.png
	$(GBAGFX) $< $@ -num_tiles 82

$(TILESETDIR)/secondary/secret_base/tree/unused_tiles.4bpp: $(TILESETDIR)/secondary/secret_base/tree/tiles.png
	$(GBAGFX) $< $@ -num_tiles 82

$(TILESETDIR)/secondary/secret_base/shrub/unused_tiles.4bpp: $(TILESETDIR)/secondary/secret_base/shrub/tiles.png
	$(GBAGFX) $< $@ -num_tiles 82

$(TILESETDIR)/secondary/secret_base/blue_cave/unused_tiles.4bpp: $(TILESETDIR)/secondary/secret_base/blue_cave/tiles.png
	$(GBAGFX) $< $@ -num_tiles 82

$(TILESETDIR)/secondary/secret_base/yellow_cave/unused_tiles.4bpp: $(TILESETDIR)/secondary/secret_base/yellow_cave/tiles.png
	$(GBAGFX) $< $@ -num_tiles 82

$(TILESETDIR)/secondary/secret_base/red_cave/unused_tiles.4bpp: $(TILESETDIR)/secondary/secret_base/red_cave/tiles.png
	$(GBAGFX) $< $@ -num_tiles 82

# Preserve the native compression overflow for cached INCGFX outputs.
$(ASSETS_DIR_NAME)/$(TILESETDIR)/secondary/pokemon_school/tiles.png%.lz: GFX_OPTS := -overflow 10
$(ASSETS_DIR_NAME)/$(TILESETDIR)/secondary/pokemon_fan_club/tiles.png%.lz: GFX_OPTS := -overflow 12
$(ASSETS_DIR_NAME)/$(TILESETDIR)/secondary/pretty_petal_flower_shop/tiles.png%.lz: GFX_OPTS := -overflow 8
$(ASSETS_DIR_NAME)/$(TILESETDIR)/secondary/pokemon_day_care/tiles.png%.lz: GFX_OPTS := -overflow 14
$(ASSETS_DIR_NAME)/$(TILESETDIR)/secondary/inside_of_truck/tiles.png%.lz: GFX_OPTS := -overflow 10
$(ASSETS_DIR_NAME)/$(TILESETDIR)/secondary/battle_tower/tiles.png%.lz: GFX_OPTS := -overflow 16

graphics/fonts/font0_jpn.1bpp: graphics/fonts/font0_jpn.png
	$(RSFONT) $< $@ 240 1

graphics/fonts/font1_jpn.1bpp: graphics/fonts/font1_jpn.png
	$(RSFONT) $< $@ 256 0

graphics/fonts/font3_jpn.4bpp: graphics/fonts/font3_jpn.png
	$(RSFONT) $< $@ 252 2

graphics/fonts/font4_jpn.4bpp: graphics/fonts/font4_jpn.png
	$(RSFONT) $< $@ 220 0

graphics/fonts/font0_lat.1bpp: graphics/fonts/font0_lat.png
	$(RSFONT) $< $@ 256 1

graphics/fonts/font1_lat.1bpp: graphics/fonts/font1_lat.png
	$(RSFONT) $< $@ 256 0

graphics/fonts/font3_lat.4bpp: graphics/fonts/font3_lat.png
	$(RSFONT) $< $@ 254 1

graphics/fonts/german/font3_lat.4bpp: graphics/fonts/german/font3_lat.png
	$(RSFONT) $< $@ 254 1

graphics/fonts/font3_lat_rev1.4bpp: graphics/fonts/font3_lat_rev1.png
	$(RSFONT) $< $@ 254 1

graphics/fonts/font4_lat.4bpp: graphics/fonts/font4_lat.png
	$(RSFONT) $< $@ 220 0

graphics/fonts/font4_lat_rev1.4bpp: graphics/fonts/font4_lat_rev1.png
	$(RSFONT) $< $@ 220 0

graphics/fonts/font6_braille.1bpp: graphics/fonts/font6_braille.png
	$(RSFONT) $< $@ 192 0

#### Pokemon Storage System ####

PSSGFXDIR := graphics/pokemon_storage

$(PSSGFXDIR)/header.4bpp: GFX_OPTS := -num_tiles 47

$(PSSGFXDIR)/misc1.4bpp: GFX_OPTS := -num_tiles 91

$(PSSGFXDIR)/wallpapers/forest/frame.4bpp: GFX_OPTS := -num_tiles 49
$(PSSGFXDIR)/wallpapers/forest/tiles.4bpp: $(PSSGFXDIR)/wallpapers/forest/frame.4bpp $(PSSGFXDIR)/wallpapers/forest/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/forest/frame.4bpp $(PSSGFXDIR)/wallpapers/forest/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/city/frame.4bpp: GFX_OPTS := -num_tiles 37
$(PSSGFXDIR)/wallpapers/city/tiles.4bpp: $(PSSGFXDIR)/wallpapers/city/frame.4bpp $(PSSGFXDIR)/wallpapers/city/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/city/frame.4bpp $(PSSGFXDIR)/wallpapers/city/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/desert/frame.4bpp: GFX_OPTS := -num_tiles 48
$(PSSGFXDIR)/wallpapers/desert/tiles.4bpp: $(PSSGFXDIR)/wallpapers/desert/frame.4bpp $(PSSGFXDIR)/wallpapers/desert/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/desert/frame.4bpp $(PSSGFXDIR)/wallpapers/desert/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/savanna/frame.4bpp: GFX_OPTS := -num_tiles 40
$(PSSGFXDIR)/wallpapers/savanna/tiles.4bpp: $(PSSGFXDIR)/wallpapers/savanna/frame.4bpp $(PSSGFXDIR)/wallpapers/savanna/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/savanna/frame.4bpp $(PSSGFXDIR)/wallpapers/savanna/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/crag/frame.4bpp: GFX_OPTS := -num_tiles 46
$(PSSGFXDIR)/wallpapers/crag/tiles.4bpp: $(PSSGFXDIR)/wallpapers/crag/frame.4bpp $(PSSGFXDIR)/wallpapers/crag/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/crag/frame.4bpp $(PSSGFXDIR)/wallpapers/crag/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/volcano/frame.4bpp: GFX_OPTS := -num_tiles 49
$(PSSGFXDIR)/wallpapers/volcano/tiles.4bpp: $(PSSGFXDIR)/wallpapers/volcano/frame.4bpp $(PSSGFXDIR)/wallpapers/volcano/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/volcano/frame.4bpp $(PSSGFXDIR)/wallpapers/volcano/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/snow/frame.4bpp: GFX_OPTS := -num_tiles 46
$(PSSGFXDIR)/wallpapers/snow/tiles.4bpp: $(PSSGFXDIR)/wallpapers/snow/frame.4bpp $(PSSGFXDIR)/wallpapers/snow/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/snow/frame.4bpp $(PSSGFXDIR)/wallpapers/snow/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/cave/frame.4bpp: GFX_OPTS := -num_tiles 57
$(PSSGFXDIR)/wallpapers/cave/tiles.4bpp: $(PSSGFXDIR)/wallpapers/cave/frame.4bpp $(PSSGFXDIR)/wallpapers/cave/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/cave/frame.4bpp $(PSSGFXDIR)/wallpapers/cave/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/beach/frame.4bpp: GFX_OPTS := -num_tiles 48
$(PSSGFXDIR)/wallpapers/beach/tiles.4bpp: $(PSSGFXDIR)/wallpapers/beach/frame.4bpp $(PSSGFXDIR)/wallpapers/beach/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/beach/frame.4bpp $(PSSGFXDIR)/wallpapers/beach/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/seafloor/frame.4bpp: GFX_OPTS := -num_tiles 45
$(PSSGFXDIR)/wallpapers/seafloor/tiles.4bpp: $(PSSGFXDIR)/wallpapers/seafloor/frame.4bpp $(PSSGFXDIR)/wallpapers/seafloor/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/seafloor/frame.4bpp $(PSSGFXDIR)/wallpapers/seafloor/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/river/frame.4bpp: GFX_OPTS := -num_tiles 57
$(PSSGFXDIR)/wallpapers/river/tiles.4bpp: $(PSSGFXDIR)/wallpapers/river/frame.4bpp $(PSSGFXDIR)/wallpapers/river/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/river/frame.4bpp $(PSSGFXDIR)/wallpapers/river/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/sky/frame.4bpp: GFX_OPTS := -num_tiles 45
$(PSSGFXDIR)/wallpapers/sky/tiles.4bpp: $(PSSGFXDIR)/wallpapers/sky/frame.4bpp $(PSSGFXDIR)/wallpapers/sky/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/sky/frame.4bpp $(PSSGFXDIR)/wallpapers/sky/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/polkadot/frame.4bpp: GFX_OPTS := -num_tiles 34
$(PSSGFXDIR)/wallpapers/polkadot/tiles.4bpp: $(PSSGFXDIR)/wallpapers/polkadot/frame.4bpp $(PSSGFXDIR)/wallpapers/polkadot/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/polkadot/frame.4bpp $(PSSGFXDIR)/wallpapers/polkadot/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/pokecenter/bg.4bpp: GFX_OPTS := -num_tiles 38
$(PSSGFXDIR)/wallpapers/pokecenter/tiles.4bpp: $(PSSGFXDIR)/wallpapers/pokecenter/frame.4bpp $(PSSGFXDIR)/wallpapers/pokecenter/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/pokecenter/frame.4bpp $(PSSGFXDIR)/wallpapers/pokecenter/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/machine/frame.4bpp: GFX_OPTS := -num_tiles 46
$(PSSGFXDIR)/wallpapers/machine/tiles.4bpp: $(PSSGFXDIR)/wallpapers/machine/frame.4bpp $(PSSGFXDIR)/wallpapers/machine/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/machine/frame.4bpp $(PSSGFXDIR)/wallpapers/machine/bg.4bpp >$@

$(PSSGFXDIR)/wallpapers/plain/frame.4bpp: GFX_OPTS := -num_tiles 18
$(PSSGFXDIR)/wallpapers/plain/tiles.4bpp: $(PSSGFXDIR)/wallpapers/plain/frame.4bpp $(PSSGFXDIR)/wallpapers/plain/bg.4bpp
	@cat $(PSSGFXDIR)/wallpapers/plain/frame.4bpp $(PSSGFXDIR)/wallpapers/plain/bg.4bpp >$@


#### Intro ####

INTROGFXDIR := graphics/intro

$(INTROGFXDIR)/scene_1/drops_logo.4bpp: $(INTROGFXDIR)/scene_1/drops.4bpp $(INTROGFXDIR)/scene_1/logo.4bpp
	@cat $(INTROGFXDIR)/scene_1/drops.4bpp $(INTROGFXDIR)/scene_1/logo.4bpp >$@

$(INTROGFXDIR)/scene_1/bg.4bpp: $(INTROGFXDIR)/scene_1/bg_base.4bpp $(INTROGFXDIR)/scene_1/bg_leaves.4bpp
	@cat $(INTROGFXDIR)/scene_1/bg_base.4bpp $(INTROGFXDIR)/scene_1/bg_leaves.4bpp >$@

$(INTROGFXDIR)/scene_3/battle_effects.4bpp: $(INTROGFXDIR)/scene_3/battle_star.4bpp $(INTROGFXDIR)/scene_3/battle_attack.4bpp $(INTROGFXDIR)/scene_3/battle_explosion.4bpp
	@cat $(INTROGFXDIR)/scene_3/battle_star.4bpp $(INTROGFXDIR)/scene_3/battle_attack.4bpp $(INTROGFXDIR)/scene_3/battle_explosion.4bpp >$@

$(INTROGFXDIR)/copyright.4bpp: GFX_OPTS := -num_tiles 43
$(INTROGFXDIR)/german/copyright.4bpp: GFX_OPTS := -num_tiles 47


#### Title Screen ####

TITLEGFXDIR := graphics/title_screen

$(TITLEGFXDIR)/press_start.4bpp: GFX_OPTS := -num_tiles 41


#### Interface ####

MENUGFXDIR := graphics/interface

$(MENUGFXDIR)/wordgroup_frame.4bpp: GFX_OPTS := -num_tiles 65
$(MENUGFXDIR)/german/wordgroup_frame.4bpp: GFX_OPTS := -num_tiles 76

$(MENUGFXDIR)/party_menu_misc.4bpp: GFX_OPTS := -num_tiles 116

$(MENUGFXDIR)/mon_markings_menu.4bpp: GFX_OPTS := -num_tiles 41

graphics/summary_screen/tiles.4bpp: GFX_OPTS := -num_tiles 217



#### Battle Interface ####

BATTLEINTERFACEDIR := graphics/battle_interface

$(BATTLEINTERFACEDIR)/battle_bar.4bpp: $(BATTLEINTERFACEDIR)/hpbar_anim_unused.4bpp $(BATTLEINTERFACEDIR)/numbers1.4bpp $(BATTLEINTERFACEDIR)/numbers2.4bpp
	@cat $(BATTLEINTERFACEDIR)/hpbar_anim_unused.4bpp $(BATTLEINTERFACEDIR)/numbers1.4bpp $(BATTLEINTERFACEDIR)/numbers2.4bpp >$@

#### PokeNav ####

PKNAVGFXDIR := graphics/pokenav

$(PKNAVGFXDIR)/condition/search_results.gbapal: $(PKNAVGFXDIR)/condition/search_results.png
	$(GBAGFX) $< $@ $(GFX_OPTS)

$(PKNAVGFXDIR)/region_map/map.8bpp: GFX_OPTS := -num_tiles 233

$(PKNAVGFXDIR)/device_outline.4bpp: GFX_OPTS := -num_tiles 43

$(PKNAVGFXDIR)/options/options.4bpp: $(PKNAVGFXDIR)/options/hoenn_map.4bpp $(PKNAVGFXDIR)/options/condition.4bpp $(PKNAVGFXDIR)/options/trainers_eyes.4bpp $(PKNAVGFXDIR)/options/ribbons.4bpp $(PKNAVGFXDIR)/options/switch_off.4bpp
	@cat $(PKNAVGFXDIR)/options/hoenn_map.4bpp $(PKNAVGFXDIR)/options/condition.4bpp $(PKNAVGFXDIR)/options/trainers_eyes.4bpp $(PKNAVGFXDIR)/options/ribbons.4bpp $(PKNAVGFXDIR)/options/switch_off.4bpp >$@

$(PKNAVGFXDIR)/options/german/options.4bpp: $(PKNAVGFXDIR)/options/german/hoenn_map.4bpp $(PKNAVGFXDIR)/options/german/condition.4bpp $(PKNAVGFXDIR)/options/german/trainers_eyes.4bpp $(PKNAVGFXDIR)/options/german/ribbons.4bpp $(PKNAVGFXDIR)/options/german/switch_off.4bpp
	@cat $^ >$@

$(PKNAVGFXDIR)/options/condition_search.4bpp: $(PKNAVGFXDIR)/options/cool.4bpp $(PKNAVGFXDIR)/options/beauty.4bpp $(PKNAVGFXDIR)/options/cute.4bpp $(PKNAVGFXDIR)/options/smart.4bpp $(PKNAVGFXDIR)/options/tough.4bpp $(PKNAVGFXDIR)/options/cancel.4bpp
	@cat $(PKNAVGFXDIR)/options/cool.4bpp $(PKNAVGFXDIR)/options/beauty.4bpp $(PKNAVGFXDIR)/options/cute.4bpp $(PKNAVGFXDIR)/options/smart.4bpp $(PKNAVGFXDIR)/options/tough.4bpp $(PKNAVGFXDIR)/options/cancel.4bpp >$@

$(PKNAVGFXDIR)/options/german/condition_search.4bpp: $(PKNAVGFXDIR)/options/german/cool.4bpp $(PKNAVGFXDIR)/options/german/beauty.4bpp $(PKNAVGFXDIR)/options/german/cute.4bpp $(PKNAVGFXDIR)/options/german/smart.4bpp $(PKNAVGFXDIR)/options/german/tough.4bpp $(PKNAVGFXDIR)/options/german/cancel.4bpp
	@cat $^ >$@


#### Trade ####

TRADEGFXDIR := graphics/trade

$(TRADEGFXDIR)/gba_affine.8bpp: GFX_OPTS := -num_tiles 129

$(TRADEGFXDIR)/menu.4bpp: GFX_OPTS := -num_tiles 148


#### Casino ####

REELGFXDIR := graphics/slot_machine
ROULGFXDIR := graphics/roulette

$(REELGFXDIR)/reel_time_gfx.4bpp: $(REELGFXDIR)/reel_time_pikachu.4bpp $(REELGFXDIR)/reel_time_machine.4bpp
	@cat $(REELGFXDIR)/reel_time_pikachu.4bpp $(REELGFXDIR)/reel_time_machine.4bpp >$@

$(ROULGFXDIR)/roulette_tilt.4bpp: $(ROULGFXDIR)/shroomish.4bpp $(ROULGFXDIR)/tailow.4bpp
	@cat $(ROULGFXDIR)/shroomish.4bpp $(ROULGFXDIR)/tailow.4bpp >$@

$(ROULGFXDIR)/wheel_icons.4bpp: $(ROULGFXDIR)/wynaut.4bpp $(ROULGFXDIR)/azurill.4bpp $(ROULGFXDIR)/skitty.4bpp $(ROULGFXDIR)/makuhita.4bpp
	@cat $(ROULGFXDIR)/wynaut.4bpp $(ROULGFXDIR)/azurill.4bpp $(ROULGFXDIR)/skitty.4bpp $(ROULGFXDIR)/makuhita.4bpp >$@


#### Battle Animations ####

BTLANMSPRGFXDIR := graphics/battle_anims/sprites
MASKSGFXDIR := graphics/battle_anims/masks

$(BTLANMSPRGFXDIR)/spark.4bpp: $(BTLANMSPRGFXDIR)/spark_0.4bpp $(BTLANMSPRGFXDIR)/spark_1.4bpp
	@cat $(BTLANMSPRGFXDIR)/spark_0.4bpp $(BTLANMSPRGFXDIR)/spark_1.4bpp >$@

$(BTLANMSPRGFXDIR)/ice_cube.4bpp: $(BTLANMSPRGFXDIR)/ice_cube_0.4bpp $(BTLANMSPRGFXDIR)/ice_cube_1.4bpp $(BTLANMSPRGFXDIR)/ice_cube_2.4bpp $(BTLANMSPRGFXDIR)/ice_cube_3.4bpp
	@cat $(BTLANMSPRGFXDIR)/ice_cube_0.4bpp $(BTLANMSPRGFXDIR)/ice_cube_1.4bpp $(BTLANMSPRGFXDIR)/ice_cube_2.4bpp $(BTLANMSPRGFXDIR)/ice_cube_3.4bpp >$@

$(BTLANMSPRGFXDIR)/mud_sand.4bpp: $(BTLANMSPRGFXDIR)/mud_sand_0.4bpp $(BTLANMSPRGFXDIR)/mud_sand_1.4bpp
	@cat $(BTLANMSPRGFXDIR)/mud_sand_0.4bpp $(BTLANMSPRGFXDIR)/mud_sand_1.4bpp >$@

$(BTLANMSPRGFXDIR)/ice_crystals.4bpp: $(BTLANMSPRGFXDIR)/ice_crystals_0.4bpp $(BTLANMSPRGFXDIR)/ice_crystals_1.4bpp $(BTLANMSPRGFXDIR)/ice_crystals_2.4bpp $(BTLANMSPRGFXDIR)/ice_crystals_3.4bpp $(BTLANMSPRGFXDIR)/ice_crystals_4.4bpp
	@cat $(BTLANMSPRGFXDIR)/ice_crystals_0.4bpp $(BTLANMSPRGFXDIR)/ice_crystals_1.4bpp $(BTLANMSPRGFXDIR)/ice_crystals_2.4bpp $(BTLANMSPRGFXDIR)/ice_crystals_3.4bpp $(BTLANMSPRGFXDIR)/ice_crystals_4.4bpp >$@

$(BTLANMSPRGFXDIR)/flower.4bpp: $(BTLANMSPRGFXDIR)/flower_0.4bpp $(BTLANMSPRGFXDIR)/flower_1.4bpp
	@cat $(BTLANMSPRGFXDIR)/flower_0.4bpp $(BTLANMSPRGFXDIR)/flower_1.4bpp >$@

$(MASKSGFXDIR)/unused_level_up.4bpp: GFX_OPTS := -num_tiles 14


#### Battle Transition

BATTRANSGFXDIR := graphics/battle_transitions

$(BATTRANSGFXDIR)/vs_frame.4bpp: GFX_OPTS := -num_tiles 16


#### Contest ####

CONTESTGFXDIR := graphics/contest

$(CONTESTGFXDIR)/nextturn.4bpp: GFX_OPTS := -num_tiles 8


#### Picture Frame ####

PICFRAMEGFXDIR := graphics/picture_frame

$(PICFRAMEGFXDIR)/lobby.4bpp: GFX_OPTS := -num_tiles 86


#### Move Types ####

TYPESGFXDIR := graphics/types

types := normal fight flying poison ground rock bug ghost steel mystery fire water grass electric psychic ice dragon dark
contest_types := cool beauty cute smart tough

$(TYPESGFXDIR)/move_types.4bpp: $(types:%=$(TYPESGFXDIR)/%.4bpp) $(contest_types:%=$(TYPESGFXDIR)/contest_%.4bpp)
	@cat $^ >$@

$(TYPESGFXDIR)/german/move_types.4bpp: $(foreach type,$(types),$(TYPESGFXDIR)/$(if $(filter normal mystery,$(type)),,german/)$(type).4bpp) $(contest_types:%=$(TYPESGFXDIR)/german/contest_%.4bpp)
	@cat $^ >$@

$(TYPESGFXDIR)/move_types.gbapal: $(TYPESGFXDIR)/move_types_1.gbapal $(TYPESGFXDIR)/move_types_2.gbapal $(TYPESGFXDIR)/move_types_3.gbapal
	@cat $(TYPESGFXDIR)/move_types_1.gbapal $(TYPESGFXDIR)/move_types_2.gbapal $(TYPESGFXDIR)/move_types_3.gbapal >$@


#### Miscellaneous ####

MISCGFXDIR := graphics/misc

$(MISCGFXDIR)/hof.4bpp: GFX_OPTS := -num_tiles 37

graphics/credits/the_end_copyright.4bpp: GFX_OPTS := -num_tiles 90
graphics/credits/german/the_end_copyright.4bpp: GFX_OPTS := -num_tiles 92

STARTERCHOOSEGFXDIR := graphics/starter_choose

$(STARTERCHOOSEGFXDIR)/tiles.4bpp: $(STARTERCHOOSEGFXDIR)/birch_bag.4bpp $(STARTERCHOOSEGFXDIR)/birch_grass.4bpp
	@cat $(STARTERCHOOSEGFXDIR)/birch_bag.4bpp $(STARTERCHOOSEGFXDIR)/birch_grass.4bpp >$@

WALLCLOCKGFXDIR := graphics/wallclock

$(WALLCLOCKGFXDIR)/hand.4bpp: $(WALLCLOCKGFXDIR)/hands.4bpp $(WALLCLOCKGFXDIR)/am_pm.4bpp
	@cat $(WALLCLOCKGFXDIR)/hands.4bpp $(WALLCLOCKGFXDIR)/am_pm.4bpp >$@


#### Unused ####

UNUSEDGFXDIR := graphics/unused
JPCONTESTGFXDIR := graphics/contest/japanese

$(UNUSEDGFXDIR)/redyellowgreen_frame.bin: $(UNUSEDGFXDIR)/red_frame.bin $(UNUSEDGFXDIR)/yellow_frame.bin $(UNUSEDGFXDIR)/green_frame.bin $(UNUSEDGFXDIR)/blank_frame.bin
	@cat $(UNUSEDGFXDIR)/red_frame.bin $(UNUSEDGFXDIR)/yellow_frame.bin $(UNUSEDGFXDIR)/green_frame.bin $(UNUSEDGFXDIR)/blank_frame.bin >$@

$(UNUSEDGFXDIR)/color_frames.4bpp: GFX_OPTS := -num_tiles 353

$(JPCONTESTGFXDIR)/composite_1.4bpp: $(JPCONTESTGFXDIR)/frame_1.4bpp $(JPCONTESTGFXDIR)/floor.4bpp $(JPCONTESTGFXDIR)/frame_2.4bpp $(JPCONTESTGFXDIR)/symbols.4bpp $(JPCONTESTGFXDIR)/meter.4bpp $(JPCONTESTGFXDIR)/letters.4bpp $(JPCONTESTGFXDIR)/numbers.4bpp
	@cat $(JPCONTESTGFXDIR)/frame_1.4bpp $(JPCONTESTGFXDIR)/floor.4bpp $(JPCONTESTGFXDIR)/frame_2.4bpp $(JPCONTESTGFXDIR)/symbols.4bpp $(JPCONTESTGFXDIR)/meter.4bpp $(JPCONTESTGFXDIR)/letters.4bpp $(JPCONTESTGFXDIR)/numbers.4bpp >$@

$(JPCONTESTGFXDIR)/composite_2.4bpp: $(JPCONTESTGFXDIR)/interface.4bpp $(JPCONTESTGFXDIR)/audience.4bpp
	@cat $(JPCONTESTGFXDIR)/interface.4bpp $(JPCONTESTGFXDIR)/audience.4bpp >$@

$(UNUSEDGFXDIR)/obi_palpak1.gbapal: $(UNUSEDGFXDIR)/old_pal1.gbapal $(UNUSEDGFXDIR)/old_pal2.gbapal $(UNUSEDGFXDIR)/old_pal3.gbapal
	@cat $(UNUSEDGFXDIR)/old_pal1.gbapal $(UNUSEDGFXDIR)/old_pal2.gbapal $(UNUSEDGFXDIR)/old_pal3.gbapal >$@

$(UNUSEDGFXDIR)/obi_palpak3.gbapal: $(UNUSEDGFXDIR)/old_pal5.gbapal $(UNUSEDGFXDIR)/old_pal6.gbapal $(UNUSEDGFXDIR)/old_pal7.gbapal
	@cat $(UNUSEDGFXDIR)/old_pal5.gbapal $(UNUSEDGFXDIR)/old_pal6.gbapal $(UNUSEDGFXDIR)/old_pal7.gbapal >$@

$(UNUSEDGFXDIR)/obi1.4bpp: $(UNUSEDGFXDIR)/old_bulbasaur.4bpp $(UNUSEDGFXDIR)/old_charizard.4bpp
	@cat $(UNUSEDGFXDIR)/old_bulbasaur.4bpp $(UNUSEDGFXDIR)/old_charizard.4bpp >$@

$(UNUSEDGFXDIR)/obi2.4bpp: $(UNUSEDGFXDIR)/old_bulbasaur2.4bpp $(UNUSEDGFXDIR)/old_battle_interface_1.4bpp $(UNUSEDGFXDIR)/old_battle_interface_2.4bpp $(UNUSEDGFXDIR)/old_battle_interface_3.4bpp
	@cat $(UNUSEDGFXDIR)/old_bulbasaur2.4bpp $(UNUSEDGFXDIR)/old_battle_interface_1.4bpp $(UNUSEDGFXDIR)/old_battle_interface_2.4bpp $(UNUSEDGFXDIR)/old_battle_interface_3.4bpp >$@

graphics/bag/german/check_berry.4bpp: GFX_OPTS := -num_tiles 97
