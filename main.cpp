/** @file */
#include <iostream>
#include "funkcje.h"
#include <string>
#include <fstream>

int main(int argc, char** argv)
{
    std::string sciezka_wejsciowa, sciezka_wyjsciowa;
    int k{}; 
    int d{};

    if (argc < 9) {
        wyswietl_pomoc();
        return 1;
    }

    for (int i = 1; i < argc - 1; ++i)
    {
        std::string parametr = argv[i];
        if (parametr == "-i") {
            sciezka_wejsciowa = argv[++i];
        }
        else if (parametr == "-o") {
            sciezka_wyjsciowa = argv[++i];
        }
        else if (parametr == "-k") {
            k = atoi(argv[++i]);
        }
        else if (parametr == "-d") {
            d = atoi(argv[++i]);
        }
        else {
            std::cerr << "Nieznany parametr: " << parametr << "\n";
            wyswietl_pomoc();
            return 1;
        }
    }

    std::vector<Typ_wektor_nr_klastru> wektor_struktur = przepisz(d, sciezka_wejsciowa);
    if (wektor_struktur.empty()) {
        return 1;
    }

    auto ilosc_wierszy = wektor_struktur.size();
    std::vector<std::vector<double>> centroidy = pierwsze_centroidy(wektor_struktur, k, ilosc_wierszy);

    double warunek = 1;
    double warunek_stary;
    double stala = 0.0001;
    double obliczenia;

    int li = 0;
    while (li < 100) {
        std::vector<std::vector<double>> wektor_odleglosci = euklides(d, k, ilosc_wierszy, centroidy, wektor_struktur);
        std::vector<std::vector<double>> posegregowane = segregowanie(k, ilosc_wierszy, wektor_odleglosci);
        przyporzadkowanie_do_klastrow(posegregowane, wektor_struktur, k, ilosc_wierszy);
        std::vector<std::vector<double>> centroidy_nowe = nowe_centroidy(wektor_struktur, k, ilosc_wierszy, d);

        if (li > 0)
        {
            warunek_stary = warunek;
            warunek = blad_kwantylizacji(wektor_struktur, centroidy_nowe, d, k, ilosc_wierszy);
            if (warunek == 0) break;
            obliczenia = (warunek_stary - warunek) / warunek;
            if (obliczenia < stala) break;
        }
        else {
            warunek = blad_kwantylizacji(wektor_struktur, centroidy_nowe, d, k, ilosc_wierszy);
        }

        li++;
        centroidy = centroidy_nowe;
    }

    wypisz(sciezka_wyjsciowa, wektor_struktur, centroidy, ilosc_wierszy, k, d);

    return 0;
}
