#pragma once
#include <string>
#include <vector>
#include "lyudi.h"

class Terminal {
protected:
    int nomer;
    bool vklyuchen;
    std::string mesto;
public:
    Terminal(int n, std::string m) : nomer(n), vklyuchen(false), mesto(m) {}
    void vklyuchit() { vklyuchen = true; }
    void vyklyuchit() { vklyuchen = false; }
    std::string status() const { return vklyuchen ? "rabotaet" : "vyklyuchen"; }
};

class Kassa : public Terminal {
private:
    double dengiVKasse;
    Kassir* kassir;
    bool otkryta;
public:
    Kassa(int n, std::string m) : Terminal(n, m), dengiVKasse(0), kassir(nullptr), otkryta(false) {}
    void otkryt(Kassir* k) { kassir = k; otkryta = true; vklyuchit(); }
    void zakryt() { otkryta = false; kassir = nullptr; vyklyuchit(); }
    void obsluzhit(Pokupatel& pokupatel, Oplata& oplata) { if (!otkryta) throw KassaZakryta(nomer); pokupatel.zaplatit(oplata); dengiVKasse += oplata.kakayaSumma(); if (kassir != nullptr) kassir->prinyatDengi(oplata.kakayaSumma()); }
    bool kakOtkryta() const { return otkryta; }
};

class Samoobsluzhivanie : private Terminal {
private:
    Korzina* korzina;
    int otskanirovano;
public:
    Samoobsluzhivanie(int n, std::string m, Korzina* k) : Terminal(n, m), korzina(k), otskanirovano(0) {}
    using Terminal::vklyuchit;
    using Terminal::status;
    void skanirovat(Tovar* tovar) { if (!vklyuchen) throw KassaZakryta(nomer); korzina->dobavit(tovar, 1); otskanirovano++; }
    double zavershit() { korzina->proveritNePustaya(); return korzina->podschitat(); }
};

class Skaner {
private:
    std::string model;
    bool aktiven;
    std::string poslednyKod;
public:
    Skaner(std::string m) : model(m), aktiven(false) {}
    bool schitat(const ShtrihKod& kod) { if (!aktiven || !kod.proverit()) return false; poslednyKod = kod.kodTekstom(); return true; }
    void vklyuchitLazer() { aktiven = true; }
    void vyklyuchitLazer() { aktiven = false; }
};

class Vesy {
private:
    double maksVes;
    double tara;
    double tekushiyVes;
public:
    Vesy(double m, double t) : maksVes(m), tara(t), tekushiyVes(0) {}
    void vzvesit(double ves) { tekushiyVes = ves; }
    void obnulit() { tekushiyVes = 0; }
    bool perevesy() const { return tekushiyVes > maksVes; }
    double chistyVes() const { return tekushiyVes - tara; }
};

class Kamera {
private:
    int nomer;
    bool zapis;
    std::string mesto;
public:
    Kamera(int n, std::string m) : nomer(n), zapis(false), mesto(m) {}
    void nachatZapis() { zapis = true; }
    void ostanovitZapis() { zapis = false; }
    void smenitMesto(std::string novoe) { mesto = novoe; }
    bool idetZapis() const { return zapis; }
};

class SistemaOhrany {
private:
    std::vector<Kamera*> kamery;
    bool vklyuchena;
    Ohrannik* ohrannik;
public:
    SistemaOhrany() : vklyuchena(false), ohrannik(nullptr) {}
    void dobavitKameru(Kamera* kamera) { kamery.push_back(kamera); }
    void vklyuchitOhranu() { vklyuchena = true; for (Kamera* k : kamery) k->nachatZapis(); }
    void trevoga() { for (Kamera* k : kamery) k->nachatZapis(); if (ohrannik != nullptr) ohrannik->zastupitNaPost(); }
    void naznachitOhrannika(Ohrannik* o) { ohrannik = o; }
};

class Smena {
private:
    Sotrudnik* sotrudnik;
    int nachalo;
    int konec;
public:
    Smena(Sotrudnik* s, int n, int k) : sotrudnik(s), nachalo(n), konec(k) {}
    int dlitelnost() const { return konec - nachalo; }
    void sdvinut(int chasov) { nachalo += chasov; konec += chasov; }
    bool pereraboika() const { return dlitelnost() > 12; }
    Sotrudnik* kakoySotrudnik() const { return sotrudnik; }
};

class Raspisanie {
private:
    std::vector<Smena> smeny;
    Menedzher* otvetstvenny;
public:
    Raspisanie() : otvetstvenny(nullptr) {}
    void dobavitSmenu(const Smena& smena) { smeny.push_back(smena); }
    int vsegoChasov() const { int s = 0; for (const Smena& sm : smeny) s += sm.dlitelnost(); return s; }
    void naznachitOtvetstvennogo(Menedzher* m) { otvetstvenny = m; }
};

class Vedomost {
private:
    std::vector<Sotrudnik*> sotrudniki;
    Data data;
    double itog;
public:
    Vedomost(Data d) : data(d), itog(0) {}
    void dobavitSotrudnika(Sotrudnik* s) { sotrudniki.push_back(s); }
    double poschitatVseZarplaty() { itog = 0; for (Sotrudnik* s : sotrudniki) itog += s->raschitatZarplatu(); return itog; }
    Sotrudnik* naitiSotrudnika(int nomer) const { for (Sotrudnik* s : sotrudniki) if (s->kakoyTabelny() == nomer) return s; throw SotrudnikNeNaiden(nomer); }
};
