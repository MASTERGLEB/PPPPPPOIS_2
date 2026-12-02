#pragma once
#include <string>
#include "tovary.h"
#include "prodazha.h"

class Sotrudnik : virtual public Chelovek {
protected:
    int tabelnyNomer;
    double zarplata;
    Data dataPriema;
public:
    Sotrudnik(std::string i, std::string f, int v, int nomer, double zp) : Chelovek(i, f, v), tabelnyNomer(nomer), zarplata(zp), dataPriema(1, 9, 2026) {}
    virtual double raschitatZarplatu() const { return zarplata; }
    virtual std::string dolzhnost() const { return "sotrudnik"; }
    void povysitZarplatu(double procent) { zarplata += zarplata * procent / 100.0; }
    std::string predstavitsya() const override { return Chelovek::predstavitsya() + " [" + dolzhnost() + "]"; }
    int kakoyTabelny() const { return tabelnyNomer; }
};

class Kassir : virtual public Sotrudnik {
protected:
    int chasyVSmene;
    double summaVKasse;
public:
    Kassir(std::string i, std::string f, int v, int nomer, double zp, int chasy) : Chelovek(i, f, v), Sotrudnik(i, f, v, nomer, zp), chasyVSmene(chasy), summaVKasse(0) {}
    void prinyatDengi(double summa) { summaVKasse += summa; }
    void vydatSdachu(double summa) { if (summa > summaVKasse) throw NedostatochnoDeneg(summa, summaVKasse); summaVKasse -= summa; }
    std::string nachatSmenu() { return "Kassir otkryl smenu na " + std::to_string(chasyVSmene) + " chasov"; }
    std::string dolzhnost() const override { return "kassir"; }
    double kakayaSummaVKasse() const { return summaVKasse; }
};

class Menedzher : virtual public Sotrudnik {
protected:
    double premiya;
    std::string otdel;
public:
    Menedzher(std::string i, std::string f, int v, int nomer, double zp, double pr, std::string o) : Chelovek(i, f, v), Sotrudnik(i, f, v, nomer, zp), premiya(pr), otdel(o) {}
    void naznachitPremiyu(double summa) { premiya = summa; }
    double raschitatZarplatu() const override { return zarplata + premiya; }
    void utverditZakaz(ZakazPostavshiku& zakaz) { zakaz.otpravit(); }
    std::string nachatSmenu() { return "Menedzher proveril otdel " + otdel; }
    std::string dolzhnost() const override { return "menedzher"; }
};

class Kladovshchik : public Sotrudnik {
private:
    std::string zona;
    int perenesenoTovarov;
public:
    Kladovshchik(std::string i, std::string f, int v, int nomer, double zp, std::string z) : Chelovek(i, f, v), Sotrudnik(i, f, v, nomer, zp), zona(z), perenesenoTovarov(0) {}
    void perenesti(int skolko) { perenesenoTovarov += skolko; }
    std::string dolzhnost() const override { return "kladovshchik zony " + zona; }
    void sbrositSchetchik() { perenesenoTovarov = 0; }
};

class Ohrannik : public Sotrudnik {
private:
    int nomerPosta;
    bool napostu;
public:
    Ohrannik(std::string i, std::string f, int v, int nomer, double zp, int post) : Chelovek(i, f, v), Sotrudnik(i, f, v, nomer, zp), nomerPosta(post), napostu(false) {}
    void zastupitNaPost() { napostu = true; }
    void ujtiSPosta() { napostu = false; }
    std::string dolzhnost() const override { return "ohrannik, post " + std::to_string(nomerPosta); }
    bool kakNaPostu() const { return napostu; }
};

class StarshiyKassir : public Kassir, public Menedzher {
private:
    int podchinennyh;
public:
    StarshiyKassir(std::string i, std::string f, int v, int nomer, double zp, int chasy, double pr, std::string o, int p) : Chelovek(i, f, v), Sotrudnik(i, f, v, nomer, zp), Kassir(i, f, v, nomer, zp, chasy), Menedzher(i, f, v, nomer, zp, pr, o), podchinennyh(p) {}
    using Kassir::nachatSmenu;
    std::string dolzhnost() const override { return "starshiy kassir"; }
    double raschitatZarplatu() const override { return Menedzher::raschitatZarplatu() + podchinennyh * 50; }
    void dobavitPodchinennogo() { podchinennyh++; }
    std::string nachatSmenuMenedzhera() { return Menedzher::nachatSmenu(); }
};

class Pokupatel : public Chelovek {
protected:
    double koshelek;
    int nomerKarty;
    Korzina korzina;
public:
    Pokupatel(std::string i, std::string f, int v, double k, int karta) : Chelovek(i, f, v), koshelek(k), nomerKarty(karta) {}
    void polozhitVKorzinu(Tovar* tovar, int skolko) { korzina.dobavit(tovar, skolko); }
    bool hvatitLiDeneg() const { return koshelek >= korzina.podschitat(); }
    void popolnitKoshelek(double summa) { koshelek += summa; }
    void zaplatit(Oplata& oplata) { double summa = korzina.podschitat(); if (koshelek < summa) throw NedostatochnoDeneg(summa, koshelek); oplata.provesti(); koshelek -= summa; }
    Korzina& kakayaKorzina() { return korzina; }
};

class LoyalnyPokupatel : public Pokupatel {
protected:
    int ballyi;
    int uroven;
public:
    LoyalnyPokupatel(std::string i, std::string f, int v, double k, int karta) : Pokupatel(i, f, v, k, karta), ballyi(0), uroven(1) {}
    void nachislitBally(double summa) { ballyi += (int)(summa / 10); if (ballyi >= 100) uroven = 2; }
    bool mozhnoSpisat(int skolko) const { return ballyi >= skolko; }
    double skidka() const { return uroven * 2.0; }
};

class VipPokupatel : protected LoyalnyPokupatel {
private:
    double procentSkidki;
    Menedzher* lichnyMenedzher;
public:
    VipPokupatel(std::string i, std::string f, int v, double k, int karta, double proc, Menedzher* m) : LoyalnyPokupatel(i, f, v, k, karta), procentSkidki(proc), lichnyMenedzher(m) {}
    using LoyalnyPokupatel::nachislitBally;
    using LoyalnyPokupatel::skidka;
    using LoyalnyPokupatel::predstavitsya;
    void naznachitMenedzhera(Menedzher* m) { lichnyMenedzher = m; }
    double vipSkidka() const { return skidka() + procentSkidki; }
    std::string kakoyMenedzher() const { return lichnyMenedzher != nullptr ? lichnyMenedzher->polnoeImya() : "net"; }
};

class KartaLoyalnosti {
private:
    int nomer;
    Pokupatel* vladelec;
    int ballyi;
    bool zablokirovana;
    Data dataVypuska;
public:
    KartaLoyalnosti(int n, Pokupatel* v, Data d) : nomer(n), vladelec(v), ballyi(0), zablokirovana(false), dataVypuska(d) {}
    void nachislit(int skolko) { if (!zablokirovana) ballyi += skolko; }
    void spisat(int skolko) { if (skolko > ballyi) throw NedostatochnoDeneg(skolko, ballyi); ballyi -= skolko; }
    void blokirovat() { zablokirovana = true; }
    void razblokirovat() { zablokirovana = false; }
};

class Otzyv {
private:
    Pokupatel* avtor;
    int ocenka;
    std::string tekst;
public:
    Otzyv(Pokupatel* a, int o, std::string t) : avtor(a), ocenka(o), tekst(t) {}
    bool horoshiy() const { return ocenka >= 4; }
    void izmenitOcenku(int novaya) { ocenka = novaya; }
    std::string kratko() const { return std::to_string(ocenka) + "/5: " + tekst; }
};
