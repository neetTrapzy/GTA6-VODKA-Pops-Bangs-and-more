// reglages.h : PopsBangs.ini. Lu par notre fil seulement, relu quand le fichier change.
#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <algorithm>

namespace reg {

enum Son { S_JEU, S_MAISON, S_MELANGE, S_BANQUE };
enum Essai { E_RIEN, E_FLAMME200, E_FLAMME400, E_SON_JEU, E_BANQUE1, E_BANQUE2, E_MAISON1, E_MAISON2, E_MAISON3, E_MAISON4, E_SALVE_LACHER, E_SALVE_RAPPORT, E_EFFET1, E_EFFET2, E_EFFET3, E_EFFET4, E_EFFET5, NB_E };
const char* const ESSAI_TXT[NB_E] = { "", "flamme200", "flamme400", "son_jeu", "son_banque1", "son_banque2", "son_maison1", "son_maison2", "son_maison3", "son_maison4", "salve_lacher", "salve_rapport", "flamme1", "flamme2", "flamme3", "flamme4", "flamme5" };
const char* const SON_TXT[4] = { "jeu", "maison", "melange", "banque" };

struct Reglages {   // ces valeurs servent si une ligne manque ou est illisible : le strict minimum
    bool menu = true, actif = true, automatique = true, bang = true, passage = true, arret = false, journal = true, serre = false;
    int etape = 3, son = S_MAISON, style = 1, volume = 70, flammes = 100, touche = 0, effet = 1, lueur = 0, coupsMaxi = 6, irregularite = 2, toucheMenu = VK_F3; int sprache = 0, zufall = 20, hoehe = 10, flang = 30, brenn = 60, farbe = 0, versatz = 0, kamera = 0, vibra = 0; int antilag = 0, grenze = 93, dauerf = 0, runter = 1, rollen = 25, alsTempo = 14, alsKlang = 0; float alsDauer = 5; int bass = 50, schaerfe = 50, prasseln = 25, hall = 20, chance = 100, bangs = 30; float laenge = 1, dauer = 2, abstand = 1, pause = 0.7f;
    float frequence = 1, force = 1, regimeMini = 0.55f, taille = 1, hauteur = 1;   // un ancien .ini, sans les lignes de la 1.2 : tout se passe comme en 1.1. Seuls le rythme irregulier et le menu viennent d'eux-memes. etape absente : 3, tout marche ; etape illisible : 1
    long essai = -1; int genre = E_RIEN; bool essaiInconnu = false; char toucheTxt[8] = "";   // essai -1 : ligne vide
};

const char MODELE[] =
"\xEF\xBB\xBF"
"; PopsBangs für Vodka Continued / Tequila : Auspuffknallen und Flammen.\r\n"
"; AM EINFACHSTEN: im Spiel F3 drücken. Oder Pause, Einstellungen, Tab \"Pops & Bangs\". Alles wird dort eingestellt und hier gespeichert.\r\n"
"; Du kannst diese Datei auch bei laufendem Spiel ändern: speichern, nach unter einer Sekunde gilt es.\r\n"
"; Zeilen mit ; sind Kommentare. Löschst du die Datei, wird sie neu angelegt.\r\n"
"\r\n"
"; 1 = Mod an, 0 = keine Pops (das Menü bleibt)\r\n"
"actif=1\r\n"
"; Sprache des Menüs: auto = wie das Spiel, sonst de, en oder fr\r\n"
"sprache=auto\r\n"
"\r\n"
"; ---------- Klang ----------\r\n"
"; maison = echte Aufnahmen im Mod, jeu = Fehlzündung des Spiels, melange = beides, banque = anderes Spielgeräusch (die letzten drei sind experimentell)\r\n"
"son=maison\r\n"
"; Echte Aufnahmen: 1 Audi R8, 2 V10 tief, 3 VW Crackle, 4 Rallye, 5 Brutal (mehrere Aufnahmen übereinander)\r\n"
"style=5\r\n"
"; Lautstärke 0 bis 100\r\n"
"volume=70\r\n"
"; Zusätzliche Kraft: 0.2 schwach, 1 normal, 2 stark\r\n"
"force=1.0\r\n"
"; Tonhöhe: 0.5 viel tiefer, 1 normal, 1.5 höher\r\n"
"hauteur=1.00\r\n"
"; Bass 0 bis 100\r\n"
"bass=50\r\n"
"; Schärfe 0 (dumpf, weich) bis 100 (hell, hart), 50 = wie aufgenommen\r\n"
"schaerfe=50\r\n"
"; Knistern hinter jedem Pop, 0 bis 100\r\n"
"prasseln=25\r\n"
"; Nachhall der Umgebung, 0 bis 100\r\n"
"hall=20\r\n"
"; Länge eines einzelnen Pops: 0.5 kurz, 1 normal, 2 lang\r\n"
"pop_laenge=1.00\r\n"
"\r\n"
"; ---------- Rhythmus ----------\r\n"
"; Wie oft es beim Gaswegnehmen überhaupt knallt, in Prozent, 10 bis 100\r\n"
"chance=100\r\n"
"; Pops je Salve, 1 bis 30. Genau so viele kommen, wenn der Zufall auf 0 steht\r\n"
"pops=6\r\n"
"; Zufall bei der Anzahl in Prozent: 0 = immer genau, 25 = bis zu ein Viertel mehr oder weniger\r\n"
"pops_zufall=20\r\n"
"; Höchstdauer einer Salve in Sekunden, 0.3 bis 8. Reicht sie nicht, rücken die Pops enger zusammen\r\n"
"salve_dauer=2.5\r\n"
"; Abstand zwischen den Pops: 0.5 schnell, 1 normal, 2.5 langsam\r\n"
"abstand=1.00\r\n"
"; Mindestpause zwischen zwei Salven in Sekunden, 0.2 bis 10\r\n"
"pause=0.7\r\n"
"; 0 gleichmäßig, 1 natürlich, 2 sehr unregelmäßig\r\n"
"irregularite=2\r\n"
"; Große Bangs: 1 an, 0 aus\r\n"
"bang=1\r\n"
"; Wie oft ein großer Bang kommt, 0 bis 100\r\n"
"bang_haeufigkeit=25\r\n"
"; 1 = auch beim Hochschalten unter Vollgas\r\n"
"passage=1\r\n"
"; 1 = auch beim Runterschalten\r\n"
"runterschalten=1\r\n"
"; Wie oft es beim Rollen ohne Gas weiter blubbert, 0 nie bis 100 ständig\r\n"
"rollen=25\r\n"
"; Ab welcher Drehzahl: 0.35 fast immer, 0.55 normal, 0.9 nur ganz oben\r\n"
"regime_mini=0.55\r\n"
"; 1 = auch im Stand\r\n"
"arret=1\r\n"
"; Nur bei irregularite=0: 1 = sehr dichte Pops\r\n"
"serre=0\r\n"
"\r\n"
"; ---------- Anti-Lag ----------\r\n"
"; 1 = im Drehzahlbegrenzer knallt es durchgehend, solange du auf dem Gas bleibst. 0 = aus\r\n"
"antilag=0\r\n"
"; Ab wie viel Prozent der Höchstdrehzahl der Begrenzer zählt, 80 bis 99\r\n"
"begrenzer_ab=93\r\n"
"; Knalle pro Sekunde, 4 bis 25 (auch fürs Dauerfeuer)\r\n"
"antilag_tempo=14\r\n"
"; 0 = gewählte Klangart, 1 = immer der Rallye-Klang\r\n"
"antilag_klang=0\r\n"
"\r\n"
"; ---------- Dauerfeuer ----------\r\n"
"; 0 aus, 1 durchgehend beim Gaswegnehmen, 2 ENDSTUFE: immer, solange der Motor läuft\r\n"
"dauerfeuer=0\r\n"
"; Höchstdauer beim Gaswegnehmen in Sekunden, 0.5 bis 15\r\n"
"dauerfeuer_dauer=5.0\r\n"
"\r\n"
"; ---------- Flammen ----------\r\n"
"; Wie oft ein Pop eine Flamme hat, in Prozent: 0 nie, 100 jeder Pop\r\n"
"flammen_haeufigkeit=100\r\n"
"; Größe 0.5 bis 6 (1 = wie im Spiel)\r\n"
"taille_flammes=2.5\r\n"
"; Höhe: wie steil die Flamme nach oben schlägt, 0 bis 100\r\n"
"flammen_hoehe=10\r\n"
"; Länge: wie weit die Flamme nach hinten reicht, 0 bis 100\r\n"
"flammen_laenge=30\r\n"
"; Nachbrennen in Millisekunden, 0 bis 400\r\n"
"nachbrennen=60\r\n"
"; 1 Fehlzündung, 2 getönt, 3 dezent, 4 Blitz, 5 dicht\r\n"
"effet_flammes=1\r\n"
"; Farbe: 0 Original, 1 Rot, 2 Orange, 3 Gelb, 4 Grün, 5 Türkis, 6 Blau, 7 Lila, 8 Pink, 9 Weiß, 10 Blau mit orangen Bangs, 11 Regenbogen, 12 Zufall\r\n"
"farbe=0\r\n"
"; Leuchten am Auspuff: 0 aus, 1 normal, 2 stark\r\n"
"lueur=2\r\n"
"; Feinabstimmung Ton zu Flamme in Millisekunden, -100 bis 100. Plus: Ton später. Minus: Flamme später\r\n"
"versatz=0\r\n"
"\r\n"
"; ---------- Effekte ----------\r\n"
"; Kamerawackeln bei Knallen, 0 bis 100\r\n"
"kamera=0\r\n"
"; Controller-Vibration bei Knallen, 0 bis 100\r\n"
"vibration=0\r\n"
"\r\n"
"; ---------- Menü ----------\r\n"
"; 1 = Tab in den Spieleinstellungen, 0 = kein Tab (gilt ab dem nächsten Start)\r\n"
"menu=1\r\n"
"; Taste fürs Menü: F1 bis F12 oder einfg. Leer = keine\r\n"
"touche_menu=F3\r\n"
"\r\n"
"; ---------- Fehlersuche ----------\r\n"
"; 1 = schreibt PopsBangs_journal.txt\r\n"
"journal=1\r\n"
"; 3 = alles an, 2 = nur mitlesen, 1 = nur einklinken\r\n"
"etape=3\r\n"
"; 1 = automatische Pops, 0 = nur Tests\r\n"
"auto=1\r\n"
"; Testtaste für eine Salve im Auto, zum Beispiel F7. Leer = keine\r\n"
"touche=\r\n"
"; Test: Nummer;Name, zum Beispiel essai=1;salve_lacher\r\n"
"essai=\r\n";
inline volatile LONG g_sprache = 0;   // 0 wie das Spiel, 1 de, 2 en, 3 fr

inline std::string Net(std::string s) { size_t a = 0, b = s.size(); while (a < b && (unsigned char)s[a] <= ' ') ++a; while (b > a && (unsigned char)s[b - 1] <= ' ') --b; s = s.substr(a, b - a); for (char& c : s) if (c >= 'A' && c <= 'Z') c += 32; return s; }
inline bool Nombre(std::string s, double& v) { for (char& c : s) if (c == ',') c = '.'; char* f = nullptr; v = strtod(s.c_str(), &f); while (*f && (unsigned char)*f <= ' ') ++f; return f != s.c_str() && !*f && std::isfinite(v); }   // virgule ou point ; tout le texte doit etre un nombre
inline int Touche(const std::string& s) {   // F1 a F12, une lettre ou un chiffre ; jamais F3 ni F8
    if (s.size() == 1 && ((s[0] >= 'a' && s[0] <= 'z') || (s[0] >= '0' && s[0] <= '9'))) return s[0] >= 'a' ? s[0] - 32 : s[0];
    double n; if (s.size() >= 2 && s.size() <= 3 && s[0] == 'f' && s[1] >= '0' && s[1] <= '9' && Nombre(s.substr(1), n) && n >= 1 && n <= 12 && n == (int)n ) return VK_F1 + (int)n - 1; return 0; }
inline int ToucheMenu(const std::string& s) { if (s == "einfg" || s == "inser" || s == "insert") return VK_INSERT; return s.size() > 1 ? Touche(s) : 0; }   // jamais une lettre ni un chiffre : ecrire un texte n'ouvre pas le menu
inline std::string EnUtf8(const std::string& s) {   // fichier enregistre en « Unicode » (UTF-16) : on le convertit
    if (s.size() < 2) return s; const unsigned char a = s[0], b = s[1]; const bool petit = a == 0xFF && b == 0xFE; if (!petit && !(a == 0xFE && b == 0xFF)) return s;
    std::wstring w; for (size_t i = 2; i + 1 < s.size(); i += 2) { const unsigned char x = s[i], y = s[i + 1]; w += (wchar_t)(petit ? x | y << 8 : y | x << 8); }
    const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), nullptr, 0, nullptr, nullptr); std::string r(n > 0 ? n : 0, 0); if (n > 0) WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), &r[0], n, nullptr, nullptr); return r;
}

struct Lecteur {   // chaque valeur pas comprise est dite, avec ce qui est pris a la place
    std::vector<std::string>* dires; std::string k, v;
    void Dire(const std::string& s) { if (dires && dires->size() < 10) dires->push_back(k.substr(0, 20) + (k.empty() ? "" : "=" + v.substr(0, 24) + " : ") + s); }
    static std::string Court(double x) { char b[32]; sprintf_s(b, "%g", x); return b; }
    float Reel(float a, float b, float sinon) { double x; if (!Nombre(v, x)) { Dire("pas compris, je prends " + Court(sinon)); return sinon; } const float y = (float)x, z = std::clamp(y, a, b); if (z != y) Dire("hors limites, je prends " + Court(z)); return z; }
    int Entier(int a, int b, int sinon) { return (int)Reel((float)a, (float)b, (float)sinon); }
    bool Oui(bool sinon) { for (auto o : { "1", "oui", "on", "vrai", "true", "yes" }) if (v == o) return true; for (auto n : { "0", "non", "off", "faux", "false", "no" }) if (v == n) return false; Dire(std::string("pas compris, je prends ") + (sinon ? "1" : "0")); return sinon; }
};

inline Reglages Analyser(const std::string& brut, std::vector<std::string>* dires = nullptr) {
    const std::string texte = EnUtf8(brut); Reglages r; size_t i = 0;
    while (i < texte.size()) {
        size_t f = texte.find_first_of("\r\n", i); if (f == std::string::npos) f = texte.size(); std::string l = texte.substr(i, f - i); i = f + 1; if (l.compare(0, 3, "\xEF\xBB\xBF") == 0) l.erase(0, 3);
        Lecteur L{ dires, "", "" }; const std::string net = Net(l); if (net.empty() || net[0] == ';' || net[0] == '#' || net[0] == '[') continue;
        const size_t e = l.find('='); if (e == std::string::npos) { L.Dire("ligne pas comprise : " + net.substr(0, 40)); continue; } const std::string k = L.k = Net(l.substr(0, e)); std::string& v = L.v; v = Net(l.substr(e + 1));
        if (k == "essai") {   // numero ; nom ; le reste est un commentaire
            if (v.empty()) continue; const size_t p = v.find(';'); double n = 0; if (p == std::string::npos || !Nombre(v.substr(0, p), n) || n < 0 || n > 2e9 || n != (double)(long)n) { L.Dire("il faut un numero, un point-virgule, un nom. Exemple : essai=1;salve_lacher"); continue; }
            std::string g = v.substr(p + 1); const size_t q = g.find(';'); if (q != std::string::npos) g.resize(q); g = Net(g); r.essai = (long)n; r.genre = E_RIEN; for (int j = 1; j < NB_E; ++j) if (g == ESSAI_TXT[j]) r.genre = j; r.essaiInconnu = r.genre == E_RIEN; continue; }
        const size_t p = v.find(';'); if (p != std::string::npos) v = Net(v.substr(0, p));   // commentaire en bout de ligne
        if (k == "actif") r.actif = L.Oui(false);   // c'est l'interrupteur d'arret : dans le doute, arrete
        else if (k == "etape") r.etape = L.Entier(1, 3, 1); else if (k == "auto") r.automatique = L.Oui(true);
        else if (k == "son") { if (v == "m\xC3\xA9lange" || v == "m\xC3\x89lange" || v == "m\xE9lange") v = "melange"; int s = -1; for (int j = 0; j < 4; ++j) if (v == SON_TXT[j]) s = j; if (s < 0) L.Dire("pas compris, je prends maison"); else r.son = s; }
        else if (k == "style") r.style = L.Entier(1, 5, 5); else if (k == "volume") r.volume = L.Entier(0, 100, 80); else if (k == "flammen_haeufigkeit") r.flammes = L.Entier(0, 100, 100);
        else if (k == "taille_flammes") r.taille = L.Reel(0.5f, 6, 1); else if (k == "effet_flammes") r.effet = L.Entier(1, 5, 1); else if (k == "lueur") r.lueur = L.Entier(0, 2, 0); else if (k == "pops" || k == "coups_maxi") r.coupsMaxi = L.Entier(1, 30, 8); else if (k == "serre") r.serre = L.Oui(false);
        else if (k == "force") r.force = L.Reel(0.2f, 2, 1); else if (k == "hauteur") r.hauteur = L.Reel(0.5f, 1.5f, 1); else if (k == "regime_mini") r.regimeMini = L.Reel(0.35f, 0.9f, 0.55f);
        else if (k == "bang") r.bang = L.Oui(true); else if (k == "passage") r.passage = L.Oui(true); else if (k == "arret") r.arret = L.Oui(false); else if (k == "journal") r.journal = L.Oui(true);
        else if (k == "irregularite") r.irregularite = L.Entier(0, 2, 2); else if (k == "menu") r.menu = L.Oui(true);
        else if (k == "touche_menu") { r.toucheMenu = v.empty() ? 0 : ToucheMenu(v); if (!r.toucheMenu && !v.empty()) L.Dire("touche du menu refusee, aucune touche"); }
        else if (k == "touche") { r.touche = v.empty() ? 0 : Touche(v); r.toucheTxt[0] = 0; if (r.touche) strcpy_s(r.toucheTxt, v.substr(0, 7).c_str()); else if (!v.empty()) L.Dire(v == "f3" || v == "f8" ? "touche refusee, aucune touche" : "touche pas comprise, aucune touche"); }
        else if (k == "bass") r.bass = L.Entier(0, 100, 50); else if (k == "schaerfe") r.schaerfe = L.Entier(0, 100, 50); else if (k == "prasseln") r.prasseln = L.Entier(0, 100, 25); else if (k == "hall") r.hall = L.Entier(0, 100, 20);
        else if (k == "pop_laenge") r.laenge = L.Reel(0.5f, 2, 1); else if (k == "chance") r.chance = L.Entier(10, 100, 100); else if (k == "bang_haeufigkeit") r.bangs = L.Entier(0, 100, 30); else if (k == "salve_dauer") r.dauer = L.Reel(0.3f, 8, 2.5f);
        else if (k == "abstand") r.abstand = L.Reel(0.5f, 2.5f, 1); else if (k == "pause") r.pause = L.Reel(0.2f, 10, 0.7f); else if (k == "antilag") r.antilag = L.Entier(0, 1, 0); else if (k == "begrenzer_ab") r.grenze = L.Entier(80, 99, 93); else if (k == "dauerfeuer") r.dauerf = L.Entier(0, 2, 0); else if (k == "runterschalten") r.runter = L.Oui(true); else if (k == "rollen") r.rollen = L.Entier(0, 100, 25); else if (k == "antilag_tempo") r.alsTempo = L.Entier(4, 25, 14); else if (k == "dauerfeuer_dauer" || k == "antilag_dauer") r.alsDauer = L.Reel(0.5f, 15, 5); else if (k == "antilag_klang") r.alsKlang = L.Entier(0, 1, 0);
        else if (k == "sprache") r.sprache = v == "de" ? 1 : v == "en" ? 2 : v == "fr" ? 3 : 0;
        else if (k == "pops_zufall") r.zufall = L.Entier(0, 100, 20); else if (k == "flammen_hoehe") r.hoehe = L.Entier(0, 100, 10); else if (k == "flammen_laenge") r.flang = L.Entier(0, 100, 30); else if (k == "nachbrennen") r.brenn = L.Entier(0, 400, 60);
        else if (k == "farbe") r.farbe = L.Entier(0, 12, 0); else if (k == "versatz") r.versatz = L.Entier(-100, 100, 0); else if (k == "kamera") r.kamera = L.Entier(0, 100, 0); else if (k == "vibration") r.vibra = L.Entier(0, 100, 0);
        else if (k == "frequence" || k == "flammes") {}   // alte Dateien
        else L.Dire("ce reglage n'existe pas");
    }
    return r;
}


// ---------- changer une valeur dans le texte du fichier ----------
// Tout le reste est rendu octet pour octet : commentaires, ordre, fins de ligne, encodage (UTF-8 avec ou sans marque, UTF-16). Si une cle est ecrite deux fois, la derniere compte : c'est elle qu'on change.
inline std::string Changer(const std::string& brut, const std::string& cle, const std::string& valeur) {
    const bool u16 = brut.size() >= 2 && ((unsigned char)brut[0] == 0xFF && (unsigned char)brut[1] == 0xFE || (unsigned char)brut[0] == 0xFE && (unsigned char)brut[1] == 0xFF); const int pas = u16 ? 2 : 1, bas = u16 && (unsigned char)brut[0] == 0xFE ? 1 : 0;
    std::string t = brut; auto car = [&](size_t i) -> char { return u16 && t[i * 2 + 1 - bas] ? '?' : t[i * pas + bas]; }; auto large = [&](const std::string& x) { if (!u16) return x; std::string r; for (char c : x) { if (bas) { r += '\0'; r += c; } else { r += c; r += '\0'; } } return r; };   // cles et valeurs : lettres simples seulement
    const size_t n = t.size() / pas; size_t i = 0, a = std::string::npos, b = 0; while (i < n) { size_t f = i; std::string l; for (; f < n && car(f) != '\r' && car(f) != '\n'; ++f) l += car(f);
        size_t d = l.compare(0, 3, "\xEF\xBB\xBF") == 0 ? 3 : 0; if (u16 && !i) d = 1; const size_t e = l.find('='); if (e != std::string::npos && e >= d && Net(l.substr(d, e - d)) == cle) {
            size_t v = e + 1, z = l.find(';', v); if (z == std::string::npos) z = l.size(); while (v < z && (unsigned char)l[v] <= ' ') ++v; while (z > v && (unsigned char)l[z - 1] <= ' ') --z; a = i + v; b = i + z; } i = f + 1; }
    if (a != std::string::npos) return t.replace(a * pas, (b - a) * pas, large(valeur));
    if (n && car(n - 1) != '\n' && car(n - 1) != '\r') t += large("\r\n"); return t + large(cle + "=" + valeur + "\r\n");
}

// La valeur ecrite pour cette cle (la derniere compte) ; « ? » si la cle n'y est pas.
inline std::string Valeur(const std::string& brut, const std::string& cle) {
    const std::string t = EnUtf8(brut); std::string r = "?"; size_t i = t.compare(0, 3, "\xEF\xBB\xBF") == 0 ? 3 : 0; while (i < t.size()) { size_t f = t.find_first_of("\r\n", i); if (f == std::string::npos) f = t.size(); const std::string l = t.substr(i, f - i); i = f + 1; const size_t e = l.find('='); if (e == std::string::npos || Net(l.substr(0, e)) != cle) continue; std::string v = l.substr(e + 1); const size_t p = v.find(';'); if (p != std::string::npos) v.resize(p); r = Net(v); } return r; }
inline bool Blanc(const std::string& s) { for (char c : s) { const unsigned char x = c; if (x > ' ' && x != 0xEF && x != 0xBB && x != 0xBF && x != 0xFE && x != 0xFF) return false; } return true; }   // vide, ou seulement des blancs, des zeros et la marque du debut

}   // namespace reg
