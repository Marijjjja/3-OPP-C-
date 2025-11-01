#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <random>
#include <fstream>
#include <sstream>
#include <chrono>
#include <list>
#include <algorithm>
#include <csignal> 

using namespace std;

struct Studentas{
    string vardas;
    string pav;
    vector<int> namu_darbu_balas;
    int egzas;
    double galutinis_balas = 0;
    };


template<typename F>
void lentele(const vector<Studentas>& vestud_vectorctor, const string& header, F function);

void handleInterrupt(int);
Studentas rankinis_ivedimas();
Studentas atisitiktiniai_skaiciai();
// Kategorizacija studento_kategorizacija(vector<Studentas> &vektorius);

double mean_calculation(vector<int> value);
double median_calculation(vector<int> value);

double mean_student(const Studentas& s);
double median_student(const Studentas& s);

void file_nuskaitymas(string path, string rezultato_tipas, int rezimas, int pagal_ka_rusuoti, int strategija);
void sorting_values(vector<Studentas>& klasiu_vektorius, int pagal_ka);
void generated_files(int n);
void lenteles_atvaizdavimas(string tipas, vector<Studentas> student_vector);
int ivadas();

void lenteles_atvaizdavimas_file(string tipas, const vector<Studentas>& student_vector);
template<typename F>
void lentele_file(const vector<Studentas>& stud_vector, const string& header, F function, std::ostream& out); 

//list funckijos
void sorting_values_list(list<Studentas>& klasiu_vektorius, int pagal_ka);
template<typename F>
void lentele_list(const list<Studentas>& stud_vector, const string& header, F function);
void lenteles_atvaizdavimas_list(string tipas, list<Studentas> student_vector);
void file_nuskaitymas_list(string path, string rezultato_tipas, int rezimas, int pagal_ka_rusuoti, int strategija);
void lenteles_atvaizdavimas_list_file(string tipas, const list<Studentas>& student_vector);
template<typename F>
void lentele_list_file(const list<Studentas>& stud_vector, const string& header, F function, std::ostream& out);