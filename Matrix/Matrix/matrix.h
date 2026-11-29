#pragma once

#include <iostream>
#include <memory>

class matrix {
private:
    int n;                                  // aktualny logiczny rozmiar macierzy (n x n)
    int zaalokowany_rozmiar;                // faktyczny zaalokowany wymiar pod kątem metody alokuj(int n)
    std::unique_ptr<int[]> dane;            // ciągła tablica dynamiczna o rozmiarze zaalokowany_rozmiar * zaalokowany_rozmiar

public:
    // Konstruktory i destruktor
    matrix(void);
    matrix(int n);
    matrix(int n, int* t);
    matrix(matrix& m);
    ~matrix(void);

    // Zarządzanie pamięcią
    matrix& alokuj(int n);

    // Podstawowe operacje na elementach i przekształcenia
    matrix& wstaw(int x, int y, int wartosc);
    int pokaz(int x, int y);
    matrix& dowroc(void);

    // Wypełnianie macierzy
    matrix& losuj(void);
    matrix& losuj(int x);
    matrix& diagonalna(int* t);
    matrix& diagonalna_k(int k, int* t);
    matrix& kolumna(int x, int* t);
    matrix& wiersz(int y, int* t);
    matrix& przekatna(void);
    matrix& pod_przekatna(void);
    matrix& nad_przekatna(void);
    matrix& szachownica(void);

    // Operatory arytmetyczne (macierz - macierz oraz macierz - skalar)
    matrix& operator+(matrix& m);
    matrix& operator*(matrix& m);
    matrix& operator+(int a);
    matrix& operator*(int a);
    matrix& operator-(int a);

    // Zaprzyjaźnione operatory arytmetyczne (skalar - macierz)
    friend matrix operator+(int a, matrix& m);
    friend matrix operator*(int a, matrix& m);
    friend matrix operator-(int a, matrix& m);

    // Operatory inkrementacji, dekrementacji i przypisania złożonego
    matrix& operator++(int);
    matrix& operator--(int);
    matrix& operator+=(int a);
    matrix& operator-=(int a);
    matrix& operator*=(int a);

    // Operator funkcyjny
    matrix& operator()(double);

    // Operator strumieniowy
    friend std::ostream& operator<<(std::ostream& o, matrix& m);

    // Operatory porównania
    friend bool operator==(const matrix& lewa, const matrix& prawa);
    bool operator>(const matrix& m);
    bool operator<(const matrix& m);
};