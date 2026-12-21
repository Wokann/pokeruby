$(INTERFACEGFXDIR)/wordgroup_frame.4bpp: $(INTERFACEGFXDIR)/wordgroup_frame.png
	$(GFX) $< $@ -num_tiles 76

graphics/bag/check_berry.4bpp: graphics/bag/check_berry.png
	$(GFX) $< $@ -num_tiles 97

$(INTROGFXDIR)/copyright.4bpp: $(INTROGFXDIR)/copyright.png
	$(GFX) $< $@ -num_tiles 47

graphics/credits/the_end_copyright.4bpp: graphics/credits/the_end_copyright.png
	$(GFX) $< $@ -num_tiles 92

$(TILESETDIR)/secondary/shop/tiles.4bpp: $(TILESETDIR)/secondary/shop/tiles.png
	$(GFX) $< $@ -num_tiles 503
