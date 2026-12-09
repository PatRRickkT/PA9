# PA9 Tower Defense: Checklist to Fully Playable

Status as of 2026-12-08. Every source file compiles on its own against SFML 3.1. The current build
(`build/PA9`) is just `exampleMain.cpp`: a map you can drag towers onto, but no enemies, no waves,
and no win or lose.

## What already works
- [x] SFML window, font, and textures load (`exampleMain.cpp`)
- [x] HUD: hearts and base HP, XP, wave number, menu button (`Gui`)
- [x] Tower shop with drag and drop, cost check, grayed-out icons you can't afford (`Gui`)
- [x] Tile map with grass, path, spawn, and base tiles; green/red placement highlight (`Spawn`)
- [x] Tower placement rules: walls on the path, gun and flame on grass, no stacking (`Spawn`)
- [x] Upgrade panel shows 3 labeled slots per tower type and reports clicks (`Gui`)
- [x] Console login, accounts, and leaderboard saved to `players.txt` (`UserLogin.cpp`, `Run.cpp`)
- [x] Tower stat classes: `Tower`, `GunTower`, `Flamethrower`, `Wall`, `Base`
- [x] Enemy stat classes: `Entity`, `Zombie1/2/3` (health, speed, damage, XP)

---

## 1. Build and project wiring (do first)
- [ ] Settle on one `main()`. `exampleMain.cpp` runs the SFML window and `Run.cpp` is a separate console
      menu; nothing connects them.
- [ ] `Run.cpp` and `UserLogin.cpp` have no includes or header. `Run.cpp` uses `AccountStore`, `Player`
      and `readChoice` without including them. Split into `UserLogin.hpp/.cpp` and `Run.hpp/.cpp`.
- [ ] Add a build file (CMakeLists.txt or Makefile) so every teammate builds the same way. The binary
      currently links SFML from one person's home folder (`~/SFML`).
- [ ] Make asset paths work no matter where the game is started from (copy assets next to the binary,
      or set the working directory). Right now textures and the font only load if you run from the repo root.
- [ ] Add include guards to `Bullet.h`, `Zombie1.h`, `Zombie2.h`, `Zombie3.h`.
- [ ] `.gitignore`: add `build/`, `.DS_Store`, `players.txt`, `players.txt.tmp`.

## 2. Map and path
- [ ] Fix the map layout in `Spawn.cpp`. Row 7 has spaces (`"S#.........     ###...B"`), which load as
      grass and break the path. The path from `S` doesn't connect to `B`.
- [ ] The map has 13 rows × 60 px = 780 px. Check it lines up with the HUD panel starting at y=781.
- [ ] The design calls for two spawn tunnels; the layout has only one `S`.
- [ ] Build an ordered list of waypoints (pixel centers) from `S` to `B`. `Entity::update()` takes a
      `path` vector but nothing produces it yet.
- [ ] Place a `Base` object at the `B` tile.

## 3. Enemies
- [ ] Write movement in `Entity::update()`: walk toward the next waypoint at `mSpeed` × `dt`, then
      advance to the next waypoint. (The body is only a comment right now.)
- [ ] Add a current-waypoint index and getters (`getPos`, `getXP`, `getDamage`) to `Entity`.
- [ ] When an enemy reaches the base, set `mBaseHitBoxBreached` and damage the base on a cooldown.
- [ ] Walls block enemies. Enemies should stop at a wall, attack it, and continue when it breaks.
- [ ] Draw enemies (a sprite or a colored circle per zombie type, plus a health bar).
- [ ] Fix `damageDone()`. It stores the result in an `int`, so 0.5 × 1.5 becomes 0. In normal mode it
      returns 0 for rounds 1 and 2, so enemies deal no damage there.
- [ ] `Entity::Health()` is declared but never defined. Remove it or write it.
- [ ] Fix `damageTaken()`: it subtracts a `double` from an `int`.

## 4. Towers in combat
- [ ] Create real `GunTower`, `Flamethrower`, `Wall` objects when placing. `Spawn::placeTower` only
      stores a colored rectangle (`PlacedTower`), not a `Tower`.
- [ ] Each frame, every tower lowers its `cooldown`. When it reaches 0, it finds targets in range with
      `inRange` and hits them: gun hits 1 target, flamethrower hits up to 3.
- [ ] `Tower::targets` is never set in the base constructor (uninitialized for `Base`).
- [ ] `Base` re-declares every `Tower` member, which hides the parent's copies. Delete the duplicates.
- [ ] Bullets: finish `Bullet` (move, hit check, remove) or drop it and use instant hits.
      `hasCollided` is never initialized.
- [ ] Draw tower sprites using the existing gun, flame, and wall PNGs instead of colored squares.
- [ ] Optional: show the tower's range circle on hover or while dragging.

## 5. Waves
- [ ] Wave manager: what spawns each wave (how many of Zombie1/2/3, spawn interval), and scaling for infinite mode.
- [ ] Wave state: build phase, then wave running, then wave cleared, then the next build phase.
      Add a "Start Wave" button or timer.
- [ ] Update `Gui::setWaveNum` when a wave starts.
- [ ] Normal mode: win after wave 3. Infinite mode: continue until the base falls.

## 6. Economy and upgrades
- [ ] Killing an enemy adds its XP. Call `gui.setxpCount(...)` and update `Player.xp`/`kills`.
      Gui and Player each keep their own XP count; pick one to hold it.
- [ ] Starting XP. The current example sets it to 500 by hand.
- [ ] Clicking a placed tower should open `showUpgrades(type)` for that tower. Right now the panel is
      only opened by hard-coded test code.
- [ ] Apply upgrades: map `takeUpgradeClick()` slots to stat changes (damage, fire rate, range, burn,
      health, and so on), set costs, a level cap, and gray out upgrades you can't afford.
- [ ] Decide what Mine and Electricity do on walls, or remove them.
- [ ] Optional: sell or remove a tower.

## 7. Base, game over, and score
- [ ] Base health: `Gui` starts at 3, `Base` at 6. Use one value and keep the HUD in sync.
- [ ] When the base is destroyed, show a game-over screen and set `player.gameOver`.
- [ ] Show a win screen after wave 3 in normal mode.
- [ ] Send kills and XP into `AccountStore::recordScore` when an infinite game ends.

## 8. Menus and flow
- [ ] Choose: keep login and the menu in the console before the window opens (easiest), or rebuild
      them in SFML.
- [ ] Menu button (`takeMenuRequest`): show a pause menu with Resume, Restart, and Quit to menu.
      It only prints to the console now.
- [ ] Restart: `Gui::reset()` exists. `Spawn` also needs a reset that clears towers, and enemies need clearing too.
- [ ] Pause game updates while the menu is open.

## 9. Polish (nice to have)
- [ ] Use frame time (`sf::Clock`) for all movement and cooldowns, and cap the frame rate (`setFramerateLimit(60)`).
- [ ] Scale the window or view for screens smaller than 1920×1080.
- [ ] Sound effects and music.
- [ ] Fill in the README: how to build, controls, and rules.
- [ ] Passwords are saved as plain text in `players.txt`. Acceptable for a class project, but mention it in the README.

---

### Suggested order
1 (build) → 2 (path) → 3 (enemies walk and hit base) → 7 (game over) → 4 (towers shoot)
→ 6 (XP from kills) → 5 (waves) → 8 (menus) → 6 (upgrades) → 9.
After step 7 there's a minimal playable loop. Steps 4–6 make it a real game.
