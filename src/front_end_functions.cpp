#include "header.h"

int ivadas(){
    int rezimas;

    cout << "\n";
    cout << "╔════════════════════════════════════════════════════════════╗\n";
    cout << "║                  STUDENTŲ REZULTATŲ SISTEMA                ║\n";
    cout << "╠════════════════════════════════════════════════════════════╣\n";
    cout << "║  0    'Rule of 3' testas                                   ║\n";
    cout << "║  1    Įvesti viską rankiniu būdu                           ║\n";
    cout << "║  2    Vardas/pavardė ranka, pažymiai - atsitiktiniai       ║\n";
    cout << "║  3    Nuskaityti duomenis iš failo                         ║\n";
    cout << "║  4    Generuoti atsitiktinius duomenis                     ║\n";
    cout << "║  5    Rūšiuoti į du failus                                 ║\n";
    cout << "╚════════════════════════════════════════════════════════════╝\n";
    cout << "\n";

    while (true) {
        if (cin >> rezimas && rezimas >= 0 && rezimas <= 5) {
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
             cout << left<< setw(10) << i.vardas() << setw(10) << i.pavarde() <<mean_student(i)<<"/"<<median_student(i)<<setw(10)<< endl;
            }
    }
}

template<typename F>
void lentele(const vector<Studentas>& stud_vector, const string& header, F function) {
    cout << left << setw(10) << "Vardas" << setw(10) << "Pavardė" << setw(25) << header << endl << endl;

    for (auto& i : stud_vector){
        double namu_darbu_dalis = function(i);
        double galutinis_balas = i.egzaminas()*0.6 + namu_darbu_dalis *0.4;
        cout << left << setw(10) << i.vardas() << setw(10) << i.pavarde() << setw(10) << galutinis_balas<< endl;
    }
}

void lenteles_atvaizdavimas_file(string tipas, const vector<Studentas>& student_vector) {
    std::ofstream output_file("rezultatas.txt");
    if (!output_file.is_open()) {
        cerr << "Klaida: nepavyko sukurti 'rezultatas.txt' failo!" << endl;
        return;
    }

    if (tipas == "vidurkis") {
        lentele_file(student_vector, "Vidurkis", mean_student, output_file);
    }
    else if (tipas == "mediana") {
        lentele_file(student_vector, "Mediana", median_student, output_file);
    }
    else {
        output_file << left << setw(18) << "Vardas"
                    << setw(18) << "Pavardė"
                    << setw(18) << "Rezultatas (vidurkis/mediana)" << endl;

        for (auto& i : student_vector) {
            output_file << left << setw(18) << i.vardas()
                        << setw(18) << i.pavarde()
                        << mean_student(i) << "/" << median_student(i) << endl;
        }
    }

    output_file.close();
    cout << "Rezultatai įrašyti į 'rezultatas.txt'!" << endl;
}

template<typename F>
void lentele_file(const vector<Studentas>& stud_vector, const string& header, F function, std::ostream& out) {
    out << left << setw(18) << "Vardas"
        << setw(18) << "Pavardė"
        << setw(25) << header << endl << endl;

    for (auto& i : stud_vector) {
        double namu_darbu_dalis = function(i);
        double galutinis_balas = i.egzaminas() * 0.6 + namu_darbu_dalis * 0.4;
        out << left << setw(18) << i.vardas()
            << setw(18) << i.pavarde()
            << setw(18) << galutinis_balas << endl;
    }
}

//list funkcijos

void lenteles_atvaizdavimas_list_file(string tipas, const list<Studentas>& student_vector) {
    std::ofstream output_file("rezultatas.txt");
    if (!output_file.is_open()) {
        cerr << "Klaida: nepavyko sukurti 'rezultatas.txt' failo!" << endl;
        return;
    }

    if (tipas == "vidurkis") {
        lentele_list_file(student_vector, "Vidurkis", mean_student, output_file);
    }
    else if (tipas == "mediana") {
        lentele_list_file(student_vector, "Mediana", median_student, output_file);
    }
    else {
        output_file << left << setw(18) << "Vardas"
                    << setw(18) << "Pavardė"
                    << setw(18) << "Rezultatas (vidurkis/mediana)" << endl << endl;

        for (auto& i : student_vector) {
            output_file << left << setw(18) << i.vardas()
                        << setw(18) << i.pavarde()
                        << mean_student(i) << "/" << median_student(i) << endl;
        }
    }

    output_file.close();
    cout << "Rezultatai įrašyti į 'rezultatas.txt'!" << endl;
}

void lenteles_atvaizdavimas_list(string tipas, list<Studentas> student_vector){
    if(tipas=="vidurkis"){
        lentele_list(student_vector, tipas, mean_student);
    }
    else if(tipas=="mediana"){
        lentele_list(student_vector, tipas, median_student);
    }
    else{
        cout << left << setw(18) << "Vardas" << setw(18) << "Pavarde" << setw(18) << "Rezultatas (vidurkis/mediana)"<<endl;
        cout << endl;
        for(auto i: student_vector) {
             cout << left<< setw(18) << i.vardas() << setw(18) << i.pavarde() <<mean_student(i)<<"/"<<median_student(i)<<setw(18)<< endl;
            }
    }
}

template<typename F>
void lentele_list_file(const list<Studentas>& stud_vector, const string& header, F function, std::ostream& out) {
    out << left << setw(18) << "Vardas"
        << setw(18) << "Pavardė"
        << setw(25) << header << endl << endl;

    for (auto& i : stud_vector) {
        double namu_darbu_dalis = function(i);
        double galutinis_balas = i.egzaminas() * 0.6 + namu_darbu_dalis * 0.4;
        out << left << setw(18) << i.vardas()
            << setw(18) << i.pavarde()
            << setw(18) << galutinis_balas << endl;
    }
}


template<typename F>
void lentele_list(const list<Studentas>& stud_vector, const string& header, F function) {
    cout << left << setw(18) << "Vardas" << setw(18) << "Pavardė" << setw(18) << header << endl << endl;

    for (auto& i : stud_vector){
        double namu_darbu_dalis = function(i);
        double galutinis_balas = i.egzaminas()*0.6 + namu_darbu_dalis *0.4;
        cout << left << setw(18) << i.vardas() << setw(18) << i.pavarde() << setw(18) << galutinis_balas<< endl;
    }
}