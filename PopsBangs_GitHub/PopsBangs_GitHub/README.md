# Pops & Bangs Extended

![Pops & Bangs Extended](PopsBangs_Bild.jpg)

**[Download the latest version](https://github.com/neetTrapzy/GTA6-VODKA-Pops-Bangs-and-more/raw/main/PopsBangs_Extended_1.6.1.zip)**

[English](#english) · [Deutsch](#deutsch)

## English

Lift off and the exhaust goes off: real recordings instead of synthetic sounds, flames in your colour and anti-lag on the limiter. Everything is adjustable in game.

### Features
- 5 sound types from real recordings: Audi R8, Deep V10, VW Crackle, Rally, Brutal
- Pops on lift-off, upshifts, downshifts and while coasting
- Anti-lag: bangs non-stop on the rev limiter
- Non-stop fire up to MAXIMUM: bangs all the time
- Flames: frequency, size, height, length, afterburn and 12 colour modes including rainbow
- Sound: volume, pitch, bass, sharpness, crackle, echo
- Ready-made presets: Subtle, Street, Rally, Drift, MAXIMUM
- Optional camera shake and controller vibration
- Native-style menu in English, German and French, follows the game language

### Requirements
- GTA VI on PC, version **930.048.020**
- **Vodka Continued** (tested). Tequila should work too, but is untested with this version
- Story mode only, offline

### Installation
1. Close the game.
2. Copy `PopsBangs.asi` and `PopsBangs.ini` into the `mods` folder next to `vodka-continued.exe`.
3. Start the game, wait about 15 seconds, press **F3**.

### Good to know
- Anti-lag and non-stop fire are off by default.
- Only for cars and motorbikes with a combustion engine.
- Sound and flames only, your car does not get faster.
- F3 already in use? Change the menu key in the menu.
- Problems? Please open an issue and attach `PopsBangs_journal.txt` from the `mods` folder.

## Deutsch

Vom Gas gehen und der Auspuff knallt, mit echten Aufnahmen statt künstlichem Sound, Flammen in deiner Farbe und Anti-Lag im Begrenzer. Alles direkt im Spiel einstellbar.

### Funktionen
- 5 Klangarten aus echten Aufnahmen: Audi R8, V10 tief, VW Crackle, Rallye, Brutal
- Pops beim Gaswegnehmen, Hochschalten, Runterschalten und Rollen
- Anti-Lag: knallt durchgehend im Drehzahlbegrenzer
- Dauerfeuer bis zur ENDSTUFE: knallt immer
- Flammen: Häufigkeit, Größe, Höhe, Länge, Nachbrennen und 12 Farbmodi inklusive Regenbogen
- Klang: Lautstärke, Tonhöhe, Bass, Schärfe, Knistern, Nachhall
- Fertige Profile: Dezent, Straße, Rallye, Drift, ENDSTUFE
- Optional: Kamerawackeln und Controller-Vibration
- Menü im Stil des Spiels auf Deutsch, Englisch und Französisch, folgt der Spielsprache

### Voraussetzungen
- GTA VI auf PC, Version **930.048.020**
- **Vodka Continued** (damit getestet). Tequila sollte auch gehen, ist mit dieser Version aber nicht getestet
- Nur Story-Modus, offline

### Installation
1. Spiel schließen.
2. `PopsBangs.asi` und `PopsBangs.ini` in den Ordner `mods` neben `vodka-continued.exe` kopieren.
3. Spiel starten, etwa 15 Sekunden warten, **F3** drücken.

### Gut zu wissen
- Anti-Lag und Dauerfeuer sind anfangs aus.
- Nur für Autos und Motorräder mit Verbrennungsmotor.
- Der Mod macht Sound und Flammen, das Auto wird nicht schneller.
- F3 belegt? Die Menütaste lässt sich im Menü ändern.
- Probleme? Bitte ein Issue öffnen und die `PopsBangs_journal.txt` aus dem `mods`-Ordner anhängen.

## Source code

The full source is in [`Quellcode`](Quellcode) (MIT, see [LICENSE.txt](LICENSE.txt)). `popsbangs.cpp` is the main file, `proben.bin` holds the sound recordings. Built on Linux with clang and the MinGW-w64 GCC 13 (posix) headers and libraries, run inside `Quellcode`:

```sh
G=/usr/lib/gcc/x86_64-w64-mingw32/13-posix/include/c++
clang++ --target=x86_64-w64-mingw32 -std=c++17 -O2 -DNOMINMAX -fms-extensions -isystem $G -isystem $G/x86_64-w64-mingw32 -c popsbangs.cpp -o popsbangs.o
x86_64-w64-mingw32-g++-posix -shared -static -s -o PopsBangs.asi popsbangs.o -lole32 -luser32
```

## Credits

- Based on [Pops & Bangs](https://github.com/nxnvvme/pops-and-bangs) by nxnvvme (MIT)
- Recordings from Freesound: modusmogulus, craigsmith, CeebFrack, 2011Rhode, Pól (CC0) and Jonas_Jocys, klankbeeld, JustInvoke, moodyfingers, JaimeLopes (CC BY 4.0, edited). All links are in [CREDITS.txt](CREDITS.txt)
- Recordings cut by [Heatwave](https://github.com/homophobiaa/heatwave), game functions from [VISE](https://github.com/letilav0/VISE)
- Extended with the help of AI (Claude)
- Licence: see [LICENSE.txt](LICENSE.txt)
