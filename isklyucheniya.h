#pragma once
#include <stdexcept>
#include <string>

class OshibkaMagazina : public std::runtime_error {
public:
    OshibkaMagazina(const std::string& tekst) : std::runtime_error(tekst) {}
};

class NetNaSklade : public OshibkaMagazina {
public:
    NetNaSklade(const std::string& tovar) : OshibkaMagazina("Net na sklade: " + tovar) {}
};

class SrokGodnostiVyshel : public OshibkaMagazina {
public:
    SrokGodnostiVyshel(const std::string& tovar) : OshibkaMagazina("Srok godnosti vyshel: " + tovar) {}
};

class NedostatochnoDeneg : public OshibkaMagazina {
public:
    NedostatochnoDeneg(double nuzhno, double est) : OshibkaMagazina("Nedostatochno deneg: nuzhno " + std::to_string(nuzhno) + ", est " + std::to_string(est)) {}
};

class NeverniyShtrihkod : public OshibkaMagazina {
public:
    NeverniyShtrihkod(const std::string& kod) : OshibkaMagazina("Neverniy shtrihkod: " + kod) {}
};

class VozrastnoeOgranichenie : public OshibkaMagazina {
public:
    VozrastnoeOgranichenie(const std::string& kto) : OshibkaMagazina("Pokupatel mladshe 18 let: " + kto) {}
};

class OplataOtklonena : public OshibkaMagazina {
public:
    OplataOtklonena(const std::string& prichina) : OshibkaMagazina("Oplata otklonena: " + prichina) {}
};

class NeverniyaCena : public OshibkaMagazina {
public:
    NeverniyaCena(double cena) : OshibkaMagazina("Neverniya cena: " + std::to_string(cena)) {}
};

class SkladPerepolnen : public OshibkaMagazina {
public:
    SkladPerepolnen(const std::string& gde) : OshibkaMagazina("Net mesta: " + gde) {}
};

class SotrudnikNeNaiden : public OshibkaMagazina {
public:
    SotrudnikNeNaiden(int nomer) : OshibkaMagazina("Sotrudnik ne naiden, nomer " + std::to_string(nomer)) {}
};

class PustayaKorzina : public OshibkaMagazina {
public:
    PustayaKorzina() : OshibkaMagazina("Korzina pusta") {}
};

class KassaZakryta : public OshibkaMagazina {
public:
    KassaZakryta(int nomer) : OshibkaMagazina("Kassa zakryta, nomer " + std::to_string(nomer)) {}
};

class NeverniyaAkciya : public OshibkaMagazina {
public:
    NeverniyaAkciya(const std::string& nazvanie) : OshibkaMagazina("Neverniya akciya ili kupon: " + nazvanie) {}
};

class NarushenaTemperatura : public OshibkaMagazina {
public:
    NarushenaTemperatura(const std::string& tovar, double t) : OshibkaMagazina("Narushena temperatura hraneniya " + tovar + ": " + std::to_string(t)) {}
};
