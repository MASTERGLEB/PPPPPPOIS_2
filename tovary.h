#pragma once
#include <string>
#include <vector>
#include "osnova.h"

class Tovar {
protected:
    std::string nazvanie;
    double cena;
    ShtrihKod shtrihkod;
    int kolichestvo;
public:
    Tovar(std::string n, double c, ShtrihKod k) : nazvanie(n), cena(c), shtrihkod(k), kolichestvo(0) {}
    virtual ~Tovar() {}
    virtual std::string opisanie() const { return nazvanie + " (" + std::to_string((int)cena) + " rub)"; }
    virtual double itogovayaCena() const { return cena; }
    void izmenitCenu(double novaya) { if (novaya <= 0) throw NeverniyaCena(novaya); cena = novaya; }
    void dobavitNaSklad(int skolko) { kolichestvo += skolko; }
    void spisat(int skolko) { if (skolko > kolichestvo) throw NetNaSklade(nazvanie); kolichestvo -= skolko; }
    bool estVNalichii() const { return kolichestvo > 0; }
    void proveritShtrihkod() const { if (!shtrihkod.proverit()) throw NeverniyShtrihkod(shtrihkod.kodTekstom()); }
    std::string kakoeNazvanie() const { return nazvanie; }
    double kakayaCena() const { return cena; }
    int skolkoOstalos() const { return kolichestvo; }
};

class Skoroportyashchiysya : virtual public Tovar {
protected:
    Data srokGodnosti;
    double temperaturaHraneniya;
    int dneyDoSkidki;
public:
    Skoroportyashchiysya(std::string n, double c, ShtrihKod k, Data srok, double t) : Tovar(n, c, k), srokGodnosti(srok), temperaturaHraneniya(t), dneyDoSkidki(3) {}
    bool prosrochen(const Data& segodnya) const { return srokGodnosti.ranshe(segodnya); }
    void proveritSrok(const Data& segodnya) const { if (prosrochen(segodnya)) throw SrokGodnostiVyshel(nazvanie); }
    void proveritTemperaturu(double t) const { if (t > temperaturaHraneniya) throw NarushenaTemperatura(nazvanie, t); }
    double itogovayaCena() const override { return cena * 0.95; }
    void prodlitSrok(int dney) { srokGodnosti.dobavitDni(dney); }
    std::string markirovka() const { return "godno do " + srokGodnosti.dataTekstom(); }
};

class Upakovanny : virtual public Tovar {
protected:
    int vesGramm;
    std::string upakovka;
public:
    Upakovanny(std::string n, double c, ShtrihKod k, int ves, std::string upak) : Tovar(n, c, k), vesGramm(ves), upakovka(upak) {}
    double cenaZaKilogramm() const { return cena * 1000.0 / vesGramm; }
    std::string opisanie() const override { return nazvanie + ", " + std::to_string(vesGramm) + " g, " + upakovka; }
    void smenitUpakovku(std::string novaya) { upakovka = novaya; }
    std::string markirovka() const { return upakovka + ", " + std::to_string(vesGramm) + " g"; }
};

class Molochka : public Skoroportyashchiysya, public Upakovanny {
private:
    double zhirnost;
    bool bezLaktozy;
public:
    Molochka(std::string n, double c, ShtrihKod k, Data srok, double t, int ves, std::string upak, double zh, bool bl) : Tovar(n, c, k), Skoroportyashchiysya(n, c, k, srok, t), Upakovanny(n, c, k, ves, upak), zhirnost(zh), bezLaktozy(bl) {}
    using Skoroportyashchiysya::markirovka;
    std::string opisanie() const override { return Upakovanny::opisanie() + ", zhirnost " + std::to_string((int)zhirnost) + "%"; }
    bool podhoditDlyaDieti() const { return bezLaktozy; }
    std::string polnayaMarkirovka() const { return Skoroportyashchiysya::markirovka() + "; " + Upakovanny::markirovka(); }
};

class Myaso : public Skoroportyashchiysya, public Upakovanny {
private:
    std::string vid;
    bool zamorozheno;
public:
    Myaso(std::string n, double c, ShtrihKod k, Data srok, double t, int ves, std::string upak, std::string v, bool zam) : Tovar(n, c, k), Skoroportyashchiysya(n, c, k, srok, t), Upakovanny(n, c, k, ves, upak), vid(v), zamorozheno(zam) {}
    using Upakovanny::markirovka;
    std::string opisanie() const override { return Upakovanny::opisanie() + ", " + vid; }
    void zamorozit() { zamorozheno = true; }
    void razmorozit() { zamorozheno = false; }
    bool kakZamorozheno() const { return zamorozheno; }
};

class Napitok : public Upakovanny {
protected:
    int obyomMl;
    bool gazirovanny;
public:
    Napitok(std::string n, double c, ShtrihKod k, int ves, std::string upak, int obyom, bool gaz) : Tovar(n, c, k), Upakovanny(n, c, k, ves, upak), obyomMl(obyom), gazirovanny(gaz) {}
    std::string opisanie() const override { return nazvanie + ", " + std::to_string(obyomMl) + " ml" + (gazirovanny ? ", gazirovannyi" : ""); }
    int skolkoStakanov() const { return obyomMl / 250; }
};

class Alkogol : public Napitok {
private:
    double krepost;
public:
    Alkogol(std::string n, double c, ShtrihKod k, int ves, std::string upak, int obyom, bool gaz, double kr) : Tovar(n, c, k), Napitok(n, c, k, ves, upak, obyom, gaz), krepost(kr) {}
    void proveritVozrast(const Chelovek& pokupatel) const { if (pokupatel.kakojVozrast() < 18) throw VozrastnoeOgranichenie(pokupatel.polnoeImya()); }
    double itogovayaCena() const override { return cena * 1.1; }
    bool krepkiy() const { return krepost > 20; }
};

class Vypechka : public Skoroportyashchiysya {
private:
    Data dataVypechki;
    std::string nachinka;
public:
    Vypechka(std::string n, double c, ShtrihKod k, Data srok, double t, Data vypechena, std::string nach) : Tovar(n, c, k), Skoroportyashchiysya(n, c, k, srok, t), dataVypechki(vypechena), nachinka(nach) {}
    bool tolkoChtoIspechena(const Data& segodnya) const { return !segodnya.ranshe(dataVypechki) && !dataVypechki.ranshe(segodnya); }
    std::string opisanie() const override { return nazvanie + " s nachinkoi: " + nachinka; }
    void smenitNachinku(std::string novaya) { nachinka = novaya; }
};

class Sneki : public Upakovanny {
private:
    std::string vkus;
    bool ostry;
public:
    Sneki(std::string n, double c, ShtrihKod k, int ves, std::string upak, std::string v, bool o) : Tovar(n, c, k), Upakovanny(n, c, k, ves, upak), vkus(v), ostry(o) {}
    std::string opisanie() const override { return nazvanie + " so vkusom " + vkus; }
    bool podhoditDetyam() const { return !ostry; }
};

class BytovayaHimiya : public Tovar {
private:
    std::string marka;
    bool opasno;
public:
    BytovayaHimiya(std::string n, double c, ShtrihKod k, std::string m, bool o) : Tovar(n, c, k), marka(m), opasno(o) {}
    std::string opisanie() const override { return nazvanie + " (" + marka + ")"; }
    std::string predupredit() const { return opasno ? "Hranit' ot detei" : "Bezopasno"; }
};

class Sigarety : public Upakovanny {
private:
    int sigaretVPachke;
    double akciz;
public:
    Sigarety(std::string n, double c, ShtrihKod k, int ves, std::string upak, int sht, double a) : Tovar(n, c, k), Upakovanny(n, c, k, ves, upak), sigaretVPachke(sht), akciz(a) {}
    double itogovayaCena() const override { return cena + akciz; }
    void proveritVozrastSigaret(const Chelovek& pokupatel) const { if (!pokupatel.sovershennoletniy()) throw VozrastnoeOgranichenie(pokupatel.polnoeImya()); }
    int sigaretVBloke() const { return sigaretVPachke * 10; }
};

class Kategoriya {
private:
    std::string nazvanie;
    std::vector<Tovar*> tovary;
    Kategoriya* roditel;
public:
    Kategoriya(std::string n, Kategoriya* r = nullptr) : nazvanie(n), roditel(r) {}
    void dobavitTovar(Tovar* tovar) { tovary.push_back(tovar); }
    Tovar* naitiPoNazvaniyu(const std::string& n) const { for (Tovar* t : tovary) if (t->kakoeNazvanie() == n) return t; return nullptr; }
    int skolkoTovarov() const { return tovary.size(); }
    Tovar* samyDorogoy() const { Tovar* luchshiy = nullptr; for (Tovar* t : tovary) if (luchshiy == nullptr || t->kakayaCena() > luchshiy->kakayaCena()) luchshiy = t; return luchshiy; }
};

class Polka {
private:
    int nomer;
    int vmestimost;
    std::vector<Tovar*> tovary;
public:
    Polka(int n, int v) : nomer(n), vmestimost(v) {}
    void polozhit(Tovar* tovar) { if ((int)tovary.size() >= vmestimost) throw SkladPerepolnen("polka " + std::to_string(nomer)); tovary.push_back(tovar); }
    Tovar* vzyat(int index) { Tovar* t = tovary[index]; tovary.erase(tovary.begin() + index); return t; }
    int zapolnennost() const { return tovary.size() * 100 / vmestimost; }
    Tovar* naiti(const std::string& n) const { for (Tovar* t : tovary) if (t->kakoeNazvanie() == n) return t; return nullptr; }
    int kakayaVmestimost() const { return vmestimost; }
};

class Prohod {
private:
    int nomer;
    Kategoriya* kategoriya;
    std::vector<Polka> polki;
public:
    Prohod(int n, Kategoriya* k) : nomer(n), kategoriya(k) {}
    void dobavitPolku(const Polka& polka) { polki.push_back(polka); }
    int obshayaVmestimost() const { int s = 0; for (const Polka& p : polki) s += p.kakayaVmestimost(); return s; }
    Tovar* naitiTovar(const std::string& n) const { for (const Polka& p : polki) { Tovar* t = p.naiti(n); if (t != nullptr) return t; } return nullptr; }
    Polka& poslednyayaPolka() { return polki.back(); }
};

class Holodilnik {
private:
    double temperatura;
    int vmestimost;
    std::vector<Skoroportyashchiysya*> produkty;
public:
    Holodilnik(double t, int v) : temperatura(t), vmestimost(v) {}
    void polozhitProdukt(Skoroportyashchiysya* produkt) { if ((int)produkty.size() >= vmestimost) throw SkladPerepolnen("holodilnik"); produkty.push_back(produkt); }
    void proveritVseProdukty() const { for (Skoroportyashchiysya* p : produkty) p->proveritTemperaturu(temperatura); }
    int ochistitProsrochennye(const Data& segodnya) { int udaleno = 0; for (size_t i = 0; i < produkty.size(); ) { if (produkty[i]->prosrochen(segodnya)) { produkty.erase(produkty.begin() + i); udaleno++; } else i++; } return udaleno; }
    void izmenitTemperaturu(double novaya) { temperatura = novaya; }
};

class Sklad {
private:
    Adres adres;
    int vmestimost;
    std::vector<Tovar*> tovary;
public:
    Sklad(Adres a, int v) : adres(a), vmestimost(v) {}
    void prinyat(Tovar* tovar) { if ((int)tovary.size() >= vmestimost) throw SkladPerepolnen(adres.polny()); tovary.push_back(tovar); }
    Tovar* vydat(const std::string& n) { for (size_t i = 0; i < tovary.size(); i++) if (tovary[i]->kakoeNazvanie() == n) { Tovar* t = tovary[i]; tovary.erase(tovary.begin() + i); return t; } throw NetNaSklade(n); }
    int svobodnoMesta() const { return vmestimost - (int)tovary.size(); }
    int inventarizaciya() const { int summa = 0; for (Tovar* t : tovary) summa += t->skolkoOstalos(); return summa; }
};

class Postavshik {
private:
    std::string nazvanie;
    Adres adres;
    double reiting;
public:
    Postavshik(std::string n, Adres a, double r) : nazvanie(n), adres(a), reiting(r) {}
    void povysitReiting() { if (reiting < 5) reiting += 0.5; }
    void ponizitReiting() { if (reiting > 0) reiting -= 0.5; }
    bool nadezhen() const { return reiting >= 4; }
    std::string kakoyPostavshik() const { return nazvanie; }
};

class Postavka {
private:
    Postavshik* postavshik;
    Data data;
    std::vector<Tovar*> tovary;
    double summa;
public:
    Postavka(Postavshik* p, Data d) : postavshik(p), data(d), summa(0) {}
    void dobavitTovar(Tovar* tovar) { tovary.push_back(tovar); summa += tovar->kakayaCena() * tovar->skolkoOstalos(); }
    void proveritTovary() const { for (Tovar* t : tovary) t->proveritShtrihkod(); }
    void prinyatNaSklad(Sklad& sklad) { for (Tovar* t : tovary) sklad.prinyat(t); }
    double stoimost() const { return summa; }
};

class ZakazPostavshiku {
private:
    int nomer;
    Postavshik* postavshik;
    double summa;
    bool otpravlen;
public:
    ZakazPostavshiku(int n, Postavshik* p) : nomer(n), postavshik(p), summa(0), otpravlen(false) {}
    void dobavitStroku(Tovar* tovar, int skolko) { summa += tovar->kakayaCena() * skolko; }
    void otpravit() { otpravlen = true; }
    void otmenit() { otpravlen = false; summa = 0; }
    bool uzheOtpravlen() const { return otpravlen; }
};

class Akciya {
private:
    std::string nazvanie;
    int procent;
    Data deistvuetDo;
public:
    Akciya(std::string n, int p, Data d) : nazvanie(n), procent(p), deistvuetDo(d) {}
    bool deistvuetLi(const Data& segodnya) const { return !deistvuetDo.ranshe(segodnya); }
    double primenit(double cena) const { if (procent <= 0 || procent > 90) throw NeverniyaAkciya(nazvanie); return cena * (100 - procent) / 100.0; }
    void prodlit(int dney) { deistvuetDo.dobavitDni(dney); }
};

class Kupon {
private:
    std::string kod;
    double summaSkidki;
    bool ispolzovan;
public:
    Kupon(std::string k, double s) : kod(k), summaSkidki(s), ispolzovan(false) {}
    double ispolzovat() { if (ispolzovan) throw NeverniyaAkciya(kod); ispolzovan = true; return summaSkidki; }
    bool eshyoDeistvuet() const { return !ispolzovan; }
    void sbrosit() { ispolzovan = false; }
};

class PraysList {
private:
    std::vector<Tovar*> tovary;
    Data dataObnovleniya;
public:
    PraysList(Data d) : dataObnovleniya(d) {}
    void dobavitVPrays(Tovar* tovar) { tovary.push_back(tovar); }
    double naitiCenu(const std::string& n) const { for (Tovar* t : tovary) if (t->kakoeNazvanie() == n) return t->kakayaCena(); throw NetNaSklade(n); }
    void obnovit(const Data& novaya) { dataObnovleniya = novaya; }
};
