# Instrukcje projektowe — klasa `matrix` (C++20)

- Projekt realizowany jest w standardzie **C++20** bez zewnętrznych bibliotek macierzowych (dozwolona wyłącznie standardowa biblioteka C++).
- Klasa `matrix` ma deklarację w `matrix.h` oraz definicje metod i operatorów w `matrix.cpp`; funkcja `main()` znajduje się w `main.cpp` i testuje wszystkie funkcjonalności dla wymiaru co najmniej `n = 30`.
- Dane macierzy kwadratowej `n x n` przechowuj w ciągłej tablicy zarządzanej przez `std::unique_ptr<int[]>` wraz z polami kontrolującymi rozmiar logiczny oraz zaalokowaną pojemność (`alokuj(int n)` nie zmniejsza większej istniejącej alokacji).
- Zachowuj dokładnie sygnatury metod i operatorów zdefiniowane w `matrix.h` (w tym `dowroc()`, `alokuj`, `wstaw`, `pokaz`, `losuj`, `diagonalna`, `diagonalna_k`, `kolumna`, `wiersz`, operatory składowe i `friend`).
- Funkcje `friend` definiuj w `matrix.cpp` bez powtarzania słowa kluczowego `friend`; dla operatorów porównania dbaj o brak niejednoznaczności przeciążeń w C++20 (błąd MSVC `C2666`).
- Komentarze i nazwy elementów pisz spójnie z resztą kodu projektu.