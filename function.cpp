#include "header.h"

Studentas rankinis_ivedimas(string tipas){
    Studentas Laik;
    int sum=0;
    string m;
    int grade;
        
    cout<<"Ivesk varda: "; cin>> Laik.vardas;
    cout<<"Ivesk pavarde: "; cin>> Laik.pav;


    cout << "iveskite namu darbu pazymi (iveskite -1, kad pabaigti): " << endl;
    while (cin >> grade) {
        if (grade == -1) break;        // stop condition
        Laik.namu_darbu_balas.push_back(grade);
        sum += grade;
    }

    cout<<"Ivesk egzamino rezultata: "; 
    cin>> Laik.egzas;
    return Laik;
}

Studentas atisitiktiniai_skaiciai(string tipas){
    Studentas Laik;
    int namu_darbu_kiekis;
    int sum=0;
    int grade;
    string m;
        
    cout<<"Ivesk varda: "; cin>> Laik.vardas;
    cout<<"Ivesk pavarde: "; cin>> Laik.pav;

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); //ignoruoja paskutini 

    cout << "Kiek norite, kad mokinys turetu namu darbu pazymiu?"<< endl;
    cin >> namu_darbu_kiekis;

    random_device rd;  
    mt19937 gen(rd()); 
    uniform_int_distribution<> dist(1, 10);

    for(int i=0; i<namu_darbu_kiekis; i++){
        grade = dist(gen);
        Laik.namu_darbu_balas.push_back(grade);
        sum += grade;
    }

    Laik.egzas = dist(gen);
    return Laik; 
}

void file_nuskaitymas(string path, string rezultato_tipas, int rezimas, int pagal_ka_rusuoti){
    ifstream inFile;
    fstream output_file;
    vector<string> header;
    string headerLine;
    string line;
    string token;
    vector<Studentas> students;
    // Kategorizacija sukagorizuoti_studentai;
    int nameIdx=-1, surnameIdx=-1, examIdx=-1;
    vector<int> homeworkIdx;
    long lineNum = 0;


    //file'o nuskaitymas
    inFile.open(path);
    if (!inFile) {
        cout << "Nepavyko atidaryti file'o -- ivyko klaida.";
        exit(1); // uzbaigia kodo veikima su klaida jei kazkas negerai
    }

    // sutvarkome pirmaja eilute, kuri nurodo kur kokia reiksme yra:
    getline(inFile, headerLine);

    stringstream ss(headerLine);
    while (ss >> token) { 
        header.push_back(token);
    }

    //skirta nustatyti kur koks stulpelis
    for (int i=0; i<header.size(); i++) {
        string col = header[i];
        if (col.find("ardas") != string::npos) nameIdx = i;
        else if (col.find("avar") != string::npos) surnameIdx = i;
        else if (col.find("ND") != string::npos) homeworkIdx.push_back(i);
        else if (col.find("Egz") != string::npos) examIdx = i;
    }
    
    //duomenu nuskanavimas is txt file'o ir pridejimas prie vektoriaus
    while (getline(inFile, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        Studentas Laik;
        double sum=0;

        if (lineNum % 10000 == 0) {
            cout << "Nuskaitytų eilučių skaičius: "<< lineNum << endl;
        }

        while (ss >> token) { 
        tokens.push_back(token);
        }

        Laik.vardas = tokens[nameIdx];
        Laik.pav = tokens[surnameIdx];

        for (int idx: homeworkIdx) {
            string s = tokens[idx];
            if (!s.empty())
                Laik.namu_darbu_balas.push_back(stoi(s));
            else
                Laik.namu_darbu_balas.push_back(0);
        }

        Laik.egzas = stoi(tokens[examIdx]);

        students.push_back(Laik);
        lineNum += 1;
    }
    inFile.close();

    sorting_values(students, pagal_ka_rusuoti);

    // sukagorizuoti_studentai = studento_kategorizacija(students);

    if(rezimas==5){
        ofstream geri("geri_rezultatai.txt");
        ofstream blogi("prasti_rezultatai.txt");

        auto print_header = [](ofstream& f) {
            f << left << setw(18) << "Vardas" << setw(18) << "Pavarde"
            << setw(18) << "Pazymys" << setw(18) << "Kategorija" << endl << endl;
        };

        print_header(geri);
        print_header(blogi);

        auto calc = (rezultato_tipas == "vidurkis")
            ? mean_calculation
            : median_calculation;

        for (auto& i : students) {
            i.galutinis_balas = i.egzas*0.6 + calc(i.namu_darbu_balas)*0.4;
        }
        
        sorting_values(students, pagal_ka_rusuoti);

        for(auto& i : students){
            ofstream& target = (i.galutinis_balas >= 5.0) ? geri : blogi;

            target << left << setw(18) << i.vardas
                << setw(18) << i.pav
                << setw(18) << i.galutinis_balas
                << setw(18) << "yay!" << endl; //sita reikia sutvarkyti gale
        }

        geri.close();
        blogi.close();

        }
   
    else {
        output_file.open("rezultatas.txt", ios::out);
        if (output_file.is_open()){
            lenteles_atvaizdavimas(rezultato_tipas, students);
            output_file.close();
            cout<<"Rezultatai nuskaityti į rezultatai.txt file'ą!"<< endl;
                }
        }
    }

void generated_files(int n){
    ifstream inFile;
    fstream output_file;
    double rezultatas;
    int grade;
    double sum;
    int nd_kiekis;
    vector<int> skaiciu_vektorius;

    random_device rd;  
    mt19937 gen(rd()); 
    uniform_int_distribution<> dist(1, 10);
    uniform_int_distribution<> dist_0(4, 10);

    nd_kiekis = dist_0(rd);

    output_file.open("duomenys__.txt", ios::out);
        output_file << left << setw(18) << "Vardas" 
                            << setw(18) << "Pavarde";
        for(int j=0; j<nd_kiekis; j++){
            output_file << setw(8) << ("ND" + to_string(j+1));
        }
        output_file<< setw(18) << "Egzaminas"<<endl;

    for(int i=0; i<n; i++){

        rezultatas = dist(rd);

        output_file << left << setw(18) << ("Vardas" + to_string(i+1))
                            << setw(18) << ("Pavarde" + to_string(i+1));

        for(int j=0; j<nd_kiekis; j++){
            output_file << setw(8) << dist(rd);
        }
        output_file<< setw(18) << rezultatas << endl;

        }
        output_file.close();
    }

// auto start = std::chrono::high_resolution_clock::now();    // Paleisti
// auto end = std::chrono::high_resolution_clock::now();      // Stabdyti
// std::chrono::duration<double> diff = end-start;            // Skirtumas (s)
// std::cout << "Nuskaityti file'ą užtruko: "<< diff.count() << " s\n";

// for (int grade: Laik.namu_darbu_balas) {
//     sum += grade;
// }

// if(rezultato_tipas=="vidurkis" || rezultato_tipas=="abu"){  
//     if(Laik.namu_darbu_balas.size()!=0){  
//         Laik.rez_avg= Laik.egzas*0.6 + double(sum)/double(Laik.namu_darbu_balas.size()) *0.4;
//     } else {
//         cout << "Nebuvo ivesta namu darbu!" << endl;
//     }
// }
// if(rezultato_tipas=="mediana" || rezultato_tipas=="abu"){
//     Laik.rez_median= Laik.egzas*0.6 + median_calculation(Laik.namu_darbu_balas) *0.4;
// }