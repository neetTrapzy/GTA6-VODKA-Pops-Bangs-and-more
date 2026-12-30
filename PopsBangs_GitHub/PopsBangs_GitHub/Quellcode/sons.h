// sons.h : les petarades calculees par notre code, et leur sortie par XAudio2 dans un fil a nous. Aucun fichier de son, aucun acces au jeu.
#pragma once
#include <windows.h>
#include <xaudio2.h>
#include <cmath>
#include <cstdint>
#include <vector>
#include "rythme.h"
#include "proben.h"

namespace sons {

constexpr int FREQ = 48000, STYLES = 5, POPS = 8, BANGS = 4, DUREES = 3; constexpr float DUREE_X[DUREES] = { 0.70f, 1.0f, 1.35f };   // court, normal, long
constexpr float PI2 = 6.2831853f;
using Onde = std::vector<int16_t>;

// ---------- Klang aus echten Aufnahmen ----------
// Jeder Knall ist eine echte Fehlzuendung. Die Regler bearbeiten nur : Klangfarbe, Laenge, Druck von unten, Nachknistern, Raum.
struct Ton { float bass = 0.5f, schaerfe = 0.5f, hall = 0.20f, prasseln = 0.25f, laenge = 1; bool operator==(const Ton& o) const { return bass == o.bass && schaerfe == o.schaerfe && hall == o.hall && prasseln == o.prasseln && laenge == o.laenge; } };
struct Schnitt { int probe = -1; float tempo = 1, ms = 0, kraft = 1; };   // tempo : 0,8 = tiefer ; ms : so lange darf sie ausklingen
struct Recette { const char* nom; Schnitt pop[POPS], bang[BANGS], popZwei[POPS], bangZwei[BANGS]; float tief, hoch, satt; };   // ...Zwei : zweite echte Aufnahme genau darunter ; tief, hoch : Grundfarbe in dB ; satt : Dichte
const Recette RECETTES[STYLES] = {
    { "Audi R8",    { { 13, 1, 190 }, { 14, 1, 190 }, { 16, 1, 190 }, { 10, 1, 190 }, { 25, 1, 200 }, { 26, 1, 200 }, { 11, 1, 180 }, { 28, 1, 200 } }, { { 37, 1.05f, 420 }, { 27, 0.90f, 300 }, { 35, 1.10f, 380 }, { 37, 0.92f, 420 } },
      { { 25, 0.85f, 120, 0.35f }, { 16, 1, 90, 0.30f }, { 13, 0.88f, 150, 0.40f }, {}, { 13, 0.9f, 140, 0.30f }, {}, {}, {} }, { { 13, 0.8f, 200, 0.5f }, { 37, 0.95f, 380, 0.6f }, { 25, 0.9f, 200, 0.6f }, { 28, 0.9f, 200, 0.5f } }, 2, 1, 0.35f },
    { "V10 tief",   { { 25, 0.80f, 260 }, { 13, 0.78f, 260 }, { 28, 0.82f, 260 }, { 14, 0.76f, 260 }, { 37, 1.12f, 210 }, { 10, 0.80f, 260 }, { 26, 0.80f, 260 }, { 34, 0.80f, 200 } }, { { 37, 0.86f, 480 }, { 35, 0.92f, 480 }, { 33, 1.00f, 750 }, { 35, 0.80f, 520 } },
      { { 37, 0.95f, 200, 0.45f }, { 34, 0.85f, 160, 0.35f }, { 37, 0.90f, 200, 0.45f }, { 35, 1.05f, 190, 0.45f }, { 13, 0.85f, 200, 0.5f }, { 37, 0.9f, 180, 0.35f }, { 35, 1.0f, 180, 0.4f }, { 13, 0.75f, 220, 0.6f } }, { { 34, 0.75f, 300, 0.6f }, { 37, 0.85f, 420, 0.6f }, { 34, 0.7f, 300, 0.7f }, { 25, 0.75f, 260, 0.6f } }, 3, 0, 0.35f },
    { "VW Crackle", { { 22, 1, 260 }, { 23, 1, 260 }, { 24, 1, 260 }, { 17, 0.90f, 120 }, { 23, 1.06f, 220 }, { 24, 0.93f, 280 }, { 16, 1, 190 }, { 22, 0.93f, 280 } }, { { 34, 0.85f, 420 }, { 35, 1.08f, 400 }, { 24, 0.80f, 420 }, { 29, 0.85f, 400 } },
      { { 13, 0.9f, 120, 0.45f }, { 25, 0.9f, 120, 0.45f }, { 14, 0.9f, 120, 0.40f }, { 24, 1, 200, 0.5f }, { 16, 1, 100, 0.4f }, { 28, 0.9f, 120, 0.4f }, { 23, 1, 220, 0.5f }, {} }, { { 24, 0.8f, 380, 0.5f }, { 23, 0.85f, 380, 0.5f }, { 37, 0.9f, 380, 0.7f }, { 35, 0.9f, 400, 0.8f } }, 3, -1.5f, 0.3f },
    { "Rallye ALS", { { 18, 1, 120 }, { 19, 1, 120 }, { 20, 1, 120 }, { 21, 1, 120 }, { 1, 1, 100 }, { 2, 1, 105 }, { 5, 1, 100 }, { 7, 1, 100 } }, { { 30, 1, 650 }, { 31, 1, 650 }, { 32, 1, 650 }, { 36, 0.85f, 260 } },
      { { 16, 0.95f, 80, 0.5f }, { 25, 0.95f, 100, 0.5f }, { 34, 0.95f, 90, 0.45f }, { 14, 0.95f, 90, 0.5f }, { 16, 0.9f, 90, 0.45f }, { 34, 0.9f, 100, 0.5f }, { 25, 0.9f, 100, 0.5f }, { 13, 0.95f, 100, 0.5f } }, { { 34, 0.8f, 260, 0.9f }, { 37, 0.9f, 350, 0.8f }, { 35, 0.95f, 350, 0.8f }, { 37, 0.85f, 380, 0.8f } }, 3, 3, 0.6f },
    { "Brutal",     { { 25, 0.92f, 230 }, { 13, 0.90f, 230 }, { 34, 0.92f, 200 }, { 14, 0.88f, 230 }, { 28, 0.92f, 230 }, { 16, 0.90f, 220 }, { 26, 0.90f, 230 }, { 37, 1.08f, 220 } }, { { 37, 0.90f, 520 }, { 34, 0.74f, 460 }, { 35, 0.88f, 520 }, { 33, 0.95f, 650 } },
      { { 22, 0.90f, 240, 0.55f }, { 23, 0.90f, 250, 0.50f }, { 37, 1.0f, 200, 0.60f }, { 24, 0.90f, 250, 0.45f }, { 23, 0.95f, 230, 0.50f }, { 22, 0.95f, 240, 0.55f }, { 24, 0.95f, 240, 0.45f }, { 23, 0.90f, 240, 0.45f } }, { { 23, 0.80f, 400, 0.7f }, { 35, 0.85f, 480, 0.8f }, { 30, 1.0f, 600, 0.55f }, { 34, 0.8f, 400, 0.9f } }, 4, 1.5f, 0.45f },
};
inline float Bruit(rythme::Hasard& h) { return h.Entre(-1, 1); }
struct Biquad {   // RBJ
    float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
    static Biquad Kante(float hz, float db, bool oben) { const float A = std::pow(10.0f, db / 40), w = PI2 * hz / FREQ, c = std::cos(w), al = std::sin(w) / 2 * 1.41421f, k = 2 * std::sqrt(A) * al, z = oben ? -1.0f : 1.0f; Biquad q;
        const float a0 = (A + 1) + z * (A - 1) * c + k; q.b0 = A * ((A + 1) - z * (A - 1) * c + k) / a0; q.b1 = 2 * z * A * ((A - 1) - z * (A + 1) * c) / a0; q.b2 = A * ((A + 1) - z * (A - 1) * c - k) / a0; q.a1 = -2 * z * ((A - 1) + z * (A + 1) * c) / a0; q.a2 = ((A + 1) + z * (A - 1) * c - k) / a0; return q; }
    static Biquad Tiefpass(float hz) { const float w = PI2 * hz / FREQ, c = std::cos(w), al = std::sin(w) / 1.41421f, a0 = 1 + al; Biquad q; q.b0 = q.b2 = (1 - c) / 2 / a0; q.b1 = (1 - c) / a0; q.a1 = -2 * c / a0; q.a2 = (1 - al) / a0; return q; }
    static Biquad Hochpass(float hz) { const float w = PI2 * hz / FREQ, c = std::cos(w), al = std::sin(w) / 1.41421f, a0 = 1 + al; Biquad q; q.b0 = q.b2 = (1 + c) / 2 / a0; q.b1 = -(1 + c) / a0; q.a1 = -2 * c / a0; q.a2 = (1 - al) / a0; return q; }
    float operator()(float x) { const float y = b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2; x2 = x1; x1 = x; y2 = y1; y1 = y; return y; }
    void Alles(std::vector<float>& v) { for (float& s : v) s = (*this)(s); } };

inline void Dazu(std::vector<float>& ziel, int ab, const Schnitt& s, float laenge, float kraft) {   // Aufnahme hineinmischen, kubisch umgerechnet, mit weichem Ausklang
    const Probe& p = PROBEN[s.probe]; const int16_t* d = g_proben + p.ab; const int n = std::min((int)(p.n / s.tempo) - 3, (int)(FREQ * s.ms * laenge / 1000)), aus = std::max(1, (int)(n * 0.55f));
    for (int i = 0; i < n && ab + i < (int)ziel.size(); ++i) { const double x = i * (double)s.tempo; const int k = (int)x; const float f = (float)(x - k), y0 = k ? d[k - 1] : 0.0f, y1 = d[k], y2 = k + 1 < p.n ? d[k + 1] : 0.0f, y3 = k + 2 < p.n ? d[k + 2] : 0.0f;
        const float y = y1 + 0.5f * f * (y2 - y0 + f * (2 * y0 - 5 * y1 + 4 * y2 - y3 + f * (3 * (y1 - y2) + y3 - y0))); const int rest = n - i; const float h = rest < aus ? 0.5f - 0.5f * std::cos(PI2 / 2 * rest / aus) : 1; ziel[ab + i] += kraft * h * y / 32768; } }

inline const std::vector<float>& Tafel(int hl) { static std::vector<float> t[20]; int k = 0; while ((1 << k) < hl) ++k; auto& v = t[k]; if (v.empty()) { std::vector<float> q(hl * 2); for (int i = 0; i < hl; ++i) { q[i] = (float)std::cos(3.141592653589793 * i / hl); q[hl + i] = (float)std::sin(3.141592653589793 * i / hl); } v = std::move(q); } return v; }   // nur ein Faden rechnet
struct Fft {   // klein und genau genug : fuer den Raum
    static void Lauf(std::vector<float>& r, std::vector<float>& m, bool zurueck) { const int n = (int)r.size(); for (int i = 1, j = 0; i < n; ++i) { int b = n >> 1; for (; j & b; b >>= 1) j ^= b; j ^= b; if (i < j) { std::swap(r[i], r[j]); std::swap(m[i], m[j]); } }
        for (int l = 2; l <= n; l <<= 1) { const int hl = l / 2; const float* c = Tafel(hl).data(); const float* s0 = Tafel(hl).data() + hl; const float vz = zurueck ? 1.0f : -1.0f;
            for (int i = 0; i < n; i += l) for (int k = 0; k < hl; ++k) { float &ar = r[i + k], &am = m[i + k], &br = r[i + k + hl], &bm = m[i + k + hl]; const float sk = vz * s0[k], tr = br * c[k] - bm * sk, tm = br * sk + bm * c[k]; br = ar - tr; bm = am - tm; ar += tr; am += tm; } }
        if (zurueck) for (int i = 0; i < n; ++i) { r[i] /= n; m[i] /= n; } } };
constexpr int RAUM = 1 << 15;
struct Raum { std::vector<float> r[2], m[2]; };   // Strasse zwischen Haeusern : Bodenecho, zwei Waende, dichter Ausklang, dessen Hoehen zuerst verschwinden
inline const Raum& Strasse() { static const Raum R = [] { Raum q; rythme::Hasard h; h.Graine(4711); for (int c = 0; c < 2; ++c) { std::vector<float> v(RAUM * 2, 0.0f); float t1 = 0, t2 = 0; const int bis = FREQ * 62 / 100;
        for (int i = FREQ * 9 / 1000; i < bis; ++i) { const float s = (float)i / FREQ, g = std::exp(-s / 0.115f) * (1 - std::exp(-(s - 0.009f) / 0.018f)), hz = 700 + 6500 * std::exp(-s / 0.09f), k = 1 - std::exp(-PI2 * hz / FREQ), b = Bruit(h) + Bruit(h); t1 += k * (b - t1); t2 += k * (t1 - t2); v[i] += t2 * g * std::sqrt(3000 / hz); }
        double e = 0; for (float x : v) e += x * x; const float z = (float)(1 / std::sqrt(e)); for (float& x : v) x *= z; for (auto w : { std::pair<float, float>{ 14.3f + 2.7f * c, 0.09f }, { 23.7f - 3.4f * c, -0.08f }, { 37.1f + 4.0f * c, 0.06f } }) for (int k = -3; k <= 3; ++k) v[(int)(FREQ * w.first / 1000) + k] += w.second * (1 - std::abs(k) / 4.0f) / 4;   // Waende schlucken Hoehen
        q.r[c] = v; q.m[c].assign(RAUM * 2, 0.0f); Fft::Lauf(q.r[c], q.m[c], false); } return q; }(); return R; }

inline Onde Calculer(int style, bool bang, int nr, float longueur = 1, const Ton& ton = Ton()) {   // Stereo, verschachtelt
    const Recette& r = RECETTES[style]; rythme::Hasard h; h.Graine(1000u * style + 100u * bang + nr + 7); const Schnitt& s = bang ? r.bang[nr] : r.pop[nr]; const float L = std::clamp(longueur * ton.laenge, 0.35f, 2.9f);
    const int platz = RAUM; std::vector<float> x(platz, 0.0f); Dazu(x, 0, s, L, 1); { const Schnitt& z = bang ? r.bangZwei[nr] : r.popZwei[nr]; if (z.probe >= 0) Dazu(x, (int)(FREQ * h.Entre(0, 0.0016f)), z, L, z.kraft); }
    { float sp = 1e-6f; for (float v : x) sp = std::max(sp, std::fabs(v)); for (int i = 0; i < platz; ++i) { const float v = x[i] / sp, ms = 1000.0f * i / FREQ; x[i] = (v + r.satt * std::tanh(3.2f * v)) / (1 + r.satt) * (1 + 0.95f * std::exp(-ms / 6)); } }   // Dichte wie bei einem vollen Mitschnitt, der erste Schlag bleibt vorn
    { std::vector<float> u(platz, 0.0f); Dazu(u, 0, { 37, bang ? 0.72f : 0.95f, bang ? 380.0f : 125.0f }, std::sqrt(L), 1); Biquad t = Biquad::Tiefpass(130), t2 = t; t.Alles(u); t2.Alles(u); const float g = ton.bass * (bang ? 1.3f : 0.8f); for (int i = 0; i < platz; ++i) x[i] += g * u[i]; }   // Druck von unten : der tiefe Teil eines echten Lamborghini-Knalls
    const int funken = (int)std::lround(ton.prasseln * (bang ? 9 : 5) * h.Entre(0.6f, 1.4f)); static const int KLEIN[] = { 13, 14, 16, 17, 25, 22, 24 };
    for (int i = 0; i < funken; ++i) { const float w = std::sqrt(h.Entre(0.02f, 1)); Dazu(x, (int)(FREQ * (0.016f + w * (bang ? 0.24f : 0.11f) * L)), { KLEIN[h.Entier(0, 6)], h.Entre(1.05f, 1.65f), h.Entre(14, 40) }, 1, h.Entre(0.10f, 0.34f) * (1.15f - 0.6f * w)); }
    Biquad::Hochpass(34).Alles(x); Biquad::Kante(170, r.tief + (ton.bass - 0.5f) * 16, false).Alles(x); Biquad::Kante(2600, r.hoch + (ton.schaerfe - 0.5f) * 22, true).Alles(x); if (ton.schaerfe < 0.5f) Biquad::Tiefpass(2200 * std::pow(8.0f, ton.schaerfe * 2)).Alles(x);

    std::vector<float> aus[2] = { x, x };
    if (ton.hall > 0.01f) { const Raum& q = Strasse(); std::vector<float> a(RAUM * 2, 0.0f), b(RAUM * 2, 0.0f); std::copy(x.begin(), x.end(), a.begin()); Fft::Lauf(a, b, false);
        for (int c = 0; c < 2; ++c) { std::vector<float> u(RAUM * 2), v(RAUM * 2); for (int i = 0; i < RAUM * 2; ++i) { u[i] = a[i] * q.r[c][i] - b[i] * q.m[c][i]; v[i] = a[i] * q.m[c][i] + b[i] * q.r[c][i]; } Fft::Lauf(u, v, true); aus[c].resize(RAUM * 2, 0.0f); for (int i = 0; i < RAUM * 2; ++i) aus[c][i] += 0.95f * ton.hall * u[i]; } }

    if (std::fabs(L - 1) > 0.02f) { const float w = (1 / L - 1) / 75; for (auto& a : aus) for (int i = 0; i < (int)a.size(); ++i) { const float ms = 1000.0f * i / FREQ; a[i] *= std::min(4.5f, std::exp(-w * std::max(0.0f, ms - 8))); } }   // Laenge : der echte Ausklang wird kuerzer oder laenger gezogen

    // gleiche empfundene Lautstaerke, Spitzen weich begrenzt (vorausschauend, nichts wird abgeschnitten)
    const int N = (int)aus[0].size(), f = FREQ * 30 / 1000; float laut = 1e-9f; { Biquad w = Biquad::Hochpass(75); double sum = 0; std::vector<float> g(N); for (int i = 0; i < N; ++i) { g[i] = w(0.5f * (aus[0][i] + aus[1][i])); g[i] *= g[i]; sum += g[i]; if (i >= f) sum -= g[i - f]; laut = std::max(laut, (float)std::sqrt(std::max(0.0, sum) / f)); } }
    const float k = (bang ? 0.24f : 0.145f) / laut, decke = bang ? 0.90f : 0.72f; const int vor = FREQ * 2 / 1000; std::vector<float> noetig(N, 1.0f), glatt(N); for (int i = 0; i < N; ++i) { const float p = std::max(std::fabs(aus[0][i]), std::fabs(aus[1][i])) * k; if (p > decke) for (int j = std::max(0, i - vor); j <= i; ++j) noetig[j] = std::min(noetig[j], decke / p); }
    float gz = 1; for (int i = 0; i < N; ++i) { gz = noetig[i] < gz ? std::max(noetig[i], gz - 0.03f) : gz + (noetig[i] - gz) * 0.0012f; glatt[i] = gz; }
    int ende = 1; for (int i = 0; i < N; ++i) if (std::max(std::fabs(aus[0][i]), std::fabs(aus[1][i])) * k > 0.0009f) ende = i + 1; const int n = std::min(N, ende + 480);
    Onde o(n * 2); for (int i = 0; i < n; ++i) { const float rand = std::min(1.0f, (n - i) / 960.0f); for (int c = 0; c < 2; ++c) o[i * 2 + c] = (int16_t)std::lround(32767 * std::clamp(aus[c][i] * k * glatt[i] * rand, -1.0f, 1.0f)); } return o;
}
struct Famille { Onde pop[POPS], bang[BANGS]; };
inline Famille CalculerFamille(int style, int duree = 1, const Ton& t = Ton()) { Famille f; const float x = DUREE_X[duree]; for (int i = 0; i < POPS; ++i) f.pop[i] = Calculer(style, false, i, x, t); for (int i = 0; i < BANGS; ++i) f.bang[i] = Calculer(style, true, i, x, t); return f; }

// ---------- la sortie ----------
struct Demande { int style; bool bang; float force, hauteur; int duree; double quand; int source; LONG serie; };   // force 0 a 1, volume deja compte ; quand : heure voulue (Heure()), 0 = tout de suite
inline double Heure() { static const double f = [] { LARGE_INTEGER q; QueryPerformanceFrequency(&q); return 1000.0 / (double)q.QuadPart; }(); LARGE_INTEGER t; QueryPerformanceCounter(&t); return f * (double)t.QuadPart; }
enum { ARRET, MARCHE, PANNE };

class Sortie {
public:
    volatile LONG etat = ARRET, joues = 0, perdus = 0; volatile float maitre = 1, forceVue = -1, hauteur = 1;   // forceVue : la derniere demandee ; maitre : 0 pour un essai muet
    volatile HRESULT erreur = 0; volatile LONG retardMax = 0, annules = 0;   // retardMax : le pire retard d'un son sur son heure, en microsecondes

    // Depuis un fil du jeu : ne bloque pas, n'alloue rien. Une seule source a la fois (le tic a son propre verrou).
    // source : 0 la voiture, 1 « Ecouter ». Annuler(source) jette ce qui attend encore son heure.
    void Annuler(int source) { InterlockedIncrement(&series_[source]); }
    void Demander(int style, bool bang, float force, float h = 1, int duree = 1, double quand = 0, int source = 0) {
        forceVue = force; if (!fil_) { InterlockedIncrement(&perdus); return; }
        if (!TryAcquireSRWLockExclusive(&verrou_)) { InterlockedIncrement(&perdus); return; }
        if (nombre_ < 64) file_[(tete_ + nombre_++) % 64] = { style, bang, force, h, duree, quand, source, series_[source] }; else InterlockedIncrement(&perdus);
        ReleaseSRWLockExclusive(&verrou_); SetEvent(reveil_);
    }
    void Demarrer() { if (fil_) return; fin_ = 0; if (!reveil_) reveil_ = CreateEventW(nullptr, FALSE, FALSE, nullptr); fil_ = CreateThread(nullptr, 0, Entree, this, 0, nullptr); }
    void Arreter() { if (!fil_) return; InterlockedExchange(&fin_, 1); SetEvent(reveil_); if (WaitForSingleObject(fil_, 3000) == WAIT_OBJECT_0) { CloseHandle(fil_); fil_ = nullptr; } }
    void Stimmen(int style, const Ton& t) { AcquireSRWLockExclusive(&verrou_); const bool neu = !(t == wunsch_) || style != wunschArt_; if (neu) { wunsch_ = t; wunschArt_ = style; bereit_ = 0; } ReleaseSRWLockExclusive(&verrou_); if (neu && reveil_) SetEvent(reveil_); }   // neuer Klang : wird im Tonfaden gerechnet, sobald nichts wartet
    bool Bereit() const { return bereit_ != 0; }   // der gewuenschte Klang ist fertig gerechnet
    bool Tourne() const { return fil_ != nullptr; }

private:
    static constexpr int VOIX = 40; volatile LONG series_[2] = {};
    struct Panne : IXAudio2EngineCallback { volatile LONG vu = 0; void STDMETHODCALLTYPE OnProcessingPassStart() override {} void STDMETHODCALLTYPE OnProcessingPassEnd() override {} void STDMETHODCALLTYPE OnCriticalError(HRESULT) override { vu = 1; } } panne_;
    HANDLE fil_ = nullptr, reveil_ = nullptr; volatile LONG fin_ = 0; SRWLOCK verrou_ = SRWLOCK_INIT; Demande file_[64] = {}; int tete_ = 0, nombre_ = 0;
    volatile LONG bereit_ = 0; Ton wunsch_; int wunschArt_ = 0; Ton stand_[STYLES] = { { -1 }, { -1 }, { -1 }, { -1 } }; int aktiv_[STYLES] = {}, voixArt_[40] = {}, voixBank_[40] = {}; double letzte_ = -1e9;
    Famille familles_[2][DUREES][STYLES]; int dernier_[STYLES][2] = {}; rythme::Hasard hasard_;
    IXAudio2* xa_ = nullptr; IXAudio2MasteringVoice* maitresse_ = nullptr; IXAudio2SourceVoice* voix_[VOIX] = {}; int suivante_ = 0;

    static DWORD WINAPI Entree(void* p) { ((Sortie*)p)->Boucle(); return 0; }
    bool Ouvrir() {
        using Creer = HRESULT(__stdcall*)(IXAudio2**, UINT32, XAUDIO2_PROCESSOR);
        static HMODULE m = LoadLibraryExW(L"xaudio2_9.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); const Creer creer = m ? (Creer)GetProcAddress(m, "XAudio2Create") : nullptr;
        if (!creer) { erreur = HRESULT_FROM_WIN32(GetLastError()); return false; }
        WAVEFORMATEX f = {}; f.wFormatTag = WAVE_FORMAT_PCM; f.nChannels = 2; f.nSamplesPerSec = FREQ; f.wBitsPerSample = 16; f.nBlockAlign = 4; f.nAvgBytesPerSec = FREQ * 4;
        HRESULT r = creer(&xa_, 0, XAUDIO2_DEFAULT_PROCESSOR); if (FAILED(r)) { xa_ = nullptr; erreur = r; return false; }
        panne_.vu = 0; xa_->RegisterForCallbacks(&panne_); r = xa_->CreateMasteringVoice(&maitresse_); if (FAILED(r)) maitresse_ = nullptr;
        for (auto& v : voix_) if (SUCCEEDED(r)) { r = xa_->CreateSourceVoice(&v, &f, 0, 2.0f); if (SUCCEEDED(r)) r = v->Start(); else v = nullptr; }
        erreur = r; if (FAILED(r)) { Fermer(); return false; } return true;
    }
    void Fermer() { for (auto& v : voix_) if (v) { v->DestroyVoice(); v = nullptr; } if (maitresse_) { maitresse_->DestroyVoice(); maitresse_ = nullptr; } if (xa_) { xa_->Release(); xa_ = nullptr; } }
    bool Jouer(const Demande& d) {
        const int s = std::clamp(d.style, 0, STYLES - 1), n = d.bang ? BANGS : POPS; int k = hasard_.Entier(0, n - 2); if (k >= dernier_[s][d.bang]) ++k; dernier_[s][d.bang] = k;   // jamais deux fois le meme de suite
        const Famille& f = familles_[aktiv_[s]][std::clamp(d.duree, 0, DUREES - 1)][s]; const Onde& o = d.bang ? f.bang[k] : f.pop[k]; IXAudio2SourceVoice* v = nullptr; if (o.empty()) return true;   // diese Art ist noch nicht gerechnet
        for (int i = 0; i < VOIX && !v; ++i) { IXAudio2SourceVoice* x = voix_[(suivante_ + i) % VOIX]; XAUDIO2_VOICE_STATE e; x->GetState(&e, XAUDIO2_VOICE_NOSAMPLESPLAYED); if (!e.BuffersQueued) { v = x; const int nr = (suivante_ + i) % VOIX; voixArt_[nr] = s; voixBank_[nr] = aktiv_[s]; suivante_ = (nr + 1) % VOIX; } }
        if (!v) return true;   // 16 sons deja en cours : celui-ci ne manquera a personne
        XAUDIO2_BUFFER b = {}; b.Flags = XAUDIO2_END_OF_STREAM; b.AudioBytes = (UINT32)(o.size() * 2); b.pAudioData = (const BYTE*)o.data();
        v->SetFrequencyRatio(std::clamp(std::clamp((float)hauteur, 0.5f, 1.5f) * (1 + (d.hauteur - 1) * 0.45f) * hasard_.Entre(0.965f, 1.035f), 0.4f, 1.95f)); v->SetVolume(std::min(1.0f, d.force * std::pow(10.0f, hasard_.Entre(-3, 3) / 20)) * maitre);
        const HRESULT r = v->SubmitSourceBuffer(&b); if (FAILED(r)) { erreur = r; return false; } InterlockedIncrement(&joues); letzte_ = Heure(); return true;
    }
    bool Frei(int s, int bank) { if (xa_) for (int i = 0; i < VOIX; ++i) if (voix_[i] && voixArt_[i] == s && voixBank_[i] == bank) { XAUDIO2_VOICE_STATE e; voix_[i]->GetState(&e, XAUDIO2_VOICE_NOSAMPLESPLAYED); if (e.BuffersQueued) return false; } return true; }
    // Gerechnet wird in einem eigenen, nachrangigen Faden : der Tonfaden stockt nie, auch nicht mitten im Anti-Lag.
    HANDLE rechner_ = nullptr, arbeit_ = nullptr; volatile LONG jobDa_ = 0, jobFertig_ = 0; int jobArt_ = 0, jobBank_ = 0; Ton jobTon_;
    static DWORD WINAPI Rechnen(void* p) { Sortie& o = *(Sortie*)p; SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL); while (WaitForSingleObject(o.arbeit_, INFINITE) == WAIT_OBJECT_0 && !o.fin_) { for (int d = 0; d < DUREES && !o.fin_; ++d) o.familles_[o.jobBank_][d][o.jobArt_] = CalculerFamille(o.jobArt_, d, o.jobTon_); InterlockedExchange(&o.jobFertig_, 1); SetEvent(o.reveil_); } return 0; }
    bool Nachstimmen() {   // eine Klangart nach der anderen, die gewaehlte zuerst. Die alte bleibt, solange sie noch klingt. Wahr : es bleibt etwas zu tun
        if (jobDa_) { if (!jobFertig_) return true; aktiv_[jobArt_] = jobBank_; stand_[jobArt_] = jobTon_; jobFertig_ = 0; InterlockedExchange(&jobDa_, 0); }
        Ton t; int art; AcquireSRWLockShared(&verrou_); t = wunsch_; art = std::clamp(wunschArt_, 0, STYLES - 1); ReleaseSRWLockShared(&verrou_); int s = -1; for (int i = 0; i < STYLES && s < 0; ++i) { const int k = (art + i) % STYLES; if (!(stand_[k] == t)) s = k; }
        InterlockedExchange(&bereit_, stand_[art] == t); if (s < 0) return false; const int b = 1 - aktiv_[s]; if (!Frei(s, b)) return true; jobArt_ = s; jobBank_ = b; jobTon_ = t; InterlockedExchange(&jobDa_, 1); SetEvent(arbeit_); return true; }
    void Boucle() {
        CoInitializeEx(nullptr, COINIT_MULTITHREADED); hasard_.Graine(GetTickCount());
        if (!arbeit_) arbeit_ = CreateEventW(nullptr, FALSE, FALSE, nullptr); ResetEvent(arbeit_); jobDa_ = jobFertig_ = 0; rechner_ = CreateThread(nullptr, 0, Rechnen, this, 0, nullptr);
        ULONGLONG essaiA = 0; Demande attente[32]; int na = 0;   // ceux qui attendent leur heure
        HANDLE minuteur = CreateWaitableTimerExW(nullptr, nullptr, 0x2, TIMER_ALL_ACCESS); if (!minuteur) minuteur = CreateWaitableTimerExW(nullptr, nullptr, 0, TIMER_ALL_ACCESS);   // 2 : precis au demi-millieme ; sinon l'ordinaire
        while (!fin_) {
            if (!xa_ && GetTickCount64() >= essaiA) { if (Ouvrir()) InterlockedExchange(&etat, MARCHE); else { InterlockedExchange(&etat, PANNE); essaiA = GetTickCount64() + 3000; } }   // casque debranche : on retente
            const bool offen = Nachstimmen(); double tot = 1e18; for (int i = 0; i < na; ++i) tot = std::min(tot, attente[i].quand); const double d0 = tot - Heure();
            if (d0 > 0.05) { DWORD ms = offen ? 30 : 500; if (minuteur) CancelWaitableTimer(minuteur); if (d0 < ms) { LARGE_INTEGER q; q.QuadPart = -(LONGLONG)(d0 * 10000); if (!minuteur || !SetWaitableTimer(minuteur, &q, 0, nullptr, nullptr, FALSE)) ms = (DWORD)d0; } HANDLE h[2] = { reveil_, minuteur }; WaitForMultipleObjects(minuteur ? 2 : 1, h, FALSE, ms); }
            AcquireSRWLockExclusive(&verrou_); for (; nombre_ && na < 32; --nombre_, tete_ = (tete_ + 1) % 64) attente[na++] = file_[tete_]; ReleaseSRWLockExclusive(&verrou_);
            for (int i = 0; i < na && !fin_;) { const Demande d = attente[i]; const double ici = Heure(); const bool jete = d.quand > 0 && d.serie != series_[d.source]; if (!jete && d.quand > ici + 0.2) { ++i; continue; }   // pas encore l'heure
                for (int k = i + 1; k < na; ++k) attente[k - 1] = attente[k]; --na; if (jete) { InterlockedIncrement(&annules); continue; }
                if (d.quand > 0) { const LONG us = (LONG)((ici - d.quand) * 1000); if (us > retardMax) retardMax = us; } if (!xa_ || !Jouer(d)) { InterlockedIncrement(&perdus); if (xa_) panne_.vu = 1; } }
            if (xa_ && panne_.vu) { Fermer(); InterlockedExchange(&etat, PANNE); essaiA = GetTickCount64() + 1000; }
        }
        SetEvent(arbeit_); WaitForSingleObject(rechner_, 2500); CloseHandle(rechner_); rechner_ = nullptr; if (minuteur) CloseHandle(minuteur); Fermer(); nombre_ = 0; InterlockedExchange(&etat, ARRET); CoUninitialize();
    }
};

}   // namespace sons
