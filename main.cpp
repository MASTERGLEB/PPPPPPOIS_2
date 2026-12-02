#include <iostream>
#include "magazin.h"

int main() {
    Data segodnya(29, 11, 2026);
    Magazin magazin("Zvezda", Adres("Lenina", "Minsk", 15), 100);

    Molochka moloko("Moloko", 3.5, ShtrihKod("4810000000011"), Data(2, 12, 2026), 6, 900, "paket", 3.2, false);
    Myaso kurica("Kurica", 12.0, ShtrihKod("4810000000028"), Data(1, 12, 2026), 4, 1000, "lotok", "kurica", false);
    Napitok voda("Voda", 1.2, ShtrihKod("4810000000035"), 1500, "butylka", 1500, false);
    Alkogol vino("Vino", 25.0, ShtrihKod("4810000000042"), 750, "butylka", 750, false, 12.0);
    Vypechka bulochka("Bulochka", 1.0, ShtrihKod("4810000000059"), Data(30, 11, 2026), 20, Data(29, 11, 2026), "vishnya");
    Sneki chipsy("Chipsy", 2.5, ShtrihKod("4810000000066"), 150, "pachka", "syr", false);
    BytovayaHimiya poroshok("Poroshok", 9.9, ShtrihKod("4810000000073"), "Lotos", true);
    Sigarety sigarety("Sigarety", 6.0, ShtrihKod("4810000000080"), 40, "pachka", 20, 1.5);

    std::vector<Tovar*> tovary = {&moloko, &kurica, &voda, &vino, &bulochka, &chipsy, &poroshok, &sigarety};
    for (Tovar* t : tovary) {
        t->dobavitNaSklad(20);
        magazin.kakoySklad().prinyat(t);
        magazin.kakoyPrays().dobavitVPrays(t);
        std::cout << t->opisanie() << " -> " << t->itogovayaCena() << "\n";
    }

    std::cout << moloko.markirovka() << "\n";
    std::cout << kurica.markirovka() << "\n";
    std::cout << moloko.polnayaMarkirovka() << "\n";

    Kategoriya molochnye("Molochnye");
    molochnye.dobavitTovar(&moloko);
    Prohod prohod(1, &molochnye);
    Polka polka(1, 10);
    polka.polozhit(&moloko);
    prohod.dobavitPolku(polka);
    magazin.dobavitProhod(prohod);
    std::cout << "Zapolnennost polki: " << polka.zapolnennost() << "%\n";

    Holodilnik holodilnik(3, 10);
    holodilnik.polozhitProdukt(&moloko);
    holodilnik.polozhitProdukt(&kurica);
    holodilnik.proveritVseProdukty();

    Kassir kassir("Anna", "Ivanova", 25, 1, 1000, 8);
    Menedzher menedzher("Petr", "Sidorov", 40, 2, 2000, 500, "produkty");
    StarshiyKassir starshiy("Olga", "Smirnova", 35, 3, 1500, 8, 300, "kassy", 4);
    Kladovshchik kladovshchik("Ivan", "Kuznecov", 30, 4, 900, "A");
    Ohrannik ohrannik("Sergei", "Volkov", 45, 5, 1100, 1);

    std::vector<Sotrudnik*> sotrudniki = {&kassir, &menedzher, &starshiy, &kladovshchik, &ohrannik};
    Vedomost vedomost(segodnya);
    for (Sotrudnik* s : sotrudniki) {
        vedomost.dobavitSotrudnika(s);
        std::cout << s->predstavitsya() << ", zarplata " << s->raschitatZarplatu() << "\n";
    }
    std::cout << "Vsego zarplat: " << vedomost.poschitatVseZarplaty() << "\n";
    std::cout << starshiy.nachatSmenu() << "\n";
    std::cout << starshiy.nachatSmenuMenedzhera() << "\n";

    Pokupatel pokupatel("Mikhail", "Petrov", 30, 100, 111);
    pokupatel.polozhitVKorzinu(&moloko, 2);
    pokupatel.polozhitVKorzinu(&bulochka, 3);
    Kassa kassa(1, "vhod");
    kassa.otkryt(&kassir);
    magazin.dobavitKassu(&kassa);
    double summa = pokupatel.kakayaKorzina().podschitat();
    Nalichnye nalichnye(summa, 50);
    kassa.obsluzhit(pokupatel, nalichnye);
    Chek chek(1, segodnya, pokupatel.kakayaKorzina());
    chek.napechatat();
    magazin.zapisatChek(chek);
    OtchetOProdazhah otchet(segodnya);
    otchet.dobavitChek(chek);
    otchet.sformirovat();
    otchet.pokazat();

    VipPokupatel vip("Elena", "Lebedeva", 28, 500, 222, 5, &menedzher);
    vip.nachislitBally(2000);
    std::cout << vip.predstavitsya() << ", skidka " << vip.vipSkidka() << ", menedzher " << vip.kakoyMenedzher() << "\n";

    Korzina korzinaKioska;
    Samoobsluzhivanie kiosk(1, "zal", &korzinaKioska);
    kiosk.vklyuchit();
    std::cout << "Kiosk " << kiosk.status() << "\n";
    kiosk.skanirovat(&voda);
    std::cout << "Itog kioska: " << kiosk.zavershit() << "\n";

    std::vector<Oplata*> oplaty;
    Nalichnye o1(10, 20);
    Karta o2(10, "4000", 1234, 100);
    Telefon o3(10, "+375291234567", 777);
    o3.podtverdit(777);
    oplaty.push_back(&o1);
    oplaty.push_back(&o2);
    oplaty.push_back(&o3);
    for (Oplata* o : oplaty) {
        o->provesti();
        std::cout << "Oplata " << o->tip() << " uspeshna: " << o->uspeshna() << "\n";
    }

    std::cout << "\nIsklyucheniya\n";
    Pokupatel rebenok("Kolya", "Ivanov", 12, 10, 333);
    Korzina pustaya;
    Kupon kupon("SALE5", 5);
    Akciya plohayaAkciya("Nulevaya", 0, Data(1, 1, 2027));
    Postavshik postavshik("Molokozavod", Adres("Zavodskaya", "Minsk", 1), 4.5);
    Sklad malenkiySklad(Adres("Mira", "Minsk", 3), 0);
    Karta zablokirovannaya(10, "5000", 1111, 100);
    Skoroportyashchiysya* skoroport[] = {&moloko};
    Vedomost pustayaVedomost(segodnya);
    Magazin zakrytyMagazin("Zakrytyi", Adres("Mira", "Minsk", 3), 1);
    Kassa zakrytayaKassa(9, "zapas");
    Sigarety plohieSigarety("Plohie", 6.0, ShtrihKod("123"), 40, "pachka", 20, 1.5);

    try { voda.spisat(1000); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { moloko.proveritSrok(Data(10, 12, 2026)); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { Nalichnye malo(100, 1); malo.provesti(); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { plohieSigarety.proveritShtrihkod(); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { vino.proveritVozrast(rebenok); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { for (int i = 0; i < 3; i++) zablokirovannaya.vvestiPin(0); zablokirovannaya.provesti(); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { voda.izmenitCenu(-5); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { malenkiySklad.prinyat(&voda); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { pustayaVedomost.naitiSotrudnika(99); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { pustaya.proveritNePustaya(); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { zakrytyMagazin.naitiOtkrytuyuKassu(); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { plohayaAkciya.primenit(100); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { kupon.ispolzovat(); kupon.ispolzovat(); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { skoroport[0]->proveritTemperaturu(12); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { Samoobsluzhivanie vyklyuchennyi(2, "zal", &korzinaKioska); vyklyuchennyi.skanirovat(&voda); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }
    try { kassa.zakryt(); kassa.obsluzhit(pokupatel, nalichnye); } catch (const OshibkaMagazina& e) { std::cout << e.what() << "\n"; }

    return 0;
}
