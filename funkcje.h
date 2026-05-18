/** @file */
#ifndef funkcje_h
#define funkcje_h
#include <vector>
#include <string>

struct Typ_wektor_nr_klastru
{
    std::vector<double>wektor;
    int aktualny_numer_klastru = -1;
};

int rand_int(int low, int high);

std::vector<std::vector<double>> euklides(int liczba_d, int liczba_k, int il_w, std::vector<std::vector<double>>& c, std::vector<Typ_wektor_nr_klastru>& w);

std::vector<std::vector<double>> segregowanie(int k, int ct, std::vector<std::vector<double>>& w);

std::vector<Typ_wektor_nr_klastru> przepisz(int d, std::string wejscie);

void przyporzadkowanie_do_klastrow(std::vector<std::vector<double>>& w, std::vector<Typ_wektor_nr_klastru>& t, int k, int il_w);

std::vector<std::vector<double>> nowe_centroidy(std::vector<Typ_wektor_nr_klastru>& m, int k, int w, int d);

void wyswietl_pomoc();

void wypisz(std::string wyjscie, std::vector<Typ_wektor_nr_klastru>& macierz, std::vector<std::vector<double>>centroidy, int ilosc_wierszy, int k, int d);

std::vector<std::vector<double>> pierwsze_centroidy(std::vector<Typ_wektor_nr_klastru>s1, int k, int il_w);

double blad_kwantylizacji(std::vector<Typ_wektor_nr_klastru>& ws, std::vector<std::vector<double>>& nowy, int d, int k, int il_w);

#endif 
