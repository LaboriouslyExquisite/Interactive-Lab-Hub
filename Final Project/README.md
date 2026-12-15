# The Frankenstein Heart Wants a Hug

**Interactive Devices final project · Jaclyn Pham, Viktor Radev, Demi Hu, and Vasudha**

The Frankenstein Heart is a walking sculpture that seeks human warmth. When someone holds out a hand or stands nearby, the sculpture can turn and walk toward the warmth. The team combined Jaclyn’s woven heart cage and first walking prototype, Viktor’s twelve-leg chassis, Demi’s heat-sensing and drive controls, and final assembly by Vasudha, Demi, and Viktor. The finished heart was tested with people outside the team.

[V11 user test with people outside the team](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-visitor-hard-floor-test.mp4) · [Presentation floor run](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-showcase-floor-demo.mp4) · [Showcase video linked by Jaclyn](https://www.youtube.com/watch?v=UF-X_p3PvVo)

[Download the v11 print plates](https://github.com/LaboriouslyExquisite/Interactive-Lab-Hub/raw/743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/design/v11/downloads/v11-print-plates.zip) · [Open the illustrated assembly guide](design/v11/ASSEMBLY_GUIDE.md)

![The assembled v11 prototype with its mesh heart, white chassis, and red acrylic legs](media/v11-physical.jpg)

*The v11 build at the end of fabrication and testing. The mesh heart sits between the printed chassis wings, with the thermal camera and display above the leg mechanism.*

### Team and contributions

| Person | Contribution |
|---|---|
| Jaclyn Pham | Created the concept storyboard, wove and fitted the heart cage, built the first moving model, tested a single-crank mechanism, and documented the project and showcase. |
| Viktor Radev | Designed the custom chassis and linkages through v11, prepared CAD and fabrication files, troubleshot the prototypes, and assembled the final build with Vasudha and Demi. |
| Demi Hu | Developed the thermal scan, camera sweep, OLED heat display, and steering firmware. Tuned the drive during testing and helped assemble the final robot. |
| Vasudha | Helped assemble the custom mechanism and worked with Viktor and Demi to put together the final v11 robot. |

[Jaclyn’s project write-up](https://github.com/jaclynpham/Jaclyn-Lab-Hub/blob/Fall2026/moving%20heart/README.md) · [Demi’s project repository](https://github.com/bydemihu/Interactive-Lab-Hub/tree/Fall2026/Final)

## 1. Project plan

### Big idea

The team wanted the heart to feel like a creature asking for closeness. A visitor can stand nearby or hold out a hand and watch how the heart responds. Jaclyn’s storyboard also imagined the heart breaking apart and resuming its search after someone put it back together. That repair was part of the original story about vulnerability and connection. For the presentation, the team focused on walking and turning, getting the thermal camera and display working on the chassis, and fitting the sculpted heart to the base.

![The Frankenstein Heart Wants a Hug concept slide, showing a walking heart and parts separated beside it](media/concept-storyboard.png)

*Jaclyn Pham’s concept storyboard from page 6 of Frankenstein Immortals. The renderings illustrate the proposed interaction.*

### Build timeline

The course scheduled concepts for November 9, team formation for November 11, working sessions for November 16 and 18, the functional check-off during the week of December 1, the showcase for December 7, and the write-up for December 14.

| Stage | What the team did |
|---|---|
| Concept and sketches | Jaclyn developed the storyboard. The team explored warmth as the interaction and drew the sensor layout, motors, supports, bearings, and leg pivots. |
| Heart cage and first physical prototype | Jaclyn built the cage and first moving mechanism. The team used a yellow Strandbeest-style toy to see how a crank and repeated linkages produce a walking gait and tried carrying the mesh heart on the early mechanism. |
| Printable reference | Printed a [Spider Robot from MakerWorld](https://makerworld.com/en/models/1265317-spider-robot) to study printable joints, frame layout, and how the crank couples to the legs. |
| Custom design | Viktor used both builds as references for the custom chassis. Across 11 revisions, he split the left and right drives, adjusted stance and spacing, and developed a frame around the sculpted heart. |
| Electronics development | Demi tested the thermal sensor and pan servo, mapped readings to the OLED, and connected the selected heat direction to the two motors. |
| Fabrication and presentation | The team selected v11 to print and laser-cut. Vasudha, Demi, and Viktor assembled the final robot. The team presented it on December 7 and collected floor and hallway footage. |

| Parts needed | What to gather |
|---|---|
| Early prototypes | Yellow walking toy and MakerWorld spider prints. |
| V11 frame and legs | PLA for the printed chassis, wings, cranks, rods, spacers, and arms. Nominal 3 mm red acrylic for 12 leg assemblies, four links per leg. |
| Hardware | Two outer ball bearings, chassis fasteners, and 48 Chicago screw sets. The assembly guide specifies 24 sets with 8 mm barrels and 24 with 6 mm barrels for its reference stack. |
| Electronics | ESP32, DRV8833 dual motor driver, two TT gear motors, AMG8833 thermal sensor, pan servo, SSD1306 OLED, wiring, and an external supply. |
| Heart cage | Sculpture mesh, PCB tubes, and beads, as documented by Jaclyn. |

See the [assembly guide](design/v11/ASSEMBLY_GUIDE.md) and [print plate manifest](design/v11/plate_manifest.csv) for counts and placement.

**Fallback for the updated plan.** If the assembled heart cannot sustain a floor run, demonstrate the thermal sensor and OLED on the bench and use the early walker to show the gait. Run the v11 chassis on a support to show how the cranks and legs move without loading the linkage.

## 2. Functioning project

The main technical loop is **warmth → thermal scan → target heading → differential motor drive → turn and walk**. The presented v11 build has 12 legs across two independently driven wings. Each wing has three crank stations phased 120° apart, and each station drives a pair of legs. The red acrylic links pivot around fixed rods, and white printed arms clip to the moving crank pins. Driving the wings at different speeds changes the robot’s heading. The thermal camera and OLED sit above the chassis, where visitors can see the scan and display.

**How visitors interact with it.** Visitors can give the robot room to move, then hold out a hand or stand to one side of the camera. The OLED builds a picture from heat readings as the camera sweeps. During testing, the screen helped visitors see what the heart was responding to.

The videos and test observations are in Section 5.

## 3. Documentation of the design process

### Original hand sketches

The team drew these by hand during the initial exploration. The top-down sketch places a person near a moving heart and considers multiple thermal sensors, a distance sensor, and a magnetic break-apart mechanism. Other drawings explore outboard gears, motors under the electronics, end bearings, a fixed leg rod, and the change from eight to twelve legs.

| Interaction layout | Linkage and leg count |
|---|---|
| [![Top-down hand sketch of heat sensors, distance sensing, and a person](media/sketch-interaction.jpg)](media/sketch-interaction.jpg) | [![Hand sketch exploring leg linkage geometry and moving from eight to twelve legs](media/sketch-linkage.jpg)](media/sketch-linkage.jpg) |

| End gears and supports | Centered motors and electronics | Crank, bearings, and fixed rod |
|---|---|---|
| [![End gears, supports, and inboard motors](media/sketch-gears.jpg)](media/sketch-gears.jpg) | [![Centered motors beneath an early Pi layout](media/sketch-motors.jpg)](media/sketch-motors.jpg) | [![Outer bearings, central heart envelope, crankshaft, and parallel fixed rod](media/sketch-axles.jpg)](media/sketch-axles.jpg) |

### Heart cage and first moving model

Jaclyn hand-wove sculpture mesh into a heart-shaped volume and added PCB tubes and beads. She adjusted the cage’s density and mounting points as she fitted it to the base. She also made the first moving model and tested the direction of a single crank. That early prototype helped define the problem for the custom chassis. To turn, the heart needed separate control of its two wings. [Cage documentation and showcase photos](https://github.com/jaclynpham/Jaclyn-Lab-Hub/tree/Fall2026/moving%20heart) · [Single-crank prototype code](https://github.com/jaclynpham/Jaclyn-Lab-Hub/blob/Fall2026/moving%20heart/strandbeest_leg.py).

### From the toy to a custom chassis

The team studied the gait on the toy and used the MakerWorld print as a reference for the crank and clip joints. They kept the linkage geometry and tested laser-cut leg parts. When the acrylic clips snapped, the team switched back to printed C-clip arms. Viktor developed a center body with separate motor-to-crank drives so one side could slow relative to the other. He moved from a two-phase drive with 180° spacing to three stations phased 120° apart to spread out the footfalls.

[Watch the yellow walker floor test](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/early-walker-floor-test.mp4) and the [bench test of the early chassis](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/early-walker-bench-test.mp4). The [early prototype frame sheet](media/video-frames-3.jpg) also shows the yellow walker carrying the mesh heart in IMG_8440.

### Eleven CAD revisions

| Revision | Mechanical decisions and results |
|---|---|
| v1 | First checkpoint in Viktor’s custom chassis series, built around the working linkage from the preceding prototype. |
| v2 | Split the left and right drives around the existing eight-leg layout. Introduced pivot rods and captured collars to control side play. |
| v3 | Moved to 12 legs and three 120° crank stations per wing. Station pitch was 100 mm in the saved model. |
| v4 | Opened the body for the hand-sculpted mesh heart and moved stations inward to 80 mm pitch. |
| v5 | Narrowed the electronics tray, stacked boards over the motors, and raised the camera. Tightened station pitch to 72 mm. [v5 CAD view](media/v5-cad.png) |
| v6 | Shaped the webs and rails around an anatomical visual language. Modeled solid chassis volume dropped by about 23% compared with v5. [v6 CAD view](media/v6-cad.png) |
| v7 | Shortened the wings to a 57.80 mm station pitch. Kept separate rails, webs, crank sections, and rod sleeves. [v7 CAD view](media/v7-cad.png) |
| v8 | Reached 50.50 mm station pitch and reduced nominal axial play at the fixed pivot. [v8 CAD view](media/v8-cad.png) |
| v9 | Differentiated the left and right webs and rails with different ribs and openings. [v9 CAD view](media/v9-cad.png) |
| v10 | Developed different acrylic outlines for the inner, middle, and outer legs while keeping their pivot geometry. [v10 CAD view](media/v10-cad.png) |
| **v11** | Reached 25 mm nominal station pitch, revised the rods, cranks, rails, and spacer stacks, and put the two printed drive arms on opposite faces of each leg. **Selected, fabricated, tested, and presented.** |

| v5 · Frame before the anatomical redesign | v6 · Anatomical frame | v10 · Different leg profiles by bay |
|---|---|---|
| [![v5 CAD with straight rails and flat frame supports](media/v5-cad.png)](media/v5-cad.png) | [![v6 CAD with contoured ribs and forked supports](media/v6-cad.png)](media/v6-cad.png) | [![v10 CAD with distinct leg outlines for each bay](media/v10-cad.png)](media/v10-cad.png) |

![Final v11 CAD showing the compact frame, camera mount, and twelve-leg linkage](media/v11-cad.png)

*V11 CAD before adding the mesh shell. The 25 mm station pitch and 0.80 mm minimum sampled CAD frame clearance are model results. Real builds still depend on tolerances, fasteners, flex, and fit.*

### Electronics development and integration

Demi developed the electronics in stages. The early scripts explored thermal readings, calibration, and servo movement. The integrated ESP32 sketch used the strongest heat reading to choose a heading, drew a heat panorama on the OLED, and sent separate commands to the two wing motors. This connected the sensor to the physical interaction. During testing, Demi refined the scan and drive, including the removal of repeated motor starts and stops after brownouts. [Demi’s thermal scan, calibration, and firmware files](https://github.com/bydemihu/Interactive-Lab-Hub/tree/Fall2026/Final).

### Final assembly and fabrication fixes

Vasudha helped assemble the custom mechanism and joined Demi and Viktor to assemble the final v11 robot. The build brought together the two printed wings and twelve acrylic legs, Jaclyn’s hand-woven cage, and Demi’s camera, display, and motor controls. The assembled robot exposed several fit and grip problems that were harder to see while working on individual parts. [V11 assembly guide](design/v11/ASSEMBLY_GUIDE.md).

- **Legs wobbled, shifted sideways, or caught.** The team adjusted the sleeve and collar stacks on the fixed rods and changed the order of the crank clips to move a joint away from the frame. The A/B rod lengths and mirrored stacks became important assembly checks.
- **The pivot needed to hold together and spin.** Screws and nuts projected into nearby parts. Chicago screws gave a flatter profile and smooth running surface, but some loosened and one mixed acrylic-and-printed stack was too thick for the posts on hand. Printed pins fit the stack more closely, but caps could come off even when glued.
- **The first layers on some printed arms were incomplete.** The team tried brims, slower first layers, and a flat 2 mm arm variant. For the acrylic pivots, a physical fit trial led to 3.30 mm holes. The final laser files are separated by bay, with black marking for etching and red contours for cutting.
- **Frame alignment and floor grip mattered.** The separate web and rail parts were difficult to hold parallel. Some drilled holes split the print. Heat-shrink socks gave the acrylic feet a grippier contact surface. A future version could use continuous tie rods or a one-piece frame, and a hand-crank access point would make setup easier.

| Sorting and assembly | First-layer failure |
|---|---|
| ![Red acrylic leg sets and printed rods sorted on a labeled bench layout](media/v11-assembly.jpg) | ![Red drive arms with incomplete spans on a textured build plate](media/first-layer.jpg) |

## 4. Archive of code and design patterns

### Tools used

- **Python and build123d** for parametric CAD. The [v11 source ZIP](design/v11/downloads/v11-cad-source.zip) includes the chassis, crank, and linkage geometry and the scripts for exporting STEP and 3MF files.
- **NumPy and SciPy** for assembly poses, linkage motion, clearance, and stance checks. **lib3mf** was used to verify the exported print plates.
- **Bambu Studio** for arranging and slicing the 3MF print plates. **SVG** files supplied the acrylic laser-cut and etch patterns.
- **Cirkit Designer** for the team wiring diagram.

### Final mechanical design — v11

| Item | File |
|---|---|
| Print plates | [V11 print plates ZIP](https://github.com/LaboriouslyExquisite/Interactive-Lab-Hub/raw/743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/design/v11/downloads/v11-print-plates.zip). This contains the five color-grouped H2D projects from the build and the separately labeled X2D reprint plates. |
| Assembly and placement | [Illustrated assembly guide](design/v11/ASSEMBLY_GUIDE.md), [animated offline viewer](design/v11/View_robot.html) |
| Editable geometry | [Chassis STEP](design/v11/CAD/Heart_Spider_v11_chassis.step), [parametric CAD and validation files ZIP](design/v11/downloads/v11-cad-source.zip), [main chassis script](design/v11/source/heart_chassis.py) |
| Final laser patterns | [Inner](design/v11/final-laser/Inner.svg), [Middle](design/v11/final-laser/Middle.svg), [Outer](design/v11/final-laser/Outer.svg). Four complete leg sets per file, 48 acrylic pieces total. Use 100% scale and check fit on the actual material. |
| Electronics | [Team wiring diagram](media/frankenstein-wiring.png), [electronics setup and firmware notes](firmware/README.md), [Demi’s archived Arduino sketch](firmware/frankensteinheart/frankensteinheart.ino) |
| Heart cage and earlier mechanism | [Jaclyn’s cage build and showcase photos](https://github.com/jaclynpham/Jaclyn-Lab-Hub/tree/Fall2026/moving%20heart), [single-crank prototype code](https://github.com/jaclynpham/Jaclyn-Lab-Hub/blob/Fall2026/moving%20heart/strandbeest_leg.py) |

**Build order.** Cut and sort the acrylic by bay. Print the chassis, mounts, wings, crank sections, rods, spacers, and arms. Fit one wing and hand-turn it through a full revolution before repeating on the other side. Mount and wire the motors, servo, sensor, and OLED, then fit the mesh heart and check that it clears the drivetrain and the camera sweep.

**Print the five H2D projects once each.** Extract the plate ZIP, then open the individual 3MF files in its **H2D** folder as projects in Bambu Studio. The saved projects retain the brim, first-layer settings, and color groupings. The **X2D-reprints** folder contains the flat A–K and D–K arms, replacement spacers, and A/B pivot rods. Use the relevant reprint if needed. The flat arms change the fastener stack, so measure the assembled pivot before choosing barrel length.

**Cut and dry-fit one leg first.** Use the 3.30 mm Inner, Middle, and Outer patterns linked in the table. Each final SVG contains four complete leg sets. Check that the hardware fits the test leg and that the crank turns freely before cutting and assembling all twelve legs.

**Bring up one subsystem at a time.** Follow the [assembly guide](design/v11/ASSEMBLY_GUIDE.md) for mirrored rod placement, crank phasing, and clip order. Use the [electronics notes](firmware/README.md) to check the sensor and display against the archived sensing sketch before testing both drives under load. Refer to the [heart cage documentation](https://github.com/jaclynpham/Jaclyn-Lab-Hub/tree/Fall2026/moving%20heart) for the hand-woven shell and its fit on the chassis.

### Electronics and firmware

The archived `frankensteinheart.ino` shows how the AMG8833 scan picks a target direction, fills the OLED panorama, and steers with the two motors. It stops the motors during a scan, then commands a two-second walking burst when it finds a target above 22 °C. The [electronics notes](firmware/README.md) describe that revision’s pin assignments, libraries, and display settings.

The team ran Demi’s `heart2.ino` at the showcase. In that version, she removed the repeated motor start and stop cycle after the robot began browning out after a few runs. Demi’s lab repository documents the sensing sketch and the earlier thermal-sensing, calibration, and servo experiments. [Demi’s code archive](https://github.com/bydemihu/Interactive-Lab-Hub/tree/Fall2026/Final) · [Pinned sensing sketch](https://github.com/bydemihu/Interactive-Lab-Hub/blob/9e04b542281b3d916cab94a5e6a3b58041d1b38d/Final/frankensteinheart/frankensteinheart.ino).

## 5. Testing with people and video evidence

### Test setup and visitor response

The team tested the heart with people outside the project. The robot crawled while the team stood back and watched how visitors approached it on their own. Several people came closer and held out a hand. The team then showed visitors how the OLED fills in from heat readings. Seeing the display helped them connect their gestures to the heart’s search for warmth.

### Recorded trials

The first two clips show separate trials with people outside the team. Both show a person crouching near the heart and extending a hand. The first trial ends with the chassis tipped on its side. [Open the showcase video linked by Jaclyn](https://www.youtube.com/watch?v=UF-X_p3PvVo).

| Video | Test shown |
|---|---|
| **[Participant reaches toward the heart](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-visitor-hard-floor-test.mp4)** | A crouching participant holds out a hand as the robot steps and changes heading. The robot tips at about 0:05–0:06. IMG_2323, 9 seconds. |
| [Second participant floor trial](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-visitor-second-floor-test.mp4) | The heart moves across the floor near a crouching participant, who extends a hand as it passes and reaches toward it near the end. IMG_2321, 11 seconds. |
| [Presentation floor run on grey concrete](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-showcase-floor-demo.mp4) | The robot is positioned on the floor while people watch. They give it room and it takes steps. IMG_2320, 17 seconds. |
| [Tabletop viewing and discussion](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-visitor-tabletop.mp4) | People gather around the assembled heart and inspect its components and earlier build pieces. IMG_2317, 8 seconds. |
| [V11 interaction on grey concrete](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-grey-concrete-interaction.mp4) | People walk alongside the finished heart and reach toward it as it moves. IMG_8621, 21 seconds. |
| [Reaching toward the heart](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-grey-concrete-reach-test.mp4) | A person repeatedly extends a hand as the robot moves near the wall. IMG_8625, 22 seconds. |
| [Kneeling beside the heart](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-grey-concrete-kneeling-test.mp4) | A person kneels near the robot and reaches toward it. IMG_8631, 25 seconds. |
| [Setting the heart down](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-placement-and-close-up.mp4) | A person positions the assembled heart and the camera moves in for a closer view. IMG_8601, 15 seconds. |
| [Chassis and heart cage close-up](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-chassis-and-shell-close-up.mp4) | A handheld view shows the finished shell, electronics, and leg assemblies. IMG_8633, 21 seconds. |
| [V11 carpet trial](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-carpet-trial.mp4) | A low-angle view shows the chassis in different positions and headings on carpet. IMG_8639, 38 seconds. |
| [Separate v11 walking test on the tan floor](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-chassis-floor-test.mp4) | The assembled chassis is set down near glass doors and walks across the tan floor. IMG_2296, 24 seconds. |
| [Yellow walker floor test](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/early-walker-floor-test.mp4) | Walk and turn test with the early yellow chassis and exposed wiring. Source clip IMG_8467. |
| [Early chassis bench test](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/early-walker-bench-test.mp4) | Hands-on adjustments to the yellow walker and its electronics. Source clip IMG_2149. |
| [Motor bench test](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/motor-bench-test.mp4) | Close view of the yellow gear motors and wiring on the bench. Source clip IMG_2147. |

### Participant observations and follow-up

| Trial | Observation |
|---|---|
| [First floor trial, IMG_2323](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-visitor-hard-floor-test.mp4) | The participant reaches forward during the first few seconds. At about 0:05–0:06, the robot tips and stays tilted for the rest of the clip. |
| [Second floor trial, IMG_2321](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-visitor-second-floor-test.mp4) | At about 0:05, the participant extends a hand toward the walking heart. Near 0:10 they reach down toward it. The reaching gesture appeared in another trial without an initial explanation. |
| [Hallway interaction, IMG_8621](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-grey-concrete-interaction.mp4) | Walking alongside the heart and reaching from different positions give another view of how people tried to get its attention. [Timestamped frames](media/video-frames-1.jpg) |
| Carpet trial, IMG_8639, 0:09–0:35 | The v11 chassis appears at different positions and headings on carpet. This records a second surface for comparison. [Watch the carpet trial](https://cdn.jsdelivr.net/gh/LaboriouslyExquisite/Interactive-Lab-Hub@743a7276199d72d756871c7204dd472e08499ef2/Final%20Project/videos/v11-carpet-trial.mp4) |

### Changes after testing

| Observation | Change and result |
|---|---|
| On the first run, the heart moved, but the scan took too long and the turn was too slow. | The team shortened the scan and ran it more often so the controller could update its heading sooner. The assessment was based on observation. |
| During the showcase, the motors stopped. The team suspected commands below roughly 100 were too weak to keep a loaded crankshaft turning. | The team raised the minimum motor command until the crankshaft kept turning. The walker resumed moving after the adjustment. |
| Repeated motor starts and stops were followed by brownouts after several runs. | Demi removed that cycle in `heart2.ino`, the firmware used at the showcase. |

The footage shows people reaching toward the heart and the walker changing position. The tip in the hard-floor interaction shows a stability limit. Matching each turn to a heat target would require synchronized readings and motor commands.

## 6. Lessons from the build

The hardest mechanical problem was getting twelve legs to work together while the chassis turned. A single linkage could step on the bench even when the complete assembly would bind. Assembling one wing and turning the crank by hand exposed where the spacers, clips, and pivots needed more clearance.

The visitor tests also showed what the interaction needed from each part of the build. The cage gave people a recognizable creature to approach, the moving chassis prompted them to reach out, and the OLED helped explain why the heart would turn. A future iteration could test one complete crank station under the weight of the shell and electronics before cutting all twelve leg sets. Filming the visitor and OLED while logging motor commands would help explain how the robot responds when a visitor moves.

