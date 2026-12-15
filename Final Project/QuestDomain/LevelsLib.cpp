#include "LevelsLib.hpp"
#include "ScenesLib.hpp"
#include "NotesLib.hpp"
#include "WeaponsLib.hpp"
#include "EnemiesLib.hpp"
#include "TownsfolkLib.hpp"
#include "LightSourcesLib.hpp"
#include "CluesLib.hpp"
#include "ContainersLib.hpp"
#include "ConsumablesLib.hpp"
#include "OraclesLib.hpp"

namespace GameObjectsLib
{
    std::unique_ptr<Level>createPlainsLevel()
    {
        std::unique_ptr<Level> level =
            std::make_unique<Level>(
                PLAINS_LEVEL_ID,
                PLAINS_LEVEL_NAME,
                "Wide open plains."
            );

        // Create scenes
        level->addScene(GameObjectsLib::createValleyScene());
        level->addScene(GameObjectsLib::createStoneArchScene());
        level->addScene(GameObjectsLib::createBrook());
        level->addScene(GameObjectsLib::createCaveEntrance());
        level->addScene(GameObjectsLib::createCave());
        level->addScene(GameObjectsLib::createCaveBelly());

        // Connect scenes
        level->connect(
            GameObjectsLib::VALLEY_SCENE_ID,
            Direction::North,
            GameObjectsLib::STONEARCH_SCENE_ID
        );

        level->connect(
            GameObjectsLib::STONEARCH_SCENE_ID,
            Direction::East,
            GameObjectsLib::BROOK_SCENE_ID
        );

        level->connect(
            GameObjectsLib::BROOK_SCENE_ID,
            Direction::East,
            GameObjectsLib::CAVE_ENTRANCE_SCENE_ID
        );

        level->connect(
            GameObjectsLib::CAVE_ENTRANCE_SCENE_ID,
            Direction::Down,
            GameObjectsLib::CAVE_SCENE_ID,
            false
        );

        level->connect(
            GameObjectsLib::CAVE_SCENE_ID,
            Direction::Down,
            GameObjectsLib::CAVE_BELLY_SCENE_ID
        );

        // set starting scene
        level->setStart(GameObjectsLib::VALLEY_SCENE_ID);

        //level->addCharacter(GameObjectsLib::createRat(), GameObjectsLib::STONEARCH_SCENE_ID);
        level->scene(GameObjectsLib::STONEARCH_SCENE_ID)->
            addItem(GameObjectsLib::
                createLeaflet(
                    ANSI_BOLDTEXT + ANSI_UNDERLINETEXT +
                    "Thanks!" +
                    ANSI_RESETTEXT +
                    "\n\n" +
                    ANSI_ITALICTEXT +
                    "     Thanks for playing!" +
                    ANSI_RESETTEXT));

        level->scene(GameObjectsLib::STONEARCH_SCENE_ID)->addItem(GameObjectsLib::createPotion());
        level->scene(GameObjectsLib::STONEARCH_SCENE_ID)->addItem(GameObjectsLib::createTorch());
        level->scene(GameObjectsLib::STONEARCH_SCENE_ID)->addItem(GameObjectsLib::createRustySword());

        level->scene(GameObjectsLib::BROOK_SCENE_ID)->addItem(GameObjectsLib::createSword());
        level->addCharacter(GameObjectsLib::createYoungTroll(), GameObjectsLib::CAVE_ENTRANCE_SCENE_ID);

        // adding an item
        level->scene(GameObjectsLib::CAVE_ENTRANCE_SCENE_ID)->addItem(GameObjectsLib::createFootprints());

        // adding a character
        level->addCharacter(GameObjectsLib::createAdultTroll(), GameObjectsLib::CAVE_BELLY_SCENE_ID);

        // setting scene darkness
        level->scene(GameObjectsLib::CAVE_BELLY_SCENE_ID)->setDark(true);

        return level;
    }

    std::unique_ptr<Level>createCryptLevel() {
        std::unique_ptr<Level> level =
            std::make_unique<Level>(
                CRYPT_LEVEL_ID,
                CRYPT_LEVEL_NAME,
                CRYPT_LEVEL_DESC
            );

        // Create scenes
        level->addScene(GameObjectsLib::createCampScene());
        level->addScene(GameObjectsLib::createEntranceScene());
        level->addScene(GameObjectsLib::createEntrywayScene());

        // Connect scenes
        level->connect(GameObjectsLib::CAMP_SCENE_ID, Direction::North, GameObjectsLib::ENTRANCE_SCENE_ID);
        level->connect(GameObjectsLib::ENTRANCE_SCENE_ID, Direction::North, GameObjectsLib::ENTRYWAY_SCENE_ID, false);

        // set starting scene
        level->setStart(GameObjectsLib::CAMP_SCENE_ID);

        //level->addCharacter(GameObjectsLib::createRat(), GameObjectsLib::STONEARCH_SCENE_ID);
        level->scene(GameObjectsLib::CAMP_SCENE_ID)->
            addItem(GameObjectsLib::
                createLeaflet(
                    ANSI_ITALICTEXT +
                    "     \n\n...The crypt of an ancient pharaoh has been discovered... ...estimated to be over 1000 years old. "
                    "The pharaoh... ...buried with all his treasure has not yet been found." +
                    ANSI_RESETTEXT));

        level->scene(GameObjectsLib::CAMP_SCENE_ID)->addItem(GameObjectsLib::createBackpack());
        level->scene(GameObjectsLib::CAMP_SCENE_ID)->addItem(GameObjectsLib::createShovel());

        level->addCharacter(GameObjectsLib::createMyles(), GameObjectsLib::CAMP_SCENE_ID);
        level->addCharacter(GameObjectsLib::createZombie(), GameObjectsLib::ENTRYWAY_SCENE_ID);

        return level;
    }

    std::unique_ptr<Level> createGlassTeethLevel()
    {
        auto level = std::make_unique<Level>(
            GLASSTEETH_LEVEL_ID,
            GLASSTEETH_LEVEL_NAME,
            "Winter Haven's dead have stopped staying buried.");

        const auto scene = [&](const char* id, const char* name, const char* description)
            {
                return level->addScene(std::make_unique<Scene>(id, name, description));
            };

        using enum Direction;
        const auto path = [&](const char* from, Direction heading, const char* to)
            {
                level->connect(from, heading, to);
            };

        const auto npc = [&](const char* where, const char* id, const char* name, const char* description, std::vector<std::string> lines)
            {
                level->addCharacter(std::make_unique<Townsfolk>(id, name, description, std::move(lines)), where);
            };

        const auto enemy = [&](const char* where, const char* id, const char* name, const char* description, std::vector<std::string> lines, int health, int damage)
            {
                level->addCharacter(std::make_unique<Enemy>(id, name, description, std::move(lines), health, damage), where);
            };

        auto* start = scene("gt_valley", "Snow Crash Valley",
            "(     .\\/.                                                  .\\/.     )\n"
            "(    -=><=-       ___    _   _   _____   ____    _____     -=><=-    )\n"
            "(     '/\\'       / _ \\  | | | | | ____| / ___|  |_   _|     '/\\'     )\n"
            "(   __ /\\ __    | | | | | | | | |  _|   \\___ \\    | |     __ /\\ __   )\n"
            "(   \\_`\\/`_/    | |_| | | |_| | | |___   ___) |   | |     \\_`\\/`_/   )\n"
            "(   <_>()<_>     \\__\\_\\  \\___/  |_____| |____/    |_|     <_>()<_>   )\n"
            "(   /_,/\\,_\\                                              /_,/\\,_\\   )\n"
            "(      \\/           T H E   G L A S S   T E E T H            \\/      )\n"
            "(     .\\/.                                                  .\\/.     )\n"
            "(    -=><=-           /\\        /\\  /\\        /\\           -=><=-    )\n"
            "(     '/\\'       /\\  /  \\  /\\  /  \\/  \\  /\\  /  \\  /\\       '/\\'     )\n"
            "(         __ ___/  \\/    \\/  \\/        \\/  \\/    \\/  \\______         )\n\n"
            "The last thing you remember is the slope breaking beneath your boots. You "
            "wake half buried, one arm free and your pack strap still looped around "
            "your wrist. You claw your way out of the snow and debris. Meltwater has "
            "soaked the pack and left rust along your sword's edge.\n\n"
            "To the south, a winding path climbs out of the valley. A faint amber glow "
            "shows through the blowing snow, the only sign of warmth for miles.");

        scene(
            "gt_clearing",
            "Glenna's Clearing",
            "The wind eases where the pines shelter a small clearing. Amber light "
            "spills from a cabin window onto the snow, and woodsmoke drifts from "
            "the chimney. A single stone step leads up to the cabin door. To the "
            "north, the winding path drops back into Snow Crash Valley. To the "
            "south, hardy pines crowd the road as it enters Bitter Wood.");

        scene(
            "gt_cabin",
            "Glenna's Cabin",
            "Bundles of dried herbs hang from the rafters, and a kettle hisses "
            "over the hearth. Glenna, an old woman with white hair and a heavy "
            "wool shawl, sits beside the fire with an empty chair pulled close. "
            "On the table, three graves are circled on a map of Winter Haven. "
            "The door opens onto a stone step down to the clearing.");

        scene(
            "gt_wood", "Bitter Wood",
            "The pines creak and moan as the wind passes through them. To the north, smoke "
            "from Glenna's cabin rises above the trees. A broken fence leads west to what "
            "appears to be farm land . To the east, dripping water echoes from the mouth of a cavern. To "
            "the south, old lantern posts mark the road towards a well traveled Valley Path.");

        auto* farm = scene(
            "gt_farm",
            "Abandoned Farm",
            "The barn door hangs from one hinge. A dead farmer lies beneath the broken "
            "lintel, his traveling coat stiff with frost. To the east, the fence "
            "disappears into Bitter Wood. To the south, half-buried wagon ruts lead "
            "into a field full of snow drifts .");

        scene(
            "gt_fields",
            "Snow Drift Fields",
            "Wind strips snow from one row of stubble and heaps it against the next. "
            "To the north, the abandoned farmhouse leans into the wind. To the east, "
            "wagon ruts meet the cleared road at Valley Path. To the south, crooked "
            "gravestones rise above the drifts.");


        scene(
            "gt_road",
            "Valley Path",
            "The road has been shoveled clear, though the wind is already filling it "
            "in. To the north, pines crowd the road into Bitter Wood. To the west, "
            "wagon ruts cross the Snow Drift Fields. To the south, steam rises from "
            "the walls of Winter Haven and lanterns burn at the main gate.");

        scene(
            "gt_echo",
            "Echo Caverns",
            "A drop strikes the stone, and the sound comes back twice. To the west, "
            "gray daylight outlines the pines of Bitter Wood. A rope handline leads "
            "down into the Sprawling Caves, where the last of the daylight gives out. "
            "A lit torch would help on the descent.");

        auto* caves = scene(
            "gt_caves",
            "Sprawling Caves",
            "Water runs beneath a shelf of stone. The rope handline climbs up toward "
            "Echo Caverns. To the west, miners' chisel marks point toward a supply "
            "cache. To the east, claw marks score a passage rimmed with blue ice. "
            "Below, a warm draft rises through a fissure lit faintly by a red glow "
            "as you approach the heat intensifies.");

        auto* cache = scene(
            "gt_cache",
            "Miner's Cache",
            "A dry shelf above the high-water mark bears a tally that ends halfway "
            "through a line. To the east, water trickles beneath the low opening back "
            "into the Sprawling Caves.");

        scene(
            "gt_den",
            "Frost Den",
            "Deer ribs jut from a shelf of blue ice. Coarse fur clings to the lip of a "
            "hollow where the snow has been packed flat. Deep claw marks score the "
            "narrow passage west to the Sprawling Caves.");

        scene(
            "gt_lava",
            "Lava Streams",
            "Red currents creep beneath a shelf of black rock. Drops of meltwater "
            "vanish in bursts of steam. A rough climb leads up through the fissure to "
            "the Sprawling Caves.");

        scene(
            "gt_city",
            "Winter Haven Main Gate",
            "Lanterns hang under the stone arch, banks of snow pile high  "
            "along the wall. To the north, Valley a Path climbs back into the wind. To "
            "the west, a footpath skirts the wall toward the old graves. To the east, "
            "lanterns sway above the stalls of a market. Straight south, the "
            "cobbled street widens into Town Square.");

        auto* market = scene(
            "gt_market",
            "Lantern Market",
            "Snow swirls in the wind. Throughout the market shoppers in "
            "bright wool scarves shake the snow from their coats and stop to warm "
            "their hands around cups of spiced cider. Evergreen garlands hang between "
            "the lanterns, and laughter carries over the stalls as neighbors call "
            "greetings to one another. Baskets of greens from the Glass Gardens sit "
            "beside trays of honey cakes. Near the middle of the market, a painted brass "
            "lantern swings above a broad wooden counter. To the west, the lane leads "
            "back to the main gate. To the south, a holly wreath hangs over the door "
            "of Hope Hearth Tavern.");

            auto* keep = scene(
                "gt_keep",
                "Green Keep",
                "Meltwater has pooled beside the watch's boot rack. A map of the old "
                "graves covers the council table, with several routes marked toward the "
                "tower. To the east, a stone walk follows the warm spring pipes back to "
                "the Glass Gardens.");

        auto* gardens = scene(
            "gt_gardens",
            "Glass Gardens",
            "Hot spring water runs through pipes beneath the glasshouse floor. "
            "Frostleaf grows in rows behind the fogged panes. To the east, voices "
            "carry from Town Square. To the west, a stone walk leads uphill to the city "
            "Keep.");

        auto* tavern = scene(
            "gt_tavern",
            "Hope Hearth Tavern",
            "Holly branches dry above the hearth. A bed beside the fire offers a place "
            "to recover your health. To the west, the doorway looks out over Town "
            "Square. To the north, the lanterns of Lantern Market light the lane.");

        scene(
            "gt_well",
            "Town Square and Well",
            "Steam curls around a stone well at the center of the square. To the "
            "north, the cobbled street leads back to the main gate. To the west, the "
            "fogged panes of the Glass Gardens glow in the cold. To the east, "
            "firelight shines through the windows of Hope Hearth Tavern. To the south, "
            "a large barred wooden gate blocks Mountain Way. Inside the well, an iron "
            "ladder leads down into the sewers.");

        scene(
            "gt_sewer",
            "Winter Haven Sewers",
            "Slushy runoff moves through a narrow stone channel. Rat tracks converge on "
            "a dry ledge littered with cloth and shells cracked open by teeth. The iron "
            "ladder leads up to the well in Town Square. To the east, the channel passes "
            "under a low arch into a wider chamber, where dripping water echoes.");

        scene(
            "gt_cistern",
            "Cistern",
            "Iron braces span a basin stained by old waterlines. Gnawed scraps of cloth "
            "have collected against the steps, and rat tracks crisscross the silt. To "
            "the west, the low arch leads back to the sewers. To the east, a worn path "
            "follows the rim of the basin to a doorway set into the stone.");

        scene(
            "gt_smuggler_cache",
            "Smuggler's Cache",
            "Crate marks score the floor of a dry chamber beyond the cistern. Iron "
            "hooks line the walls, and a stone shelf bears a scorch mark shaped like "
            "an open hand. A few grains of green wax cling to the mortar beneath it. "
            "To the west, the doorway opens onto the rim of the cistern.");

        scene(
            "gt_graves",
            "Haunted Old Graves",
            "Coffin boards lie on top of the snow. The earth around the newest graves "
            "has been pushed up from below. To the north, drifts spill in from the "
            "Snow Drift Fields. To the east, lanterns burn at Winter Haven's main "
            "gate. To the south, an eerie green glow emanates from an area beneath a "
            "pale tower and tracks from the opened graves lead towards the light.");

        scene(
            "gt_hunt",
            "Haunted Grounds",
            "Broken spears jut from the drifts. Green lanterns hang from iron posts "
            "around a ring of stones. Each stone bears the name of someone buried "
            "in the old graves, with a blackened rune cut beneath it. The snow is "
            "scorched between the stones, and a tangle of bare footprints and spear "
            "grooves leads from the cemetery straight into the ring. To the north, "
            "the last row of gravestones marks the way back. To the south, the pale "
            "white walls of the Tower of Bones rise above the drifts. Its open parapet "
            "stands high enough to overlook the cemetery and the lanterns of Winter "
            "Haven beyond.");

        scene(
            "gt_tower",
            "Tower of Bones",
            "The pale stone walls are thick enough to muffle the wind. Inside the "
            "watchroom, a row of empty helmets rests on iron pegs, and deep gouges "
            "scar the flagstones at the foot of a spiral stair. Through the doorway "
            "to the north, green lanterns pick out the ring of scorched stones in "
            "the Haunted Grounds. The stair climbs up to the Vile Laboratory. "
            "Farther overhead, wind whistles through the gaps in the open parapet.");

        auto* lab = scene(
            "gt_lab",
            "Vile Laboratory",
            "Maps and animal bones cover a slate workbench. Old wax has hardened in "
            "rings around a stack of research notes. The spiral stair leads down to "
            "the watchroom. Beyond the bench, a narrow stair climbs up to the Lich's "
            "Battlement.");

        scene(
            "gt_lich",
            "Lich's Battlement",
            "Wind sweeps across a broad, open platform at the top of the Tower of "
            "Bones. From the parapet, you can see the opened graves below, the roads "
            "crossing the valley, and the walls and lanterns of Winter Haven beyond. "
            "The narrow stair leads down to the Vile Laboratory.");

        // Scene connections
        path("gt_valley", South, "gt_clearing");
        path("gt_clearing", Up, "gt_cabin");
        path("gt_clearing", South, "gt_wood");
        path("gt_wood", West, "gt_farm");
        path("gt_farm", South, "gt_fields");
        path("gt_fields", East, "gt_road");
        path("gt_wood", South, "gt_road");
        path("gt_fields", South, "gt_graves");
        path("gt_wood", East, "gt_echo");
        path("gt_echo", Down, "gt_caves");
        path("gt_caves", West, "gt_cache");
        path("gt_caves", East, "gt_den");
        path("gt_caves", Down, "gt_lava");
        path("gt_road", South, "gt_city");
        path("gt_city", West, "gt_graves");
        path("gt_city", South, "gt_well");
        path("gt_well", East, "gt_tavern");
        path("gt_well", West, "gt_gardens");
        path("gt_gardens", West, "gt_keep");
        path("gt_tavern", North, "gt_market");
        path("gt_market", West, "gt_city");
        path("gt_well", Down, "gt_sewer");
        // Mountain Way is south of Town Square and has no traversable connection.
        path("gt_graves", South, "gt_hunt");
        path("gt_hunt", South, "gt_tower");
        path("gt_tower", Up, "gt_lab");
        path("gt_lab", Up, "gt_lich");
        path("gt_well", Down, "gt_sewer");
        path("gt_sewer", East, "gt_cistern");
        path("gt_cistern", East, "gt_smuggler_cache");

        // Starting scene
        level->setStart("gt_valley");

        caves->setDark(true);
        level->scene("gt_den")->setDark(true);

        auto bag = std::make_unique<Container>(
            "bag",
            "Bag",
            "A travel bag half buried in snow. Use it to open it.");

        bag->put(createRustySword());
        bag->put(createPotion());
        bag->put(createTorch());

        start->addItem(std::move(bag));

        level->scene("gt_cabin")->addItem(std::make_unique<Weapon>(
            "refurbished sword",
            "Refurbished Sword",
            "A worn blade Glenna has cleaned and sharpened. It rests beside the hearth.",
            1, 35));

        farm->addItem(std::make_unique<Note>(
            "note",
            "Note",
            ANSI_ITALICTEXT +
            "I'm leaving the farm tonight. The dead are stirring in the old graves, "
            "and Neil saw them heading toward the Tower of Bones. If you find this, "
            "go to Green Keep and tell the lord what happened here." 
            + ANSI_RESETTEXT));

        cache->addItem(createPotion());

        market->addItem(createTorch());
        market->addItem(std::make_unique<Weapon>(
            "fine steel sword",
            "Fine Steel Sword",
            "A well-balanced blade Torik set aside for the watch.",
            1, 50));

        gardens->addItem(std::make_unique<Consumable>(
            "frostleaf",
            "Frostleaf",
            "A bitter leaf Jenna grows for treating wounds.",
            25));

        level->scene("gt_smuggler_cache")->addItem(std::make_unique<Weapon>(
            "silver sword",
            "Silver Sword",
            "Winter Haven's stolen blade. Its silver edge can break the Lich's binding.",
            1, 65));

        lab->addItem(std::make_unique<Note>(
            "research notes",
            "Research Notes",
            ANSI_ITALICTEXT + 
            "The Lich's binding rejects ordinary steel. The stolen Silver Sword "
            "can cut through the binding and wound him." 
            + ANSI_RESETTEXT));

        class TavernBed final : public Item
        {
        public:
            TavernBed()
                : Item("bed", "Tavern Bed", "A clean bed beside the hearth.", 0, false)
            {
            }

            std::string use(Character& guest) override
            {
                guest.heal(guest.maxHealth());
                return "You sleep beside the hearth and wake fully rested.";
            }
        };

        tavern->addItem(std::make_unique<TavernBed>());
        npc("gt_cabin",
            "glenna",
            "Glenna the Hedge Witch",
            "An old woman with white hair and a heavy wool shawl.", {
                "Come sit by the fire. Were you on the path when the slope broke?",
                "I felt the dead stir before the snow came down. Winter Haven's watch needs to know what happened out here.",
                "I've cleaned and sharpened a spare sword. Take it with you. Wolves have been following the road.",
                "Step down into the clearing, then head south through Bitter Wood. Keep south on Valley Path and you'll "      		    	                "reach the main  gate.",
                "Tell the lord what you find. If the old stories are true, only silver can harm what's inside that tower."
            });

        npc("gt_fields",
            "neil",
            "Neil the Huntsman",
            "A huntsman in a fur-lined coat, with snow crusted on his boots.", {
                "I followed those tracks from the farm. They run south into the old graves, and whoever made them walked barefoot in this cold.",
                "If you haven't checked the farmhouse, go north. The farmer may have left something that tells us what he saw.",
                "The tracks keep south beyond the graves, toward the green lanterns. The Tower of Bones stands just past them.",
                "The wagon ruts east will take you to Valley Path. Follow the road south from there to Winter Haven.",
                "The snow here fills in tracks fast. These must have been made since the last squall."
            });

        npc("gt_gardens",
            "jenna",
            "Jenna",
            "A gardener with soil under her nails and a wool scarf tucked into her apron.", {
                "Take a sprig of frostleaf if you're heading back out. It'll help if you get hurt.",
                "If you need a proper rest, head east to Town Square and east again to Hope Hearth Tavern. Ask Deloris about the bed.",
                "The lord is west of here at Green Keep. Follow the stone walk uphill to his door.",
                "The gardeners have been bringing greens to Lantern Market all winter. By supper, there'll hardly be a basket left.",
                "Pull the glasshouse door shut behind you, would you? The seedlings feel every draft."
            });

        npc("gt_market",
            "torik",
            "Torik the Generous",
            "A stallkeeper in a red wool vest beneath a painted brass lantern.", {
                "Over here, by the brass lantern! Come warm your hands. I'm Torik. What brings you to Winter Haven?",
                "Take the fine steel sword if you're heading back out. It was meant for the watch, but you look like you'll put it to use.",
                "There's a torch here too. Light it before you head down into the caves or the sewers.",
                "For the Glass Gardens, go south to Hope Hearth Tavern, then west through Town Square and west again.",
                "If a strap breaks out there, bring it back. I've got leather to spare."
            });

        npc("gt_keep",
            "lord",
            "Lord of Winter Haven",
            "A weathered man in a green cloak, with ink stains on his cuffs.", {
                "A stranger came asking about the opened graves. After he left, I found the sword chest open and the Silver Sword gone.",
                "I had the watch ready to march on the tower. Ordinary steel can't harm the Lich, and the blade he stole was the only silver sword we had.",
                "My watch followed the thief to the well in Town Square. Go east through the Glass Gardens, then east again to the square. The ladder inside the well leads down.",
                "If you recover the blade, keep it. From the square, go north to the main gate, west to the old graves, and south through the Haunted Grounds to the tower.",
                "My scouts saw a laboratory above the watchroom. Another stair climbs from there to the open battlement. That's where I'd look for the Lich."
            });

        npc("gt_tavern",
            "deloris",
            "Deloris",
            "An innkeeper with rolled sleeves and a flour-dusted apron.", {
                "Come in out of the snow. Use the bed if you're hurt or worn out. I've put a fresh blanket on it.",
                "The market is north of my door. Town Square is west. You'll see the well as soon as you step outside.",
                "Ask the bard about the Tower of Bones. He knows a verse about the stairs, though you'll have to get him past the first rhyme.",
                "Leave your wet coat by the hearth. I'll keep an eye on it.",
                "There's stew in the pot if you're staying awhile. Jenna sent over a basket of greens this morning."
            });

        npc("gt_tavern",
            "bard",
            "The Bard",
            "A traveler with a battered lute and a bright scarf patched at both ends.", {
                "Up the stair in the tower of bone, past wax and ink on cold gray stone. Up once more where the wild winds moan, and there the dead king stands alone.",
                "The old song says his wounds closed as soon as they were made, until a silver blade struck him.",
                "The lord's scouts climbed as far as the laboratory. One told me he could hear the wind through the stairwell above it.",
                "From that parapet you could see the graves, the valley roads, and every lantern along Winter Haven's walls.",
                "Tell me where you've been. I may know a song about it, though the good ones usually cost a cup of cider."
            });


        enemy("gt_road",
            "lean wolf",
            "Lean Wolf",
            "A narrow-flanked gray wolf with ice crusted along its muzzle.", {
                "The wolf lowers its head and gives a warning growl.",
                "Its paws slip on the packed snow as it lunges.",
                "The wolf snaps once, then circles toward the edge of the road."
            }, 22, 6);

        enemy("gt_fields",
            "snow wolf",
            "Snow Wolf",
            "A thick-coated white wolf with a notch in one ear.", {
                "A low growl rises from behind the drift.",
                "The wolf bounds across the wagon ruts, flinging snow behind it.",
                "It bares its teeth and digs its claws into the frozen stubble."
            }, 30, 8);

        enemy("gt_den",
            "cave bear",
            "Cave Bear",
            "A broad-shouldered bear with coarse fur and a scar across its muzzle.", {
                "The bear gives a low grunt that echoes off the ice.",
                "Claws scrape against the stone as the bear swipes.",
                "The bear rears up, shaking loose a dusting of frost."
            }, 58, 13);

        enemy("gt_sewer",
            "sewer rat",
            "Sewer Rat",
            "A slick-furred rat with whiskers long enough to brush both sides of the drain.", {
                "Squeak!",
                "The rat skitters across the ledge and snaps at your boot.",
                "Wet claws patter along the stones."
            }, 16, 5);

        enemy("gt_cistern",
            "rat king",
            "Rat King",
            "A knot of rats joined at the tails, each trying to lead in a different direction.", {
                "Squeak!",
                "I am the biggest rat! Count the tails if you don't believe me.",
                "Have you seen my crown? It was a very good bottle cap.",
                "Three heads lunge forward while the rest try to back away."
            }, 52, 12);

        enemy("gt_smuggler_cache",
            "lead acolyte",
            "Lead Acolyte",
            "A seasoned wizard in a smoke-dark robe, with silver thread burned away at the cuffs.", {
                "I saw the sword raised against us in a dream. That is why I took it from your lord.",
                "By dawn, the graves will stand empty and Winter Haven will have a new watch.",
                "The blade stays here. I know what its edge can do, and you'll never get close enough to try it.",
                "The wizard thrusts out an open hand. A blast of green fire tears across the chamber.",
                "A white flash cracks between the wizard's fingers, followed by a burst of force."
            }, 72, 17);

        enemy("gt_hunt",
            "skeleton",
            "Skeleton",
            "A skeleton in scraps of old armor, gripping a chipped spear.", {
                "Its teeth rattle.",
                "Xylobone noises.",
                "The spear shaft knocks against its ribs as it draws back for a thrust.",
                "Its jaw drops open. After a moment, it clicks shut again."
            }, 38, 10);

        enemy("gt_tower",
            "death knight",
            "Death Knight",
            "An armored corpse in battered plate, with an old Winter Haven crest on its shield.", {
                "I wore Winter Haven's colors when I stood this watch. Look closely. They're still on the shield.",
                "I heard the bells the night they buried me. I can still name every house that rang one.",
                "I swore to hold this stair. The grave did nothing to release me from that oath.",
                "If you reach the parapet, look down at the city. Remember what its lights looked like before tonight.",
                "The knight brings its blade down hard enough to chip the flagstones."
            }, 90, 19);

        enemy("gt_lich",
            "lich",
            "Lich",
            "A gaunt figure in frost-stiff robes, with pale light burning behind its teeth.", {
                "Look down at Winter Haven. When the last lantern goes dark, the dead will know which doors to knock on.",
                "Your lord counted graves and called them losses. I counted soldiers.",
                "Before dawn, the families below will hear the voices of those they buried. How many do you think will open their doors?",
                "I have seen this battlement under tomorrow's snow. In every vision but one, I stand here alone.",
                "The Lich raises a hand, and a wave of grave-cold air rushes across the parapet."
            }, 115, 22);

        level->character("rat king")->addItem(std::make_unique<Item>(
            "bottlecap crown",
            "BottleCap Crown",
            "A remarkably pretty bottle cap, with its edges bent up and a hole "
            "punched through it. It's just the right size for a rat to wear as "
            "a tiny crown."));

        level->character("lead acolyte")->addItem(std::make_unique<Weapon>(
            "cinder wand",
            "Cinder Wand",
            "A charred ash wand with a copper grip. Green sparks gather at its "
            "tip when you point it.",
            1, 58));

        level->character("death knight")->addItem(std::make_unique<Item>(
            "watch badge",
            "Watch Badge",
            "A dented badge stamped with Winter Haven's crest. The words "
            "'Night Watch' are still legible on the back."));
        return level;
    }
}
