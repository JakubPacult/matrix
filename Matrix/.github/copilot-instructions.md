# Copilot Instructions

## General Guidelines
- Użytkownik wymaga stosowania instrukcji zapisanych w pliku .github/copilot-instructions.md podczas pracy z kodem.

## Project-Specific Rules
- C2666: matrix::operator ==: przeciążone funkcje mają podobne konwersje (C2666 error fix - equality operator overloading matrix class)- Define `operator==` implementation for matrix classbool operator==(const matrix& lewa, const matrix& prawa)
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