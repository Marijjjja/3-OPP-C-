#include "header.h"

Studentas rankinis_ivedimas(){
    Studentas Laik;
    string vard, pav;
    int grade;
    vector<int> nd;
    int egz;
        
    cout<<"Ivesk varda: "; cin>> vard;
    Laik.setVardas(vard);

    cout<<"Ivesk pavarde: "; cin>> pav;
    Laik.setPavarde(pav);

    cout << "iveskite namu darbu pazymi (iveskite -1, kad pabaigti): " << endl;
    while (cin >> grade) {
        if (grade == -1) break;  
        nd.push_back(grade);
    }
    Laik.setNamuDarbai(nd);

    cout<<"Ivesk egzamino rezultata: "; 
    cin>> egz;

    Laik.setEgzaminas(egz);

    return Laik;
}

Studentas atisitiktiniai_skaiciai(){
    Studentas Laik;
    string vard, pav;
    int grade;
    vector<int> nd;
    int namu_darbu_kiekis;
        
    cout<<"Ivesk varda: "; cin>> vard;
    Laik.setVardas(vard);

    cout<<"Ivesk pavarde: "; cin>> pav;
    Laik.setPavarde(pav);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Kiek norite, kad mokinys turetu namu darbu pazymiu?"<< endl;
    cin >> namu_darbu_kiekis;

    random_device rd;  
    mt19937 gen(rd()); 
    uniform_int_distribution<> dist(1, 10);

    for(int i=0; i<namu_darbu_kiekis; i++){
        grade = dist(gen);
        nd.push_back(grade);
    }
    Laik.setNamuDarbai(nd);

    Laik.setEgzaminas(dist(gen));

    return Laik; 
}

void file_nuskaitymas(string path, string rezultato_tipas, int rezimas, int pagal_ka_rusuoti, int strategija){
    ifstream inFile;
    fstream output_file;
    vector<string> header;
    string headerLine;
    string line;
    string token;
    vector<Studentas> students;
    int nameIdx=-1, surnameIdx=-1, examIdx=-1;
    vector<int> homeworkIdx;
    long lineNum = 0;

    inFile.open(path);
    if (!inFile) {
        cout << "Nepavyko atidaryti file'o -- ivyko klaida.";
        exit(1); 
    }

    // sutvarkome pirmaja eilute, kuri nurodo kur kokia reiksme yra:
    getline(inFile, headerLine);

    stringstream ss(headerLine);
    while (ss >> token) { 
        header.push_back(token);
    }

    //skirta nustatyti kur koks stulpelis
    for (size_t i=0; i<header.size(); i++) {
        string col = header[i];
        if (col.find("ardas") != string::npos) nameIdx = i;
        else if (col.find("avar") != string::npos) surnameIdx = i;
        else if (col.find("ND") != string::npos) homeworkIdx.push_back(i);
        else if (col.find("Egz") != string::npos) examIdx = i;
    }
    
    //duomenu nuskanavimas is txt file'o ir pridejimas prie vektoriaus
    auto start = std::chrono::high_resolution_clock::now();    // Paleisti
    while (getline(inFile, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        Studentas Laik;

        if (lineNum % 10000 == 0 && lineNum!=0) {
            cout << "Nuskaitytų eilučių skaičius: "<< lineNum << endl;
        }

        while (ss >> token) { 
        tokens.push_back(token);
        }

        Laik.setVardas(tokens[nameIdx]);
        Laik.setPavarde(tokens[surnameIdx]);

        vector<int> nd;
        for (int idx : homeworkIdx) {
            string s = tokens[idx];
            if (!s.empty())
                nd.push_back(stoi(s));
            else
                nd.push_back(0);
        }
        Laik.setNamuDarbai(nd);

        Laik.setEgzaminas(stoi(tokens[examIdx]));

        students.push_back(Laik);
        lineNum += 1;
    }
    auto end = std::chrono::high_resolution_clock::now();      // Stabdyti
    std::chrono::duration<double> diff = end-start;            // Skirtumas (s)
    std::cout << "Nuskaityti file'ą užtruko: "<< diff.count() << " s\n";

    inFile.close();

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
            i.skaiciuotiGalutini(calc);
        }

        sorting_values(students, pagal_ka_rusuoti);

        if(strategija==0){

        for(auto& i : students){
            ofstream& target = (i.galutinis_balas() >= 5.0) ? geri : blogi;

            target << left << setw(18) << i.vardas()
                << setw(18) << i.pavarde()
                << setw(18) << i.galutinis_balas() << endl;
            }
        }

        if(strategija==1){
            vector<Studentas> vargsiukas;
            vector<Studentas> galvocius;
            
            for (auto& i : students) {
                if (i.galutinis_balas() >= 5.0)
                    galvocius.push_back(i);
                else
                    vargsiukas.push_back(i);
            }

            for(auto& i: galvocius){
                geri << left << setw(18) << i.vardas()
                << setw(18) << i.pavarde()
                << setw(18) << i.galutinis_balas() << endl;
            }

            for(auto& i: vargsiukas){
                blogi << left << setw(18) << i.vardas()
                << setw(18) << i.pavarde()
                << setw(18) << i.galutinis_balas() << endl;
            }

        }

        if(strategija==2){
            vector<Studentas> vargsiukas;

            copy_if(students.begin(), students.end(), back_inserter(vargsiukas),
             [](const Studentas& s) { return s.galutinis_balas() < 5.0; });

            students.erase(remove_if(students.begin(), students.end(),
                            [](const Studentas& s) { return s.galutinis_balas() < 5.0; }), students.end());


            for(auto& i: vargsiukas){
                blogi << left << setw(18) << i.vardas()
                << setw(18) << i.pavarde()
                << setw(18) << i.galutinis_balas() << endl;
            }

            for(auto& i: students){
                geri << left << setw(18) << i.vardas()
                << setw(18) << i.pavarde()
                << setw(18) << i.galutinis_balas() << endl;
            }

        }
        if (strategija == 3) {
            vector<Studentas> vargsiukai;
            auto start1 = std::chrono::high_resolution_clock::now();
            auto it = find_if(students.begin(), students.end(),
                [](const Studentas& s) { return s.galutinis_balas() == 5.0; });

            if (it != students.end()) {
                vargsiukai = vector<Studentas>(students.begin(), it); 
                students.erase(students.begin(), it);
            }

            for (auto& i : vargsiukai) {
                blogi << left << setw(18) << i.vardas()
                    << setw(18) << i.pavarde()
                    << setw(18) << i.galutinis_balas() << endl;
            }

            for (auto& i : students) {
                geri << left << setw(18) << i.vardas()
                    << setw(18) << i.pavarde()
                    << setw(18) << i.galutinis_balas() << endl;
            }

            auto end1 = std::chrono::high_resolution_clock::now();      // Stabdyti
            std::chrono::duration<double> diff1 = end1-start1;            // Skirtumas (s)
            std::cout << "Surusiuoti file'ą užtruko: "<< diff1.count() << " s\n";
        }

        geri.close();
        blogi.close();
    }
    else {
        lenteles_atvaizdavimas_file(rezultato_tipas, students);
        }
    }

void generated_files(int n){
    ifstream inFile;
    fstream output_file;
    double rezultatas;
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

// --------------- list funkcijos --------------- 

void file_nuskaitymas_list(string path, string rezultato_tipas, int rezimas, int pagal_ka_rusuoti, int strategija){
    ifstream inFile;
    fstream output_file;
    vector<string> header;
    string headerLine;
    string line;
    string token;
    list<Studentas> students;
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
    for (size_t i=0; i<header.size(); i++) {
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

        if (lineNum % 10000 == 0 && lineNum!=0) {
            cout << "Nuskaitytų eilučių skaičius: "<< lineNum << endl;
        }

        while (ss >> token) { 
        tokens.push_back(token);
        }

        Laik.setVardas(tokens[nameIdx]);
        Laik.setPavarde(tokens[surnameIdx]);

        vector<int> nd;
        for (int idx : homeworkIdx) {
            string s = tokens[idx];
            if (!s.empty())
                nd.push_back(stoi(s));
            else
                nd.push_back(0);
        }
        Laik.setNamuDarbai(nd);

        Laik.setEgzaminas(stoi(tokens[examIdx]));

        students.push_back(Laik);
        lineNum += 1;
    }
    inFile.close();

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
            i.skaiciuotiGalutini(calc);
        }

        sorting_values_list(students, pagal_ka_rusuoti);
        
        if(strategija==0){

        for(auto& i : students){
            ofstream& target = (i.galutinis_balas() >= 5.0) ? geri : blogi;

            target << left << setw(18) << i.vardas()
                << setw(18) << i.pavarde()
                << setw(18) << i.galutinis_balas() << endl;
                }
        }
        if(strategija==1){
            auto start2 = std::chrono::high_resolution_clock::now();    // Paleisti
            list<Studentas> vargsiukas;
            list<Studentas> galvocius;
            
            for (auto& i : students) {
                if (i.galutinis_balas() >= 5.0)
                    galvocius.push_back(i);
                else
                    vargsiukas.push_back(i);
            }
            auto end2 = std::chrono::high_resolution_clock::now();      // Stabdyti
            std::chrono::duration<double> diff2 = end2-start2;            // Skirtumas (s)
            std::cout << "Surasyti i fileus uztruko: "<< diff2.count() << " s\n";


            for(auto& i: galvocius){
                geri << left << setw(18) << i.vardas()
                << setw(18) << i.pavarde()
                << setw(18) << i.galutinis_balas() << endl;
            }

            for(auto& i: vargsiukas){
                blogi << left << setw(18) << i.vardas()
                << setw(18) << i.pavarde()
                << setw(18) << i.galutinis_balas() << endl;
            }
        }

        if(strategija==2){
            list<Studentas> vargsiukai;

            auto start = std::chrono::high_resolution_clock::now();

            for (auto it = students.begin(); it != students.end(); ) {
                if (it->galutinis_balas() < 5.0) {
                    vargsiukai.splice(vargsiukai.end(), students, it++);
                } else {
                    ++it;
                }
            }

            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> diff = end - start;
            std::cout << "Skaidymas i vargsiukus ir kietiakus uztruko: " 
                    << diff.count() << " s\n";

            for(auto& i: vargsiukai){
                blogi << left << setw(18) << i.vardas()
                << setw(18) << i.pavarde()
                << setw(18) << i.galutinis_balas() << endl;
            }

            for(auto& i: students){
                geri << left << setw(18) << i.vardas()
                << setw(18) << i.pavarde()
                << setw(18) << i.galutinis_balas() << endl;
            }
        }

        if (strategija == 3) {
            
            auto start = std::chrono::high_resolution_clock::now();
            list<Studentas> vargsiukai;

            auto it = std::partition(students.begin(), students.end(),
                [](const Studentas& s) { return s.galutinis_balas() < 5.0; });

            vargsiukai.splice(vargsiukai.begin(), students, students.begin(), it);

            // auto it = find_if(students.begin(), students.end(),
            //     [](const Studentas& s) { return s.galutinis_balas == 5.0; });

            // if (it != students.end()) {
            //     vargsiukai = list<Studentas>(students.begin(), it);
            //     students.erase(students.begin(), it);
            // }
            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> diff = end - start;
            std::cout << "Skaidymas i vargsiukus ir kietiakus uztruko: " 
                    << diff.count() << " s\n";

            for (auto& i : vargsiukai) {
                blogi << left << setw(18) << i.vardas()
                    << setw(18) << i.pavarde()
                    << setw(18) << i.galutinis_balas() << endl;
            }

            for (auto& i : students) {
                geri << left << setw(18) << i.vardas()
                    << setw(18) << i.pavarde()
                    << setw(18) << i.galutinis_balas() << endl;
            }
        }

        geri.close();
        blogi.close();
    }   
    else {
        lenteles_atvaizdavimas_list_file(rezultato_tipas, students);
        }
    } 

void sorting_values_list(list<Studentas>& klasiu_vektorius, int pagal_ka){
    klasiu_vektorius.sort([&](const Studentas &a, const Studentas &b) {
        if (pagal_ka == 1) return a.vardas() < b.vardas();
        if (pagal_ka == 2) return a.pavarde() < b.pavarde();
        if (pagal_ka == 3) return a.galutinis_balas() < b.galutinis_balas();
        return false;
        });
    }

