#include "matrix.h"

#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

namespace
{
    std::mt19937& generator()
    {
        static std::mt19937 gen(std::random_device{}());
        return gen;
    }
}

/**
 * @brief Tworzy pustą macierz o rozmiarze 0 x 0.
 */
matrix::matrix(void)
    : n(0), zaalokowany_rozmiar(0), dane(nullptr)
{
}

/**
 * @brief Tworzy macierz kwadratową o podanym rozmiarze.
 *
 * Wszystkie elementy nowej macierzy są inicjalizowane wartością 0.
 *
 * @param rozmiar Liczba wierszy i kolumn macierzy.
 */
matrix::matrix(int rozmiar)
    : n(0), zaalokowany_rozmiar(0), dane(nullptr)
{
    alokuj(rozmiar);
}

/**
 * @brief Tworzy macierz na podstawie tablicy jednowymiarowej.
 *
 * Elementy są kopiowane z tablicy w kolejności wierszowej.
 *
 * @param rozmiar Liczba wierszy i kolumn macierzy.
 * @param t Tablica zawierająca wartości elementów macierzy.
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
 *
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

/**
 * @brief Niszczy macierz i zwalnia zajmowaną pamięć.
 */
matrix::~matrix(void)
{
    // unique_ptr automatycznie zwalnia pamięć.
}

/**
 * @brief Przydziela pamięć dla macierzy o podanym rozmiarze.
 *
 * Istniejące dane zostają usunięte, a wszystkie elementy nowej macierzy
 * są ustawiane na 0. Ujemny rozmiar jest traktowany jako 0.
 *
 * @param rozmiar Liczba wierszy i kolumn macierzy.
 * @return Referencja do bieżącego obiektu.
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
 * @brief Ustawia wartość elementu macierzy.
 *
 * Współrzędne spoza zakresu macierzy są ignorowane.
 *
 * @param x Indeks kolumny.
 * @param y Indeks wiersza.
 * @param wartosc Nowa wartość elementu.
 * @return Referencja do bieżącego obiektu.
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
 * @brief Zwraca wartość elementu macierzy.
 *
 * Dla współrzędnych spoza zakresu macierzy zwracana jest wartość 0.
 *
 * @param x Indeks kolumny.
 * @param y Indeks wiersza.
 * @return Wartość elementu macierzy lub 0, gdy indeksy są niepoprawne.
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
 * @brief Transponuje macierz.
 *
 * Wiersze macierzy zostają zamienione z jej kolumnami.
 *
 * @return Referencja do zmodyfikowanego obiektu.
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
 * @brief Wypełnia macierz losowymi wartościami z zakresu 0–9.
 *
 * @return Referencja do zmodyfikowanego obiektu.
 */
matrix& matrix::losuj(void)
{
    return losuj(9);
}

/**
 * @brief Wypełnia macierz losowymi wartościami.
 *
 * Losowane wartości należą do przedziału domkniętego
 * od 0 do `maksymalna_wartosc`.
 *
 * @param maksymalna_wartosc Maksymalna możliwa wartość elementu.
 * @return Referencja do zmodyfikowanego obiektu.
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

matrix& matrix::operator++(int)
{
    return operator+=(1);
}

matrix& matrix::operator--(int)
{
    return operator-=(1);
}

matrix& matrix::operator+=(int a)
{
    return operator+(a);
}

matrix& matrix::operator-=(int a)
{
    return operator-(a);
}

matrix& matrix::operator*=(int a)
{
    return operator*(a);
}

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
            suma_m += m.dane[y * m.zaalokowanych