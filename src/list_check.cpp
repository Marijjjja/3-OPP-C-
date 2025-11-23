
#include "header.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <random>
#include <fstream>
#include <sstream>
#include <list>

using namespace std;

int main(){
    list<Studentas> Grupe;
    int studentu_kiekis = 0;
    string rezultato_tipas;
    int rezimas;
    string path;
    int number;
    int pagal_ka_rusuoti;
    int strategija;

    cout << "\n";
    cout << "╔══════════════════════╗\n";
    cout << "║        PASTABA       ║\n";
    cout << "╠══════════════════════╣\n";
    cout << "║ Dirbate List režimus ║\n";
    cout << "╚══════════════════════╝\n";
    cout << "\n";

    rezimas = ivadas();

    if(rezimas == 0){
        Studentas a;
        a.setVardas("Marija");
        a.setEgzaminas(10);
        a.setNamuDarbai({8, 6, 5});

        a.skaiciuotiGalutini(vidurkis);

        //Kopijavimo konstruktorius:
        Studentas b(a);             
        Studentas c; 
        
        //Kopijavimo priskirimo konstruktorius
        c = a;  

        cout << "A prieš tai: " << a.vardas() << " " << a.galutinis_balas() << endl;
        cout << "B prieš tai: " << b.vardas() << " " << b.galutinis_balas() << endl;
        cout << "C prieš tai: " << c.vardas() << " " << c.galutinis_balas() << endl;

        a.setVardas("Julius");
        a.setEgzaminas(5);
        a.setNamuDarbai({1, 1, 1});
        a.skaiciuotiGalutini(vidurkis);

        cout << "A po to:  " << a.vardas() << " " << a.galutinis_balas() << endl;
        cout << "B po to:  " << b.vardas() << " " << b.galutinis_balas() << endl;
        cout << "C po to:  " << c.vardas() << " " << c.galutinis_balas() << endl;

        //v1.5 testavimas
        // Zmogus z;
        // Zmogus* ptr = new Zmogus();

    }

    if(rezimas == 4){
        cout << "Iveskite, kiek eiluciu norite, kad jusu file'e butu"<< endl;
        cin >> number;

        generated_files(number);
        cout << "File'as su "<< number <<" eiluciu buvo sukurtas."<<endl;
        return 0;
    }

    cout << endl;
    cout << "═════════════════════════════════════════" << endl;
    cout<<"   Galutinių ezultatų pateikimo formatas:"<<endl;
    cout << "═════════════════════════════════════════" << endl;
    cout<<"   vidurkis     rezultatų vidurkis"<<endl;
    cout<<"   mediana      rezultatų mediana"<<endl;
    cout<<"   abu          rezultatų vidurkis ir mediana"<<endl;
    cout << "═════════════════════════════════════════" << endl;

    do {
    cin >> rezultato_tipas; 
    } while(rezultato_tipas != "vidurkis" && rezultato_tipas != "mediana" && rezultato_tipas != "abu");
    cout << endl;

    if(rezimas == 1 || rezimas == 2){
        cout << "Kiek studentu noresite ivesti? "<< endl;
        cin >> studentu_kiekis; 
    } 
    else if(rezimas == 3 || rezimas == 5){
        cout << "Pateikite file'o path: "<< endl;
        cin >> path;
    }

    //rezimo executionas
    for(int j=0; j<studentu_kiekis; j++){
        if(rezimas==1){
            cout<<"Iveskite studenta: "<<j+1<<"/"<<studentu_kiekis<<endl;
            Grupe.push_back(rankinis_ivedimas()); //redundant tas tipas
        }
        else if (rezimas == 2){
            cout<<"Iveskite studenta: "<<j+1<<"/"<<studentu_kiekis<<endl;
            Grupe.push_back(atisitiktiniai_skaiciai()); //redundant tas tipas
        }
        // cout << "Objekto adresas atmintyje: " << &Grupe.back() << endl;
    }
    if(rezimas != 5 && rezimas != 3){
    lenteles_atvaizdavimas_list(rezultato_tipas, Grupe);
    }

    if(rezimas == 3 || rezimas == 5){
        if(rezimas==5){
            cout << "════════════════════════════════════════════════════" << endl;
            cout << "   Pagal ką norėtumėte rūšiuoti duomenis?"<<endl;
            cout << "════════════════════════════════════════════════════" << endl;
            cout << "1    pagal vardą"<< endl;
            cout << "2    pagal pavardą"<< endl;
            cout << "3    pagal galutinį pazymį"<< endl;
            cout << "════════════════════════════════════════════════════" << endl;
            cin>>pagal_ka_rusuoti;
            cout << endl;
            cout << "════════════════════════════════════════════════════" << endl;
            cout << "v1.0 konteinerių strategijos:"<<endl;
            cout << "════════════════════════════════════════════════════" << endl;
            cout << "0   originalus metodas"<< endl;
            cout << "1   du nauji to paties tipo konteineriai"<< endl;
            cout << "2   panaudojant tik vieną naują konteinerį: vargšiukai"<< endl;
            cout << "3   panaudojant efektyvius konteinerius"<< endl;
            cout << "════════════════════════════════════════════════════" << endl;
            cin>> strategija;

        } else {
            pagal_ka_rusuoti = 0;
            strategija = 0;
        }
        file_nuskaitymas_list(path, rezultato_tipas, rezimas, pagal_ka_rusuoti, strategija);
    }
cout << "\n";
cout << "✿──────────────────────────────────────────────────────────────✿\n";
cout << "│      Jūsų darbas su sistema baigtas! Gražios dienos!         │\n";
cout << "✿──────────────────────────────────────────────────────────────✿\n";
}
