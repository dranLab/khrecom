// ATK_KIND and ATK_ATTR. The original's .mdebug shows a separate header for these two enums (always adjacent, in
// this order, in 160 units, also in units without CollParam.h's or BattleEnemy.h's types) but doesn't record its
// name, so the file name is ours (user decision 2026-11-20; the same approach as System/Graphic/LightData.h for the
// light structs).
#ifndef GAME_ATTACKKIND_H
#define GAME_ATTACKKIND_H

enum ATK_KIND {
    ATK_KIND_NONE = 0,
    ATK_KIND_DMG_SMALL = 1,
    ATK_KIND_DMG_BIG = 2,
    ATK_KIND_DMG_BLOWN = 3,
    ATK_KIND_DMG_TOSS = 4,
    ATK_KIND_DMG_BEAT = 5,
    ATK_KIND_DMG_VOLLEY = 6,
    ATK_KIND_STUN = 7,
    ATK_KIND_STOP = 8,
    ATK_KIND_BIND = 9,
    ATK_KIND_CONFUSE = 10,
    ATK_KIND_TERROR = 11,
    ATK_KIND_FREEZE = 12,
    ATK_KIND_GRAVITY = 13,
    ATK_KIND_DEGENERATOR = 14,
    ATK_KIND_DEGENERATE = 15,
    ATK_KIND_SHOCK = 16,
    ATK_KIND_TORNADO = 17,
    ATK_KIND_QUAKE = 18,
    ATK_KIND_SYNCHRO = 19,
    ATK_KIND_MAGNET = 20,
    ATK_KIND_DRAIN = 21,
    ATK_KIND_SUSPEND = 22,
    ATK_KIND_ABSOLUTE_STOP = 23,
    ATK_KIND_BANANA_SKIN = 24,
    ATK_KIND_RECOVER = 25,
    ATK_KIND_WITHOUT = 26,
    ATK_KIND_BLADE_STORM = 27,
    ATK_KIND_THUNDER = 28,
    ATK_KIND_THUNDRA = 29,
    ATK_KIND_THUNDAGA = 30,
    ATK_KIND_DEGENERATE_BREAK = 31,
    ATK_KIND_DARK_PUNISHER = 32,
    ATK_KIND_PRONOUNCE = 33,
    ATK_KIND_DEATH = 34,
    ATK_KIND_DISCARD = 35,
    ATK_KIND_GM_DAMAGE = 36,
    ATK_KIND_GM_FAINT = 37,
    ATK_KIND_GM_BIG_DAMAGE = 38,
    ATK_KIND_GM_JACK_BOX = 39,
    ATK_KIND_GM_TENTACLE = 40,
    ATK_KIND_GM_DECISION = 41,
    ATK_KIND_GM_CONFUSE = 42
};

enum ATK_ATTR {
    ATK_ATTR_PHYSICAL = 0,
    ATK_ATTR_NONE = 1,
    ATK_ATTR_FIRE = 2,
    ATK_ATTR_ICE = 3,
    ATK_ATTR_THUNDER = 4,
    ATK_ATTR_SPECIAL = 5,
    ATK_ATTR_MAX = 6
};

#endif // GAME_ATTACKKIND_H
