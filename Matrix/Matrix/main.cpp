#include <iostream>
#include "matrix.h"

/**
 * @brief Wyświetla nazwę testu oraz zawartość macierzy.
 * @param nazwa Nazwa wykonywanego testu.
 * @param m Macierz przeznaczona do wyświetlenia.
 */
void pokaz_test(const char* nazwa, matrix& m)
{
    std::cout << "\n--- " << nazwa << " ---\n";
    std::cout << m << '\n';
}

/**
 * @brief Uruchamia demonstrację działania klasy matrix.
 *
 * Program prezentuje tworzenie, wypełnianie i przekształcanie macierzy,
 * operacje arytmetyczne oraz operatory porównania.
 *
 * @return 0 po poprawnym zakończeniu programu.
 */
int main()
{
    std::cout << "Test klasy matrix\n";

    matrix a(3);
    pokaz_test("Pusta macierz 3x3", a);

    a.wstaw(0, 0, 1)
        .wstaw(1, 0, 2)
        .wstaw(2, 0, 3)
        .wstaw(0, 1, 4)
        .wstaw(1, 1, 5)
        .wstaw(2, 1, 6)
        .wstaw(0, 2, 7)
        .wstaw(1, 2, 8)
        .wstaw(2, 2, 9);

    pokaz_test("Macierz po wstawieniu elementow", a);

    std::cout << "\nElement [1][1]: "
        << a.pokaz(1, 1) << '\n';

    matrix kopia(a);
    pokaz_test("Kopia macierzy", kopia);

    kopia.dowroc();
    pokaz_test("Macierz po transpozycji", kopia);

    int tablica[9] =
    {
        1, 2, 3,
        4, 5, 6,
        7, 8, 9
    };

    matrix z_tablicy(3, tablica);
    pokaz_test("Macierz utworzona z tablicy", z_tablicy);

    int przekatna[3] = { 10, 20, 30 };

    matrix m1(3);
    m1.diagonalna(przekatna);
    pokaz_test("Diagonalna", m1);

    matrix m2(3);
    m2.diagonalna_k(1, przekatna);
    pokaz_test("Diagonalna nad glowna", m2);

    matrix m3(3);
    m3.diagonalna_k(-1, przekatna);
    pokaz_test("Diagonalna pod glowna", m3);

    matrix m4(3);
    m4.kolumna(1, przekatna);
    pokaz_test("Kolumna nr 1", m4);

    matrix m5(3);
    m5.wiersz(2, przekatna);
    pokaz_test("Wiersz nr 2", m5);

    matrix m6(3);
    m6.przekatna();
    pokaz_test("Macierz jednostkowa", m6);

    matrix m7(3);
    m7.pod_przekatna();
    pokaz_test("Elementy pod przekatna", m7);

    matrix m8(3);
    m8.nad_przekatna();
    pokaz_test("Elementy nad przekatna", m8);

    matrix m9(4);
    m9.szachownica();
    pokaz_test("Szachownica", m9);

    matrix losowa(3);
    losowa.losuj();
    pokaz_test("Losowa macierz od 0 do 9", losowa);

    losowa.losuj(100);
    pokaz_test("Losowa macierz od 0 do 100", losowa);

    matrix arytmetyka(2);

    arytmetyka.wstaw(0, 0, 1)
        .wstaw(1, 0, 2)
        .wstaw(0, 1, 3)
        .wstaw(1, 1, 4);

    pokaz_test("Macierz arytmetyczna", arytmetyka);

    arytmetyka + 2;
    pokaz_test("Macierz + 2", arytmetyka);

    arytmetyka - 1;
    pokaz_test("Macierz - 1", arytmetyka);

    arytmetyka * 3;
    pokaz_test("Macierz * 3", arytmetyka);

    arytmetyka += 1;
    arytmetyka -= 1;
    arytmetyka *= 2;
    pokaz_test("Operatory +=, -=, *=", arytmetyka);

    arytmetyka++;
    pokaz_test("Operator postinkrementacji", arytmetyka);

    arytmetyka--;
    pokaz_test("Operator postdekrementacji", arytmetyka);

    arytmetyka(0.5);
    pokaz_test("Operator funkcyjny (mnozenie przez 0.5)", arytmetyka);

    matrix lewa(2);
    lewa.wstaw(0, 0, 1)
        .wstaw(1, 0, 2)
        .wstaw(0, 1, 3)
        .wstaw(1, 1, 4);

    matrix prawa(2);
    prawa.wstaw(0, 0, 5)
        .wstaw(1, 0, 6)
        .wstaw(0, 1, 7)
        .wstaw(1, 1, 8);

    lewa + prawa;
    pokaz_test("Dodawanie macierzy", lewa);

    matrix mnozenie(2);
    mnozenie.wstaw(0, 0, 1)
        .wstaw(1, 0, 2)
        .wstaw(0, 1, 3)
        .wstaw(1, 1, 4);

    matrix druga(2);
    druga.wstaw(0, 0, 5)
        .wstaw(1, 0, 6)
        .wstaw(0, 1, 7)
        .wstaw(1, 1, 8);

    mnozenie* druga;
    pokaz_test("Mnozenie macierzy", mnozenie);

    matrix skalar(2);
    skalar.wstaw(0, 0, 1)
        .wstaw(1, 0, 2)
        .wstaw(0, 1, 3)
        .wstaw(1, 1, 4);

    matrix wynik_plus = 10 + skalar;
    pokaz_test("10 + macierz", wynik_plus);

    matrix wynik_razy = 2 * skalar;
    pokaz_test("2 * macierz", wynik_razy);

    matrix wynik_minus = 10 - skalar;
    pokaz_test("10 - macierz", wynik_minus);

    matrix porownywana_1(2);
    porownywana_1.wstaw(0, 0, 1)
        .wstaw(1, 0, 2)
        .wstaw(0, 1, 3)
        .wstaw(1, 1, 4);

    matrix porownywana_2(porownywana_1);

    std::cout << "\n--- Porownanie ---\n";
    std::cout << "Czy macierze sa rowne: "
        << (porownywana_1 == porownywana_2 ? "tak" : "nie")
        << '\n';

    std::cout << "Czy pierwsza jest wieksza: "
        << (porownywana_1 > porownywana_2 ? "tak" : "nie")
        << '\n';

    std::cout << "Czy pierwsza jest mniejsza: "
        << (porownywana_1 < porownywana_2 ? "tak" : "nie")
        << '\n';

    matrix alokowana;
    alokowana.alokuj(2);
    alokowana.przekatna();
    pokaz_test("Macierz po alokuj(2)", alokowana);

    std::cout << "\nTesty zakonczone.\n";
    return 0;
}