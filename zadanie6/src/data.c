/*
 *  Definicie
 */

#include "data.h"

// databaza predmetov, ktore moze mat bojova jednotka v inventari
const ITEM items[NUMBER_OF_ITEMS] = {
        // predmety, ktore zaberaju 1 slot, zoradene podla atributu 'att'
        {.name = "wand", .description = "A magical staff that lets you strike from afar. Deals decent damage and affects enemies within a radius. Perfect for mages who prefer to stay at a distance while hitting multiple targets.", .att = 12, .def = 4, .slots = 1, .range = 4, .radius = 2}, // kuzelna palica
        {.name = "fireball", .description = "A powerful explosive spell that bursts on impact, damaging all enemies in a large radius. Ideal for crowd control and area denial, but requires careful aim.", .att = 11, .def = 0, .slots = 1, .range = 3, .radius = 3}, // ohniva gula
        {.name = "sword", .description = "A classic melee weapon offering balanced attack and defense. Reliable in close combat, it's a staple for any frontline warrior.", .att = 9, .def = 2, .slots = 1, .range = 0, .radius = 0}, // mec
        {.name = "spear", .description = "A long weapon with extended reach. Can strike enemies at a short distance and hit multiple targets in a small radius. Great for keeping threats at bay.", .att = 6, .def = 1, .slots = 1, .range = 1, .radius = 1}, // ostep
        {.name = "dagger", .description = "A fast and light weapon suited for quick strikes. Though low in damage, it's ideal for stealthy or agile fighters looking for speed over power.", .att = 4, .def = 0, .slots = 1, .range = 0, .radius = 0}, // dyka
        {.name = "rock", .description = "A throwable object that deals moderate area damage. Not fancy, but practical in a pinch when you need a ranged option with a bit of splash.",.att = 3, .def = 0, .slots = 1, .range = 2, .radius = 1}, // skala
        {.name = "armor", .description = "Heavy protective gear that significantly boosts defense. Offers minimal attack power, but makes the wearer much harder to kill.", .att = 2, .def = 7, .slots = 1, .range = 0, .radius = 0}, // brnenie
        {.name = "shield", .description = "A solid defense tool that blocks incoming damage and adds a small attack bonus. Essential for those who protect allies or hold the line.", .att = 2, .def = 6, .slots = 1, .range = 0, .radius = 0}, // stit
        {.name = "gloves", .description = "Enhances grip and hand protection. Provides modest defense and a slight attack boost. Useful for light fighters or as supplementary gear.", .att = 1, .def = 4, .slots = 1, .range = 0, .radius = 0}, // rukavice
        {.name = "helmet", .description = "Protects the head from critical hits. While it adds only a little attack, it offers solid defense and rounds out your protective gear.", .att = 1, .def = 5, .slots = 1, .range = 0, .radius = 0}, // helma
        {.name = "aura", .description = "A magical barrier that increases your defense significantly. It’s passive but powerful, providing lasting protection throughout battle.", .att = 0, .def = 8, .slots = 1, .range = 0, .radius = 0}, // ochranna aura

        // predmety, ktore zaberaju 2 sloty, zoradene podla atributu 'att'
        {.name = "cannon", .description = "A devastating siege weapon with massive range and area damage. Destroys groups of enemies with one shot, but takes up both slots.", .att = 12, .def = 0, .slots = 2, .range = 4, .radius = 4}, // kanon
        {.name = "axe", .description = "A heavy weapon delivering powerful strikes. Combines high attack with decent defense, making it great for offensive warriors.", .att = 10, .def = 2, .slots = 2, .range = 1, .radius = 1}, // sekera
        {.name = "hammer", .description = "Delivers crushing blows and can affect multiple enemies within a radius. Especially effective against armored foes.", .att = 8, .def = 2, .slots = 2, .range = 1, .radius = 2}, // kladivo
        {.name = "crossbow", .description = "A precise, long-range weapon ideal for picking off enemies from afar. Requires two slots but offers reliable ranged firepower.",.att = 5, .def = 1, .slots = 2, .range = 3, .radius = 0}, // kusa
        {.name = "slingshot", .description = "A simple ranged weapon for quick, mid-range attacks. Low damage, but good for harassing enemies from a distance with minimal risk.", .att = 2, .def = 0, .slots = 2, .range = 2, .radius = 1} // prak
};
