# Лабораторная работа №2. Наследование в C++. Минимаркет

Предметная область: **минимаркет**. Программа моделирует товары, склад, торговый зал, сотрудников, покупателей, кассы и оплату. Названия классов, полей и методов записаны транслитом, чтобы их было легко читать и набирать.

## Сборка и запуск

```bash
g++ -std=c++17 -o minimarket main.cpp
./minimarket
```

На Windows: `g++ -std=c++17 -o minimarket.exe main.cpp` и затем `minimarket.exe`.

## Файлы проекта

| Файл | Содержимое |
|---|---|
| `isklyucheniya.h` | 14 классов исключений |
| `osnova.h` | Data, Adres, ShtrihKod, Chelovek |
| `tovary.h` | иерархия товаров, склад, полки, поставки, акции |
| `prodazha.h` | корзина, чек, способы оплаты, возврат |
| `lyudi.h` | сотрудники и покупатели |
| `oborudovanie.h` | терминалы, кассы, охрана, смены, ведомость |
| `magazin.h` | отчёты и класс Magazin |
| `main.cpp` | демонстрация всех возможностей |

## Выполнение количественных требований

| Требование | Нужно | Сделано |
|---|---|---|
| Классы | не менее 50 | 58 (без классов исключений) |
| Поля | не менее 150 | 158 |
| Уникальные поведения (методы с логикой, без конструкторов и простых геттеров) | не менее 100 | 169 уникальных имён, всего 196 методов |
| Ассоциации | не менее 30 | 74 |
| Собственные классы исключений | не менее 12 | 14 |

## Концепции наследования из задания

| Концепция | Где использована |
|---|---|
| Открытое наследование | `Kassir`, `Menedzher`, `Kladovshchik`, `Ohrannik` от `Sotrudnik`; `Napitok`, `Sneki`, `Sigarety` от `Upakovanny`; `Alkogol` от `Napitok`; `Pokupatel` и `LoyalnyPokupatel`; `Nalichnye`, `Karta`, `Telefon` от `Oplata`; `Kassa` от `Terminal` |
| Защищённое наследование | `VipPokupatel : protected LoyalnyPokupatel` |
| Закрытое наследование | `Samoobsluzhivanie : private Terminal` |
| Виртуальные методы | `Tovar::opisanie`, `Tovar::itogovayaCena`, `Chelovek::predstavitsya`, `Sotrudnik::dolzhnost`, `Sotrudnik::raschitatZarplatu`; чисто виртуальные `Oplata::provesti` и `Oplata::tip` |
| Using-директива (разрешение имён) | `Molochka`: `using Skoroportyashchiysya::markirovka`; `Myaso`: `using Upakovanny::markirovka`; `StarshiyKassir`: `using Kassir::nachatSmenu`; `VipPokupatel`: `using LoyalnyPokupatel::nachislitBally`, `skidka`, `predstavitsya`; `Samoobsluzhivanie`: `using Terminal::vklyuchit`, `status` |
| Множественное наследование | `Molochka` и `Myaso` (от `Skoroportyashchiysya` и `Upakovanny`); `StarshiyKassir` (от `Kassir` и `Menedzher`) |
| Виртуальное наследование | `Skoroportyashchiysya` и `Upakovanny` наследуют `virtual public Tovar`; `Kassir` и `Menedzher` наследуют `virtual public Sotrudnik`; `Sotrudnik` наследует `virtual public Chelovek` |

## Иерархии классов

```
Chelovek
├── Sotrudnik (virtual)
│   ├── Kassir (virtual)  ─┐
│   ├── Menedzher (virtual) ┴─ StarshiyKassir
│   ├── Kladovshchik
│   └── Ohrannik
└── Pokupatel
    └── LoyalnyPokupatel
        └── VipPokupatel (protected)

Tovar
├── Skoroportyashchiysya (virtual) ─┬─ Molochka
├── Upakovanny (virtual)           ─┴─ Myaso
│   ├── Napitok ── Alkogol
│   ├── Sneki
│   └── Sigarety
├── Skoroportyashchiysya ── Vypechka
└── BytovayaHimiya

Oplata (абстрактный)
├── Nalichnye
├── Karta
└── Telefon

Terminal
├── Kassa
└── Samoobsluzhivanie (private)

Otchet ── OtchetOProdazhah
```

## Таблица классов

Формат строки: `Класс | число полей | число методов | связанные классы`. Методы — это поведения без конструкторов, деструкторов и простых методов, которые только возвращают поле.

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| Data | 3 | 3 | — |
| Adres | 3 | 3 | — |
| ShtrihKod | 1 | 2 | — |
| Chelovek | 3 | 4 | — |
| Tovar | 4 | 6 | ShtrihKod |
| Skoroportyashchiysya | 3 | 6 | Data, ShtrihKod |
| Upakovanny | 2 | 4 | ShtrihKod |
| Molochka | 2 | 2 | Data, ShtrihKod |
| Myaso | 2 | 3 | Data, ShtrihKod |
| Napitok | 2 | 2 | ShtrihKod |
| Alkogol | 1 | 3 | Chelovek, ShtrihKod |
| Vypechka | 2 | 3 | Data, ShtrihKod |
| Sneki | 2 | 2 | ShtrihKod |
| BytovayaHimiya | 2 | 2 | ShtrihKod |
| Sigarety | 2 | 3 | Chelovek, ShtrihKod |
| Kategoriya | 3 | 4 | Tovar |
| Polka | 3 | 4 | Tovar |
| Prohod | 3 | 4 | Kategoriya, Polka |
| Holodilnik | 3 | 4 | Data, Skoroportyashchiysya |
| Sklad | 3 | 4 | Adres, Tovar |
| Postavshik | 3 | 3 | Adres |
| Postavka | 4 | 3 | Data, Postavshik, Sklad, Tovar |
| ZakazPostavshiku | 4 | 3 | Postavshik, Tovar |
| Akciya | 3 | 3 | Data |
| Kupon | 3 | 3 | — |
| PraysList | 2 | 3 | Data, Tovar |
| KorzinaStroka | 2 | 3 | Tovar |
| Korzina | 3 | 9 | Akciya, KorzinaStroka, Kupon, Tovar |
| Chek | 4 | 2 | Data, Korzina |
| Oplata | 2 | 3 | — |
| Nalichnye | 1 | 3 | — |
| Karta | 4 | 3 | — |
| Telefon | 3 | 3 | — |
| Vozvrat | 4 | 3 | Chek |
| Sotrudnik | 3 | 3 | Data |
| Kassir | 2 | 4 | — |
| Menedzher | 2 | 5 | ZakazPostavshiku |
| Kladovshchik | 2 | 3 | — |
| Ohrannik | 2 | 3 | — |
| StarshiyKassir | 1 | 4 | — |
| Pokupatel | 3 | 4 | Korzina, Oplata, Tovar |
| LoyalnyPokupatel | 2 | 3 | — |
| VipPokupatel | 2 | 3 | Menedzher |
| KartaLoyalnosti | 5 | 4 | Data, Pokupatel |
| Otzyv | 3 | 3 | Pokupatel |
| Terminal | 3 | 3 | — |
| Kassa | 3 | 3 | Kassir, Oplata, Pokupatel |
| Samoobsluzhivanie | 2 | 2 | Korzina, Tovar |
| Skaner | 3 | 3 | ShtrihKod |
| Vesy | 3 | 4 | — |
| Kamera | 3 | 3 | — |
| SistemaOhrany | 3 | 4 | Kamera, Ohrannik |
| Smena | 3 | 3 | Sotrudnik |
| Raspisanie | 2 | 3 | Menedzher, Smena |
| Vedomost | 3 | 3 | Data, Sotrudnik |
| Otchet | 3 | 3 | Data |
| OtchetOProdazhah | 2 | 3 | Chek, Data |
| Magazin | 7 | 5 | Adres, Chek, Kassa, PraysList, Prohod, Sklad |
| **Итого** | **158** | **196** | **74** |

## Подробное описание классов

### Data

Дата (день, месяц, год): сравнение и прибавление дней.

- Поля: `den`, `mesyac`, `god`
- Методы: `ranshe`, `dobavitDni`, `dataTekstom`
- Ассоциации: —

### Adres

Адрес (улица, город, дом).

- Поля: `ulica`, `gorod`, `dom`
- Методы: `polny`, `togoZheGoroda`, `pereehat`
- Ассоциации: —

### ShtrihKod

Штрихкод товара, проверка формата.

- Поля: `kod`
- Методы: `proverit`, `strana`
- Простые методы доступа: `kodTekstom`
- Ассоциации: —

### Chelovek

Базовый класс любого человека (имя, фамилия, возраст).

- Поля: `imya`, `familiya`, `vozrast`
- Методы: `predstavitsya`, `sovershennoletniy`, `imeninyi`, `polnoeImya`
- Простые методы доступа: `kakojVozrast`
- Ассоциации: —

### Tovar

Базовый класс товара (виртуальный базовый класс).

- Поля: `nazvanie`, `cena`, `shtrihkod`, `kolichestvo`
- Методы: `opisanie`, `izmenitCenu`, `dobavitNaSklad`, `spisat`, `estVNalichii`, `proveritShtrihkod`
- Простые методы доступа: `itogovayaCena`, `kakoeNazvanie`, `kakayaCena`, `skolkoOstalos`
- Ассоциации: `ShtrihKod`

### Skoroportyashchiysya

Скоропортящийся товар: срок годности, температура хранения.

Наследование: `virtual public Tovar`.

- Поля: `srokGodnosti`, `temperaturaHraneniya`, `dneyDoSkidki`
- Методы: `prosrochen`, `proveritSrok`, `proveritTemperaturu`, `itogovayaCena`, `prodlitSrok`, `markirovka`
- Ассоциации: `Data`, `ShtrihKod`

### Upakovanny

Упакованный товар: вес и упаковка.

Наследование: `virtual public Tovar`.

- Поля: `vesGramm`, `upakovka`
- Методы: `cenaZaKilogramm`, `opisanie`, `smenitUpakovku`, `markirovka`
- Ассоциации: `ShtrihKod`

### Molochka

Молочная продукция (множественное наследование).

Наследование: `public Skoroportyashchiysya`, `public Upakovanny`.

- Поля: `zhirnost`, `bezLaktozy`
- Методы: `opisanie`, `polnayaMarkirovka`
- Простые методы доступа: `podhoditDlyaDieti`
- Using: `Skoroportyashchiysya::markirovka`
- Ассоциации: `Data`, `ShtrihKod`

### Myaso

Мясная продукция (множественное наследование).

Наследование: `public Skoroportyashchiysya`, `public Upakovanny`.

- Поля: `vid`, `zamorozheno`
- Методы: `opisanie`, `zamorozit`, `razmorozit`
- Простые методы доступа: `kakZamorozheno`
- Using: `Upakovanny::markirovka`
- Ассоциации: `Data`, `ShtrihKod`

### Napitok

Безалкогольный напиток.

Наследование: `public Upakovanny`.

- Поля: `obyomMl`, `gazirovanny`
- Методы: `opisanie`, `skolkoStakanov`
- Ассоциации: `ShtrihKod`

### Alkogol

Алкоголь с проверкой возраста покупателя.

Наследование: `public Napitok`.

- Поля: `krepost`
- Методы: `proveritVozrast`, `itogovayaCena`, `krepkiy`
- Ассоциации: `Chelovek`, `ShtrihKod`

### Vypechka

Выпечка с начинкой.

Наследование: `public Skoroportyashchiysya`.

- Поля: `dataVypechki`, `nachinka`
- Методы: `tolkoChtoIspechena`, `opisanie`, `smenitNachinku`
- Ассоциации: `Data`, `ShtrihKod`

### Sneki

Снеки и чипсы.

Наследование: `public Upakovanny`.

- Поля: `vkus`, `ostry`
- Методы: `opisanie`, `podhoditDetyam`
- Ассоциации: `ShtrihKod`

### BytovayaHimiya

Бытовая химия.

Наследование: `public Tovar`.

- Поля: `marka`, `opasno`
- Методы: `opisanie`, `predupredit`
- Ассоциации: `ShtrihKod`

### Sigarety

Сигареты с акцизом и проверкой возраста.

Наследование: `public Upakovanny`.

- Поля: `sigaretVPachke`, `akciz`
- Методы: `itogovayaCena`, `proveritVozrastSigaret`, `sigaretVBloke`
- Ассоциации: `Chelovek`, `ShtrihKod`

### Kategoriya

Категория товаров.

- Поля: `nazvanie`, `tovary`, `roditel`
- Методы: `dobavitTovar`, `naitiPoNazvaniyu`, `skolkoTovarov`, `samyDorogoy`
- Ассоциации: `Tovar`

### Polka

Полка с ограниченной вместимостью.

- Поля: `nomer`, `vmestimost`, `tovary`
- Методы: `polozhit`, `vzyat`, `zapolnennost`, `naiti`
- Простые методы доступа: `kakayaVmestimost`
- Ассоциации: `Tovar`

### Prohod

Проход торгового зала с полками.

- Поля: `nomer`, `kategoriya`, `polki`
- Методы: `dobavitPolku`, `obshayaVmestimost`, `naitiTovar`, `poslednyayaPolka`
- Ассоциации: `Kategoriya`, `Polka`

### Holodilnik

Холодильная витрина для скоропортящихся продуктов.

- Поля: `temperatura`, `vmestimost`, `produkty`
- Методы: `polozhitProdukt`, `proveritVseProdukty`, `ochistitProsrochennye`, `izmenitTemperaturu`
- Ассоциации: `Data`, `Skoroportyashchiysya`

### Sklad

Склад магазина.

- Поля: `adres`, `vmestimost`, `tovary`
- Методы: `prinyat`, `vydat`, `svobodnoMesta`, `inventarizaciya`
- Ассоциации: `Adres`, `Tovar`

### Postavshik

Поставщик товаров.

- Поля: `nazvanie`, `adres`, `reiting`
- Методы: `povysitReiting`, `ponizitReiting`, `nadezhen`
- Простые методы доступа: `kakoyPostavshik`
- Ассоциации: `Adres`

### Postavka

Поставка товаров от поставщика.

- Поля: `postavshik`, `data`, `tovary`, `summa`
- Методы: `dobavitTovar`, `proveritTovary`, `prinyatNaSklad`
- Простые методы доступа: `stoimost`
- Ассоциации: `Data`, `Postavshik`, `Sklad`, `Tovar`

### ZakazPostavshiku

Заказ поставщику.

- Поля: `nomer`, `postavshik`, `summa`, `otpravlen`
- Методы: `dobavitStroku`, `otpravit`, `otmenit`
- Простые методы доступа: `uzheOtpravlen`
- Ассоциации: `Postavshik`, `Tovar`

### Akciya

Акция со скидкой в процентах.

- Поля: `nazvanie`, `procent`, `deistvuetDo`
- Методы: `deistvuetLi`, `primenit`, `prodlit`
- Ассоциации: `Data`

### Kupon

Купон на скидку в рублях (одноразовый).

- Поля: `kod`, `summaSkidki`, `ispolzovan`
- Методы: `ispolzovat`, `eshyoDeistvuet`, `sbrosit`
- Ассоциации: —

### PraysList

Прайс-лист магазина.

- Поля: `tovary`, `dataObnovleniya`
- Методы: `dobavitVPrays`, `naitiCenu`, `obnovit`
- Ассоциации: `Data`, `Tovar`

### KorzinaStroka

Строка корзины: товар и количество.

- Поля: `tovar`, `kolichestvo`
- Методы: `summa`, `uvelichit`, `umenshit`
- Простые методы доступа: `kakoyTovar`
- Ассоциации: `Tovar`

### Korzina

Корзина покупателя.

- Поля: `stroki`, `akciya`, `kupon`
- Методы: `dobavit`, `ubrat`, `podschitat`, `ochistit`, `proveritNePustaya`, `primenitKupon`, `primenitAkciyu`, `itogSKuponom`, `kolichestvoPozicij`
- Ассоциации: `Akciya`, `KorzinaStroka`, `Kupon`, `Tovar`

### Chek

Кассовый чек.

- Поля: `nomer`, `data`, `korzina`, `summa`
- Методы: `napechatat`, `dobavitSkidku`
- Простые методы доступа: `itogo`
- Ассоциации: `Data`, `Korzina`

### Oplata

Абстрактная оплата (чисто виртуальные методы).

- Поля: `summa`, `provedena`
- Методы: `provesti`, `tip`, `otmenit`
- Простые методы доступа: `uspeshna`, `kakayaSumma`
- Ассоциации: —

### Nalichnye

Оплата наличными.

Наследование: `public Oplata`.

- Поля: `dano`
- Методы: `provesti`, `tip`, `sdacha`
- Ассоциации: —

### Karta

Оплата банковской картой.

Наследование: `public Oplata`.

- Поля: `nomerKarty`, `pin`, `popytki`, `limit`
- Методы: `provesti`, `tip`, `vvestiPin`
- Ассоциации: —

### Telefon

Оплата с телефона с подтверждением по коду.

Наследование: `public Oplata`.

- Поля: `nomer`, `kodPodtverzhdeniya`, `podtverzhdeno`
- Методы: `provesti`, `tip`, `podtverdit`
- Ассоциации: —

### Vozvrat

Возврат товара по чеку.

- Поля: `chek`, `prichina`, `summa`, `odobren`
- Методы: `oformit`, `odobrit`, `otklonit`
- Простые методы доступа: `kakOdobren`
- Ассоциации: `Chek`

### Sotrudnik

Сотрудник магазина (виртуальный базовый класс).

Наследование: `virtual public Chelovek`.

- Поля: `tabelnyNomer`, `zarplata`, `dataPriema`
- Методы: `dolzhnost`, `povysitZarplatu`, `predstavitsya`
- Простые методы доступа: `raschitatZarplatu`, `kakoyTabelny`
- Ассоциации: `Data`

### Kassir

Кассир.

Наследование: `virtual public Sotrudnik`.

- Поля: `chasyVSmene`, `summaVKasse`
- Методы: `prinyatDengi`, `vydatSdachu`, `nachatSmenu`, `dolzhnost`
- Простые методы доступа: `kakayaSummaVKasse`
- Ассоциации: —

### Menedzher

Менеджер.

Наследование: `virtual public Sotrudnik`.

- Поля: `premiya`, `otdel`
- Методы: `naznachitPremiyu`, `raschitatZarplatu`, `utverditZakaz`, `nachatSmenu`, `dolzhnost`
- Ассоциации: `ZakazPostavshiku`

### Kladovshchik

Кладовщик.

Наследование: `public Sotrudnik`.

- Поля: `zona`, `perenesenoTovarov`
- Методы: `perenesti`, `dolzhnost`, `sbrositSchetchik`
- Ассоциации: —

### Ohrannik

Охранник.

Наследование: `public Sotrudnik`.

- Поля: `nomerPosta`, `napostu`
- Методы: `zastupitNaPost`, `ujtiSPosta`, `dolzhnost`
- Простые методы доступа: `kakNaPostu`
- Ассоциации: —

### StarshiyKassir

Старший кассир (множественное наследование: кассир и менеджер).

Наследование: `public Kassir`, `public Menedzher`.

- Поля: `podchinennyh`
- Методы: `dolzhnost`, `raschitatZarplatu`, `dobavitPodchinennogo`, `nachatSmenuMenedzhera`
- Using: `Kassir::nachatSmenu`
- Ассоциации: —

### Pokupatel

Покупатель с кошельком и корзиной.

Наследование: `public Chelovek`.

- Поля: `koshelek`, `nomerKarty`, `korzina`
- Методы: `polozhitVKorzinu`, `hvatitLiDeneg`, `popolnitKoshelek`, `zaplatit`
- Простые методы доступа: `kakayaKorzina`
- Ассоциации: `Korzina`, `Oplata`, `Tovar`

### LoyalnyPokupatel

Покупатель с баллами и уровнем лояльности.

Наследование: `public Pokupatel`.

- Поля: `ballyi`, `uroven`
- Методы: `nachislitBally`, `mozhnoSpisat`, `skidka`
- Ассоциации: —

### VipPokupatel

VIP-покупатель (защищённое наследование).

Наследование: `protected LoyalnyPokupatel`.

- Поля: `procentSkidki`, `lichnyMenedzher`
- Методы: `naznachitMenedzhera`, `vipSkidka`, `kakoyMenedzher`
- Using: `LoyalnyPokupatel::nachislitBally`, `LoyalnyPokupatel::skidka`, `LoyalnyPokupatel::predstavitsya`
- Ассоциации: `Menedzher`

### KartaLoyalnosti

Карта лояльности.

- Поля: `nomer`, `vladelec`, `ballyi`, `zablokirovana`, `dataVypuska`
- Методы: `nachislit`, `spisat`, `blokirovat`, `razblokirovat`
- Ассоциации: `Data`, `Pokupatel`

### Otzyv

Отзыв покупателя.

- Поля: `avtor`, `ocenka`, `tekst`
- Методы: `horoshiy`, `izmenitOcenku`, `kratko`
- Ассоциации: `Pokupatel`

### Terminal

Базовый терминал (касса, самообслуживание).

- Поля: `nomer`, `vklyuchen`, `mesto`
- Методы: `vklyuchit`, `vyklyuchit`, `status`
- Ассоциации: —

### Kassa

Касса, обслуживает покупателя и принимает оплату.

Наследование: `public Terminal`.

- Поля: `dengiVKasse`, `kassir`, `otkryta`
- Методы: `otkryt`, `zakryt`, `obsluzhit`
- Простые методы доступа: `kakOtkryta`
- Ассоциации: `Kassir`, `Oplata`, `Pokupatel`

### Samoobsluzhivanie

Касса самообслуживания (закрытое наследование).

Наследование: `private Terminal`.

- Поля: `korzina`, `otskanirovano`
- Методы: `skanirovat`, `zavershit`
- Using: `Terminal::vklyuchit`, `Terminal::status`
- Ассоциации: `Korzina`, `Tovar`

### Skaner

Сканер штрихкодов.

- Поля: `model`, `aktiven`, `poslednyKod`
- Методы: `schitat`, `vklyuchitLazer`, `vyklyuchitLazer`
- Ассоциации: `ShtrihKod`

### Vesy

Весы.

- Поля: `maksVes`, `tara`, `tekushiyVes`
- Методы: `vzvesit`, `obnulit`, `perevesy`, `chistyVes`
- Ассоциации: —

### Kamera

Камера видеонаблюдения.

- Поля: `nomer`, `zapis`, `mesto`
- Методы: `nachatZapis`, `ostanovitZapis`, `smenitMesto`
- Простые методы доступа: `idetZapis`
- Ассоциации: —

### SistemaOhrany

Система охраны с камерами и охранником.

- Поля: `kamery`, `vklyuchena`, `ohrannik`
- Методы: `dobavitKameru`, `vklyuchitOhranu`, `trevoga`, `naznachitOhrannika`
- Ассоциации: `Kamera`, `Ohrannik`

### Smena

Рабочая смена сотрудника.

- Поля: `sotrudnik`, `nachalo`, `konec`
- Методы: `dlitelnost`, `sdvinut`, `pereraboika`
- Простые методы доступа: `kakoySotrudnik`
- Ассоциации: `Sotrudnik`

### Raspisanie

Расписание смен.

- Поля: `smeny`, `otvetstvenny`
- Методы: `dobavitSmenu`, `vsegoChasov`, `naznachitOtvetstvennogo`
- Ассоциации: `Menedzher`, `Smena`

### Vedomost

Зарплатная ведомость.

- Поля: `sotrudniki`, `data`, `itog`
- Методы: `dobavitSotrudnika`, `poschitatVseZarplaty`, `naitiSotrudnika`
- Ассоциации: `Data`, `Sotrudnik`

### Otchet

Базовый отчёт.

- Поля: `zagolovok`, `data`, `tekst`
- Методы: `dopisat`, `pokazat`, `ochistitTekst`
- Ассоциации: `Data`

### OtchetOProdazhah

Отчёт о продажах.

Наследование: `public Otchet`.

- Поля: `vyruchka`, `kolichestvoChekov`
- Методы: `dobavitChek`, `srednyChek`, `sformirovat`
- Ассоциации: `Chek`, `Data`

### Magazin

Минимаркет: склад, прайс, кассы, проходы, чеки.

- Поля: `nazvanie`, `adres`, `sklad`, `praysList`, `kassy`, `prohody`, `cheki`
- Методы: `dobavitKassu`, `naitiOtkrytuyuKassu`, `dobavitProhod`, `zapisatChek`, `vyruchkaZaDen`
- Простые методы доступа: `kakoySklad`, `kakoyPrays`
- Ассоциации: `Adres`, `Chek`, `Kassa`, `PraysList`, `Prohod`, `Sklad`

## Ассоциации

Ассоциация — это случай, когда один класс входит в другой как поле или как параметр метода.

| Класс | Содержит или принимает в методах |
|---|---|
| Tovar | ShtrihKod |
| Skoroportyashchiysya | Data, ShtrihKod |
| Upakovanny | ShtrihKod |
| Molochka | Data, ShtrihKod |
| Myaso | Data, ShtrihKod |
| Napitok | ShtrihKod |
| Alkogol | Chelovek, ShtrihKod |
| Vypechka | Data, ShtrihKod |
| Sneki | ShtrihKod |
| BytovayaHimiya | ShtrihKod |
| Sigarety | Chelovek, ShtrihKod |
| Kategoriya | Tovar |
| Polka | Tovar |
| Prohod | Kategoriya, Polka |
| Holodilnik | Data, Skoroportyashchiysya |
| Sklad | Adres, Tovar |
| Postavshik | Adres |
| Postavka | Data, Postavshik, Sklad, Tovar |
| ZakazPostavshiku | Postavshik, Tovar |
| Akciya | Data |
| PraysList | Data, Tovar |
| KorzinaStroka | Tovar |
| Korzina | Akciya, KorzinaStroka, Kupon, Tovar |
| Chek | Data, Korzina |
| Vozvrat | Chek |
| Sotrudnik | Data |
| Menedzher | ZakazPostavshiku |
| Pokupatel | Korzina, Oplata, Tovar |
| VipPokupatel | Menedzher |
| KartaLoyalnosti | Data, Pokupatel |
| Otzyv | Pokupatel |
| Kassa | Kassir, Oplata, Pokupatel |
| Samoobsluzhivanie | Korzina, Tovar |
| Skaner | ShtrihKod |
| SistemaOhrany | Kamera, Ohrannik |
| Smena | Sotrudnik |
| Raspisanie | Menedzher, Smena |
| Vedomost | Data, Sotrudnik |
| Otchet | Data |
| OtchetOProdazhah | Chek, Data |
| Magazin | Adres, Chek, Kassa, PraysList, Prohod, Sklad |

## Классы исключений

Все исключения наследуются от `OshibkaMagazina`, а она — от `std::runtime_error`.

| Класс | Базовый класс | Когда возникает |
|---|---|---|
| OshibkaMagazina | std | Базовое исключение всех ошибок магазина |
| NetNaSklade | OshibkaMagazina | Товара нет в нужном количестве: Tovar::spisat, Sklad::vydat, PraysList::naitiCenu |
| SrokGodnostiVyshel | OshibkaMagazina | Срок годности истёк: Skoroportyashchiysya::proveritSrok |
| NedostatochnoDeneg | OshibkaMagazina | Не хватает денег или баллов: Nalichnye::provesti, Pokupatel::zaplatit, Kassir::vydatSdachu, KartaLoyalnosti::spisat |
| NeverniyShtrihkod | OshibkaMagazina | Штрихкод имеет неверный формат: Tovar::proveritShtrihkod |
| VozrastnoeOgranichenie | OshibkaMagazina | Покупателю нет 18 лет: Alkogol::proveritVozrast, Sigarety::proveritVozrastSigaret |
| OplataOtklonena | OshibkaMagazina | Оплата отклонена: Karta::provesti, Telefon::provesti |
| NeverniyaCena | OshibkaMagazina | Цена не положительная: Tovar::izmenitCenu |
| SkladPerepolnen | OshibkaMagazina | Нет места: Sklad::prinyat, Polka::polozhit, Holodilnik::polozhitProdukt |
| SotrudnikNeNaiden | OshibkaMagazina | Сотрудник не найден: Vedomost::naitiSotrudnika |
| PustayaKorzina | OshibkaMagazina | Корзина пуста: Korzina::proveritNePustaya |
| KassaZakryta | OshibkaMagazina | Касса закрыта или выключена: Kassa::obsluzhit, Samoobsluzhivanie::skanirovat, Magazin::naitiOtkrytuyuKassu |
| NeverniyaAkciya | OshibkaMagazina | Неверная акция или повторный купон: Akciya::primenit, Kupon::ispolzovat |
| NarushenaTemperatura | OshibkaMagazina | Нарушена температура хранения: Skoroportyashchiysya::proveritTemperaturu |

## Пример вывода программы

```
Moloko, 900 g, paket, zhirnost 3% -> 3.325
Kurica, 1000 g, lotok, kurica -> 11.4
Voda, 1500 ml -> 1.2
Vino, 750 ml -> 27.5
Bulochka s nachinkoi: vishnya -> 0.95
Chipsy so vkusom syr -> 2.5
Poroshok (Lotos) -> 9.9
Sigarety, 40 g, pachka -> 7.5
godno do 2.12.2026
lotok, 1000 g
godno do 2.12.2026; paket, 900 g
Zapolnennost polki: 10%
Anna Ivanova [kassir], zarplata 1000
Petr Sidorov [menedzher], zarplata 2500
Olga Smirnova [starshiy kassir], zarplata 2000
Ivan Kuznecov [kladovshchik zony A], zarplata 900
Sergei Volkov [ohrannik, post 1], zarplata 1100
Vsego zarplat: 7500
Kassir otkryl smenu na 8 chasov
Menedzher proveril otdel kassy
Chek #1 ot 29.11.2026 summa 9.5
Otchet o prodazhah (29.11.2026)
Vyruchka: 9.500000
Chekov: 1
Elena Lebedeva, skidka 9, menedzher Sidorov Petr
Kiosk rabotaet
Itog kioska: 1.2
Oplata nalichnye uspeshna: 1
Oplata karta 4000 uspeshna: 1
Oplata telefon +375291234567 uspeshna: 1

--- Isklyucheniya ---
Net na sklade: Voda
Srok godnosti vyshel: Moloko
Nedostatochno deneg: nuzhno 100.000000, est 1.000000
Neverniy shtrihkod: 123
Pokupatel mladshe 18 let: Ivanov Kolya
Oplata otklonena: karta zablokirovana
Neverniya cena: -5.000000
Net mesta: Minsk, Mira, 3
Sotrudnik ne naiden, nomer 99
Korzina pusta
Kassa zakryta, nomer 0
Neverniya akciya ili kupon: Nulevaya
Neverniya akciya ili kupon: SALE5
Narushena temperatura hraneniya Moloko: 12.000000
Kassa zakryta, nomer 2
Kassa zakryta, nomer 1
```
