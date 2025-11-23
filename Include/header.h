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

#ifndef STUDENTAS_H
#define STUDENTAS_H

using namespace std;

//abstract klase (turi pure virtual function)
class Zmogus{
    protected:
        string vardas_;
        string pavarde_;

    public:
        Zmogus() = default;

        virtual ~Zmogus() = default;

        Zmogus(const string& vardas, const string& pavarde):
            vardas_(vardas), pavarde_(pavarde){}

        inline string vardas() const { return vardas_; }
        inline string pavarde() const { return pavarde_; }

        void setVardas(const string& v) { vardas_ = v; }
        void setPavarde(const string& p) { pavarde_ = p; }

        //pure virtual function
        virtual void print() const = 0;
};  

class Studentas: public Zmogus {
    private:
        vector<int> namu_darbai_;
        int egzaminas_;
        double galutinis_balas_;

    public:
        //konstruktoriai <- pastato musu objekta ir ji automatiskai callinama
        Studentas(): 
            Zmogus(), egzaminas_(0), galutinis_balas_(0.0){}
        
        Studentas(const string& vardas, const string& pavarde):
            Zmogus(vardas, pavarde), egzaminas_(0), galutinis_balas_(0.0){}


        //desktruktorius
        //(RULE OF 3: 1)
        ~Studentas(){
            // vardas_.clear();
            // pavarde_.clear();
            namu_darbai_.clear();
            egzaminas_ = 0 ;
            galutinis_balas_ = 0;
        }

        //(RULE OF 3: 2)
        Studentas(const Studentas& other) = default;
                    
        //(RULE OF 3: 3)
        Studentas& operator=(const Studentas& other)
            {
            if (this != &other) {
                // vardas_ = other.vardas_;
                // pavarde_ = other.pavarde_;
                namu_darbai_ = other.namu_darbai_;
                egzaminas_ = other.egzaminas_;
                galutinis_balas_ = other.galutinis_balas_;
            }
            return *this;
            }

        //grazinti privaciom reiksmem
        inline double galutinis_balas() const { return galutinis_balas_; }
        inline int egzaminas() const { return egzaminas_; }
        inline vector<int> namu_darbai() const { return namu_darbai_; }

        //nustato reiksmes
        void setEgzaminas(int e) { egzaminas_ = e; }
        void setNamuDarbai(const vector<int>& nd) { namu_darbai_ = nd; }

        double skaiciuotiGalutini(double (*metodas)(vector<int>)) {
            galutinis_balas_ = 0.4 * metodas(namu_darbai_) + 0.6 * egzaminas_;
            return galutinis_balas_;
        }

        //suteikia prieiga prie privaciu kintamuju.
        friend istream& operator>>(istream& in, Studentas& s);
        friend ostream& operator<<(ostream& out, const Studentas& s);

        void print() const override {
        cout << vardas_ << " " << pavarde_
            << " galutinis: " << galutinis_balas_ << endl;
        }
};
#endif

template<typename F>
void lentele(const vector<Studentas>& vestud_vectorctor, const string& header, F function);

Studentas rankinis_ivedimas();
Studentas atisitiktiniai_skaiciai();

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

double vidurkis(std::vector<int> v);