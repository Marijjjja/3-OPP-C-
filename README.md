# v3.0
### Trumpas programos pristatymas

Ši programa įgyvendina studentų duomenų apdorojimo sistemą, skirtą: nuskaityti studentų informaciją, apskaičiuoti galutinius balus, rūšiuoti rezultatus, išvesti duomenis vartotojui. <br>

Įgyvendintos dvi versijos:
- Vector versija: duomenys saugomi std::vector
- List versija: duomenys saugomi std::list

Abi versijos kompiliuojamos atskirai naudojant Makefile.

Projekto struktūra: <br>
```bash
projektas/
│
├── src/                      # .cpp failai
├── Include/                  # .h failai
├── obj/                      # objektiniai failai (generuojami)
├── bin/                      # galutiniai binarai (program_vector / program_list)
├── installer-macos/          # MacOS Setup.pkg struktūra
│   ├── payload/              # programos failai, kurie bus įdiegti
│   └── scripts/              # postinstall skriptas (kuria alias)
│
├── Makefile
└── README.md

```

### Kompiliavimas (su Makefile)

Projektas turi standartinį Makefile, kuris sukuria dvi programos versijas:
```bash
make
```

Programos paleidimui:
```bash
make run_vector
make run_list
```
## Detalus programos diegimo file'o (Setup.pkg) kurimo aprašas (macOS aplinkoje)
Kadangi programos kūrimo ir testavimo aplinka yra macOS, šiame projekte Windows sistemos diegiklio (setup.exe / .msi) sukūrimas nėra techniškai galimas.
Vietoje to realizuota funkcionaliai ekvivalentį Windows installer’iui atitinkanti macOS diegimo sistema, paremta pkgbuild įrankiu.
Sukurtas Setup.pkg failas atitinka visus užduotyje pateiktus reikalavimus (instaliavimo kelias, administravimo teisės, nuorodų sukūrimas, programos pateikimas vartotojui).

Lentelė, kuri apibendrina užduoties reikalavimus ir mano jos įgyvendinimą:

| Užduoties reikalavimas                       | macOS realizacija                            |
| -------------------------------------------- | -------------------------------------------- |
| Setup.exe                                    | Setup.pkg                                    |
| Įdiegti į C:\Program Files\VU\Vardas-Pavarde | /Applications/VU/Marija-Rapseviciute         |
| Sukurti desktop shortcut                     | macOS Finder alias darbalaukyje              |
| Start Menu shortcut                          | Programos įdiegimas Applications struktūroje |
| Admin teisės                                 | macOS Installer automatiškai prašo admin     |


### 1. Payload paruošimas

Diegiklio generavimo procesas reikalauja aiškiai apibrėžtos katalogų struktūros. Viena iš jų — payload katalogas, kuriame turi būti pateikti visi failai, kuriuos diegiklis įdiegs į vartotojo sistemą.
Šiame projekte payload kataloge talpinami galutiniai vykdomieji programos failai.

Veiksmai atliekami iš projekto root katalogo:
```bash
mkdir -p installer-macos/payload
cp bin/program_vector installer-macos/payload/
cp bin/program_list installer-macos/payload/
```
### 2. Postinstall skriptas (shortcut kūrimas)
macOS diegiklis leidžia vykdyti papildomus veiksmus po failų įdiegimo.
Šiame projekte naudojamas postinstall skriptas, skirtas automatiškai sukurti darbalaukio alias (macOS atitikmuo Windows „shortcut“) į įdiegtus programos vykdomuosius failus.

Skriptas patalpinamas kataloge:
```bash
installer-macos/scripts/postinstall
```
Failui suteikiamos vykdymo teisės:

```bash
chmod +x installer-macos/scripts/postinstall
```

Šis scenarijus automatiškai vykdomas paskutiniame diegiklio darbo etape ir užtikrina, kad vartotojo sąsajoje būtų sukurtos dvi programos paleidimo nuorodos.

### 3. Diegiklio (Setup.pkg) generavimas naudojant pkgbuild
Galutinis diegimo failas sukuriamas pkgbuild įrankiu, kuris suformuoja Setup.pkg paketą, atitinkantį macOS diegimo standartus.
Komanda vykdoma iš katalogo installer-macos/:
```bash
pkgbuild \
  --root payload \
  --identifier lt.vu.marija.studentai \
  --install-location /Applications/VU/Marija-Rapseviciute \
  --scripts scripts \
  Setup.pkg
```

Parametrų detalizacija:

| Parametras           | Paskirtis                                              |
| -------------------- | ------------------------------------------------------ |
| `--root payload`     | Nurodo katalogą su įdiegtinais failais                 |
| `--identifier`       | Unikalus paketo identifikatorius (reverse-DNS formato) |
| `--install-location` | Tikslinis diegimo katalogas vartotojo sistemoje        |
| `--scripts scripts`  | Katalogas su *postinstall* scenarijais                 |
| `Setup.pkg`          | Sugeneruoto diegiklio failo pavadinimas                |


Sugeneruotas failas Setup.pkg yra savarankiškas diegiklis, kurį galima įkelti į GitHub Release, testuoti ir pateikti vartotojams!

### 4. Administravimo teisių suteikimo atitikimas

macOS diegikliai (.pkg) natūraliai reikalauja administratoriaus autentifikacijos, kai failai diegiami į sistemos katalogus, tokius kaip /Applications.
Todėl:
- naudotojas automatiškai gauna administratoriaus dialogą diegiklio paleidimo metu;
- įdiegta programa turi pilnas sistemos lygmens teises;

šis elgesys funkcionaliai atitinka Windows setup.exe reikalavimą „paleisti programą su administratoriaus teisėmis“.

## Programos diegimo instrukcija (vartotojui)

1. Atsisiųskite Setup.pkg (pridedama GitHub Release v3.0 skiltyje).
2. Dukart spustelėkite failą.
3. macOS paprašys administratoriaus slaptažodžio, nes programa diegiama į sisteminį katalogą.
4. Įdiegimas sukurs katalogą:
```bash
/Applications/VU/Marija-Rapseviciute/
```
5. Įdiegimo pabaigoje automatiškai susikurs du alias’ai ant Desktop: program_vector, program_list
6. Programą paleisite tiesiog dukart spustelėję alias.

### Paaiškinimas (alias reikšmė)
Alias = macOS „shortcut“, ekvivalenti aplikacijai (app). Tai nėra tikras file'as, o nuoroda į programą kuri kuri leidžia ją paleisti neatidarant tikro katalogo. Be to, pati nuoroda gali būti ant darbalaukio, "Dock", kur bet kur kitus.

# v1.5

Ši versija įgyvendina abstrakčią bazinę klasę Žmogus, iš jos išvestą klasę Studentas, bei pilnai palaiko Trejetuko (Rule of 3) taisyklę įgyvendintą v1.2 versijoje.
Programa leidžia skaityti studentų duomenis, juos apdoroti, skaičiuoti galutinį balą (vidurkiu arba mediana), rūšiuoti, generuoti failus ir atvaizduoti lenteles.

## Abstrakti bazinė klasė „Žmogus“

Klasė Zmogus yra sukurta kaip abstrakti, nes joje yra _pure virtual_ metodas:
```bash
virtual void print() const = 0;
```

Tai reiškia, kad

- Žmogaus objektų neįmanoma sukurti tiesiogiai.
- Ši klasė apibrėžia bendrus laukus (vardas, pavarde) ir bendrą sąsają visoms išvestinėms klasėms.

Abstrakti bazinė klasė leidžia aiškiai atskirti bendrą žmogaus informaciją nuo studentui specifinių duomenų (namų darbų, egzamino, galutinio balo skaičiavimo).

## Demonstracija: kodėl „Žmogus“ objekto kurti negalima

Projekto testavimo dalyje yra tokie du eilučių pavyzdžiai:
```bash
Zmogus z;
Zmogus* ptr = new Zmogus();
```

Kai šiuos komentarus nuimame, gaunamas kompiliavimo erroras, nes abstrakti klasė negali būti instancijuojama.
Tai yra reikalaujama demonstracija, jog objektų kūrimas neįmanomas. <br>
<img width="590" height="185" alt="image" src="https://github.com/user-attachments/assets/31d41fde-7cc0-4764-b3ca-0c1deb6e92f9" />


## Išvestinė klasė „Studentas“

Studentas paveldi Zmogus:
```bash
class Studentas : public Zmogus
```

Papildomai turi: namų darbų vektorių, egzamino rezultatą, galutinio balo skaičiavimo funkcijas, print() _override_’ą kuris yra skirtas perrašyti _pure virtual_ metodą.

# v1.2
## Rule of 3
### 1. **Kopijavimo konstruktorius**
```bash
Studentas(const Studentas& other) = default;
```

Šis konstruktorius sukuriamas automatiškai (naudojant = default), todėl perkelia visus Studentas objekto laukus iš kito objekto į naują.
Kadangi klasėje yra tik standartinės bibliotekos tipai (string, vector<int>, int, double), šis konstruktorius saugiai atlieka gilią kopiją.
Naudojamas, kai objektas kopijuojamas, pvz.:

```bash
Studentas a;
Studentas b = a;   // kviečiamas kopijavimo konstruktorius
```

### 2. **Priskyrimo operatorius (kopijavimo priskyrimas)**
```bash
Studentas& operator=(const Studentas& other)
{
    if (this != &other) {
        vardas_ = other.vardas_;
        pavarde_ = other.pavarde_;
        namu_darbai_ = other.namu_darbai_;
        egzaminas_ = other.egzaminas_;
        galutinis_balas_ = other.galutinis_balas_;
    }
    return *this;
}
```

Šis operatorius apdoroja priskyrimą esamam objektui.
Tikslas – teisingai perrašyti visas reikšmes iš kito Studentas objekto, patikrinant, kad tai nėra priskyrimas sau pačiam (this != &other).

Naudojamas, kai rašoma:
```bash
Studentas a, b;
a = b;   // kviečiamas priskyrimo operatorius
```
Jis kopijuoja: vardą, pavardę, namų darbų sąrašą, egzamino rezultatą, galutinį balą

### 3. **Destruktorius**
```bash
~Studentas(){
    vardas_.clear();
    pavarde_.clear();
    namu_darbai_.clear();
    egzaminas_ = 0 ;
    galutinis_balas_ = 0;
}
```

Destruktorius kviečiamas, kai Studentas objektas baigia gyvuoti (pvz., baigiasi jo scope arba jis ištrinamas).
Šiame projekte destruktorius išvalo laukus rankiniu būdu, nors standartiniai tipai (string, vector) tai padarytų patys.
Tačiau pagal užduoties reikalavimus destruktorius turi būti realizuotas, kad būtų galima demonstruoti “Trijų taisyklę”.

Atlikti veiksmai: išvalomi tekstiniai laukai (vardas_, pavarde_); išvalomas namų darbų sąrašas; nustatomos numatytosios reikšmės skaičiams.

## Duomenų įvesties ir išvesties scenarijai
### Duomenų įvestis
Programa palaiko tris skirtingus įvesties metodus, kaip reikalauja užduotis:

1. **Rankinis įvedimas**
```bash
Studentas rankinis_ivedimas();
```
Vartotojas pats suveda: vardą, pavardę, namų darbų pažymius (kol įvedamas -1), egzamino rezultatą

2. **Automatinis (atsitiktinis) įvedimas**

```bash
Studentas atisitiktiniai_skaiciai();
```
Rankiniu būdų įvedami vardas, pavardė ir atsitiktinai sugeneruojami namų darbai ir egzamino balas.

3. **Įvedimas iš failo**
```bash
void file_nuskaitymas(...);
void file_nuskaitymas_list(...);
```

Programa nuskaito: dinaminiam ilgiui pritaikytas ND kolonas, vardą, pavardę, egzaminą.
Failai gali būti labai dideli (pvz., 10k–1M eilučių), todėl skaitymas optimizuotas ir su laiko matavimais.

### Duomenų išvestis

Programa pateikia du išvesties būdus: į ekraną ir į failus. <br>

1. **Išvestis į ekraną** <br>

Objektai gali būti išvedami kaip atskiros reikšmės arba naudojant perdengtą operatorių:
```bash
cout << studentas;
```

Taip pat yra lentelių formavimo funkcijos (lentele, lenteles_atvaizdavimas), kurios išveda duomenis tvarkingomis kolonomis.

2. **Išvestis į failus** <br>

Rezultatai išvedami į geri_rezultatai.txt ir prasti_rezultatai.txt. <br>

Išvedimas naudoja setw, left ir stulpelių formavimą:
```bash
ofstream out("geri_rezultatai.txt");
out << left << setw(18) << s.vardas()
    << setw(18) << s.pavarde()
    << setw(18) << s.galutinis_balas() << endl;
```

## Perdengti įvesties ir išvesties metodai
Klasėje Studentas yra realizuoti perdengti operator>> ir operator<<, kurie leidžia objektą nuskaityti ir išvesti taip pat patogiai, kaip ir bet kokį standartinį tipą. operator>> leidžia iš srauto (pvz., cin ar failo) nuskaityti vardą, pavardę ir egzamino rezultatą tiesiai į objekto laukus. operator<< apibrėžia, kaip visas Studentas objektas turi būti atvaizduojamas išvestyje — vardas, pavardė ir galutinis balas pateikiami vienoje eilutėje. Šie metodai užtikrina patogesnį ir intuityvesnį darbo su klase būdą, ypač naudojant failų įvestį/išvestį ar testuojant.

Klasėje aprašyti du operatoriai:
```bash
operator<<
ostream& operator<<(ostream& out, const Studentas& s) {
    out << s.vardas_ << " " << s.pavarde_ << " " << s.galutinis_balas_;
    return out;
}
```

Leidžia išvesti Studentas objektą vienu sakiniu (cout << s;).
Nustato standartinį objekto tekstinį formatą: vardas, pavardė, galutinio balo reikšmė.

```bash
operator>>
istream& operator>>(istream& in, Studentas& s) {
    in >> s.vardas_ >> s.pavarde_ >> s.egzaminas_;
    return in;
}
```

Leidžia nuskaityti Studentas objektą iš srauto (cin >> s;).
Šiuo metu skaito vardą, pavardę ir egzaminą — užtenka demonstracijai ir užduoties reikalavimui.

Panaudojimo pvz.: <br>
<img width="237" height="67" alt="image" src="https://github.com/user-attachments/assets/2053b852-4565-4619-8123-c173282ed40c" />
<img width="212" height="158" alt="image" src="https://github.com/user-attachments/assets/f83630d1-868a-4aa1-9765-db0f4a2ab008" />



# v1.1
## Spartos analizė: Kompiliatoriaus optimizavimo lygis
Pastaba: pasirinktas fiksuotas konteineris yra vektorius.

**Trumpa rezultatų santrauka ir išvados**: Atlikus programos veikimo analizę paaiškėjo, kad optimizavimo lygis turi įtaką tiek duomenų nuskaitymo, tiek rūšiavimo greičiui. Naudojant aukštesnius optimizavimo lygius (-O1, -O2, -O3), abiejų — struktūros ir klasės — versijų vykdymo laikas sumažėjo. Duomenų nuskaitymo sparta abiem atvejais buvo panaši, tačiau struktūros realizacija šiek tiek pranašesnė. Didesnis skirtumas pastebėtas rūšiavimo į dvi kategorijas etape – struktūros versija veikė žymiai greičiau, ypač apdorojant didelius duomenų kiekius. Tai gali būti paaiškinama paprastesne struktūros atminties organizacija.

### Class
Vykdomojo failo dydžiai: <br>

<img width="617" height="88" alt="image" src="https://github.com/user-attachments/assets/ccba1824-145a-4119-878c-3f36bce4039d" />

**Duomenų nuskaitymas (s)**
| File'o eilučių skaičius | -O0 | -O1 | -O2 | -O3 |
|----------------|----------------|----------------|----------------|----------------|
| 100,000        | 0.554275 | 0.116698 | 0.105573 | 0.10599 |
| 1,000,000      | 4.48454 | 0.912746 | 0.941203 | 0.858183  |

**Rūšiavimas į dvi kategorijas (s)**
| File'o eilučių skaičius | -O0 | -O1 | -O2 | -O3 |
|----------------|----------------|----------------|----------------|----------------|
| 100,000        | 0.182268 | 0.163115 | 0.149936 | 0.15032 |
| 1,000,000      | 1.86038 | 1.67986 | 1.70571 | 1.57313 |

### Struct
Vykdomojo failo dydžiai:<br>

<img width="600" height="86" alt="image" src="https://github.com/user-attachments/assets/b86cf370-b27b-4569-ac55-1b871f9befb8" />

**Duomenų nuskaitymas (s)**
| File'o eilučių skaičius | -O0 | -O1 | -O2 | -O3 |
|----------------|----------------|----------------|----------------|----------------|
| 100,000        | 0.440509 | 0.11121 | 0.101447 | 0.16138 |
| 1,000,000      | 4.04191 | 0.855706 | 0.8185096 | 0.89363  |

**Rūšiavimas į dvi kategorijas (s)**
| File'o eilučių skaičius | -O0 | -O1 | -O2 | -O3 |
|----------------|----------------|----------------|----------------|----------------|
| 100,000        | 0.0105433 | 0.00187737 | 0.888658 | 0.00172233 |
| 1,000,000      | 0.108241 | 0.026727 | 0.0248553 | 0.0369317 |

## Spartos analizė: _struct_ vs _class_
Pastaba: pasirinktas fiksuotas konteineris yra vektorius. Greičiausiai studentų skirstymo metodas buvo pasirinktas 3 (su STL metodu find_if)

**Trumpa rezultatų santrauka ir išvados**: Atlikus spartos analizę, naudojant fiksuotą konteinerį vector ir trečiąją studentų skirstymo strategiją (su STL metodu find_if), nustatyta, kad duomenų nuskaitymo ir rūšiavimo sparta skiriasi priklausomai nuo naudojamos duomenų struktūros. Struktūros (struct) versija pasižymėjo ženkliai rūšiavimu į dvi kategorijas — tiek su 100 000, tiek su 1 000 000 įrašų, rūšiavimo laikas buvo trumpesnis nei klasės (class) versijoje. Tuo tarpu duomenų nuskaitymo metu klasės realizacija veikė kiek sparčiau, tačiau šis skirtumas ne toks ryškus kaip rūšiavimo etape.
Bendrai vertinant, struct realizacija buvo efektyvesnė našumo požiūriu, ypač apdorojant didelius duomenų kiekius, o class versija išlieka pranašesnė programos struktūros, aiškumo ir palaikomumo atžvilgiu.



_Struct_
| File'o eilučių skaičius | Duomenų nuskaitymas (s) | Rūšiavimas į dvi kategorijas (s) |
|----------------|----------------|----------------|
| 100,000        | 0.444041 | 0.035864 |
| 1,000,000      | 4.40139 | 0.169597 |

_Class_
| File'o eilučių skaičius | Duomenų nuskaitymas (s) | Rūšiavimas į dvi kategorijas (s) |
|----------------|----------------|----------------|
| 100,000        | 0.109664 | 0.148199 |
| 1,000,000      | 0.898748 | 1.55969 |


# Studentų rezultatų valdymo sistema
Ši programa sukurta siekiant palengvinti studentų pažymių įvedimą, apdorojimą, rūšiavimą bei rezultatų analizę, naudojant C++ kalbą ir įvairius STL konteinerius (vector, list). Sistema leidžia dirbti tiek su duomenimis, įvedamais rankiniu būdu, tiek su duomenimis, generuojamais ar nuskaitomais iš failų.

## Projekto struktūra

**Aplankai**: <br>
Include        – antraštiniai failai (.h) <br>
src            – šaltinio failai (.cpp) <br>
obj            – automatiškai sukuriami objektiniai failai <br>
bin            – sukuriami paleidžiamieji failai (program_vector, program_list) <br>

**File'ai**: <br>
main.cpp – pagrindinis failas, skirtas darbui su vektoriaus konteineriu. <br>
list_check.cpp – alternatyvi programos versija, dirbanti su sąrašo (list) konteineriu.<br>
function.cpp – funkcijos, atsakingos už duomenų nuskaitymą, generavimą, rūšiavimą ir išsaugojimą. <br>
front_end_functions.cpp – vartotojo sąsajos funkcijos: lentelių spausdinimas, rezultatų pateikimas ekrane ar faile. <br>
helper_functions.cpp – pagalbinės funkcijos (vidurkių, medianų skaičiavimas, rikiavimas ir kt.). <br>
header.h – visų struktūrų, prototipų ir bibliotekų aprašas. <br>
Makefile – automatizuotas projekto kompiliavimo ir paleidimo įrankis Unix tipo sistemoms. <br>
README.md – projekto dokumentacija. <br>

## Funkcionalumas

### Programa suteikia šias galimybes:

**Rankinis duomenų įvedimas** – vartotojas pats įveda studentų vardus, pavardes, namų darbų pažymius ir egzamino rezultatą. <br>
**Dalinis automatizavimas** – vartotojas įveda vardą ir pavardę, o pažymiai sugeneruojami atsitiktinai. <br>
**Duomenų nuskaitymas iš failo** – programa perskaito duomenis iš pateikto .txt failo. <br>
**Atsitiktinių duomenų generavimas** – automatiškai sugeneruojamas studentų failas su nurodytu eilučių skaičiumi. <br>
**Studentų skirstymas pagal rezultatus** – rezultatai padalinami į dvi kategorijas: išlaikę studentai (galutinis balas ≥ 5.0); neišlaikę studentai (galutinis balas < 5.0). <br>
**Rezultatų pateikimas** – vartotojas gali pasirinkti rezultatų pateikimo formatą: pagal vidurkį; pagal medianą; pagal vidurkį ir medianą; <br>
**Rikiavimas** – galima rikiuoti pagal vardą, pavardę arba galutinį pažymį. <br>
**Konteinerių strategijos** – įgyvendintos kelios duomenų skirstymo strategijos, leidžiančios įvertinti veikimo efektyvumą: <br>
- 0 – originalus metodas
- 1 – du nauji konteineriai (gerų ir silpnų studentų)
- 2 – vienas papildomas konteineris (vargšiukai)
- 3 – efektyvūs STL metodai (pvz., find_if, erase, copy_if)

## Naudojimosi instrukcija
1. Atidarykite terminalą projekto kataloge.
2. Kompiliuokite projektą naudodami make: **make run_vector** arba **make run_list**
3. priklausomai nuo pasirinkto konteinerio tipo
4.Sekite programos nurodymus
5. Pasirinkite režimą (1–5)
6. Įveskite duomenis arba nurodykite failo kelią
7. Pasirinkite rezultatų pateikimo formatą
8. Jei reikia, pasirinkite rūšiavimo ir strategijos tipą
9. Rezultatai bus išvedami ekrane arba įrašomi į failus: rezultatas.txt – pagrindinis rezultatų failas; geri_rezultatai.txt – studentai su galutiniu balu ≥ 5.0; prasti_rezultatai.txt – studentai su galutiniu balu < 5.0

## Įdiegimo instrukcija
### Reikalavimai
- g++ kompiliatorius (C++11 arba naujesnė versija)
- Unix / macOS / Linux aplinka (arba Windows su make palaikymu)

## Įdiegimo ir paleidimo veiksmai (macOS / Linux)

- Atsisiųskite projektą iš GitHub:
   ```bash
  git clone https://github.com/Marijjjja/Objektinis-programavimas-su-C-3-semestras-.git
  cd Objektinis-programavimas-su-C-3-semestras-

- Sukompiliuokite programą: <br>
  ```bash
  make

- Paleiskite norimą versiją: <br>
  ```bash
  make run_vector   # darbui su vector konteineriu 
  make run_list     # darbui su list konteineriu

- Norėdami išvalyti sugeneruotus failus: <br>
  ```bash
  make clean 

## Releasai ir rezultatai
### Versija	Aprašymas	Pagrindiniai pakeitimai
1. v1.0	Pradinė versija	Įgyvendintas pagrindinis funkcionalumas (rankinis įvedimas, atsitiktiniai duomenys, failų nuskaitymas, rezultatų išvedimas).
2. v1.1	Optimizuotas kodas	Įtrauktos duomenų skirstymo strategijos, patobulintas veikimo laiko matavimas ir rezultatų rūšiavimas.
3. v1.2	Didesnių duomenų palaikymas	Pridėtas konteinerio list palaikymas, signalų gaudymas (Ctrl + C) ir patobulintas Makefile.

## Testavimo rezultatai
Testuojant skirtingus strategijų variantus pastebėta:

1. Strategija 1 – aiškus, dvigubas konteinerių užpildymas metodas.
2. Strategija 2 – greičiausiai suveikęs variantas, nes duomenys trinami vietoje.
3. Strategija 3 – efektyviausias, naudojantis STL algoritmus (find_if).

Projektą parengė Marija Rapševičiūtė,
2025 m.


# Spartos analizė (v1.0)
## Strategijų spartos patikrinimas: Duomenų rūšiavimas į dvi kategorijas

*Vector*
| File'o eilučių skaičius | Mano strategija | Strategija 1 | Strategija 2 | Strategija 3 (find_if)|
|----------------|----------------|----------------|----------------| ----------------|
| 1,000          | 0.00589383 | 0.0006075 | 0.000504959 | 0.0006215 |
| 10,000         | 0.0311602 | 0.00238529 | 0.00189517 | 0.00818954 |
| 100,000        | 0.0511892 | 0.021661 | 0.00194171 | 0.035864 |
| 1,000,000      | 2.02043 | 0.248816 | 0.188826 | 0.169597 |
| 10,000,000     | 19.8979 | 3.6581 | 2.7284  | 2.82139 |

*List*
| File'o eilučių skaičius | Mano strategija | Strategija 1 | Strategija 2 | Strategija 3 (find_if)|
|----------------|----------------|----------------|----------------| ----------------|
| 1,000          | 0.00205967 | 0.000496042 | 0.0000078 | 0.0000620875 |
| 10,000         | 0.0212031 | 0.0019345 | 0.000094 | 0.000794133 |
| 100,000        | 0.193866 | 0.0186416 | 0.0185873 | 0.016317 |
| 1,000,000      | 1.98218 | 0.204967 | 0.0987563 | 0.137681 |
| 10,000,000     | 36.4897 | 2.41152 | 1.10901 | 1.58055 |

# Spartos analizė (v0.3)
Pastaba: kadanga padariau kodo patobulinimų, pakartojau spartos analizė su vektoriais su nauju kodu.

Testavimo sistemos parametrai:
- CPU: Apple M2, 8 branduolių (4 našumo + 4 efektyvumo), 3.49 GHz
- RAM: 8 GB unified atmintis
- Saugykla: 256 GB SSD
- OS: macOS Ventura 13.x

*Vector*
| File'o eilučių skaičius | Duomenų nuskaitymas (s) | Rūšiavimas į dvi kategorijas (s) | Išvedimas į du file'us (s) |
|----------------|----------------|----------------|----------------|
| 1,000          | 0.0143587 | 0.000720792 | 0.00589383 | 
| 10,000         | 0.114136 | 0.00434504 | 0.0311602 | 
| 100,000        | 0.444041 | 0.0348334 | 0.214821 |
| 1,000,000      | 4.40139 | 0.346727 | 2.02043 |
| 10,000,000     | 55.369 | 5.34117 | 19.8979 |

*List*
| File'o eilučių skaičius | Duomenų nuskaitymas (s) | Rūšiavimas į dvi kategorijas (s) | Išvedimas į du file'us (s) |
|----------------|----------------|----------------|----------------|
| 1,000          | 0.0145892 | 0.000214166 | 0.00205967 | 
| 10,000         | 0.122912 | 0.00291904 | 0.0212031 | 
| 100,000        | 0.484329 | 0.0511892 | 0.193866 |
| 1,000,000      | 4.66112 | 0.648072 | 1.98218 |
| 10,000,000     | 57.8563 | 14.9071 | 36.4897 |

Taip pat pateikiamas pavyzdys kaip buvo nurodomas objekto saugojimas atmintyje:
(Nuotraukoje pateikta vector konteinerio naudojimo atveju)

<img width="385" height="175" alt="image" src="https://github.com/user-attachments/assets/4f5175d4-9772-473a-9937-b653da5c0751" />



# Spartos analizė (v0.2)

## Sugeneruojami atsitiktiniai file'ai
- Atsitiktinis kiekis namų darbų (gali būti nuo 1 iki 20 namų darbų);
- Vardai ir pavardės šabloninės;

| Eilučių kiekis | Bandymas 1 (s) | Bandymas 2 (s) | Bandymas 3 (s) | Vidurkis (s) |
|----------------|----------------|----------------|----------------|--------------|
| 1,000          | 0.0109772 (7 ND)| 0.007392 (1 ND)| 0.0169882 (8 ND)| **0.0114**|
| 10,000         | 0.0494063 (3 ND)| 0.0635949 (10 ND)| 0.0619037 (10 ND)| **0.0574**|
| 100,000        | 0.31102 (2 ND)| 0.397292 (5 ND)| 0.0593274 (6 ND)| **0.25577**|
| 1,000,000      | 2.44655 (1 ND)| 2.92129 (5 ND)| 2.64988 (4 ND)| **2.688**|
| 10,000,000     | 33.0758 (8 ND)| 21.1361 (1 ND)| 24.8245 (3 ND)| **26.343**|

## Kita spartos analizės dalis
| File'o eilučių skaičius | Duomenų nuskaitymas (s) | Rūšiavimas į dvi kategorijas (s) | Išvedimas į du file'us (s) |
|----------------|----------------|----------------|----------------|
| 1,000          | 0.0178124 | 0.00161804 | 0.00682213 | 
| 10,000         | 0.126219 | 0.00879004 | 0.0266387 | 
| 100,000        | 0.45203 | 0.0583921 | 0.252658 |
| 1,000,000      | 4.29845 | 0.653084 | 2.69596 |
| 10,000,000     | 55.1097 | 9.46333 | 27.0316 |



