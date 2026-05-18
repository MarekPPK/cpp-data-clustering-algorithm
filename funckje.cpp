/** @file */
#include "funkcje.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <cmath>
#include <sstream>
#include <set>

/** To jest funkcja, ktora zapisuje liczby z pliku do struktury. */

std::vector<Typ_wektor_nr_klastru> przepisz(int d, std::string wejscie) {
    std::ifstream pliczek(wejscie);
    if (!pliczek) {
        std::cerr << "nie mozna otworzyc pliku";
        pliczek.close();
        return {};
    }
    std::vector<Typ_wektor_nr_klastru> macierz;
    std::string linia;
    size_t dlugosc_pierwszego_wiersza = d;

    while (std::getline(pliczek, linia)) {
        if (linia.empty() || std::all_of(linia.begin(), linia.end(), ::isspace)) {
            continue;
        }

        std::istringstream iss(linia);
        double val;
        Typ_wektor_nr_klastru wiersz;

        while (iss >> val) {
            wiersz.wektor.push_back(val);
        }

        if (wiersz.wektor.empty()) {
            continue;
        }

        if (wiersz.wektor.size() != dlugosc_pierwszego_wiersza) {
            std::cerr << "Blad: Wiersz o niewlasciwej dlugosci ("
                << wiersz.wektor.size()
                << "), oczekiwano: "
                << dlugosc_pierwszego_wiersza << std::endl;
            pliczek.close();
            return {};
        }

        macierz.push_back(wiersz);
    }
    pliczek.close();
    return macierz;
}

/** Funkcja losujaca liczbe z podanego zakresu. */

int rand_int(int low, int high) {
    static std::default_random_engine re{ std::random_device{}() };
    std::uniform_int_distribution<int> uid(low, high);
    return uid(re);
}

/** Funkcja liczaca odleglosci punktow od centroidow. */

std::vector<std::vector<double>> euklides(int liczba_d, int liczba_k, int il_w, std::vector<std::vector<double>>& c, std::vector<Typ_wektor_nr_klastru>& w) {
    auto dlugosc_i = il_w;
    double pod_pierw = 0;
    std::vector<double> vector_z_odleglosciami;
    std::vector<std::vector<double>> vector_z_odleglosciami2;
    double odleglosc;
    double z_pierw;
    for (int z = 0; z < liczba_k; z++) {
        for (int i = 0; i < dlugosc_i; i++) {
            for (int j = 0; j < liczba_d; j++) {
                odleglosc = w.at(i).wektor.at(j) - c.at(z).at(j);
                pod_pierw += pow(odleglosc, 2);
            }
            z_pierw = sqrt(pod_pierw);
            vector_z_odleglosciami.push_back(z_pierw);
            pod_pierw = 0;
        }
    }
    vector_z_odleglosciami2.push_back(vector_z_odleglosciami);
    return vector_z_odleglosciami2;
}

/** Funkcja segregujaca wektor z odleglosciami. */

std::vector<std::vector<double>> segregowanie(int k, int ct, std::vector<std::vector<double>>& w) {
    std::vector<double> w1;
    std::vector<std::vector<double>> w2;
    int z;
    for (int i = 0; i < ct; i++) {
        z = i;
        for (int j = 0; j < k; j++) {
            w1.push_back(w.at(0).at(z));
            z += ct;
        }
    }
    w2.push_back(w1);
    return w2;
}

/** Funkcja przydziela punkty do odpowiednich klastrow na podstawie odleglosci. */

void przyporzadkowanie_do_klastrow(std::vector<std::vector<double>>& w, std::vector<Typ_wektor_nr_klastru>& t, int k, int il_w) {
    int j = 0;
    int wi = 0;
    int i;
    int x;
    for (j; j < k * il_w; j += k) {
        double do_spr = w.at(0).at(j);
        i = j + 1;
        x = 1;
        for (i; i <= k - 1 + j; i++) {
            if (w.at(0).at(i) < do_spr) {
                t.at(wi).aktualny_numer_klastru = x;
                do_spr = w.at(0).at(i);
            }
            else if (t.at(wi).aktualny_numer_klastru == -1)
                t.at(wi).aktualny_numer_klastru = 0;
            x++;
        }
        wi++;
    }
}

/** Funkcja tworzy nowe centroidy dla klastrow. */

std::vector<std::vector<double>> nowe_centroidy(std::vector<Typ_wektor_nr_klastru>& m, int k, int w, int d) {
    double ct = 0;
    double suma = 0;
    double wspolrzedna;
    std::vector<double> centroid;
    std::vector<std::vector<double>> kontener;
    for (int i = 0; i < k; i++) {
        for (int n = 0; n < d; n++) {
            for (int j = 0; j < w; j++) {
                if (m.at(j).aktualny_numer_klastru == i) {
                    suma += m.at(j).wektor.at(n);
                    ct++;
                }
            }
            if (ct > 0) wspolrzedna = suma / ct;
            centroid.push_back(wspolrzedna);
            suma = 0;
            ct = 0;
            wspolrzedna = 0;
        }
        kontener.push_back(centroid);
        centroid.clear();
    }
    return kontener;
}

/** Funkcja do wyswietlania pomocy. */

void wyswietl_pomoc() {
    std::cout << "Uzycie: ./program -i <plik_wejsciowy> -o <plik_wyjsciowy> -k <ilosc_klastrow> -d <ilosc_wymiarow>\n";
    std::cout << "Przyklad: ./program -i input.txt -o output.txt -k 4 -d 4\n";
}

/** Funkcja zapisuje obliczenia do pliku wyjsciowego. */

void wypisz(std::string wyjscie, std::vector<Typ_wektor_nr_klastru>& macierz, std::vector<std::vector<double>> centroidy, int ilosc_wierszy, int k, int d) {
    std::ofstream plik(wyjscie);
    if (plik) {
        for (int nr = 0; nr < k; nr++) {
            plik << "Klaster: " << nr << "\n";
            for (int c = 0; c < d; c++) {
                plik << centroidy.at(nr).at(c) << " ";
            }
            plik << "\n";
            for (int i = 0; i < ilosc_wierszy; i++) {
                if (macierz.at(i).aktualny_numer_klastru == nr) {
                    for (int j = 0; j < d; j++) {
                        plik << macierz.at(i).wektor.at(j) << " ";
                    }
                    plik << "\n";
                }
            }
        }
        plik.close();
    }
}

/** Funkcja losuje pierwsze centroidy z danych wejsciowych. */

std::vector<std::vector<double>> pierwsze_centroidy(std::vector<Typ_wektor_nr_klastru>s1, int k, int il_w)
{
    std::set<int>indeksy;
    std::vector<std::vector<double>> centroidy;
    int indeks;
    for (int i = 0;i < k;++i)
    {
        indeks = rand_int(0, il_w - 1);
        indeksy.insert(indeks);
        if (indeksy.size() == i)i--;
    }
    for (int x : indeksy) {
        centroidy.push_back(s1.at(x).wektor);
    }
    return centroidy;
}

/** Funkcja oblicza blad kwantylizacji pomiedzy centroidami a punktami w danych klastrach. */

double blad_kwantylizacji(std::vector<Typ_wektor_nr_klastru>& ws, std::vector<std::vector<double>>& nowy, int d, int k, int il_w)
{
    double wynik = 0;
    double suma = 0;
    for (int j = 0; j < k; j++) {
        for (int i = 0; i < il_w; i++) {
            if (ws.at(i).aktualny_numer_klastru == j) {
                for (int n = 0;n < d; n++) {
                    double roznica = ws.at(i).wektor.at(n) - nowy.at(j).at(n);
                    suma += roznica * roznica;
                }
            }
        }
    }
    wynik = suma / il_w;
    return wynik;
}

