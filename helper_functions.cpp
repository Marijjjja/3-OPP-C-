#include "header.h"

double mean_student(const Studentas& s) {
    return mean_calculation(s.namu_darbu_balas);
}

double median_student(const Studentas& s) {
    return median_calculation(s.namu_darbu_balas);
}

double mean_calculation(vector<int> value){
    int suma = 0;

    for (int i: value) {
            suma += i;
        }
    if (suma==0){
        cout<<"Skaičiuojat vidurkį bandyta dalinti iš 0";
        exit(0);
    }
    return double(suma)/double(value.size());
}

double median_calculation(vector<int> value){
    sort(value.begin(), value.end());
    int n = value.size();
    if(n % 2 == 1)
        return value[n/2];
    else
        return (value[n/2 - 1] + value[n/2]) / 2.0;
}

void sorting_values(vector<Studentas>& klasiu_vektorius, int pagal_ka){
    sort(klasiu_vektorius.begin(), klasiu_vektorius.end(), [&](const Studentas &a, const Studentas &b){
        if(pagal_ka == 1) return a.vardas < b.vardas;
        if(pagal_ka == 2) return a.pav < b.pav;
        if(pagal_ka == 3) return a.galutinis_balas < b.galutinis_balas;
        return false;
    });
}

// template <string pagal_ka>
// bool comparison(Studentas &a, Studentas &b) {
//     return a.pagal_ka < b.pagal_ka;
// }