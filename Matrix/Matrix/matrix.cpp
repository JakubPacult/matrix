#include "matrix.h"

#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

namespace
{
    /** @brief Zwraca generator liczb pseudolosowych używany przez klasę matrix. */
    std::mt19937& generator()
    {
        static std::mt19937 gen(std::random_device{}());
        return gen;
    }
}

/** @brief Tworzy pustą macierz o rozmiarze 0 x 0. */
matrix::matrix(void)
    : n(0), zaalokowany_rozmiar(0), dane(nullptr)
{
}

/**
 * @brief Tworzy macierz kwadratową o podanym rozmiarze.
 * @param rozmiar Liczba wierszy i kolumn macierzy.
 */
matrix::matrix(int rozmiar)
    : n(0), zaalokowany_rozmiar(0), dane(nullptr)
{
    alokuj(rozmiar);
}

/**
 * @brief Tworzy macierz i kopiuje do niej dane z tablicy.
 * @param rozmiar Liczba wierszy i kolumn macierzy.
 * @param t Tablica wartości początkowych.
 */
matrix::matrix(int rozmiar, int* t)
    : n(0), zaalokowany_rozmiar(0), dane(nullptr)
{
    alokuj(rozmiar);

    if (t != nullptr)
    {
        for (int y = 0; y < n; ++y)
        {
            for (int x = 0; x < n; ++x)
            {
                dane[y * zaalokowany_rozmiar + x] =
                    t[y * n + x];
            }
        }
    }
}

/**
 * @brief Tworzy kopię istniejącej macierzy.
 * @param m Macierz źródłowa.
 */
matrix::matrix(matrix& m)
    : n(0), zaalokowany_rozmiar(0), dane(nullptr)
{
    alokuj(m.n);

    for (int y = 0; y < n; ++y)
    {
        for (int x = 0; x < n; ++x)
        {
            dane[y * zaalokowany_rozmiar + x] =
                m.dane[y * m.zaalokowany_rozmiar + x];
        }
    }
}

/** @brief Zwalnia pamięć zajmowaną przez macierz. */
matrix::~matrix(void)
{
    // unique_ptr automatycznie zwalnia pamięć.
}

/**
 * @brief Przydziela pamięć dla macierzy i zeruje jej elementy.
 * @param rozmiar Nowy rozmiar macierzy.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::alokuj(int rozmiar)
{
    if (rozmiar < 0)
    {
        rozmiar = 0;
    }

    n = rozmiar;
    zaalokowany_rozmiar = rozmiar;

    if (rozmiar == 0)
    {
        dane.reset();
    }
    else
    {
        dane = std::make_unique<int[]>(
            rozmiar * rozmiar
        );

        std::fill(
            dane.get(),
            dane.get() + rozmiar * rozmiar,
            0
        );
    }

    return *this;
}

/**
 * @brief Wstawia wartość pod wskazane współrzędne.
 * @param x Indeks kolumny.
 * @param y Indeks wiersza.
 * @param wartosc Wartość elementu.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::wstaw(int x, int y, int wartosc)
{
    if (x >= 0 && x < n && y >= 0 && y < n)
    {
        dane[y * zaalokowany_rozmiar + x] = wartosc;
    }

    return *this;
}

/**
 * @brief Odczytuje wartość elementu macierzy.
 * @param x Indeks kolumny.
 * @param y Indeks wiersza.
 * @return Wartość elementu albo 0 dla nieprawidłowych współrzędnych.
 */
int matrix::pokaz(int x, int y)
{
    if (x >= 0 && x < n && y >= 0 && y < n)
    {
        return dane[y * zaalokowany_rozmiar + x];
    }

    return 0;
}

/**
 * @brief Wykonuje transpozycję macierzy.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::dowroc(void)
{
    for (int y = 0; y < n; ++y)
    {
        for (int x = y + 1; x < n; ++x)
        {
            std::swap(
                dane[y * zaalokowany_rozmiar + x],
                dane[x * zaalokowany_rozmiar + y]
            );
        }
    }

    return *this;
}

/**
 * @brief Wypełnia macierz losowymi wartościami z zakresu od 0 do 9.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::losuj(void)
{
    return losuj(9);
}

/**
 * @brief Wypełnia macierz losowymi wartościami.
 * @param maksymalna_wartosc Maksymalna losowana wartość.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::losuj(int maksymalna_wartosc)
{
    if (maksymalna_wartosc < 0)
    {
        maksymalna_wartosc = 0;
    }

    std::uniform_int_distribution<int> distribution(
        0,
        maksymalna_wartosc
    );

    for (int y = 0; y < n; ++y)
    {
        for (int x = 0; x < n; ++x)
        {
            dane[y * zaalokowany_rozmiar + x] =
                distribution(generator());
        }
    }

    return *this;
}

/**
 * @brief Tworzy macierz diagonalną.
 * @param t Tablica wartości głównej przekątnej.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::diagonalna(int* t)
{
    std::fill(
        dane.get(),
        dane.get() + n * zaalokowany_rozmiar,
        0
    );

    if (t != nullptr)
    {
        for (int i = 0; i < n; ++i)
        {
            dane[i * zaalokowany_rozmiar + i] = t[i];
        }
    }

    return *this;
}

/**
 * @brief Wypełnia wskazaną diagonalę wartościami.
 * @param k Numer diagonali względem głównej przekątnej.
 * @param t Tablica wartości diagonali.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::diagonalna_k(int k, int* t)
{
    std::fill(
        dane.get(),
        dane.get() + n * zaalokowany_rozmiar,
        0
    );

    int x = k >= 0 ? k : 0;
    int y = k < 0 ? -k : 0;
    int liczba_elementow = n - std::abs(k);

    if (t != nullptr && liczba_elementow > 0)
    {
        for (int i = 0; i < liczba_elementow; ++i)
        {
            dane[(y + i) * zaalokowany_rozmiar + x + i] = t[i];
        }
    }

    return *this;
}

/**
 * @brief Wypełnia wskazaną kolumnę wartościami.
 * @param x Indeks kolumny.
 * @param t Tablica wartości.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::kolumna(int x, int* t)
{
    std::fill(
        dane.get(),
        dane.get() + n * zaalokowany_rozmiar,
        0
    );

    if (t != nullptr && x >= 0 && x < n)
    {
        for (int y = 0; y < n; ++y)
        {
            dane[y * zaalokowany_rozmiar + x] = t[y];
        }
    }

    return *this;
}

/**
 * @brief Wypełnia wskazany wiersz wartościami.
 * @param y Indeks wiersza.
 * @param t Tablica wartości.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::wiersz(int y, int* t)
{
    std::fill(
        dane.get(),
        dane.get() + n * zaalokowany_rozmiar,
        0
    );

    if (t != nullptr && y >= 0 && y < n)
    {
        for (int x = 0; x < n; ++x)
        {
            dane[y * zaalokowany_rozmiar + x] = t[x];
        }
    }

    return *this;
}

/**
 * @brief Tworzy macierz jednostkową.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::przekatna(void)
{
    std::fill(
        dane.get(),
        dane.get() + n * zaalokowany_rozmiar,
        0
    );

    for (int i = 0; i < n; ++i)
    {
        dane[i * zaalokowany_rozmiar + i] = 1;
    }

    return *this;
}

/**
 * @brief Wypełnia jedynkami elementy pod główną przekątną.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::pod_przekatna(void)
{
    std::fill(
        dane.get(),
        dane.get() + n * zaalokowany_rozmiar,
        0
    );

    for (int y = 1; y < n; ++y)
    {
        for (int x = 0; x < y; ++x)
        {
            dane[y * zaalokowany_rozmiar + x] = 1;
        }
    }

    return *this;
}

/**
 * @brief Wypełnia jedynkami elementy nad główną przekątną.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::nad_przekatna(void)
{
    std::fill(
        dane.get(),
        dane.get() + n * zaalokowany_rozmiar,
        0
    );

    for (int y = 0; y < n; ++y)
    {
        for (int x = y + 1; x < n; ++x)
        {
            dane[y * zaalokowany_rozmiar + x] = 1;
        }
    }

    return *this;
}

/**
 * @brief Tworzy wzór szachownicy z wartości 0 i 1.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::szachownica(void)
{
    for (int y = 0; y < n; ++y)
    {
        for (int x = 0; x < n; ++x)
        {
            dane[y * zaalokowany_rozmiar + x] =
                (x + y) % 2;
        }
    }

    return *this;
}

/**
 * @brief Dodaje elementy dwóch macierzy.
 * @param m Macierz dodawana do bieżącej macierzy.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::operator+(matrix& m)
{
    if (n != m.n)
    {
        return *this;
    }

    for (int y = 0; y < n; ++y)
    {
        for (int x = 0; x < n; ++x)
        {
            dane[y * zaalokowany_rozmiar + x] +=
                m.dane[y * m.zaalokowany_rozmiar + x];
        }
    }

    return *this;
}

/**
 * @brief Mnoży bieżącą macierz przez inną macierz.
 * @param m Macierz używana w mnożeniu.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::operator*(matrix& m)
{
    if (n != m.n)
    {
        return *this;
    }

    std::vector<int> wynik(n * n, 0);

    for (int y = 0; y < n; ++y)
    {
        for (int x = 0; x < n; ++x)
        {
            for (int k = 0; k < n; ++k)
            {
                wynik[y * n + x] +=
                    dane[y * zaalokowany_rozmiar + k] *
                    m.dane[k * m.zaalokowany_rozmiar + x];
            }
        }
    }

    for (int y = 0; y < n; ++y)
    {
        for (int x = 0; x < n; ++x)
        {
            dane[y * zaalokowany_rozmiar + x] =
                wynik[y * n + x];
        }
    }

    return *this;
}

/**
 * @brief Dodaje skalar do każdego elementu macierzy.
 * @param a Skalar.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::operator+(int a)
{
    for (int y = 0; y < n; ++y)
    {
        for (int x = 0; x < n; ++x)
        {
            dane[y * zaalokowany_rozmiar + x] += a;
        }
    }

    return *this;
}

/**
 * @brief Mnoży każdy element macierzy przez skalar.
 * @param a Skalar.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::operator*(int a)
{
    for (int y = 0; y < n; ++y)
    {
        for (int x = 0; x < n; ++x)
        {
            dane[y * zaalokowany_rozmiar + x] *= a;
        }
    }

    return *this;
}

/**
 * @brief Odejmuje skalar od każdego elementu macierzy.
 * @param a Skalar.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::operator-(int a)
{
    for (int y = 0; y < n; ++y)
    {
        for (int x = 0; x < n; ++x)
        {
            dane[y * zaalokowany_rozmiar + x] -= a;
        }
    }

    return *this;
}

/**
 * @brief Dodaje skalar do macierzy.
 * @param a Skalar.
 * @param m Macierz źródłowa.
 * @return Nowa macierz wynikowa.
 */
matrix operator+(int a, matrix& m)
{
    matrix wynik(m);

    for (int y = 0; y < wynik.n; ++y)
    {
        for (int x = 0; x < wynik.n; ++x)
        {
            wynik.dane[y * wynik.zaalokowany_rozmiar + x] += a;
        }
    }

    return matrix(wynik);
}

/**
 * @brief Mnoży macierz przez skalar.
 * @param a Skalar.
 * @param m Macierz źródłowa.
 * @return Nowa macierz wynikowa.
 */
matrix operator*(int a, matrix& m)
{
    matrix wynik(m);

    for (int y = 0; y < wynik.n; ++y)
    {
        for (int x = 0; x < wynik.n; ++x)
        {
            wynik.dane[y * wynik.zaalokowany_rozmiar + x] *= a;
        }
    }

    return matrix(wynik);
}

/**
 * @brief Odejmuje elementy macierzy od skalara.
 * @param a Skalar.
 * @param m Macierz źródłowa.
 * @return Nowa macierz wynikowa.
 */
matrix operator-(int a, matrix& m)
{
    matrix wynik(m);

    for (int y = 0; y < wynik.n; ++y)
    {
        for (int x = 0; x < wynik.n; ++x)
        {
            wynik.dane[y * wynik.zaalokowany_rozmiar + x] =
                a - wynik.dane[y * wynik.zaalokowany_rozmiar + x];
        }
    }

    return matrix(wynik);
}

/** @brief Zwiększa każdy element macierzy o 1. */
matrix& matrix::operator++(int)
{
    return operator+=(1);
}

/** @brief Zmniejsza każdy element macierzy o 1. */
matrix& matrix::operator--(int)
{
    return operator-=(1);
}

/**
 * @brief Dodaje skalar do macierzy i zapisuje wynik.
 * @param a Skalar.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::operator+=(int a)
{
    return operator+(a);
}

/**
 * @brief Odejmuje skalar od macierzy i zapisuje wynik.
 * @param a Skalar.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::operator-=(int a)
{
    return operator-(a);
}

/**
 * @brief Mnoży macierz przez skalar i zapisuje wynik.
 * @param a Skalar.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::operator*=(int a)
{
    return operator*(a);
}

/**
 * @brief Mnoży każdy element macierzy przez podaną wartość.
 * @param x Współczynnik mnożenia.
 * @return Referencja do bieżącej macierzy.
 */
matrix& matrix::operator()(double x)
{
    for (int y = 0; y < n; ++y)
    {
        for (int i = 0; i < n; ++i)
        {
            dane[y * zaalokowany_rozmiar + i] =
                static_cast<int>(
                    dane[y * zaalokowany_rozmiar + i] * x
                    );
        }
    }

    return *this;
}

/**
 * @brief Zapisuje macierz do strumienia wyjściowego.
 * @param o Strumień wyjściowy.
 * @param m Macierz do wyświetlenia.
 * @return Referencja do strumienia.
 */
std::ostream& operator<<(std::ostream& o, matrix& m)
{
    for (int y = 0; y < m.n; ++y)
    {
        for (int x = 0; x < m.n; ++x)
        {
            o << m.dane[y * m.zaalokowany_rozmiar + x];

            if (x + 1 < m.n)
            {
                o << '\t';
            }
        }

        if (y + 1 < m.n)
        {
            o << '\n';
        }
    }

    return o;
}

/**
 * @brief Sprawdza równość dwóch macierzy.
 * @param lewa Pierwsza macierz.
 * @param prawa Druga macierz.
 * @return true, jeśli macierze mają taki sam rozmiar i elementy.
 */
bool operator==(const matrix& lewa, const matrix& prawa)
{
    if (lewa.n != prawa.n)
    {
        return false;
    }

    for (int y = 0; y < lewa.n; ++y)
    {
        for (int x = 0; x < lewa.n; ++x)
        {
            if (lewa.dane[y * lewa.zaalokowany_rozmiar + x] !=
                prawa.dane[y * prawa.zaalokowany_rozmiar + x])
            {
                return false;
            }
        }
    }

    return true;
}

/**
 * @brief Porównuje macierze na podstawie rozmiaru lub sumy elementów.
 * @param m Macierz porównywana z bieżącą macierzą.
 * @return true, jeśli bieżąca macierz jest większa.
 */
bool matrix::operator>(const matrix& m)
{
    if (n != m.n)
    {
        return n > m.n;
    }

    long long suma_this = 0;
    long long suma_m = 0;

    for (int y = 0; y < n; ++y)
    {
        for (int x = 0; x < n; ++x)
        {
            suma_this += dane[y * zaalokowany_rozmiar + x];
            suma_m += m.dane[y * m.zaalokowany_rozmiar + x];
        }
    }

    return suma_this > suma_m;
}

/**
 * @brief Porównuje macierze na podstawie rozmiaru lub sumy elementów.
 * @param m Macierz porównywana z bieżącą macierzą.
 * @return true, jeśli bieżąca macierz jest mniejsza.
 */
bool matrix::operator<(const matrix& m)
{
    if (n != m.n)
    {
        return n < m.n;
    }

    long long suma_this = 0;
    long long suma_m = 0;

    for (int y = 0; y < n; ++y)
    {
        for (int x = 0; x < n; ++x)
        {
            suma_this += dane[y * zaalokowany_rozmiar + x];
            suma_m += m.dane[y * m.zaalokowany_rozmiar + x];
        }
    }

    return suma_this < suma_m;
}