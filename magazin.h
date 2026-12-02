#pragma once
#include <string>
#include <vector>
#include "oborudovanie.h"

class Otchet {
protected:
    std::string zagolovok;
    Data data;
    std::string tekst;
public:
    Otchet(std::string z, Data d) : zagolovok(z), data(d) {}
    virtual ~Otchet() {}
    void dopisat(const std::string& stroka) { tekst += stroka + "\n"; }
    void pokazat() const { std::cout << zagolovok << " (" << data.dataTekstom() << ")\n" << tekst; }
    void ochistitTekst() { tekst = ""; }
};

class OtchetOProdazhah : public Otchet {
private:
    double vyruchka;
    int kolichestvoChekov;
public:
    OtchetOProdazhah(Data d) : Otchet("Otchet o prodazhah", d), vyruchka(0), kolichestvoChekov(0) {}
    void dobavitChek(const Chek& chek) { vyruchka += chek.itogo(); kolichestvoChekov++; }
    double srednyChek() const { return kolichestvoChekov == 0 ? 0 : vyruchka / kolichestvoChekov; }
    void sformirovat() { dopisat("Vyruchka: " + std::to_string(vyruchka)); dopisat("Chekov: " + std::to_string(kolichestvoChekov)); }
};

class Magazin {
private:
    std::string nazvanie;
    Adres adres;
    Sklad sklad;
    PraysList praysList;
    std::vector<Kassa*> kassy;
    std::vector<Prohod> prohody;
    std::vector<Chek> cheki;
public:
    Magazin(std::string n, Adres a, int vmestimost) : nazvanie(n), adres(a), sklad(a, vmestimost), praysList(Data(1, 11, 2026)) {}
    void dobavitKassu(Kassa* kassa) { kassy.push_back(kassa); }
    Kassa* naitiOtkrytuyuKassu() const { for (Kassa* k : kassy) if (k->kakOtkryta()) return k; throw KassaZakryta(0); }
    void dobavitProhod(const Prohod& prohod) { prohody.push_back(prohod); }
    void zapisatChek(const Chek& chek) { cheki.push_back(chek); }
    double vyruchkaZaDen() const { double s = 0; for (const Chek& c : cheki) s += c.itogo(); return s; }
    Sklad& kakoySklad() { return sklad; }
    PraysList& kakoyPrays() { return praysList; }
};
