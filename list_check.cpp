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
    int studentu_kiekis;
    string rezultato_tipas;
    int rezimas;
    string path;
    int number;
    int pagal_ka_rusuoti;
    int strategija;

    cout<<"-------PASTABA-------"<<endl;
    cout<<"dirbate list rezime"<<endl;
    cout<<"---------------------"<<endl;

    rezimas = ivadas();

    if(rezimas == 4){
        cout << "Iveskite, kiek eiluciu norite, kad jusu file'e butu"<< endl;
        cin >> number;

        generated_files(number);
        cout << "File'as su "<< number <<" eiluciu buvo sukurtas."<<endl;
        return 0;
    }

    cout << endl;
    cout<<"Iveskite, kokiu formatu norite, kad butu pateikti rezultatai:"<<endl;
    cout<<"vidurkis:  rezultatu vidurkis"<<endl;
    cout<<"mediana :  rezultatu mediana"<<endl;
    cout<<"abu     :  rezultatu vidurkis ir mediana"<<endl;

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
            Grupe.push_back(rankinis_ivedimas(rezultato_tipas)); //redundant tas tipas
        }
        else if (rezimas == 2){
            cout<<"Iveskite studenta: "<<j+1<<"/"<<studentu_kiekis<<endl;
            Grupe.push_back(atisitiktiniai_skaiciai(rezultato_tipas)); //redundant tas tipas
        }
        cout << "Objekto adresas atmintyje: " << &Grupe.back() << endl;
    }

    lenteles_atvaizdavimas_list(rezultato_tipas, Grupe);
    if(rezimas == 3 || rezimas == 5){
        if(rezimas==5){
            cout << "Pagal ka noretumete rusiuoti duomenis?"<<endl;
            cout << "1   pagal varda"<< endl;
            cout << "2   pagal pavarde"<< endl;
            cout << "3   pagal galutini pazymi"<< endl;
            cin>>pagal_ka_rusuoti; 
            cout << endl;
            cout << "v1.0 konteineriu strategijos:"<<endl;
            cout << "0   originalus metodas"<< endl;
            cout << "1   du nauji to paties tipo konteineriai"<< endl;
            cout << "2   panaudojant tik vieną naują konteinerį: vargšiukai"<< endl;
            cout << "3   panaudojant efektyvius konteinerius"<< endl;
            cin>> strategija;

        } else {
            pagal_ka_rusuoti = 0;
            strategija = 0;
        }
        file_nuskaitymas_list(path, rezultato_tipas, rezimas, pagal_ka_rusuoti, strategija);
    }

}