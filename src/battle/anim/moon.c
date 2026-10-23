#include "global.h"
#include "battle_anim.h"
#include "trig.h"
#include "sound.h"

static void AnimMoon(struct Sprite *sprite);
static void AnimMoon_Step(struct Sprite *sprite);

// moon (shows a moon image.)
// Used in Moonlight.

const struct SpriteTemplate gMoonSpriteTemplate =
{
    .tileTag = ANIM_TAG_MOON,
    .paletteTag = ANIM_TAG_MOON,
    .oam = &gOamData_AffineOff_ObjBlend_64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = AnimMoon,
};

static void AnimMoon(struct Sprite *sprite)
{
    if (IsContest())
    {
        sprite->x = 0x30;
        sprite->y = 0x28;
    }
    else
    {
        sprite->x = gBattleAnimArgs[0];
        sprite->y = gBattleAnimArgs[1];
    }

    sprite->oam.shape = SPRITE_SHAPE(64x64);
    sprite->oam.size = SPRITE_SIZE(64x64);
    sprite->data[0] = 0;
    sprite->callback = AnimMoon_Step;
}

static void AnimMoon_Step(struct Sprite *sprite)
{
    if (sprite->data[0])
        DestroyAnimSprite(sprite);
}
