#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "tovary.h"

class KorzinaStroka {
private:
    Tovar* tovar;
    int kolichestvo;
public:
    KorzinaStroka(Tovar* t, int k) : tovar(t), kolichestvo(k) {}
    double summa() const { return tovar->itogovayaCena() * kolichestvo; }
    void uvelichit(int skolko) { kolichestvo += skolko; }
    void umenshit(int skolko) { kolichestvo -= skolko; if (kolichestvo < 0) kolichestvo = 0; }
    Tovar* kakoyTovar() const { return tovar; }
};

class Korzina {
private:
    std::vector<KorzinaStroka> stroki;
    Akciya* akciya;
    Kupon* kupon;
public:
    Korzina() : akciya(nullptr), kupon(nullptr) {}
    void dobavit(Tovar* tovar, int skolko) { for (KorzinaStroka& st : stroki) if (st.kakoyTovar() == tovar) { st.uvelichit(skolko); return; } stroki.push_back(KorzinaStroka(tovar, skolko)); }
    void ubrat(const std::string& n) { for (size_t i = 0; i < stroki.size(); i++) if (stroki[i].kakoyTovar()->kakoeNazvanie() == n) { stroki.erase(stroki.begin() + i); return; } }
    double podschitat() const { double s = 0; for (const KorzinaStroka& st : stroki) s += st.summa(); if (akciya != nullptr) s = akciya->primenit(s); return s; }
    void ochistit() { stroki.clear(); }
    void proveritNePustaya() const { if (stroki.empty()) throw PustayaKorzina(); }
    void primenitKupon(Kupon* k) { kupon = k; }
    void primenitAkciyu(Akciya* a) { akciya = a; }
    double itogSKuponom() { double s = podschitat(); if (kupon != nullptr) s -= kupon->ispolzovat(); return s < 0 ? 0 : s; }
    int kolichestvoPozicij() const { return stroki.size(); }
};

class Chek {
private:
    int nomer;
    Data data;
    Korzina korzina;
    double summa;
public:
    Chek(int n, Data d, Korzina k) : nomer(n), data(d), korzina(k), summa(k.podschitat()) {}
    void napechatat() const { std::cout << "Chek #" << nomer << " ot " << data.dataTekstom() << " summa " << summa << "\n"; }
    void dobavitSkidku(double skidka) { summa -= skidka; }
    double itogo() const { return summa; }
};

class Oplata {
protected:
    double summa;
    bool provedena;
public:
    Oplata(double s) : summa(s), provedena(false) {}
    virtual ~Oplata() {}
    virtual void provesti() = 0;
    virtual std::string tip() const = 0;
    void otmenit() { provedena = false; }
    bool uspeshna() const { return provedena; }
    double kakayaSumma() const { return summa; }
};

class Nalichnye : public Oplata {
private:
    double dano;
public:
    Nalichnye(double s, double d) : Oplata(s), dano(d) {}
    void provesti() override { if (dano < summa) throw NedostatochnoDeneg(summa, dano); provedena = true; }
    std::string tip() const override { return "nalichnye"; }
    double sdacha() const { return dano - summa; }
};

class Karta : public Oplata {
private:
    std::string nomerKarty;
    int pin;
    int popytki;
    double limit;
public:
    Karta(double s, std::string nomer, int p, double l) : Oplata(s), nomerKarty(nomer), pin(p), popytki(0), limit(l) {}
    void provesti() override { if (popytki >= 3) throw OplataOtklonena("karta zablokirovana"); if (summa > limit) throw OplataOtklonena("prevyshen limit"); provedena = true; }
    std::string tip() const override { return "karta " + nomerKarty; }
    void vvestiPin(int vvedenny) { if (vvedenny == pin) popytki = 0; else popytki++; }
};

class Telefon : public Oplata {
private:
    std::string nomer;
    int kodPodtverzhdeniya;
    bool podtverzhdeno;
public:
    Telefon(double s, std::string n, int kod) : Oplata(s), nomer(n), kodPodtverzhdeniya(kod), podtverzhdeno(false) {}
    void provesti() override { if (!podtverzhdeno) throw OplataOtklonena("net podtverzhdeniya"); provedena = true; }
    std::string tip() const override { return "telefon " + nomer; }
    void podtverdit(int kod) { podtverzhdeno = (kod == kodPodtverzhdeniya); }
};

class Vozvrat {
private:
    Chek* chek;
    std::string prichina;
    double summa;
    bool odobren;
public:
    Vozvrat(Chek* c, std::string p) : chek(c), prichina(p), summa(c->itogo()), odobren(false) {}
    void oformit() { summa = chek->itogo(); }
    void odobrit() { odobren = true; }
    void otklonit() { odobren = false; summa = 0; }
    bool kakOdobren() const { return odobren; }
};
