#include "ScenesLib.hpp"

namespace GameObjectsLib
{
    /*
    std::unique_ptr<Scene> createMT01()
    {
        return std::make_unique<Scene>(
            MT_01_SCENE_ID,
            MT_01_SCENE_NAME,
            "Red cliffs squeeze the trail into a narrow passage. Pebbles shift beneath your boots, and every sound returns as a faint echo. A rusted gate bracket projects from the rock beneath the remains of a watchtower."
        );
    }

    std::unique_ptr<Scene> createMT02()
    {
        return std::make_unique<Scene>(
            MT_02_SCENE_ID,
            MT_02_SCENE_NAME,
            "Thin clouds drift across a ridge lined with pale stone cairns. Wind tugs at your clothing, carrying the sharp smell of snow. One cairn has been rebuilt with stones noticeably darker than the others."
        );
    }

    std::unique_ptr<Scene> createMT03()
    {
        return std::make_unique<Scene>(
            MT_03_SCENE_ID,
            MT_03_SCENE_NAME,
            "A sheltered valley opens between steep slopes, its grass cropped short by grazing sheep. Bells sound somewhere beyond a low stone enclosure. A folded wool blanket rests on the enclosure wall, weighted beneath a smooth rock."
        );
    }

    std::unique_ptr<Scene> createMT04()
    {
        return std::make_unique<Scene>(
            MT_04_SCENE_ID,
            MT_04_SCENE_NAME,
            "Frost coats the rocks despite the sunlight warming your face. Far below, scattered rooftops resemble chips of red pottery. A cracked brass viewing tube sits on a stone pedestal beside the worn track."
        );
    }

    std::unique_ptr<Scene> createMT05()
    {
        return std::make_unique<Scene>(
            MT_05_SCENE_ID,
            MT_05_SCENE_NAME,
            "A bowl-shaped valley gathers every noise and sends it circling back. Wildflowers grow between slabs of fallen stone. Near the center, a weathered bell hangs from a wooden frame with no rope attached."
        );
    }

    std::unique_ptr<Scene> createMT06()
    {
        return std::make_unique<Scene>(
            MT_06_SCENE_ID,
            MT_06_SCENE_NAME,
            "A broad ledge runs beside a cliff patterned with hardy shrubs. Small hoofprints cross the dust, then vanish among the rocks. A stout walking staff leans beneath a sheltered overhang."
        );
    }

    std::unique_ptr<Scene> createMT07()
    {
        return std::make_unique<Scene>(
            MT_07_SCENE_ID,
            MT_07_SCENE_NAME,
            "Purple flowers sway beneath the white shoulders of the mountains. Meltwater threads through the grass with a quiet trickling sound. An abandoned pack lies beside a flat stone used as a seat."
        );
    }

    std::unique_ptr<Scene> createMT08()
    {
        return std::make_unique<Scene>(
            MT_08_SCENE_ID,
            MT_08_SCENE_NAME,
            "A roofless tower stands on a shoulder of the mountain, its stone blackened around an old fire basket. The wind whistles through gaps in the masonry. Several bright ceramic shards lie among the rubble."
        );
    }

    std::unique_ptr<Scene> createMT09()
    {
        return std::make_unique<Scene>(
            MT_09_SCENE_ID,
            MT_09_SCENE_NAME,
            "A broad shelf is littered with old snow and splintered pine trunks. The settled debris has left a firm strip of exposed rock. A red cloth protrudes from a shallow pocket between two boulders."
        );
    }

    std::unique_ptr<Scene> createMT10()
    {
        return std::make_unique<Scene>(
            MT_10_SCENE_ID,
            MT_10_SCENE_NAME,
            "Golden light fills a valley of terraced pasture and scattered cypress trees. Water murmurs through an old irrigation channel. A stone arch stands beside the channel, its upper surface worn smooth by generations of hands."
        );
    }
    */
    /*
    std::unique_ptr<Scene> createRM01()
    {
        return std::make_unique<Scene>(
            RM_01_SCENE_ID,
            RM_01_SCENE_NAME,
            "A clear river curves between grassy banks, catching the sunlight in silver flashes. Willow branches trail across the surface. A weathered boat rests on the bank, its rope tied to an exposed root."
        );
    }

    std::unique_ptr<Scene> createRM02()
    {
        return std::make_unique<Scene>(
            RM_02_SCENE_ID,
            RM_02_SCENE_NAME,
            "Dark water pools around the roots of twisted trees. Curtains of moss brush your shoulders, and the air smells of rotting leaves. A raised strip of earth passes an abandoned hut above the black water."
        );
    }

    std::unique_ptr<Scene> createRM03()
    {
        return std::make_unique<Scene>(
            RM_03_SCENE_ID,
            RM_03_SCENE_NAME,
            "Tall reeds sway beside a slow stretch of brown water. Their dry stems rub together with a papery hiss. A woven fish trap rests on the mud beside a scatter of crushed shells."
        );
    }

    std::unique_ptr<Scene> createRM04()
    {
        return std::make_unique<Scene>(
            RM_04_SCENE_ID,
            RM_04_SCENE_NAME,
            "An aging bridge spans a rocky river gorge. Its ropes are dark with rain, and the boards sit unevenly beneath your feet. A faded ribbon hangs beside a warning scratched into a post."
        );
    }

    std::unique_ptr<Scene> createRM05()
    {
        return std::make_unique<Scene>(
            RM_05_SCENE_ID,
            RM_05_SCENE_NAME,
            "Flat stones emerge from shallow water where white herons hunt. Mud carries the sharp smell of river weeds. A carved wooden stake stands on the bank beneath a cluster of hanging seed pods."
        );
    }

    std::unique_ptr<Scene> createRM06()
    {
        return std::make_unique<Scene>(
            RM_06_SCENE_ID,
            RM_06_SCENE_NAME,
            "An idle waterwheel rises beside a ruined mill. Water presses against its lowest paddles, making the frame groan without turning. A wooden chute is clogged with branches and a faded scrap of cloth."
        );
    }

    std::unique_ptr<Scene> createRM07()
    {
        return std::make_unique<Scene>(
            RM_07_SCENE_ID,
            RM_07_SCENE_NAME,
            "Amber lights hang from poles along a firm path through the marsh. Frogs call from unseen pools. Several lanterns contain ordinary candles, but one has a greenish glow beneath its clouded glass."
        );
    }

    std::unique_ptr<Scene> createRM08()
    {
        return std::make_unique<Scene>(
            RM_08_SCENE_ID,
            RM_08_SCENE_NAME,
            "Fruit trees stand on low ridges above dark, damp soil. Fallen apples float in narrow channels between the roots. A small shrine of piled stones shelters a clay bowl beneath a bent branch."
        );
    }

    std::unique_ptr<Scene> createRM09()
    {
        return std::make_unique<Scene>(
            RM_09_SCENE_ID,
            RM_09_SCENE_NAME,
            "A low stone causeway crosses water so still that it reflects the sky without a ripple. Rushes crowd its edges. One section of parapet bears a handprint made in pale paint."
        );
    }

    std::unique_ptr<Scene> createRM10()
    {
        return std::make_unique<Scene>(
            RM_10_SCENE_ID,
            RM_10_SCENE_NAME,
            "Fine sand forms a landing beside a broad river bend. Rope fibers and footprints mark the place where boats are hauled ashore. A wooden schedule board leans against a post beneath a battered roof."
        );
    }

    std::unique_ptr<Scene> createCS01()
    {
        return std::make_unique<Scene>(
            CS_01_SCENE_ID,
            CS_01_SCENE_NAME,
            "White sand meets a sea so blue it seems painted onto the horizon. Warm waves slide over shells while seabirds wheel overhead. The remains of a watchtower stand beneath climbing vines at the edge of the dunes."
        );
    }

    std::unique_ptr<Scene> createCS02()
    {
        return std::make_unique<Scene>(
            CS_02_SCENE_ID,
            CS_02_SCENE_NAME,
            "A sheltered cove holds smooth pebbles and sea glass in shades of green. Gentle surf clicks the stones together. A half-buried wooden chest has been wedged above the waterline."
        );
    }

    std::unique_ptr<Scene> createCS03()
    {
        return std::make_unique<Scene>(
            CS_03_SCENE_ID,
            CS_03_SCENE_NAME,
            "Sea wind sweeps across pale cliffs topped with tough grass. Waves burst into white foam far below. A stone bench faces the horizon beside a plaque worn almost smooth."
        );
    }

    std::unique_ptr<Scene> createCS04()
    {
        return std::make_unique<Scene>(
            CS_04_SCENE_ID,
            CS_04_SCENE_NAME,
            "Shallow pools shine between flat coastal rocks. Tiny crabs retreat beneath ribbons of seaweed as your shadow crosses the water. One pool contains a round stone with a hole drilled through its center."
        );
    }

    std::unique_ptr<Scene> createCS05()
    {
        return std::make_unique<Scene>(
            CS_05_SCENE_ID,
            CS_05_SCENE_NAME,
            "A weathered lighthouse rises above an enclosed yard of salt-stained stone. Its windows catch the daylight, though no lamp burns within. A maintenance journal sits beneath the roof of an outdoor workbench."
        );
    }

    std::unique_ptr<Scene> createCS06()
    {
        return std::make_unique<Scene>(
            CS_06_SCENE_ID,
            CS_06_SCENE_NAME,
            "The ribs of a wreck protrude from damp sand. Wind whistles through the empty frame, carrying the smell of tar and salt. A painted nameboard lies beside a coil of hardened rope."
        );
    }

    std::unique_ptr<Scene> createCS07()
    {
        return std::make_unique<Scene>(
            CS_07_SCENE_ID,
            CS_07_SCENE_NAME,
            "A broad jetty extends over restless blue water. Gulls argue above baskets stacked beneath a canvas cover. A brass tally counter hangs from a nail beside a faded harbor notice."
        );
    }

    std::unique_ptr<Scene> createCS08()
    {
        return std::make_unique<Scene>(
            CS_08_SCENE_ID,
            CS_08_SCENE_NAME,
            "Broad stone steps descend to a sheltered tidal landing. Water laps against the lowest steps, leaving bands of green weed. A shell mosaic decorates the dry wall beside a mooring ring."
        );
    }

    std::unique_ptr<Scene> createCS09()
    {
        return std::make_unique<Scene>(
            CS_09_SCENE_ID,
            CS_09_SCENE_NAME,
            "A wooden shelter stands above a rocky inlet, its roof weighted with stones. The air smells of drying nets. A small weather vane turns above a table scattered with knotted lengths of cord."
        );
    }

    std::unique_ptr<Scene> createCS10()
    {
        return std::make_unique<Scene>(
            CS_10_SCENE_ID,
            CS_10_SCENE_NAME,
            "A heavy bell hangs between two stone posts overlooking the sea. Wind pulls at strips of cloth tied to its frame. Beyond it, the horizon darkens beneath a bank of distant rain."
        );
    }

    std::unique_ptr<Scene> createLK01()
    {
        return std::make_unique<Scene>(
            LK_01_SCENE_ID,
            LK_01_SCENE_NAME,
            "A wide lake reflects the surrounding hills with startling clarity. Small waves touch the shore beneath overhanging branches. A wooden marker stands beside a smooth stone where someone has arranged three feathers."
        );
    }

    std::unique_ptr<Scene> createLK02()
    {
        return std::make_unique<Scene>(
            LK_02_SCENE_ID,
            LK_02_SCENE_NAME,
            "White lilies cover a quiet inlet, leaving narrow lanes of open water. Bees drift above the blossoms. A shallow basket floats against the bank, tethered with a length of braided grass."
        );
    }

    std::unique_ptr<Scene> createLK03()
    {
        return std::make_unique<Scene>(
            LK_03_SCENE_ID,
            LK_03_SCENE_NAME,
            "Pine needles carpet a level landing above clear water. Resin and damp wood scent the air. A stout dock post remains after the rest of the dock has collapsed."
        );
    }

    std::unique_ptr<Scene> createLK04()
    {
        return std::make_unique<Scene>(
            LK_04_SCENE_ID,
            LK_04_SCENE_NAME,
            "Tree trunks rise from a shallow arm of the lake. Their bare branches hold the nests of waterbirds. A stone boundary marker emerges from the water beside the firm shoreline."
        );
    }

    std::unique_ptr<Scene> createLK05()
    {
        return std::make_unique<Scene>(
            LK_05_SCENE_ID,
            LK_05_SCENE_NAME,
            "Reeds frame a gentle shore where swans drift over pale water. Soft feathers catch in the grass. A small viewing shelter contains a slate covered with neat chalk marks."
        );
    }

    std::unique_ptr<Scene> createLK06()
    {
        return std::make_unique<Scene>(
            LK_06_SCENE_ID,
            LK_06_SCENE_NAME,
            "Rounded gray pebbles stretch along the lake beneath a bright open sky. Each small wave produces a rolling, rattling sound. One broad slab bears a spiral scratched into its surface."
        );
    }

    std::unique_ptr<Scene> createLK07()
    {
        return std::make_unique<Scene>(
            LK_07_SCENE_ID,
            LK_07_SCENE_NAME,
            "An open shed smells of dry grass and fresh pitch. Bundles of reeds hang above a half-finished boat on wooden supports. A small clay lamp rests beside a bench scattered with tools."
        );
    }

    std::unique_ptr<Scene> createLK08()
    {
        return std::make_unique<Scene>(
            LK_08_SCENE_ID,
            LK_08_SCENE_NAME,
            "Cold spring water runs into the lake through a channel lined with white stones. Ferns tremble in the current. A copper cup hangs from a peg beneath a faded painted sign."
        );
    }

    std::unique_ptr<Scene> createLK09()
    {
        return std::make_unique<Scene>(
            LK_09_SCENE_ID,
            LK_09_SCENE_NAME,
            "A modest stone station overlooks the lake beside a striped measuring pole. Wet boots dry beneath the porch. A public ledger lies open on a slanted shelf protected from the weather."
        );
    }

    std::unique_ptr<Scene> createLK10()
    {
        return std::make_unique<Scene>(
            LK_10_SCENE_ID,
            LK_10_SCENE_NAME,
            "Low mist curls over a narrow inlet, muffling the calls of birds. Damp gravel gives way to firm grass near a fallen tree. Someone has hung small bells from the branches with blue thread."
        );
    }

    std::unique_ptr<Scene> createVT01()
    {
        return std::make_unique<Scene>(
            VT_01_SCENE_ID,
            VT_01_SCENE_NAME,
            "A village green lies between timber houses and low garden walls. Bees gather around flowering hedges, and smoke rises from cooking fires. A public notice board stands beside a worn stone trough."
        );
    }

    std::unique_ptr<Scene> createVT02()
    {
        return std::make_unique<Scene>(
            VT_02_SCENE_ID,
            VT_02_SCENE_NAME,
            "Flour dust whitens a yard beside a working mill. The wheel's steady knocking blends with the rush of water. Sacks wait beneath a lean-to beside a chalkboard covered in names."
        );
    }

    std::unique_ptr<Scene> createVT03()
    {
        return std::make_unique<Scene>(
            VT_03_SCENE_ID,
            VT_03_SCENE_NAME,
            "Heat rolls from a forge beneath a roof blackened with soot. A smith's hammer rings against iron while finished hinges cool on a rack. A cracked plow blade rests beside the doorway."
        );
    }

    std::unique_ptr<Scene> createVT04()
    {
        return std::make_unique<Scene>(
            VT_04_SCENE_ID,
            VT_04_SCENE_NAME,
            "A plain hall opens onto a paved courtyard shaded by an old elm. Benches stand beneath the eaves. A painted village map is fixed to the wall beside a shelf of clay cups."
        );
    }

    std::unique_ptr<Scene> createVT05()
    {
        return std::make_unique<Scene>(
            VT_05_SCENE_ID,
            VT_05_SCENE_NAME,
            "Small gardens crowd a lane between whitewashed cottages. Rosemary brushes your legs, and laundry shifts overhead. A wooden box on a doorstep holds carefully labeled packets of seed."
        );
    }

    std::unique_ptr<Scene> createVT06()
    {
        return std::make_unique<Scene>(
            VT_06_SCENE_ID,
            VT_06_SCENE_NAME,
            "Ochre houses surround a modest square bright with woven awnings. Traders arrange pottery and dried fruit around a dry fountain. A set of public balance scales stands beneath a stone arch."
        );
    }

    std::unique_ptr<Scene> createVT07()
    {
        return std::make_unique<Scene>(
            VT_07_SCENE_ID,
            VT_07_SCENE_NAME,
            "Wagons stand in a dusty enclosure beside troughs and shaded stalls. Harness bells chime as animals shift their weight. A route board hangs beside the keeper's shuttered booth."
        );
    }

    std::unique_ptr<Scene> createVT08()
    {
        return std::make_unique<Scene>(
            VT_08_SCENE_ID,
            VT_08_SCENE_NAME,
            "Dyed cloth hangs across a courtyard like captured strips of sunset. Wooden looms click behind open shutters. A sample board displays several bands of repeating geometric patterns."
        );
    }

    std::unique_ptr<Scene> createVT09()
    {
        return std::make_unique<Scene>(
            VT_09_SCENE_ID,
            VT_09_SCENE_NAME,
            "A deep well stands beneath a tiled canopy where the air feels pleasantly cool. Bucket ropes creak against a worn wooden roller. A stone plaque sits among coins left on the ledge."
        );
    }

    std::unique_ptr<Scene> createVT10()
    {
        return std::make_unique<Scene>(
            VT_10_SCENE_ID,
            VT_10_SCENE_NAME,
            "Warm light escapes an inn with a terracotta roof and broad porch. The smell of stew mingles with damp cloaks drying on hooks. A guest book rests near a stack of empty bowls."
        );
    }

    std::unique_ptr<Scene> createSF01()
    {
        return std::make_unique<Scene>(
            SF_01_SCENE_ID,
            SF_01_SCENE_NAME,
            "Saffrane climbs the hillside in three walled tiers, its pale houses capped with terracotta roofs. A great horseshoe arch opens beneath square sandstone towers. Blue banners stir above a shaded inspection table where a guard sorts travelers' papers."
        );
    }

    std::unique_ptr<Scene> createSF02()
    {
        return std::make_unique<Scene>(
            SF_02_SCENE_ID,
            SF_02_SCENE_NAME,
            "Striped awnings shade stalls beneath a row of horseshoe arches. Citrus, warm bread, and spices scent the crowded passage. A merchant has arranged brass lamps around an unusually plain leather map case."
        );
    }

    std::unique_ptr<Scene> createSF03()
    {
        return std::make_unique<Scene>(
            SF_03_SCENE_ID,
            SF_03_SCENE_NAME,
            "Hammer taps ring through a courtyard hung with shining trays and lanterns. Water cools in a tiled basin beneath a fig tree. An elderly craftswoman examines a damaged metal fitting at her bench."
        );
    }

    std::unique_ptr<Scene> createSF04()
    {
        return std::make_unique<Scene>(
            SF_04_SCENE_ID,
            SF_04_SCENE_NAME,
            "Blue-green tiles surround a fountain at the meeting of several paved streets. Water falls from three shallow bowls, one above another. A courier kneels beside the fountain, trying to smooth a damp letter."
        );
    }

    std::unique_ptr<Scene> createSF05()
    {
        return std::make_unique<Scene>(
            SF_05_SCENE_ID,
            SF_05_SCENE_NAME,
            "Orange trees shade the city's middle tier behind a low carved screen. Pale houses rise around quiet tiled courtyards. A public mural shows the hill before the outer neighborhoods were built."
        );
    }

    std::unique_ptr<Scene> createSF06()
    {
        return std::make_unique<Scene>(
            SF_06_SCENE_ID,
            SF_06_SCENE_NAME,
            "Rolled maps fill shelves beneath a loggia overlooking the rooftops. A brass compass rests beside an unfinished chart. Through carved stone screens, sunlight falls across a table where a cartographer has spread several sketches."
        );
    }

    std::unique_ptr<Scene> createSF07()
    {
        return std::make_unique<Scene>(
            SF_07_SCENE_ID,
            SF_07_SCENE_NAME,
            "Tall shelves surround a tiled hall cool enough to preserve old parchment. Dust glows in narrow shafts of sunlight. An archivist sits beside a public display of drawings showing dragons in several different styles."
        );
    }

    std::unique_ptr<Scene> createSF08()
    {
        return std::make_unique<Scene>(
            SF_08_SCENE_ID,
            SF_08_SCENE_NAME,
            "Broad flights of shallow steps meet at a level courtyard in the upper city. Blue tiles trace geometric stars along the walls. A stone seat holds a small arrangement of polished pebbles beside a flowering vine."
        );
    }

    std::unique_ptr<Scene> createSF09()
    {
        return std::make_unique<Scene>(
            SF_09_SCENE_ID,
            SF_09_SCENE_NAME,
            "The summit citadel rises behind a broad forecourt paved in pale stone. Carved screens soften its heavy defenses, and blue banners hang from square towers. A captain stands beside a public memorial bearing the names of former watchkeepers."
        );
    }

    std::unique_ptr<Scene> createSF10()
    {
        return std::make_unique<Scene>(
            SF_10_SCENE_ID,
            SF_10_SCENE_NAME,
            "A wide public rampart overlooks Saffrane's three tiers and the land beyond. Evening light warms the sandstone while fountain sounds rise from the courts below. A small brass plate identifies the builders of this section of wall."
        );
    }

    std::unique_ptr<Scene> createDA01()
    {
        return std::make_unique<Scene>(
            DA_01_SCENE_ID,
            DA_01_SCENE_NAME,
            "Rolling dunes shine like hammered gold beneath the fierce sun. Wind wipes away your footprints. Half buried in sand stands a stone archway with no wall attached, its narrow shadow sheltering a panel of faint carvings."
        );
    }

    std::unique_ptr<Scene> createDA02()
    {
        return std::make_unique<Scene>(
            DA_02_SCENE_ID,
            DA_02_SCENE_NAME,
            "A ring of palms shelters a clear pool amid dry earth. Colored cloth hangs from the branches. An unlit brass lantern rests beside a stone trough and the remains of a recent campfire."
        );
    }

    std::unique_ptr<Scene> createDA03()
    {
        return std::make_unique<Scene>(
            DA_03_SCENE_ID,
            DA_03_SCENE_NAME,
            "A broad mesa top lies beneath an enormous open sky. Low shrubs cling to cracks in the rust-colored stone. A survey tripod stands beside a flat slab covered in chalk lines."
        );
    }

    std::unique_ptr<Scene> createDA04()
    {
        return std::make_unique<Scene>(
            DA_04_SCENE_ID,
            DA_04_SCENE_NAME,
            "White salt crust stretches across a flat basin, dazzling beneath the sun. Dry air carries a faint mineral smell. A wooden sled rests near a firm gravel track with sacks tied to its runners."
        );
    }

    std::unique_ptr<Scene> createDA05()
    {
        return std::make_unique<Scene>(
            DA_05_SCENE_ID,
            DA_05_SCENE_NAME,
            "Layers of rose, cream, and ochre stone tower above a broad canyon floor. Shade gathers beneath shallow overhangs. A painted handprint marks a sheltered wall beside a circle of small stones."
        );
    }

    std::unique_ptr<Scene> createDA06()
    {
        return std::make_unique<Scene>(
            DA_06_SCENE_ID,
            DA_06_SCENE_NAME,
            "Low walls shelter a stop where sand gathers around empty troughs. Leather straps creak beneath a covered hitching rail. A ceramic water jar stands in a patch of shade beside a stone bench."
        );
    }

    std::unique_ptr<Scene> createDA07()
    {
        return std::make_unique<Scene>(
            DA_07_SCENE_ID,
            DA_07_SCENE_NAME,
            "Hollow stone pillars rise from dry ground, each pierced by narrow openings. Wind passing through them produces wavering notes. One pillar has a wooden repair frame tied around its lower section."
        );
    }

    std::unique_ptr<Scene> createDA08()
    {
        return std::make_unique<Scene>(
            DA_08_SCENE_ID,
            DA_08_SCENE_NAME,
            "A shallow dry channel borders a campsite on raised gravel. Ash lies cold within a ring of stones. A weathered warning board stands beside a rope line weighted with scraps of fabric."
        );
    }

    std::unique_ptr<Scene> createDA09()
    {
        return std::make_unique<Scene>(
            DA_09_SCENE_ID,
            DA_09_SCENE_NAME,
            "Two cypress trees shade an old covered cistern. Cool air escapes through gaps in its stone lid. A winding handle stands beside a board listing travelers' names and the dates they drew water."
        );
    }

    std::unique_ptr<Scene> createDA10()
    {
        return std::make_unique<Scene>(
            DA_10_SCENE_ID,
            DA_10_SCENE_NAME,
            "A deep overhang offers relief from the bright desert. Sand outside shivers beneath the wind while the sheltered floor remains still. Charcoal drawings cover a smooth wall beside a row of shallow sleeping hollows."
        );
    }

    std::unique_ptr<Scene> createFW01()
    {
        return std::make_unique<Scene>(
            FW_01_SCENE_ID,
            FW_01_SCENE_NAME,
            "Sunlight filters through a thick canopy onto fern-covered ground. The air smells of rain and green leaves. An enormous oak stands at the center of a clearing, its roots wrapped around a stone bench."
        );
    }

    std::unique_ptr<Scene> createFW02()
    {
        return std::make_unique<Scene>(
            FW_02_SCENE_ID,
            FW_02_SCENE_NAME,
            "Purple foxgloves border a firm woodland path. Bees hum beneath branches heavy with fresh leaves. A wooden marker has been wrapped with twine and decorated with a small carved fox."
        );
    }

    std::unique_ptr<Scene> createFW03()
    {
        return std::make_unique<Scene>(
            FW_03_SCENE_ID,
            FW_03_SCENE_NAME,
            "Thick moss softens the floor of a quiet clearing. Drops fall from branches even though the sky overhead is clear. A tiny bell hangs inside a hollow stump above a scatter of nutshells."
        );
    }

    std::unique_ptr<Scene> createFW04()
    {
        return std::make_unique<Scene>(
            FW_04_SCENE_ID,
            FW_04_SCENE_NAME,
            "A fallen tree lies across an open patch of forest, its trunk wider than a doorway. Ferns grow along the bark. A cross-section exposed by an old cut shows a dense pattern of dark rings."
        );
    }

    std::unique_ptr<Scene> createFW05()
    {
        return std::make_unique<Scene>(
            FW_05_SCENE_ID,
            FW_05_SCENE_NAME,
            "A wooden shelter rests between living trees, its roof covered in fallen leaves. Bundles of dry herbs hang beside a weathered chair. A public forest ledger lies beneath a flat protective stone."
        );
    }

    std::unique_ptr<Scene> createFW06()
    {
        return std::make_unique<Scene>(
            FW_06_SCENE_ID,
            FW_06_SCENE_NAME,
            "White birch trunks crowd a gentle rise beneath fluttering leaves. Their papery bark glows in the sunlight. A neat ring of dark stones surrounds a patch of fresh earth."
        );
    }

    std::unique_ptr<Scene> createFW07()
    {
        return std::make_unique<Scene>(
            FW_07_SCENE_ID,
            FW_07_SCENE_NAME,
            "Small lights glimmer beneath the shade of dense branches. The hollow smells of damp soil and mushrooms. A smooth wooden sign stands beside a low fence woven from fallen twigs."
        );
    }

    std::unique_ptr<Scene> createFW08()
    {
        return std::make_unique<Scene>(
            FW_08_SCENE_ID,
            FW_08_SCENE_NAME,
            "Tall pines fill the air with a sharp, clean scent. Amber resin shines where the bark has been carefully cut. A collector's tray rests on a stump beneath a suspended clay pot."
        );
    }

    std::unique_ptr<Scene> createFW09()
    {
        return std::make_unique<Scene>(
            FW_09_SCENE_ID,
            FW_09_SCENE_NAME,
            "Sunlit grass fills a glade edged with blackberry bushes. Deer tracks press into soft soil near a shallow puddle. A viewing screen woven from branches stands beneath an old beech."
        );
    }

    std::unique_ptr<Scene> createFW10()
    {
        return std::make_unique<Scene>(
            FW_10_SCENE_ID,
            FW_10_SCENE_NAME,
            "Ancient standing stones lean among tangled roots. Lichen softens their markings, and leaves gather in shallow carved grooves. One stone remains exposed where a recent branch fall cleared the canopy."
        );
    }

    std::unique_ptr<Scene> createCV01()
    {
        return std::make_unique<Scene>(
            CV_01_SCENE_ID,
            CV_01_SCENE_NAME,
            "A broad cave mouth opens behind hanging ferns. Daylight reaches a level floor scattered with pale stones. Water drips from a ledge above an old wooden survey marker."
        );
    }

    std::unique_ptr<Scene> createCV02()
    {
        return std::make_unique<Scene>(
            CV_02_SCENE_ID,
            CV_02_SCENE_NAME,
            "Soft blue light rises from mushrooms clustered along the walls. The stone floor feels cool and damp. A slate tablet rests on a ledge where someone has sketched the glowing growths."
        );
    }

    std::unique_ptr<Scene> createCV03()
    {
        return std::make_unique<Scene>(
            CV_03_SCENE_ID,
            CV_03_SCENE_NAME,
            "Quartz seams catch light filtering through a narrow opening overhead. Their reflections scatter across a broad chamber. A broken lantern sits beneath the brightest wall beside a folded scrap of cloth."
        );
    }

    std::unique_ptr<Scene> createCV04()
    {
        return std::make_unique<Scene>(
            CV_04_SCENE_ID,
            CV_04_SCENE_NAME,
            "Pale mineral columns fill a chamber with the slow rhythm of falling water. A level route passes between them. One column is surrounded by a low rope barrier tied to stone weights."
        );
    }

    std::unique_ptr<Scene> createCV05()
    {
        return std::make_unique<Scene>(
            CV_05_SCENE_ID,
            CV_05_SCENE_NAME,
            "Still water fills a low basin beneath a ceiling split by a daylight shaft. Ripples spread where droplets strike. A shallow shelf holds an old measuring rod stained at several heights."
        );
    }

    std::unique_ptr<Scene> createCV06()
    {
        return std::make_unique<Scene>(
            CV_06_SCENE_ID,
            CV_06_SCENE_NAME,
            "Rough benches line a chamber beside rusted tools and an empty coal basket. A shaft of daylight illuminates chalk marks above a cold hearth. A dented lunch tin rests on the nearest bench."
        );
    }

    std::unique_ptr<Scene> createCV07()
    {
        return std::make_unique<Scene>(
            CV_07_SCENE_ID,
            CV_07_SCENE_NAME,
            "A high chamber answers even a whisper with layered echoes. Pale stone reflects the light entering through a natural opening. A brass plate has been fixed beside a row of tapped stone samples."
        );
    }

    std::unique_ptr<Scene> createCV08()
    {
        return std::make_unique<Scene>(
            CV_08_SCENE_ID,
            CV_08_SCENE_NAME,
            "Shell shapes lie embedded in a broad exposed wall. Cool air moves through a seam in the stone. A collector's brush rests beside a small label pinned beneath a rock."
        );
    }

    std::unique_ptr<Scene> createCV09()
    {
        return std::make_unique<Scene>(
            CV_09_SCENE_ID,
            CV_09_SCENE_NAME,
            "Light from a ceiling fissure turns the white walls bright and cold. The floor is broad and nearly level. Smudged chalk symbols cover one section beside an old rolled measuring cord."
        );
    }

    std::unique_ptr<Scene> createCV10()
    {
        return std::make_unique<Scene>(
            CV_10_SCENE_ID,
            CV_10_SCENE_NAME,
            "A stone workshop occupies a dry chamber beneath an opening to the sky. Rusted clamps hold a cracked wheel on a bench. A fitted cabinet stands nearby with its doors already open."
        );
    }

    std::unique_ptr<Scene> createGR01()
    {
        return std::make_unique<Scene>(
            GR_01_SCENE_ID,
            GR_01_SCENE_NAME,
            "Tall grass bends beneath a restless wind. An ancient milestone leans beside flattened earth, its lettering almost worn away. Abandoned packs rest nearby, their straps stirring against the stone."
        );
    }

    std::unique_ptr<Scene> createGR02()
    {
        return std::make_unique<Scene>(
            GR_02_SCENE_ID,
            GR_02_SCENE_NAME,
            "Cracked earth stretches beneath a sky the color of old iron. Wind whistles through the ribs of a long-dead beast. A broken pillar rises above thorn bushes, carrying a warning almost erased by weather."
        );
    }

    std::unique_ptr<Scene> createGR03()
    {
        return std::make_unique<Scene>(
            GR_03_SCENE_ID,
            GR_03_SCENE_NAME,
            "Pale columns rise from weeds beneath fragments of tiled roof. Rainwater and petals fill a shallow basin. Above the altar, a worn carving shows an open hand beneath a sun."
        );
    }

    std::unique_ptr<Scene> createGR04()
    {
        return std::make_unique<Scene>(
            GR_04_SCENE_ID,
            GR_04_SCENE_NAME,
            "Broken walls outline homes whose inhabitants are long gone. A loose shutter taps whenever the wind rises. Blue tiles still trace stars around the dry fountain in the old square."
        );
    }

    std::unique_ptr<Scene> createGR05()
    {
        return std::make_unique<Scene>(
            GR_05_SCENE_ID,
            GR_05_SCENE_NAME,
            "Low grassy hills roll beneath a sky busy with passing clouds. Red and yellow flowers crowd an old boundary stone. A discarded wooden flute lies beneath a weathered fence rail."
        );
    }

    std::unique_ptr<Scene> createGR06()
    {
        return std::make_unique<Scene>(
            GR_06_SCENE_ID,
            GR_06_SCENE_NAME,
            "A level field is bordered by crumbling practice walls. Grass grows between rows of stone footings. A wooden training shield hangs from a peg beneath the remains of a tiled shelter."
        );
    }

    std::unique_ptr<Scene> createGR07()
    {
        return std::make_unique<Scene>(
            GR_07_SCENE_ID,
            GR_07_SCENE_NAME,
            "Gray soil surrounds a small stone shelter beneath a blackened tree. New green shoots push through the old ash. A clay pitcher stands on the doorstep beside a tidy pile of rebuilding tools."
        );
    }

    std::unique_ptr<Scene> createGR08()
    {
        return std::make_unique<Scene>(
            GR_08_SCENE_ID,
            GR_08_SCENE_NAME,
            "Tall arches end abruptly above a field of broken masonry. Swallows nest in the surviving joints. A section of channel rests near ground level with mineral bands visible inside it."
        );
    }

    std::unique_ptr<Scene> createGR09()
    {
        return std::make_unique<Scene>(
            GR_09_SCENE_ID,
            GR_09_SCENE_NAME,
            "A lone cairn rises on a grassy knoll with a wide view of the surrounding land. Wind combs the slope in shifting waves. A small stone tablet lies beneath an overhanging capstone."
        );
    }

    std::unique_ptr<Scene> createGR10()
    {
        return std::make_unique<Scene>(
            GR_10_SCENE_ID,
            GR_10_SCENE_NAME,
            "Rows of upright stones cross a quiet stretch of grassland. Tiny fruit trees grow between them, protected by wicker guards. A weathered wooden sign stands beside a bucket of pruning tools."
        );
    }


    */
}