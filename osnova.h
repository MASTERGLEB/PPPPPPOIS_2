#pragma once
#include <string>
#include "isklyucheniya.h"

class Data {
private:
    int den;
    int mesyac;
    int god;
public:
    Data(int d = 1, int m = 1, int g = 2026) : den(d), mesyac(m), god(g) {}
    bool ranshe(const Data& drugaya) const { if (god != drugaya.god) return god < drugaya.god; if (mesyac != drugaya.mesyac) return mesyac < drugaya.mesyac; return den < drugaya.den; }
    void dobavitDni(int skolko) { den += skolko; while (den > 30) { den -= 30; mesyac++; } while (mesyac > 12) { mesyac -= 12; god++; } }
    std::string dataTekstom() const { return std::to_string(den) + "." + std::to_string(mesyac) + "." + std::to_string(god); }
};

class Adres {
private:
    std::string ulica;
    std::string gorod;
    int dom;
public:
    Adres(std::string u = "", std::string g = "", int d = 0) : ulica(u), gorod(g), dom(d) {}
    std::string polny() const { return gorod + ", " + ulica + ", " + std::to_string(dom); }
    bool togoZheGoroda(const Adres& drugoy) const { return gorod == drugoy.gorod; }
    void pereehat(std::string novayaUlica, int novyDom) { ulica = novayaUlica; dom = novyDom; }
};

class ShtrihKod {
private:
    std::string kod;
public:
    ShtrihKod(std::string k = "") : kod(k) {}
    bool proverit() const { if (kod.size() != 13) return false; for (char c : kod) if (c < '0' || c > '9') return false; return true; }
    std::string strana() const { return kod.substr(0, 3); }
    std::string kodTekstom() const { return kod; }
};

class Chelovek {
protected:
    std::string imya;
    std::string familiya;
    int vozrast;
public:
    Chelovek(std::string i, std::string f, int v) : imya(i), familiya(f), vozrast(v) {}
    virtual ~Chelovek() {}
    virtual std::string predstavitsya() const { return imya + " " + familiya; }
    bool sovershennoletniy() const { return vozrast >= 18; }
    void imeninyi() { vozrast++; }
    std::string polnoeImya() const { return familiya + " " + imya; }
    int kakojVozrast() const { return vozrast; }
};
