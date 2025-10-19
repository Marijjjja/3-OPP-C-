#include "header.h"

int ivadas(){
    int rezimas;

    cout << " " << endl;
    cout << " --- --- --- --- --- --- --- --- --- ---  " << endl;
    cout << " ---   STUDENTU REZULTATU SISTEMA   --- " << endl;
    cout << " --- --- --- --- --- --- --- --- --- ---  " << endl;
    cout << " " << endl;

    cout << "Pasirinkite rezima: " << endl;
    cout<<"1:   viska suvesti rankiniu budu"<<endl;
    cout<<"2:   vardas ir pavarde - rankiniu budu; pazymiai - atsitiktiniai"<<endl;
    cout<<"3:   nuskaityti duomenis is file'o"<< endl;
    cout<<"--- --- v.02 versijos dalys --- ---"<< endl;
    cout<<"4:   sugeneruoti atsitiktinius duomenis"<< endl;
    cout<<"5:   file'o rusiavimas i du file'us"<< endl;

    while (true) {
        if (cin >> rezimas && rezimas >= 1 && rezimas <= 5) {
            break;
        }
        else{ 
        cout << "Bloga įvestis, iveskite 1, 2, 3, 4, 5: "<< endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    return rezimas;
}

void lenteles_atvaizdavimas(string tipas, vector<Studentas> student_vector){
    if(tipas=="vidurkis"){
        lentele(student_vector, tipas, mean_student);
    }
    else if(tipas=="mediana"){
        lentele(student_vector, tipas, median_student);
    }
    else{
        cout << left << setw(10) << "Vardas" << setw(10) << "Pavarde" << setw(10) << "Rezultatas (vidurkis/mediana)"<<endl;
        cout << endl;
        for(auto i: student_vector) {
             cout << left<< setw(10) << i.vardas << setw(10) << i.pav <<mean_student(i)<<"/"<<median_student(i)<<setw(10)<< endl;
            }
    }

}

template<typename F>
void lentele(const vector<Studentas>& stud_vector, const string& header, F function) {
    cout << left << setw(10) << "Vardas" << setw(10) << "Pavardė" << setw(25) << header << endl << endl;

    for (auto& i : stud_vector){
        double namu_darbu_dalis = function(i);
        double galutinis_balas = i.egzas*0.6 + namu_darbu_dalis *0.4;
        cout << left << setw(10) << i.vardas << setw(10) << i.pav << setw(10) << galutinis_balas<< endl;
    }
}