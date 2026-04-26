#include <iostream>
#include <iomanip>
#include <algorithm> 
#include <cmath>     
#include "Kwadrat.h"



// ==============================================================================
// 1. KONSTRUKTORY I GETTERY/SETTERY
// ==============================================================================

Kwadrat::Kwadrat(Punkt s, double a)
{
    this->s = s;
    this->a = a;
}

// settery & gettery
Punkt Kwadrat::getS() const noexcept { return s; }
double Kwadrat::getA() const noexcept { return a; }
void Kwadrat::setS(Punkt const& s) noexcept { this->s = s; }
void Kwadrat::setA(double a) noexcept { this->a = a; }


// ==============================================================================
// 2. METODY (Pole, Obwod, Przeniesienie)
// ==============================================================================

double Kwadrat::pole() const noexcept {
    return a * a;
}

double Kwadrat::obwod() const noexcept {
    return 4 * a;
}

void Kwadrat::przenies(Punkt const& p) {
    s.x = p.x;
    s.y = p.y;
}


// ==============================================================================
// 3. OPERACJE Z PUNKTEM (Przesunięcia)
// ==============================================================================

Kwadrat Kwadrat::operator+(Punkt const& p) const noexcept {
    return Kwadrat({s.x + p.x, s.y + p.y}, a);
}

Kwadrat Kwadrat::operator-(Punkt const& p) const noexcept {
    return Kwadrat({s.x - p.x, s.y - p.y}, a);
}

Kwadrat& Kwadrat::operator+=(Punkt const& p) noexcept {
    s.x += p.x;
    s.y += p.y;
    return *this;
}

Kwadrat& Kwadrat::operator-=(Punkt const& p) noexcept {
    s.x -= p.x;
    s.y -= p.y;
    return *this;
}


// ==============================================================================
// 4. OPERACJE ZE SKALAREM (Skalowanie)
// ==============================================================================

Kwadrat Kwadrat::operator*(double k) const noexcept {
    return Kwadrat(s, a * k);
}

Kwadrat Kwadrat::operator/(double k) const noexcept {
    return Kwadrat(s, a / k);
}

Kwadrat& Kwadrat::operator*=(double k) noexcept {
    a *= k;
    return *this;
}

Kwadrat& Kwadrat::operator/=(double k) noexcept {
    a /= k;
    return *this;
}


// ==============================================================================
// 5. GEOMETRIA: KWADRAT + KWADRAT (Otoczka) i KWADRAT - KWADRAT (Czesc wspolna)
// ==============================================================================

Kwadrat Kwadrat::operator+(Kwadrat const& k) const noexcept {
    double minX = std::min(s.x - a / 2.0, k.s.x - k.a / 2.0);
    double maxX = std::max(s.x + a / 2.0, k.s.x + k.a / 2.0);
    double minY = std::min(s.y - a / 2.0, k.s.y - k.a / 2.0);
    double maxY = std::max(s.y + a / 2.0, k.s.y + k.a / 2.0);

    double szer = maxX - minX;
    double wys = maxY - minY;

    double nowy_bok = std::max(szer, wys);


    double nowy_srodek_x = (minX + maxX) / 2.0;
    double nowy_srodek_y = (minY + maxY) / 2.0;

    return Kwadrat({nowy_srodek_x, nowy_srodek_y}, nowy_bok);
}

Kwadrat Kwadrat::operator-(Kwadrat const& k) const noexcept {
    // do czesci wspolnej
    double minX = std::max(s.x - a / 2.0, k.s.x - k.a / 2.0);
    double maxX = std::min(s.x + a / 2.0, k.s.x + k.a / 2.0);
    double minY = std::max(s.y - a / 2.0, k.s.y - k.a / 2.0);
    double maxY = std::min(s.y + a / 2.0, k.s.y + k.a / 2.0);

    double szer = maxX - minX;
    double wys = maxY - minY;

    // nie przecinaja sie - return pusty
    if (szer <= 0 || wys <= 0)
    {
        return Kwadrat({0, 0}, 0); 
    }

    // cz wspolna to prostokat - bierzemy mniejszy wymiar
    double nowy_bok = std::min(szer, wys);

    double nowy_srodek_x = (minX + maxX) / 2.0;
    double nowy_srodek_y = (minY + maxY) / 2.0;

    return Kwadrat({nowy_srodek_x, nowy_srodek_y}, nowy_bok);
}


// ==============================================================================
// 6. ZAWIERA I PRZECINA
// ==============================================================================

bool Kwadrat::zawiera(Punkt const& p) const noexcept
{
    return p.x >= s.x && p.x <= s.x + a/2 && p.y >= s.y && p.y <= s.y + a/2;
}

bool Kwadrat::przecina(Kwadrat const& k) const noexcept
{
    double dystansX = std::abs(s.x - k.s.x);
    double dystansY = std::abs(s.y - k.s.y);
    
    double sumaPolowek = (a + k.a) / 2.0;

    return dystansX <= sumaPolowek && dystansY <= sumaPolowek;
}


// ==============================================================================
// 7. OPERATORY PORÓWNAŃ 
// ==============================================================================

bool Kwadrat::operator==(Kwadrat const& k) const noexcept { return s.x == k.s.x && s.y == k.s.y && a == k.a; }
bool Kwadrat::operator!=(Kwadrat const& k) const noexcept { return !(*this == k); }
bool Kwadrat::operator<(Kwadrat const& k) const noexcept { return a < k.a; }
bool Kwadrat::operator>(Kwadrat const& k) const noexcept { return a > k.a; }
bool Kwadrat::operator<=(Kwadrat const& k) const noexcept { return a <= k.a; }
bool Kwadrat::operator>=(Kwadrat const& k) const noexcept { return a >= k.a; }


// ==============================================================================
// 8. STRUMIENIE WE/WY (Ostream / Istream)
// ==============================================================================

std::ostream& operator<<(std::ostream& os, Kwadrat const& k)
{
    os << "Kwadrat(s=(" << k.getS().x << "," << k.getS().y << "), a=" << k.getA() << ")";
    return os;
}

std::istream& operator>>(std::istream& is, Kwadrat& k)
{
    double temp_x, temp_y, temp_a;
    
    if (is >> temp_x >> temp_y >> temp_a) 
    {
        if (temp_a < 0) {
            is.setstate(std::ios::failbit); 
        } else {
            k.setS({temp_x, temp_y});
            k.setA(temp_a);
        }
    }
    return is;
}

