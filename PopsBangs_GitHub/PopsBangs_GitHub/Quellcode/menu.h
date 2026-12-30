// menu.h : un onglet « Pops & Bangs » dans la vraie page « Parametres » du jeu. Le jeu dessine, anime et navigue (clavier, souris, manette) ; nous ne donnons que nos lignes.
//   1. textes (37580D0)     : le jeu designe un texte par un numero, on repond pour les notres ;
//   2. onglets (23A5590)    : le jeu cree les siens, puis on ajoute le notre par sa propre fonction ;
//   3. lignes (239E0A0)     : quand notre onglet est affiche, on fabrique nos lignes juste avant qu'il les compte ;
//   4. evenements (131CF20) : une valeur a nous a change ;
//   5. listes (18748B0)     : les mots des choix, cherches par numero ;
//   6. image (2246930)      : une fois par image, meme en pause : c'est la que la touche ouvre ou ferme la page.
// Chaque detour : 5 octets (E9) a l'ENTREE de la fonction, le reste laisse intact. Un detour deja pose par un autre mod est garde : il passe apres nous. Les appels que d'autres mods remplacent ne sont jamais touches.
// Au moindre doute, aucun des six n'est pose et le .ini reste. Tout ce que le jeu garde en main vit dans une memoire jamais liberee.
#pragma once
#include <tlhelp32.h>
#include <cstddef>
#include <string>
#include <vector>
#include "jeu.h"
#include "octets_menu.h"
#include "reglages.h"

namespace menu {
using jeu::g_base; using jeu::Copier;

enum Id { ACTIF, ESSAYER, SON, HAUTEUR, VOLUME, IRREG, COUPS, QUANTITE, BANG, PASSAGE, REGIME, ARRET, FLAMMES, TAILLE, EFFET, LUEUR, TOUCHE, ORIGINE, BASS, SCHAERFE, PRASSELN, HALL, LAENGE, CHANCE, DAUER, ABSTAND, PAUSE, BANGS, ANTILAG, ALSTEMPO, ALSDAUER, ALSKLANG, PROFIL, HOEHE, FLANG, BRENN, FARBE, VERSATZ, KAMERA, VIBRA, GRENZE, DAUERF, RUNTER, ROLLEN, OEFFNEN, NB };
static_assert(NB <= 64, "Listen haben Nummern unter 64");
constexpr struct { Id id; int16_t v[5]; } PROFILE[] = {
    { SON, { 0, 1, 3, 2, 4 } }, { VOLUME, { 50, 70, 75, 75, 90 } }, { HAUTEUR, { 100, 100, 100, 100, 100 } }, { BASS, { 45, 60, 55, 60, 70 } }, { SCHAERFE, { 45, 50, 55, 50, 55 } }, { PRASSELN, { 15, 25, 35, 50, 50 } }, { HALL, { 15, 20, 30, 25, 30 } }, { LAENGE, { 100, 100, 100, 120, 110 } }, { CHANCE, { 60, 90, 100, 100, 100 } }, { COUPS, { 3, 6, 8, 14, 20 } }, { QUANTITE, { 30, 35, 25, 25, 20 } }, { DAUER, { 10, 15, 20, 30, 40 } }, { ABSTAND, { 100, 100, 100, 90, 70 } }, { BANG, { 0, 1, 1, 1, 1 } }, { BANGS, { 0, 30, 40, 40, 70 } }, { PASSAGE, { 0, 1, 1, 1, 1 } }, { REGIME, { 65, 55, 50, 50, 40 } }, { ANTILAG, { 0, 1, 1, 1, 1 } }, { DAUERF, { 0, 0, 1, 0, 2 } }, { RUNTER, { 0, 1, 1, 1, 1 } }, { ROLLEN, { 0, 50, 60, 80, 100 } }, { ALSTEMPO, { 10, 10, 11, 12, 18 } }, { FLAMMES, { 20, 60, 100, 100, 100 } }, { TAILLE, { 100, 175, 250, 300, 400 } }, { HOEHE, { 0, 0, 10, 15, 20 } }, { FLANG, { 0, 20, 30, 50, 70 } }, { BRENN, { 0, 0, 60, 100, 160 } }, { FARBE, { 0, 0, 0, 10, 0 } }, { LUEUR, { 1, 1, 2, 2, 2 } }, { KAMERA, { 0, 10, 20, 20, 50 } }, { VIBRA, { 0, 20, 30, 40, 60 } } };
inline int g_profil = 0;

enum Sorte { INTER, GLISSE, LISTE };
constexpr int SPRACHEN = 3;   // 0 deutsch, 1 englisch, 2 franzoesisch
struct Choix { const char *n[SPRACHEN], *hilfe[SPRACHEN]; };
struct LigneDef { Id id; Sorte sorte; int mini, maxi, pas; const char *n[SPRACHEN], *hilfe[SPRACHEN]; std::vector<Choix> choix; };
struct SectionDef { const char *n[SPRACHEN]; std::vector<LigneDef> lignes; int reiter = 0; };
constexpr int REITER = 6, ZEILEN_MAXI = 17;   // das Spiel zeigt 18 Bildschirmzeilen, Ueberschrift und Linie zaehlen mit : jeder Reiter bleibt darunter, nichts muss rollen
const char* const REITER_N[REITER][SPRACHEN] = { { "Pops & Bangs", "Pops & Bangs", "Pops & Bangs" }, { "Klang", "Sound", "Son" }, { "Salven", "Bursts", "Salves" }, { "Fahren", "Driving", "Conduite" }, { "Anti-Lag", "Anti-lag", "Antilag" }, { "Flammen", "Flames", "Flammes" } };
constexpr struct { int code; const char* nom; } TOUCHES[] = { { 0, "" }, { VK_F1, "F1" }, { VK_F2, "F2" }, { VK_F3, "F3" }, { VK_F4, "F4" }, { VK_F5, "F5" }, { VK_F6, "F6" }, { VK_F7, "F7" }, { VK_F8, "F8" }, { VK_F9, "F9" }, { VK_F10, "F10" }, { VK_F11, "F11" }, { VK_F12, "F12" }, { VK_INSERT, "einfg" } };

inline const std::vector<SectionDef>& Contenu() {
    static const std::vector<SectionDef> S = {
    { { "Pops & Bangs", "Pops & Bangs", "Pops & Bangs" }, {
        { ACTIF, INTER, 0, 1, 1, { "Pops & Bangs an", "Pops and bangs", "Pétarades" }, { "Der Auspuff knallt und spuckt Flammen.", "The exhaust pops and spits flames.", "Le pot pétarde et crache des flammes." }, {  } },
        { OEFFNEN, INTER, 0, 1, 1, { "Alle Einstellungen öffnen", "Open all settings", "Ouvrir tous les réglages" }, { "Öffnet das ganze Menü mit allen Reitern: Klang, Salven, Fahren, Anti-Lag, Flammen. Geht auch direkt mit der Menütaste.", "Opens the full menu with every tab: sound, bursts, driving, anti-lag, flames. The menu key does the same.", "Ouvre le menu complet avec tous les onglets : son, salves, conduite, antilag, flammes. La touche du menu fait pareil." }, {  } },
        { PROFIL, LISTE, 0, 5, 1, { "Fertiges Profil", "Preset", "Profil prêt" }, { "Stellt alles auf einmal passend ein. Danach kannst du jeden Regler weiter ändern.", "Sets everything at once. You can still change every setting afterwards.", "Règle tout d'un coup. Vous pouvez ensuite tout modifier." }, { { { "Eigenes", "Custom", "Personnel" }, { "", "", "" } }, { { "Dezent", "Subtle", "Discret" }, { "ein paar leise Pops, wie ab Werk.", "a few quiet pops, like stock.", "quelques petits coups, comme d'origine." } }, { { "Straße", "Street", "Route" }, { "satter V10 mit gelegentlichem Bang.", "a full V10 with the odd bang.", "V10 plein, un bang parfois." } }, { { "Rallye", "Rally", "Rallye" }, { "Dauerfeuer beim Gaswegnehmen, große Flammen.", "non-stop fire on lift-off, large flames.", "tir continu au lever de pied, grandes flammes." } }, { { "Drift", "Drift", "Drift" }, { "lange Crackle-Salven, blaue Flammen mit orangen Bangs.", "long crackle bursts, blue flames, orange bangs.", "longues salves, flammes bleues, bangs orange." } }, { { "ENDSTUFE", "MAXIMUM", "MAXIMUM" }, { "alles am Anschlag: knallt immer.", "everything maxed out: bangs all the time.", "tout à fond : pétarade sans arrêt." } } } },
        { ESSAYER, INTER, 0, 1, 1, { "Probe hören", "Play a sample", "Écouter" }, { "Spielt die aktuellen Einstellungen ab. Nur der Ton. Ist Anti-Lag an, folgt es nach der Salve.", "Plays the current settings. Sound only. If anti-lag is on, it follows the burst.", "Joue les réglages actuels. Le son seulement. L'antilag suit la salve s'il est actif." }, {  } } }, 0 },
    { { "Menü", "Menu", "Menu" }, {
        { TOUCHE, LISTE, 0, (int)std::size(TOUCHES) - 1, 1, { "Menütaste", "Menu key", "Touche du menu" }, { "Öffnet und schließt diese Seite. Nimm eine freie Taste.", "Opens and closes this page. Pick a free key.", "Ouvre et ferme cette page. Choisissez une touche libre." }, { { { "Keine", "None", "Aucune" }, { "", "", "" } }, { { "F1", "F1", "F1" }, { "", "", "" } }, { { "F2", "F2", "F2" }, { "", "", "" } }, { { "F3", "F3", "F3" }, { "", "", "" } }, { { "F4", "F4", "F4" }, { "", "", "" } }, { { "F5", "F5", "F5" }, { "", "", "" } }, { { "F6", "F6", "F6" }, { "", "", "" } }, { { "F7", "F7", "F7" }, { "", "", "" } }, { { "F8", "F8", "F8" }, { "", "", "" } }, { { "F9", "F9", "F9" }, { "", "", "" } }, { { "F10", "F10", "F10" }, { "", "", "" } }, { { "F11", "F11", "F11" }, { "", "", "" } }, { { "F12", "F12", "F12" }, { "", "", "" } }, { { "Einfg", "Insert", "Inser" }, { "", "", "" } } } },
        { ORIGINE, INTER, 0, 1, 1, { "Standard wiederherstellen", "Restore defaults", "Réglages d'origine" }, { "Setzt alle Einstellungen zurück.", "Resets every setting.", "Remet tous les réglages." }, {  } } }, 0 },
    { { "Klang", "Sound", "Son" }, {
        { SON, LISTE, 0, 5, 1, { "Klangart", "Sound type", "Type de son" }, { "Alles echte Aufnahmen.", "All real recordings.", "De vrais enregistrements." }, { { { "Audi R8", "Audi R8", "Audi R8" }, { "trocken und knackig.", "dry and snappy.", "sec et net." } }, { { "V10 tief", "Deep V10", "V10 grave" }, { "R8 und Lamborghini, tiefer und wuchtiger.", "R8 and Lamborghini, deeper and heavier.", "R8 et Lamborghini, plus grave." } }, { { "VW Crackle", "VW Crackle", "VW Crackle" }, { "VW mit Crackle-Tune, langer Ausklang.", "a VW with a crackle tune, long tail.", "une VW qui crépite, longue traîne." } }, { { "Rallye", "Rally", "Rallye" }, { "harte Schläge und hallende Bangs.", "hard hits and echoing bangs.", "coups durs et bangs qui résonnent." } }, { { "Brutal", "Brutal", "Brutal" }, { "mehrere Aufnahmen übereinander: maximal Druck.", "several recordings stacked: maximum punch.", "plusieurs sons superposés : puissance maximale." } }, { { "Vom Spiel (experimentell)", "Game sound (experimental)", "Du jeu (expérimental)" }, { "die Klangregler wirken hier nicht.", "the sound sliders have no effect here.", "les réglages du son n'agissent pas ici." } } } },
        { VOLUME, GLISSE, 0, 100, 5, { "Lautstärke", "Volume", "Volume" }, { "Lautstärke der Pops.", "Loudness of the pops.", "Volume des pétarades." }, {  } },
        { HAUTEUR, GLISSE, 50, 150, 5, { "Tonhöhe", "Pitch", "Hauteur" }, { "Links tiefer, rechts höher. 100 ist natürlich.", "Left for deeper, right for higher. 100 is natural.", "À gauche plus grave, à droite plus aigu. 100 est naturel." }, {  } },
        { BASS, GLISSE, 0, 100, 5, { "Bass", "Bass", "Basses" }, { "Wie viel Druck von unten kommt.", "How much low-end punch.", "La force des graves." }, {  } },
        { SCHAERFE, GLISSE, 0, 100, 5, { "Schärfe", "Sharpness", "Netteté" }, { "Links dumpf, rechts hell und hart. 50 ist wie aufgenommen.", "Left for muffled, right for bright and hard. 50 is as recorded.", "À gauche étouffé, à droite clair et dur. 50 : comme enregistré." }, {  } },
        { PRASSELN, GLISSE, 0, 100, 5, { "Knistern", "Crackle", "Crépitement" }, { "Kleine Nachzündungen hinter jedem Pop.", "Small after-ignitions behind each pop.", "Petites explosions derrière chaque coup." }, {  } },
        { HALL, GLISSE, 0, 100, 5, { "Nachhall", "Echo", "Écho" }, { "Echo der Straße. 0 ist ganz trocken.", "Echo of the street. 0 is fully dry.", "Écho de la rue. 0 : aucun." }, {  } },
        { LAENGE, GLISSE, 50, 200, 10, { "Länge eines Pops", "Pop length", "Longueur d'un coup" }, { "Wie lange ein einzelner Pop ausklingt, in Prozent.", "How long a single pop rings out, in percent.", "Durée d'un coup, en pour cent." }, {  } } }, 1 },
    { { "Salven beim Gaswegnehmen", "Bursts on lift-off", "Salves au lever de pied" }, {
        { CHANCE, GLISSE, 10, 100, 5, { "Wie oft es knallt", "How often", "Fréquence" }, { "Wie oft beim Gaswegnehmen eine Salve kommt, in Prozent. 100 ist jedes Mal.", "How often lifting off gives a burst, in percent. 100 is every time.", "Combien de fois lever le pied donne une salve, en pour cent." }, {  } },
        { COUPS, GLISSE, 1, 30, 1, { "Pops je Salve", "Pops per burst", "Coups par salve" }, { "So viele Pops kommen in einer Salve. Gas geben beendet sie vorher.", "This many pops in one burst. Throttle ends it early.", "Le nombre de coups d'une salve. Accélérer l'arrête." }, {  } },
        { QUANTITE, GLISSE, 0, 100, 5, { "Zufall bei der Anzahl", "Random count", "Nombre au hasard" }, { "0: immer genau die Zahl oben. 25: bis zu ein Viertel mehr oder weniger.", "0: always exactly the number above. 25: up to a quarter more or less.", "0 : toujours le nombre exact. 25 : un quart de plus ou de moins." }, {  } },
        { DAUER, GLISSE, 3, 80, 1, { "Höchstdauer einer Salve", "Maximum burst length", "Durée maximale" }, { "In Zehntelsekunden: 20 sind 2 Sekunden. Reicht sie nicht, rücken die Pops zusammen.", "In tenths of a second: 20 is 2 seconds. If it is too short, the pops move closer together.", "En dixièmes de seconde : 20 font 2 secondes. Si c'est trop court, les coups se resserrent." }, {  } },
        { ABSTAND, GLISSE, 50, 250, 10, { "Abstand der Pops", "Gap between pops", "Écart entre les coups" }, { "In Prozent. Links schnell, rechts langsam.", "In percent. Left for quick, right for slow.", "En pour cent. À gauche rapide, à droite lent." }, {  } },
        { PAUSE, GLISSE, 2, 100, 1, { "Pause zwischen Salven", "Pause between bursts", "Pause entre les salves" }, { "Mindestpause in Zehntelsekunden: 10 ist 1 Sekunde.", "Minimum pause in tenths of a second: 10 is 1 second.", "Pause minimale en dixièmes de seconde : 10 fait 1 seconde." }, {  } },
        { IRREG, LISTE, 0, 2, 1, { "Unregelmäßigkeit", "Irregularity", "Irrégularité" }, { "Wie die Pops aufeinander folgen.", "How the pops follow each other.", "Comment les coups se suivent." }, { { { "Gleichmäßig", "Regular", "Régulier" }, { "und immer leiser.", "and fading out.", "et de plus en plus faibles." } }, { { "Natürlich", "Natural", "Naturel" }, { "kleine Unterschiede.", "small changes.", "petites variations." } }, { { "Sehr unregelmäßig", "Very irregular", "Très irrégulier" }, { "Gruppen, Stille und einzelne Pops.", "groups, silences and lone pops.", "groupes, silences et coups seuls." } } } } }, 2 },
    { { "Große Bangs", "Big bangs", "Gros bangs" }, {
        { BANG, INTER, 0, 1, 1, { "Große Bangs", "Big bangs", "Gros bangs" }, { "Ab und zu ein viel kräftigerer Knall.", "Every now and then, a much stronger pop.", "Parfois un coup bien plus fort." }, {  } },
        { BANGS, GLISSE, 0, 100, 5, { "Häufigkeit großer Bangs", "Big bang frequency", "Fréquence des bangs" }, { "0 ist nie, 30 ist normal, 100 ist in fast jeder Salve.", "0 is never, 30 is normal, 100 is nearly every burst.", "0 jamais, 30 normal, 100 presque à chaque salve." }, {  } } }, 2 },
    { { "Wann es knallt", "When it pops", "Quand ça pétarade" }, {
        { PASSAGE, INTER, 0, 1, 1, { "Beim Hochschalten", "On gear changes", "Aux changements de vitesse" }, { "Auch Pops beim Hochschalten unter Vollgas.", "Pops on full-throttle upshifts too.", "Des coups aussi en montant les vitesses." }, {  } },
        { RUNTER, INTER, 0, 1, 1, { "Beim Runterschalten", "On downshifts", "En rétrogradant" }, { "Bei jedem Runterschalten ein paar Pops.", "A few pops on every downshift.", "Quelques coups à chaque rétrogradage." }, {  } },
        { ROLLEN, GLISSE, 0, 100, 5, { "Beim Rollen", "While coasting", "En roue libre" }, { "Wie oft es ohne Gas weiter blubbert, solange du rollst. 0 ist nie, 100 ständig.", "How often it keeps burbling off throttle while you roll. 0 is never, 100 is constantly.", "Combien ça continue sans gaz en roulant. 0 jamais, 100 sans cesse." }, {  } },
        { ARRET, INTER, 0, 1, 1, { "Im Stand", "While stationary", "À l'arrêt" }, { "Auch, wenn du im Stand Gas gibst.", "Also when you rev without moving.", "Aussi en accélérant sans rouler." }, {  } },
        { REGIME, GLISSE, 35, 90, 5, { "Mindestdrehzahl", "Minimum revs", "Régime minimal" }, { "Links fast immer, rechts nur kurz vor dem Begrenzer.", "Left for almost always, right for near the limiter.", "À gauche presque toujours, à droite près du rupteur." }, {  } } }, 3 },
    { { "Anti-Lag im Begrenzer", "Anti-lag on the limiter", "Antilag au rupteur" }, {
        { ANTILAG, INTER, 0, 1, 1, { "Anti-Lag", "Anti-lag", "Antilag" }, { "Im Drehzahlbegrenzer knallt es durchgehend, solange du auf dem Gas bleibst.", "Bangs non-stop on the rev limiter for as long as you stay on the throttle.", "Pétarade sans arrêt au rupteur, tant que vous restez sur les gaz." }, {  } },
        { GRENZE, GLISSE, 80, 99, 1, { "Begrenzer ab", "Limiter from", "Rupteur à partir de" }, { "In Prozent der Höchstdrehzahl. Knallt es zu selten, nach links.", "In percent of maximum revs. If it bangs too rarely, go left.", "En pour cent du régime maximal. Trop rare : allez à gauche." }, {  } },
        { ALSTEMPO, GLISSE, 4, 25, 1, { "Knalle pro Sekunde", "Bangs per second", "Coups par seconde" }, { "Gilt auch fürs Dauerfeuer.", "Also used for non-stop fire.", "Vaut aussi pour le tir continu." }, {  } },
        { ALSKLANG, LISTE, 0, 1, 1, { "Klang", "Sound", "Son" }, { "Welche Aufnahmen das Anti-Lag benutzt.", "Which recordings the anti-lag uses.", "Les sons utilisés par l'antilag." }, { { { "Wie Klangart", "Same as sound type", "Comme le type de son" }, { "", "", "" } }, { { "Immer Rallye", "Always rally", "Toujours rallye" }, { "", "", "" } } } } }, 4 },
    { { "Dauerfeuer", "Non-stop fire", "Tir continu" }, {
        { DAUERF, LISTE, 0, 2, 1, { "Dauerfeuer", "Non-stop fire", "Tir continu" }, { "Knallt ohne Pause statt in einzelnen Salven.", "Bangs without a break instead of single bursts.", "Pétarade sans pause au lieu de salves." }, { { { "Aus", "Off", "Non" }, { "", "", "" } }, { { "Beim Gaswegnehmen", "On lift-off", "Au lever de pied" }, { "solange die Drehzahl hoch ist.", "while the revs are high.", "tant que le régime est haut." } }, { { "ENDSTUFE: immer", "MAXIMUM: always", "MAXIMUM : toujours" }, { "mit und ohne Gas, solange der Motor läuft.", "on and off throttle, while the engine runs.", "avec ou sans gaz, tant que le moteur tourne." } } } },
        { ALSDAUER, GLISSE, 5, 150, 5, { "Höchstdauer", "Maximum length", "Durée maximale" }, { "Beim Gaswegnehmen, in Zehntelsekunden.", "On lift-off, in tenths of a second.", "Au lever de pied, en dixièmes de seconde." }, {  } } }, 4 },
    { { "Flammen", "Flames", "Flammes" }, {
        { FLAMMES, GLISSE, 0, 100, 5, { "Wie oft", "How often", "Fréquence" }, { "Wie viele Pops eine Flamme haben, in Prozent. 100 ist jeder Pop.", "How many pops have a flame, in percent. 100 is every pop.", "Combien de coups ont une flamme, en pour cent." }, {  } },
        { TAILLE, GLISSE, 50, 600, 25, { "Größe", "Size", "Taille" }, { "In Prozent. 100 ist wie im Spiel. Ein Bang macht immer eine größere Flamme.", "In percent. 100 is the game's size. A bang always makes a larger flame.", "En pour cent. 100 : comme le jeu. Un bang fait toujours plus grand." }, {  } },
        { HOEHE, GLISSE, 0, 100, 5, { "Höhe", "Height", "Hauteur" }, { "Wie steil die Flamme nach oben schlägt. 0 ist gerade nach hinten.", "How steeply the flame shoots up. 0 is straight back.", "À quel point la flamme monte. 0 : droit vers l'arrière." }, {  } },
        { FLANG, GLISSE, 0, 100, 5, { "Länge", "Length", "Longueur" }, { "Wie weit die Flamme nach hinten reicht.", "How far back the flame reaches.", "Jusqu'où va la flamme vers l'arrière." }, {  } },
        { BRENN, GLISSE, 0, 400, 20, { "Nachbrennen", "Afterburn", "Postcombustion" }, { "Wie lange die Flamme nachlodert, in Millisekunden.", "How long the flame keeps burning, in milliseconds.", "Combien de temps la flamme dure, en millisecondes." }, {  } },
        { EFFET, LISTE, 0, 4, 1, { "Art der Flamme", "Flame type", "Type de flamme" }, { "Aussehen der Flammen.", "What the flames look like.", "L'allure des flammes." }, { { { "Fehlzündung", "Backfire", "Retour de flamme" }, { "", "", "" } }, { { "Getönt", "Tinted", "Teintée" }, { "", "", "" } }, { { "Dezent", "Subtle", "Discrète" }, { "", "", "" } }, { { "Blitz", "Flash", "Éclair" }, { "", "", "" } }, { { "Dicht", "Thick", "Fournie" }, { "", "", "" } } } },
        { FARBE, LISTE, 0, 12, 1, { "Farbe", "Colour", "Couleur" }, { "Farbe der Flammen und des Leuchtens.", "Colour of the flames and the glow.", "Couleur des flammes et de la lueur." }, { { { "Original", "Original", "D'origine" }, { "", "", "" } }, { { "Rot", "Red", "Rouge" }, { "", "", "" } }, { { "Orange", "Orange", "Orange" }, { "", "", "" } }, { { "Gelb", "Yellow", "Jaune" }, { "", "", "" } }, { { "Grün", "Green", "Vert" }, { "", "", "" } }, { { "Türkis", "Turquoise", "Turquoise" }, { "", "", "" } }, { { "Blau", "Blue", "Bleu" }, { "", "", "" } }, { { "Lila", "Purple", "Violet" }, { "", "", "" } }, { { "Pink", "Pink", "Rose" }, { "", "", "" } }, { { "Weiß", "White", "Blanc" }, { "", "", "" } }, { { "Blau, Bangs orange", "Blue, orange bangs", "Bleu, bangs orange" }, { "", "", "" } }, { { "Regenbogen", "Rainbow", "Arc-en-ciel" }, { "", "", "" } }, { { "Zufall", "Random", "Au hasard" }, { "", "", "" } } } },
        { LUEUR, LISTE, 0, 2, 1, { "Leuchten", "Glow", "Lueur" }, { "Licht am Auspuff bei jeder Flamme.", "Light around the tailpipe with each flame.", "Lumière autour du pot à chaque flamme." }, { { { "Aus", "None", "Aucune" }, { "", "", "" } }, { { "Normal", "Normal", "Normale" }, { "", "", "" } }, { { "Stark", "Strong", "Forte" }, { "", "", "" } } } },
        { VERSATZ, GLISSE, 0, 200, 5, { "Ton und Flamme abstimmen", "Sound and flame sync", "Synchroniser son et flamme" }, { "100 ist gleichzeitig. Kommt der Ton zu früh, nach rechts. Kommt er zu spät, nach links.", "100 is in sync. If the sound comes too early, go right. If too late, go left.", "100 : ensemble. Son trop tôt : à droite. Trop tard : à gauche." }, {  } } }, 5 },
    { { "Effekte", "Effects", "Effets" }, {
        { KAMERA, GLISSE, 0, 100, 5, { "Kamerawackeln", "Camera shake", "Secousse de caméra" }, { "Die Kamera ruckt bei großen Bangs. 0 ist aus.", "The camera jolts on big bangs. 0 is off.", "La caméra tremble aux gros bangs. 0 : non." }, {  } },
        { VIBRA, GLISSE, 0, 100, 5, { "Controller-Vibration", "Controller vibration", "Vibration de la manette" }, { "Der Controller vibriert bei jedem Knall. 0 ist aus.", "The controller rumbles on every pop. 0 is off.", "La manette vibre à chaque coup. 0 : non." }, {  } } }, 5 } };
    return S;
}

// ---------- reglages <-> lignes ----------
inline void Remplir(const reg::Reglages& r, int32_t* v) {
    v[ACTIF] = r.actif && r.etape == 3 && r.automatique; v[QUANTITE] = r.zufall; v[ESSAYER] = v[ORIGINE] = 0; v[SON] = r.son == reg::S_MAISON ? std::clamp(r.style, 1, 5) - 1 : 5; v[HAUTEUR] = (int)std::lround(r.hauteur * 100); v[VOLUME] = r.volume; v[IRREG] = r.irregularite; v[COUPS] = r.coupsMaxi; v[BANG] = r.bang; v[PASSAGE] = r.passage;
    v[REGIME] = (int)std::lround(r.regimeMini * 100); v[ARRET] = r.arret; v[FLAMMES] = r.flammes; v[TAILLE] = (int)std::lround(r.taille * 100); v[PROFIL] = g_profil; v[HOEHE] = r.hoehe; v[FLANG] = r.flang; v[BRENN] = r.brenn; v[FARBE] = r.farbe; v[VERSATZ] = r.versatz + 100; v[KAMERA] = r.kamera; v[VIBRA] = r.vibra; v[EFFET] = r.effet - 1; v[LUEUR] = r.lueur; v[ANTILAG] = r.antilag; v[GRENZE] = r.grenze; v[DAUERF] = r.dauerf; v[RUNTER] = r.runter; v[ROLLEN] = r.rollen; v[ALSTEMPO] = r.alsTempo; v[ALSDAUER] = (int)std::lround(r.alsDauer * 10); v[ALSKLANG] = r.alsKlang; v[BASS] = r.bass; v[SCHAERFE] = r.schaerfe; v[PRASSELN] = r.prasseln; v[HALL] = r.hall; v[CHANCE] = r.chance; v[BANGS] = r.bangs; auto z = [](float x, float f) { return (int)std::lround(x * f); }; v[LAENGE] = z(r.laenge, 100); v[DAUER] = z(r.dauer, 10); v[ABSTAND] = z(r.abstand, 100); v[PAUSE] = z(r.pause, 10);
    v[TOUCHE] = 0; for (int i = 0; i < (int)std::size(TOUCHES); ++i) if (TOUCHES[i].code == r.toucheMenu) v[TOUCHE] = i;
}
struct Changement { char cle[24], valeur[12]; };
inline int Traduire(int id, int v, Changement (&c)[3]) {   // une ligne changee -> une a trois lignes du .ini. Dans le fil de l'interface : aucune allocation
    auto un = [&](int k, const char* cle, const char* f, auto x) { strcpy_s(c[k].cle, cle); sprintf_s(c[k].valeur, f, x); return k + 1; };
    switch (id) {
    case ACTIF: un(0, "actif", "%d", v); return v ? un(un(1, "etape", "%d", 3), "auto", "%d", 1) : 1; case QUANTITE: return un(0, "pops_zufall", "%d", v); case VOLUME: return un(0, "volume", "%d", v); case IRREG: return un(0, "irregularite", "%d", v); case COUPS: return un(0, "pops", "%d", v); case BANG: return un(0, "bang", "%d", v); case PASSAGE: return un(0, "passage", "%d", v); case ARRET: return un(0, "arret", "%d", v);
    case FLAMMES: return un(0, "flammen_haeufigkeit", "%d", v); case EFFET: return un(0, "effet_flammes", "%d", v + 1); case LUEUR: return un(0, "lueur", "%d", v); case HAUTEUR: return un(0, "hauteur", "%.2f", v / 100.0); case REGIME: return un(0, "regime_mini", "%.2f", v / 100.0); case TAILLE: return un(0, "taille_flammes", "%.2f", v / 100.0);
    case ANTILAG: return un(0, "antilag", "%d", v); case ALSTEMPO: return un(0, "antilag_tempo", "%d", v); case ALSDAUER: return un(0, "dauerfeuer_dauer", "%.1f", v / 10.0); case ALSKLANG: return un(0, "antilag_klang", "%d", v);
    case GRENZE: return un(0, "begrenzer_ab", "%d", v); case DAUERF: return un(0, "dauerfeuer", "%d", v); case RUNTER: return un(0, "runterschalten", "%d", v); case ROLLEN: return un(0, "rollen", "%d", v);
    case HOEHE: return un(0, "flammen_hoehe", "%d", v); case FLANG: return un(0, "flammen_laenge", "%d", v); case BRENN: return un(0, "nachbrennen", "%d", v); case FARBE: return un(0, "farbe", "%d", v); case VERSATZ: return un(0, "versatz", "%d", v - 100); case KAMERA: return un(0, "kamera", "%d", v); case VIBRA: return un(0, "vibration", "%d", v);
    case BASS: return un(0, "bass", "%d", v); case SCHAERFE: return un(0, "schaerfe", "%d", v); case PRASSELN: return un(0, "prasseln", "%d", v); case HALL: return un(0, "hall", "%d", v); case CHANCE: return un(0, "chance", "%d", v); case BANGS: return un(0, "bang_haeufigkeit", "%d", v);
    case LAENGE: return un(0, "pop_laenge", "%.2f", v / 100.0); case DAUER: return un(0, "salve_dauer", "%.1f", v / 10.0); case ABSTAND: return un(0, "abstand", "%.2f", v / 100.0); case PAUSE: return un(0, "pause", "%.1f", v / 10.0);
    case SON: un(0, "son", "%s", v == 5 ? "jeu" : "maison"); return v == 5 ? 1 : un(1, "style", "%d", v + 1); case TOUCHE: return un(0, "touche_menu", "%s", TOUCHES[std::clamp(v, 0, (int)std::size(TOUCHES) - 1)].nom); }
    return 0;
}
// La file vers notre fil : lui seul touche au disque.
constexpr int FILE_MAXI = 96; Changement g_file[FILE_MAXI]; int g_fileN = 0; struct { int32_t v; uint32_t dits, pris, faits; } g_attente[NB];   // par ligne : la derniere valeur choisie, et si notre fil l'a deja adoptee
 SRWLOCK g_vFile = SRWLOCK_INIT; volatile LONG g_ecouter = 0; void (*g_lireReglages)(reg::Reglages&) = nullptr;
void Ranger(const Changement* c, int n) {   // verrou tenu. La meme cle deux fois : la derniere valeur gagne
    for (int i = 0; i < n; ++i) { int k = 0; while (k < g_fileN && strcmp(g_file[k].cle, c[i].cle)) ++k; if (k < (int)std::size(g_file)) { g_file[k] = c[i]; if (k == g_fileN) ++g_fileN; } } }
void Ajouter(int id, int v) {
    Changement c[3]; const int n = Traduire(id, v, c); AcquireSRWLockExclusive(&g_vFile); g_attente[id].v = v; ++g_attente[id].dits;
    Ranger(c, n); ReleaseSRWLockExclusive(&g_vFile); }
void Cacher(const reg::Reglages& r) {   // « Retablir » : les reglages sans ligne dans la page y passent aussi
    Changement c[2]; strcpy_s(c[0].cle, "force"); sprintf_s(c[0].valeur, "%.1f", r.force); strcpy_s(c[1].cle, "serre"); sprintf_s(c[1].valeur, "%d", r.serre); AcquireSRWLockExclusive(&g_vFile); Ranger(c, 2); ReleaseSRWLockExclusive(&g_vFile); }
int Prendre(Changement (&c)[FILE_MAXI]) { AcquireSRWLockExclusive(&g_vFile); const int n = g_fileN; memcpy(c, g_file, sizeof(Changement) * n); g_fileN = 0; for (auto& a : g_attente) a.pris = a.dits; ReleaseSRWLockExclusive(&g_vFile); return n; }
void Adopte() { AcquireSRWLockExclusive(&g_vFile); for (auto& a : g_attente) a.faits = a.pris; ReleaseSRWLockExclusive(&g_vFile); }   // les reglages pris sont maintenant ceux de tout le monde

// ---------- ce que le jeu lit chez nous ----------
constexpr uint32_t TXT0 = 0x504F0000, ONGLET = 0x504D0001, LISTE0 = 0x504E0001, MEMBRE0 = 0x504D0100; constexpr int TXT_MAXI = 1024, POOL = 128 * 1024;
#pragma pack(push, 1)
struct DescMembre { uint64_t attributs, z0, decalage; uint32_t nom; uint8_t type, sous; uint16_t drapeaux, ffff; uint8_t z1[10]; };
#pragma pack(pop)
static_assert(sizeof(DescMembre) == 0x2C, "description de membre");
struct Attribut { uint32_t id, vide, v[4]; };
struct Attributs { uint64_t vt; uint32_t n, vide; Attribut a[8]; };
struct Persistante { uint64_t vt, desc; DescMembre d; uint32_t vide; Attributs a; };
struct GroupeListe { uint8_t ctrl[16]; struct { uint32_t valeur, texte; } c[16]; };   // liste de choix du jeu : deux groupes de 16 cases, valeur -> numero de texte
struct alignas(16) ListeJeu { uint64_t vt, z; uint32_t aDefaut, defaut, groupes, nombre; GroupeListe* g; uint64_t vide; GroupeListe gr[2]; };
static_assert(sizeof(GroupeListe) == 0x90 && offsetof(ListeJeu, groupes) == 0x18 && offsetof(ListeJeu, g) == 0x20 && offsetof(ListeJeu, gr) == 0x30, "liste de choix");
struct EntreeTexte { uint64_t vt; const char* t; };
struct alignas(16) Detour { uint8_t relais[16], suite[48]; uint64_t apres; uint64_t vide; };   // relais : le saut du jeu arrive ici, puis va chez nous ; suite : le debut deplace de la fonction, puis son corps
#pragma warning(push)
#pragma warning(disable : 4324)   // du vide pour l'alignement : voulu
struct Bloc { Detour d[E_NOMBRE]; uint8_t texte[96]; uint64_t texteApres; volatile LONG texteN; uint8_t attr[128]; uint64_t vtAttributs[4]; int32_t val[NB], ancien[NB]; Persistante l[SPRACHEN][NB]; ListeJeu liste[SPRACHEN][NB]; EntreeTexte e[TXT_MAXI]; char pool[POOL]; };
#pragma warning(pop)
Bloc* B = nullptr; int g_pris = 0, g_txtN = 0; volatile bool g_pose = false; volatile LONG g_mort = 0;
struct { uint32_t nom, titre[14], aide, aides[16]; } g_num[SPRACHEN][NB]; uint32_t g_titre = 0, g_reiter[SPRACHEN][REITER]; uint8_t* g_eigen = nullptr; ULONGLONG g_eigenBitte = 0;   // numeros de nos textes, par langue ; titre[] : une case par section

constexpr uint32_t V_NOM = 0x98D5348, V_AIDE = 0x98D534C, V_ORDRE = 0x98D53A0, V_GENRE = 0x98D5378, V_MINI = 0x98D4AC0, V_MAXI = 0x98D4AC4, V_PAS = 0x98D4AD0, V_LANGUE = 0x71B8C70, V_PAGE = 0x78AEF40, V_RESERVE = 0x75277B8, V_GESTION = 0x999ABD8, V_DEVANT = 0x74F5BB0;
constexpr uint32_t FRANCAIS = 0xAA176149, VALEUR_CHANGEE = 0x45AEC2BF, APP_PAUSE = 0x01C46AD2, APP_REGLAGES = 0x72417E17, E_LISTE_MENU = 0xD174B801;
template <class R, class... A> R Jeu(int f, A... a) { return ((R(*)(A...))(g_base + APPELS[f].rva))(a...); }
template <class T> T& Var(uint32_t rva) { return *(T*)(g_base + rva); }
int Langue() {   // auto : das Spiel merkt sich seine Sprache als Pruefsumme des Kuerzels
    if (const LONG w = reg::g_sprache) return w - 1; const uint32_t h = Var<uint32_t>(V_LANGUE); static uint32_t gesagt = 0; const int k = h == jeu::Joaat("de") ? 0 : h == FRANCAIS ? 2 : 1; if (h != gesagt) { gesagt = h; Noter("menu : Sprache des Spiels %08X, Menue %s", h, k == 0 ? "deutsch" : k == 2 ? "franzoesisch" : "englisch"); } return k; }
static_assert(jeu::Joaat("fr") == FRANCAIS, "Sprachkuerzel");

uint32_t Texte(const char* s) {   // meme contenu, meme numero. Notre fil seulement, avant que le jeu ne voie quoi que ce soit
    for (int i = 0; i < g_txtN; ++i) if (!strcmp(B->e[i].t, s)) return TXT0 + i; const int l = (int)strlen(s) + 1; if (g_txtN >= TXT_MAXI || g_pris + l > POOL) return 0;
    char* d = B->pool + g_pris; memcpy(d, s, l); g_pris += l; B->e[g_txtN] = { g_base + 0x6501A20, d }; return TXT0 + g_txtN++; }
void Fabriquer() {   // tout est pret d'avance, dans les deux langues : pendant le jeu, plus rien n'est alloue
    static const uint8_t oui[34] = { 0x44,0x8B,0x41,0x08, 0x48,0x8D,0x41,0x10, 0x45,0x85,0xC0, 0x74,0x12, 0x39,0x10, 0x74,0x09, 0x48,0x83,0xC0,0x18, 0x41,0xFF,0xC8, 0xEB,0xEE, 0x48,0x83,0xC0,0x08, 0xC3, 0x31,0xC0, 0xC3 };   // rcx = nos attributs, edx = numero : son adresse, ou 0
    static const uint8_t vrai[4] = { 0xB0,0x01,0x90,0x90 }; memcpy(B->attr, oui, sizeof oui); memcpy(B->attr + 26, vrai, 4); memcpy(B->attr + 0x40, oui, sizeof oui);   // la premiere dit seulement s'il existe
    B->vtAttributs[0] = (uint64_t)B->attr; B->vtAttributs[1] = (uint64_t)(B->attr + 0x40); B->vtAttributs[2] = g_base + APPELS[A_ATTRIBUT].rva; g_titre = Texte("Pops & Bangs"); for (int k = 0; k < SPRACHEN; ++k) for (int t = 0; t < REITER; ++t) g_reiter[k][t] = Texte(REITER_N[t][k]);
    for (int k = 0; k < SPRACHEN; ++k) { int s = 0; for (const SectionDef& sec : Contenu()) { int ordre = (int)sec.lignes.size(); g_num[k][0].titre[s++] = Texte(sec.n[k]); for (const LigneDef& u : sec.lignes) {
        auto& n = g_num[k][u.id]; const std::string aide = u.hilfe[k]; n.nom = Texte(u.n[k]); n.aide = Texte(aide.c_str());
        for (size_t i = 0; i < u.choix.size(); ++i) { const Choix& c = u.choix[i]; const char* a = c.hilfe[k]; n.aides[i] = *a ? Texte((aide + "~n~~n~~b~" + c.n[k] + ":" + "~b~ " + a).c_str()) : n.aide; }   // comme le jeu : la description, puis le choix en gras
        if (u.sorte == LISTE) { ListeJeu& l = B->liste[k][u.id]; int nb[2] = {}; l.vt = g_base + 0x61AE530; l.groupes = 2; l.nombre = (uint32_t)u.choix.size(); l.g = l.gr; for (auto& g : l.gr) memset(g.ctrl, 0x80, 16);
            for (uint32_t i = 0; i < l.nombre; ++i) { uint32_t h = i; h ^= h >> 16; h *= 0x85EBCA6B; h ^= h >> 13; h *= 0xC2B2AE35; h ^= h >> 16; const int q = (h >> 7) & 1, c = nb[q]++; l.gr[q].ctrl[c] = h & 0x7F; l.gr[q].c[c] = { i, Texte(u.choix[i].n[k]) }; } }   // le melange du jeu (22EAF80)
        Persistante& p = B->l[k][u.id]; p.vt = g_base + 0x659E6C0; p.desc = (uint64_t)&p.d; p.d.attributs = (uint64_t)&p.a; p.d.nom = MEMBRE0 + u.id; p.d.type = u.sorte == INTER ? 0 : 6; p.d.drapeaux = 5; p.d.ffff = 0xFFFF;   // drapeau 4 : jamais « retablir par defaut »
        p.a.vt = (uint64_t)B->vtAttributs; auto at = [&](uint32_t rva, uint32_t a, uint32_t b = 0) { Attribut& x = p.a.a[p.a.n++]; x.id = Var<uint32_t>(rva); x.v[0] = a; x.v[1] = b; };
        at(V_NOM, n.nom); at(V_AIDE, n.aide); at(V_ORDRE, (uint32_t)ordre--); if (u.sorte != INTER) { at(V_GENRE, u.sorte == GLISSE ? 1 : 2, u.sorte == GLISSE ? 0 : LISTE0 + k * 64 + u.id); at(V_MINI, (uint32_t)u.mini); at(V_MAXI, (uint32_t)u.maxi); if (u.pas > 1) at(V_PAS, (uint32_t)u.pas); } } } }
}
const LigneDef* Def(int id) { for (auto& s : Contenu()) for (auto& u : s.lignes) if (u.id == id) return &u; return nullptr; }
uint32_t Aide(int k, const LigneDef& u, int v) { const int i = v - u.mini; return u.choix.empty() || i < 0 || i >= (int)u.choix.size() ? g_num[k][u.id].aide : g_num[k][u.id].aides[i]; }

volatile LONG g_ordre = 0;   // 1 Menuetaste, 2 alles oeffnen, 3 wartet, bis die alte Seite zu ist
// ---------- dans le jeu (fil de l'interface) ----------
void Faute(const char* ou) { if (InterlockedIncrement(&g_mort) == 1) Noter("menu : ERREUR %s : l'onglet ne fait plus rien jusqu'au prochain lancement, le .ini et les petarades continuent", ou); }
typedef uint64_t (*Suite)(void*, void*, void*, void*); Suite Vers(int i) { return (Suite)B->d[i].apres; }

void LignesBrut(uint8_t* rangees) {   // le jeu range sections et lignes par numero decroissant
    const uint32_t reiter = *(uint32_t*)(rangees + 0x22C) - ONGLET; if (reiter >= (uint32_t)REITER) return; const bool eigen = rangees - 0x1008 == g_eigen; uint8_t* r = Var<uint8_t*>(V_RESERVE); int frei = r ? (int)*(uint32_t*)(r + 0x0C) - (int)*(uint32_t*)(r + 0x10) - 4 : 0; if (frei < 24) { static bool dit = false; if (!dit) Noter("menu : nur Platz fuer %d von %d Zeilen", frei, 24); dit = true; } if (frei < 3) { Noter("menu : plus de place pour nos lignes"); return; }   // la reserve de lignes du jeu : vide, il s'arrete net
    bool la[NB]; int32_t voulu[NB]; AcquireSRWLockShared(&g_vFile); for (int i = 0; i < NB; ++i) { la[i] = g_attente[i].dits != g_attente[i].faits; voulu[i] = g_attente[i].v; } ReleaseSRWLockShared(&g_vFile);   // AVANT les reglages : ce que notre fil n'a pas encore pris (disque lent)
    reg::Reglages g; g_lireReglages(g); Remplir(g, B->val); for (int i = 0; i < NB; ++i) if (la[i]) B->val[i] = voulu[i]; const int k = Langue(); int ns = (int)Contenu().size(), s = 0;
    for (const SectionDef& d : Contenu()) { if (frei <= 0) break; if (d.reiter != (int)reiter) { ++s; --ns; continue; } uint32_t cle[2] = { g_num[k][0].titre[s++], (uint32_t)ns-- }; uint32_t* sec = Jeu<uint32_t*>(A_SECTION, (void*)rangees, (void*)cle); if (!sec) continue;
        for (const LigneDef& u : d.lignes) { if (u.id == OEFFNEN && eigen) continue; if (frei-- <= 0) break; int32_t& v = B->val[u.id]; v = std::clamp(v, u.mini, u.maxi); B->ancien[u.id] = v; Persistante& p = B->l[k][u.id]; p.a.a[1].v[0] = Aide(k, u, v);   // le jeu ne borne pas ce qu'il lit
            uint64_t ref[3] = { (uint64_t)&p, 0, (uint64_t)&v }; uint8_t* l = Jeu<uint8_t*>(A_LIGNE, (void*)ref); if (!l) { Noter("menu : ligne %d refusee", u.id); continue; }
            (*(void(***)(void*))l)[7](l); (*(void(***)(void*))l)[8](l);   // comme le jeu : lire la valeur, puis l'etat
            if (sec[1] == sec[0]) Jeu<void>(A_AGRANDIR, (void*)sec, sec[1] + (sec[1] >= 2 ? sec[1] / 2 : 1)); (*(uint8_t***)(sec + 2))[sec[1]++] = l; } }
}
bool LignesProtege(uint8_t* r) { __try { LignesBrut(r); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; } }
uint64_t NosLignes(void* r, void* n, void* c, void* d) { if (!g_mort && !LignesProtege((uint8_t*)r)) Faute("pendant les lignes"); return Vers(E_LIGNES)(r, n, c, d); }

// Un autre mod peut remplir cette page avec SES onglets, sans passer par le jeu (VISE le fait pour les pages de ses mods) : la, le notre n'a rien a faire. Le jeu pose toujours 1B243ADF en premier.
// page + EF4h nombre d'onglets, + EF8h tableau d'adresses ; onglet + 30h son numero
constexpr uint32_t PREMIER_DU_JEU = 0x1B243ADF;
bool PageDuJeu(uint8_t* page) { const uint32_t n = *(uint32_t*)(page + 0xEF4); uint8_t** t = *(uint8_t***)(page + 0xEF8); if (!t || !n || n > 64) return false; bool jeu = false; for (uint32_t i = 0; i < n; ++i) { if (!t[i]) return false; const uint32_t id = *(uint32_t*)(t[i] + 0x30); if (id - ONGLET < (uint32_t)REITER) return false; jeu |= id == PREMIER_DU_JEU; } return jeu; }
// Eigene Seite (Menuetaste) : die Reiter des Spiels raus, unsere sechs hinein.
void ReiterBauen(uint8_t* page, bool eigen) {
    if (eigen) Jeu<void>(A_LEEREN, (void*)(page + 0xED8));   // nur die Reiter raus. Verknuepft hat das Spiel seine Umschaltung (Q / E, LB / RB) gerade eben selbst : ein zweites Mal bliebe beim Schliessen eine haengen
    const int k = Langue(); for (int t = 0; t < (eigen ? REITER : 1); ++t) { uint32_t id = ONGLET + t; const uint32_t n = t ? g_reiter[k][t] : g_titre; Jeu<void>(A_ONGLET, (void*)page, (void*)&id, n, n, 0xE4DF46D5u); } }
int OngletBrut(uint8_t* page) { const bool eigen = g_eigenBitte && GetTickCount64() - g_eigenBitte < 5000; g_eigenBitte = 0; g_eigen = nullptr; if (!PageDuJeu(page)) return 2; ReiterBauen(page, eigen); if (eigen) g_eigen = page; return eigen ? 3 : 1; }
int OngletProtege(void* page) { __try { return OngletBrut((uint8_t*)page); } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; } }
uint64_t NosOnglets(void* page, void* b, void* c, void* d) { const uint64_t r = Vers(E_ONGLETS)(page, b, c, d); if (!g_mort) { const int q = OngletProtege(page); static int dits[4] = {}; if (!q) Faute("pendant l'onglet"); else if (dits[q] < 3) { ++dits[q]; Noter(q == 3 ? "menu : eigene Seite mit allen Reitern" : q == 1 ? "menu : onglet ajoute aux Parametres" : "menu : page d'un autre mod, pas d'onglet chez lui"); } } return r; }

uint64_t NosListes(void* n, void* b, void* c, void* d) { const uint32_t i = (uint32_t)(uint64_t)n - LISTE0; if (i < 64 * SPRACHEN && (i & 63) < NB) { ListeJeu& l = B->liste[i >> 6][i & 63]; if (l.vt) return (uint64_t)&l; } return Vers(E_LISTES)(n, b, c, d); }

void Arrondir(const LigneDef& u) {   // une glissiere va de pas en pas, meme partie d'entre deux
    int32_t& v = B->val[u.id]; const int a = B->ancien[u.id], p = u.pas, m = u.mini; if (p > 1 && (v - m) % p) { if (abs(v - a) > p) v = m + (v - m + p / 2) / p * p; else v = v > a ? m + ((a - m) / p + 1) * p : m + ((a - m + p - 1) / p - 1) * p; } v = std::clamp(v, u.mini, u.maxi); B->ancien[u.id] = v; }
// page + 1224h nombre de sections, +1228h sections de 20h { place, nombre, lignes**, ... +18h visible } ; ligne : +20h aide, +38h etat (2 cachee), +50h adresse de sa valeur ; page + 1B70h ligne du curseur ; +1320h l'aide affichee
void Redessiner(uint8_t* page, int id, bool curseur) {
    const uint32_t ns = *(uint32_t*)(page + 0x1224); uint8_t* sec = *(uint8_t**)(page + 0x1228); if (!sec || ns > 32) return; uint32_t rang = 0; uint8_t* l = nullptr;
    for (uint32_t i = 0; i < ns && !l; ++i) { uint8_t* s = sec + 0x20 * i; const uint32_t n = *(uint32_t*)(s + 4); uint8_t** t = *(uint8_t***)(s + 8); if (!t || n > 80) continue; for (uint32_t k = 0; k < n && !l; ++k) if (t[k]) { if (*(int32_t**)(t[k] + 0x50) == &B->val[id]) l = t[k]; else if (s[0x18] == 1 && t[k][0x38] != 2) ++rang; } }
    if (!l) return; const LigneDef* u = Def(id); (*(void(***)(void*))l)[7](l); (*(void(***)(void*))l)[8](l); const uint32_t h = Aide(Langue(), *u, B->val[id]);
    if (*(uint32_t*)(l + 0x20) != h) { *(uint32_t*)(l + 0x20) = h; if (curseur) Jeu<void>(A_AIDE, (void*)(page + 0x1320), h); }
    uint32_t& cur = *(uint32_t*)(page + 0x1B70); const uint32_t garde = cur; cur = rang; __try { Jeu<void>(A_REDESSINER, (void*)page); } __finally { cur = garde; }   // le jeu ne sait redessiner que la ligne du curseur : on lui montre l'autre un instant
}
int g_dedans = 0;
int AvantBrut(uint8_t* app, uint8_t* ev) {   // rend la ligne changee, -1 si ce n'est pas a nous
    if (g_dedans) return -1; if (app + 0x80 != Var<uint8_t*>(V_PAGE)) return -1; uint32_t genre = 0; (*(void(***)(void*, uint32_t*))ev)[1](ev, &genre); if (genre != VALEUR_CHANGEE) return -1;
    const uint64_t a = *(uint64_t*)(ev + 0x10), v0 = (uint64_t)B->val; if (a < v0 || a >= v0 + sizeof B->val) return -1; const int id = (int)((a - v0) / 4); const LigneDef* u = Def(id); if (!u) return -1; Arrondir(*u);
    if (id == ESSAYER) { InterlockedExchange(&g_ecouter, 1); } else if (id != ORIGINE && id != PROFIL && id != OEFFNEN) Ajouter(id, B->val[id]); return id; }
void ApresBrut(uint8_t* page, int id) {
    if (Var<uint8_t*>(V_PAGE) != page || *(uint32_t*)(page + 0x1008 + 0x22C) - ONGLET >= (uint32_t)REITER) return;   // la page s'est fermee entre-temps
    if (id == PROFIL) { g_profil = B->val[PROFIL]; if (g_profil) for (auto& p : PROFILE) { B->val[p.id] = B->ancien[p.id] = p.v[g_profil - 1]; Ajouter(p.id, B->val[p.id]); Redessiner(page, p.id, false); } }
    else if (g_profil && id != ESSAYER && id != TOUCHE && id != OEFFNEN) { g_profil = 0; B->val[PROFIL] = B->ancien[PROFIL] = 0; Redessiner(page, PROFIL, false); }   // selbst geaendert : eigenes Profil
    if (id == ORIGINE) { const reg::Reglages m = reg::Analyser(reg::MODELE, nullptr); Remplir(m, B->val); Cacher(m); for (int i = 0; i < NB; ++i) { B->ancien[i] = B->val[i]; if (i != ORIGINE && i != ESSAYER && i != PROFIL && i != OEFFNEN) { Ajouter(i, B->val[i]); Redessiner(page, i, false); } } Noter("menu : reglages d'origine"); }
    if (id == OEFFNEN) { B->val[id] = B->ancien[id] = 0; g_ordre = 2; } if (id == ESSAYER) B->val[id] = B->ancien[id] = 0; Redessiner(page, id, true); }   // un bouton : il revient tout seul a « non »
int AvantProtege(uint8_t* app, uint8_t* ev) { __try { return AvantBrut(app, ev); } __except (EXCEPTION_EXECUTE_HANDLER) { return -2; } }
bool ApresProtege(uint8_t* page, int id) { __try { ApresBrut(page, id); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; } }
uint64_t NosEvenements(void* app, void* ev, void* c, void* d) {   // notre valeur d'abord ; le jeu ensuite, qui met la ligne a jour
    const int id = g_mort || !app || !ev ? -1 : AvantProtege((uint8_t*)app, (uint8_t*)ev); if (id == -2) Faute("pendant un reglage"); const uint64_t r = Vers(E_EVENEMENTS)(app, ev, c, d);
    if (id >= 0) { ++g_dedans; if (!ApresProtege((uint8_t*)app + 0x80, id)) Faute("pendant une relecture"); --g_dedans; } return r; }

// ---------- la touche ----------
struct Params { uint32_t op, onglet, p8, ligne, p10, suivi, entree; }; static_assert(sizeof(Params) == 0x1C, "parametres de lancement");
volatile LONG g_dansImage = 0; ULONGLONG g_depuis = 0, g_lanceT = 0;
void Basculer() { if (g_pose && !g_mort) InterlockedExchange(&g_ordre, 1); }
uint8_t* App(uint32_t h) { uint8_t* m = Var<uint8_t*>(V_GESTION); if (!m) return nullptr; uint8_t* t = *(uint8_t**)(m + 0x20); const int n = *(uint16_t*)(m + 0x28); if (!t || n > 200) return nullptr; for (int i = 0; i < n; ++i) if (*(uint32_t*)(t + 16 * i) == h) { uint8_t* a = *(uint8_t**)(t + 16 * i + 8); return a ? a + 0x18 : nullptr; } return nullptr; }
uint32_t Devant() { uint8_t* p = Var<uint8_t*>(V_DEVANT); return p ? *(uint32_t*)(p + 8) : 0; }
void Lancer(uint32_t contexte) { Params p = {}; p.op = 1; p.onglet = g_titre; p.entree = E_LISTE_MENU; Jeu<int>(A_LANCER, (void*)Var<uint8_t*>(V_GESTION), APP_REGLAGES, contexte, (void*)&p); }   // le jeu met la demande en file
void ImageBrut() {
    uint8_t *sp = App(APP_PAUSE), *sr = App(APP_REGLAGES); if (!sp || !sr) { g_ordre = 0; return; } const uint32_t devant = Devant(); const ULONGLONG t = GetTickCount64(); if (!g_depuis) g_depuis = t; bool fini = true;
    if (devant == APP_REGLAGES) { uint8_t* page = Var<uint8_t*>(V_PAGE); if (g_ordre == 3) fini = false; else if (page && *(uint32_t*)(page + 0x1008 + 0x22C) - ONGLET < (uint32_t)REITER) { g_lanceT = 0; if (g_ordre == 2) { g_ordre = 3; fini = false; } Jeu<int>(A_FERMER, (void*)Var<uint8_t*>(V_GESTION), APP_REGLAGES, 0, 0); } }   // une autre page de reglages : on la laisse
    else if (g_lanceT && t - g_lanceT < 1000) ;   // deja demandee : la page met un instant a s'ouvrir
    else if (devant == APP_PAUSE && sp[0x22] == 2) { g_eigenBitte = t; Lancer(APP_PAUSE); g_lanceT = t; }   // par-dessus le menu pause : Retour y ramene
    else { Params z = {}; if (!devant && !jeu::EnPause() && (Jeu<int>(A_ACCEPTE, (void*)sp, (void*)&z) & 0xFF)) { g_eigenBitte = t; Lancer(0); g_lanceT = t; } else fini = false; }   // mort, telephone, chargement : le jeu dit non
    if (!fini && t - g_depuis > (g_ordre == 3 ? 2000u : 300u)) { fini = true; Noter("menu : pas possible maintenant (devant %08X, pause %d)", devant, jeu::EnPause() ? 1 : 0); }
    if (fini) { g_ordre = 0; g_depuis = 0; } }
bool ImageProtege() { __try { ImageBrut(); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; } }
uint64_t NotreImage(void* a, void* b, void* c, void* d) { if (g_ordre && !g_mort && !InterlockedCompareExchange(&g_dansImage, 1, 0)) { if (!ImageProtege()) { g_ordre = 0; Faute("pendant l'ouverture"); } InterlockedExchange(&g_dansImage, 0); } return Vers(E_IMAGE)(a, b, c, d); }

// ---------- poser les six detours, ou aucun ----------
// Un saut deja la n'est accepte que s'il est sur : E9 au tout debut, suite intacte (90 ou CC pour l'instruction coupee), et a chaque etape du code executable hors du jeu.
bool Executable(uint64_t a) { MEMORY_BASIC_INFORMATION m; return a && VirtualQuery((void*)a, &m, sizeof m) && m.State == MEM_COMMIT && !(m.Protect & PAGE_GUARD) && (m.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)); }
bool DansImage(uint64_t a) { return a >= g_base && a < g_base + jeu::g_taille; }
uint64_t Saut(const uint8_t* v, uint64_t ici) { uint64_t c = 0; int32_t d; if (v[0] == 0xE9) { memcpy(&d, v + 1, 4); return ici + 5 + (int64_t)d; } if (v[0] == 0xFF && v[1] == 0x25) { memcpy(&d, v + 2, 4); return Copier(&c, (void*)(ici + 6 + (int64_t)d), 8) ? c : 1; } return 0; }
const char* Juger(uint32_t rva, const uint8_t* o, int coupe, uint64_t& vers) {   // rend "" si c'est bon ; vers = 0 : octets d'origine, sinon la ou va l'autre mod
    uint8_t v[16]; vers = 0; if (!Copier(v, (void*)(g_base + rva), 16)) return "illisible"; if (!memcmp(v, o, 16)) return ""; if (v[0] != 0xE9) return "changee autrement que par un saut";
    int k = 5; while (k < coupe && (v[k] == 0x90 || v[k] == 0xCC) && v[k] != o[k]) ++k; if (memcmp(v + k, o + k, 16 - k)) return "un saut, mais la suite n'est pas intacte";
    uint64_t c = Saut(v, g_base + rva); vers = c; for (int n = 0; n < 4; ++n) { if (DansImage(c)) return "un saut qui revient dans le jeu"; if (!Executable(c)) return "un saut vers autre chose que du code"; uint8_t w[8]; if (!Copier(w, (void*)c, 8)) return ""; const uint64_t s = Saut(w, c); if (!s) return ""; c = s; } return "trop de sauts a la suite"; }
const char* JugerEntree(int i, uint64_t& vers) { return Juger(ENTREES[i].rva, ENTREES[i].octets, ENTREES[i].coupe, vers); }
void SautLong(uint8_t* p, uint64_t ou) { static const uint8_t j[6] = { 0xFF, 0x25 }; memcpy(p, j, 6); memcpy(p + 6, &ou, 8); }
void Relayer(int i, void* chez, uint64_t vers) {
    Detour& d = B->d[i]; const EntreeMenu& e = ENTREES[i]; const uint64_t ici = g_base + e.rva; memset(d.relais, 0xCC, sizeof d.relais + sizeof d.suite); SautLong(d.relais, (uint64_t)chez); if (vers) { d.apres = vers; return; }   // un autre mod est deja la : il passe apres nous, son propre retour marche toujours
    memcpy(d.suite, e.octets, e.coupe); if (e.rip) { int32_t x; memcpy(&x, d.suite + e.rip, 4); x = (int32_t)((int64_t)(ici + e.rip + 4 + x) - (int64_t)(d.suite + e.rip + 4)); memcpy(d.suite + e.rip, &x, 4); } SautLong(d.suite + e.coupe, ici + e.coupe); d.apres = (uint64_t)d.suite; }
void TexteCode() {   // la recherche de texte est appelee des milliers de fois : un petit code qui ne change que eax, et laisse passer tout ce qui n'est pas a nous
    uint8_t c[] = { 0x8B,0xC2, 0x2D,0,0,0,0, 0x3B,0x05,0,0,0,0, 0x72,0x06, 0xFF,0x25,0,0,0,0,                                        // mov eax,edx ; sub eax,TXT0 ; cmp eax,[n] ; jb +6 ; jmp [suite]
        0x48,0xC1,0xE0,0x04, 0x49,0xBA,0,0,0,0,0,0,0,0, 0x4C,0x01,0xD0, 0x49,0xBA,0,0,0,0,0,0,0,0,                                      // shl rax,4 ; mov r10,entrees ; add rax,r10 ; mov r10,« toutes les tables »
        0x48,0x85,0xC9, 0x74,0x03, 0x4C,0x89,0x11, 0x4D,0x85,0xC9, 0x74,0x03, 0x4D,0x89,0x11, 0xC3 };                                    // si rcx : [rcx] = r10 ; si r9 : [r9] = r10 ; ret
    const uint32_t t0 = TXT0; const uint64_t e0 = (uint64_t)B->e, tt = 0xFFFFFFFEA5B67FD4ull; auto rel = [&](int p, const volatile void* q) { const int32_t d = (int32_t)((const volatile uint8_t*)q - (B->texte + p + 4)); memcpy(c + p, &d, 4); };
    memcpy(c + 3, &t0, 4); rel(9, &B->texteN); rel(17, &B->texteApres); memcpy(c + 27, &e0, 8); memcpy(c + 40, &tt, 8); memcpy(B->texte, c, sizeof c); }

bool Ecrire(const uint64_t (&avant)[E_NOMBRE], const uint64_t (&apres)[E_NOMBRE], const char*& raison) {   // tous les fils arretes un instant : personne n'est au milieu de ces 5 octets, et le jeu voit les six d'un coup
    static HANDLE f[2048]; int n = 0; DWORD a[E_NOMBRE], x; int ouverts = 0; raison = "";
    for (; ouverts < E_NOMBRE; ++ouverts) if (!VirtualProtect((void*)(g_base + ENTREES[ouverts].rva), 8, PAGE_EXECUTE_READWRITE, &a[ouverts])) { raison = "page refusee par Windows"; break; }
    const DWORD moi = GetCurrentThreadId(), pid = GetCurrentProcessId(); const HANDLE s = ouverts == E_NOMBRE ? CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0) : INVALID_HANDLE_VALUE; bool dedans = false, plein = false; int faits = 0;
    if (s != INVALID_HANDLE_VALUE) {
        THREADENTRY32 e{ sizeof e }; for (BOOL ok = Thread32First(s, &e); ok; ok = Thread32Next(s, &e)) { if (e.th32OwnerProcessID != pid || e.th32ThreadID == moi) continue; if (n >= 2048) { plein = true; break; } if (const HANDLE h = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, e.th32ThreadID)) f[n++] = h; } CloseHandle(s);
        int geles = 0; for (int i = 0; i < n; ++i) if (SuspendThread(f[i]) != (DWORD)-1) f[geles++] = f[i]; else CloseHandle(f[i]); n = geles;   // d'ici au degel : aucune allocation, aucun verrou
        for (int i = 0; i < n && !dedans; ++i) { CONTEXT c; c.ContextFlags = CONTEXT_CONTROL; if (!GetThreadContext(f[i], &c)) { dedans = true; break; } for (auto& q : ENTREES) if (c.Rip > g_base + q.rva && c.Rip < g_base + q.rva + 5) dedans = true; }
        if (!dedans && !plein) { for (; faits < E_NOMBRE; ++faits) if ((uint64_t)InterlockedCompareExchange64((volatile LONG64*)(g_base + ENTREES[faits].rva), (LONG64)apres[faits], (LONG64)avant[faits]) != avant[faits]) break;
            if (faits < E_NOMBRE) for (int i = 0; i < faits; ++i) InterlockedCompareExchange64((volatile LONG64*)(g_base + ENTREES[i].rva), (LONG64)avant[i], (LONG64)apres[i]);
            for (auto& q : ENTREES) FlushInstructionCache(GetCurrentProcess(), (void*)(g_base + q.rva), 8); }
        for (int i = 0; i < n; ++i) { ResumeThread(f[i]); CloseHandle(f[i]); } }
    for (int i = 0; i < ouverts; ++i) VirtualProtect((void*)(g_base + ENTREES[i].rva), 8, a[i], &x);
    if (faits == E_NOMBRE) return true; if (!*raison) raison = plein ? "trop de fils" : dedans ? "un fil etait au milieu" : "un autre mod ecrivait au meme moment"; return false; }

bool Installer(void (*lire)(reg::Reglages&)) {   // notre fil. Faux : rien n'est pose, l'onglet n'existe pas
    if (g_pose) return true; g_lireReglages = lire; bool ok = true; uint64_t vers[E_NOMBRE] = {};
    for (int i = 0; i < E_NOMBRE; ++i) { const char* q = JugerEntree(i, vers[i]); if (*q) { ok = false; Noter("menu : %X (%s) : %s", ENTREES[i].rva, ENTREES[i].nom, q); } else if (vers[i]) Noter("menu : %X (%s) passe deja par un autre mod, garde", ENTREES[i].rva, ENTREES[i].nom); }
    for (auto& f : APPELS) { uint64_t ou = 0; const char* q = Juger(f.rva, f.octets, 12, ou); if (*q) { ok = false; Noter("menu : %X (%s) : %s", f.rva, f.nom, q); } }   // les fonctions que nous appelons : memes regles
    static const uint32_t CASES[][2] = { { 0x659E6C0, 0x4064790 }, { 0x659E6E8, 0x137810 }, { 0x61AE530, 0x22EBCC0 }, { 0x61AE548, 0x22EAF80 }, { 0x6501A28, 0x3756770 } };
    for (auto& c : CASES) { uint64_t v = 0; if (!Copier(&v, (void*)(g_base + c[0]), 8) || v != g_base + c[1]) { ok = false; Noter("menu : la table %X est differente", c[0]); } }
    uint32_t at[7] = {}; const uint32_t ou[7] = { V_NOM, V_AIDE, V_ORDRE, V_GENRE, V_MINI, V_MAXI, V_PAS }; for (int i = 0; i < 7; ++i) { if (!Copier(&at[i], (void*)(g_base + ou[i]), 4)) ok = false; for (int k = 0; k < i; ++k) if (at[i] == at[k]) { if (ok) Noter("menu : les reglages du jeu ne sont pas prets"); ok = false; } }
    if (!ok) return false;
    if (!B) { B = (Bloc*)jeu::AllouerPresDe(g_base, sizeof(Bloc)); if (!B) { Noter("menu : pas de memoire libre pres du jeu"); return false; } Fabriquer(); TexteCode(); }
    static void* const CHEZ[E_NOMBRE] = { nullptr, (void*)NosOnglets, (void*)NosLignes, (void*)NosEvenements, (void*)NosListes, (void*)NotreImage }; uint64_t avant[E_NOMBRE], apres[E_NOMBRE];
    const char* raison = ""; for (int essai = 0; essai < 20; ++essai) { ok = true;
        for (int i = 0; i < E_NOMBRE && ok; ++i) { ok = !*JugerEntree(i, vers[i]) && Copier(&avant[i], (void*)(g_base + ENTREES[i].rva), 8); if (!ok) break; Relayer(i, i == E_TEXTES ? (void*)B->texte : CHEZ[i], vers[i]); const int64_t d = (int64_t)B->d[i].relais - (int64_t)(g_base + ENTREES[i].rva + 5); if (d != (int32_t)d) ok = false; const int32_t e = (int32_t)d; apres[i] = avant[i]; ((uint8_t*)&apres[i])[0] = 0xE9; memcpy((uint8_t*)&apres[i] + 1, &e, 4); }
        if (!ok) { raison = "un autre mod vient de changer un de ces endroits"; break; } B->texteApres = B->d[E_TEXTES].apres; B->texteN = g_txtN; FlushInstructionCache(GetCurrentProcess(), B, sizeof(Bloc)); g_pose = Ecrire(avant, apres, raison); if (g_pose) return true; Sleep(5); }
    Noter("menu : %s", raison); return false;
}
}   // namespace menu
