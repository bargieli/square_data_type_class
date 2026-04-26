#pragma once
#include <iostream>


struct Punkt
{
    double x;
    double y;
};

class Kwadrat
{
private:
    Punkt s;
    double a;
public:
    // domyslny s={0,0}, a=1
    Kwadrat(Punkt s = {0,0}, double a=1);

    // kopiowanie
    Kwadrat(Kwadrat const& k) = default;
    ~Kwadrat() = default;
    Kwadrat& operator=(Kwadrat const& f) = default;

    // gettery & settery
    Punkt getS() const noexcept;
    double getA() const noexcept;
    void setS(Punkt const& s) noexcept;
    void setA(double a) noexcept;

    // pole, obwod, przeniesienie
    double pole() const noexcept;
    double obwod() const noexcept;
    void przenies(Punkt const& p);

    // operacje z punktem
    Kwadrat operator+(Punkt const& p) const noexcept;
    Kwadrat operator-(Punkt const& p) const noexcept;
    Kwadrat& operator+=(Punkt const& p) noexcept;
    Kwadrat& operator-=(Punkt const& p) noexcept;

    // operacje ze skalarem
    Kwadrat operator+(double k) const noexcept;
    Kwadrat operator-(double k) const noexcept;
    Kwadrat operator*(double k) const noexcept;
    Kwadrat operator/(double k) const noexcept;
    Kwadrat& operator*=(double k) noexcept;
    Kwadrat& operator/=(double k) noexcept;
    Kwadrat& operator+=(double k) noexcept;
    Kwadrat& operator-=(double k) noexcept;

    // kwadrat i kwadrat
    Kwadrat operator+(Kwadrat const& k) const noexcept;
    Kwadrat operator-(Kwadrat const& k) const noexcept;

    // zawiera i przecina
    bool zawiera(Punkt const& p) const noexcept;
    bool przecina(Kwadrat const& k) const noexcept;

    // porownania
    bool operator==(Kwadrat const& k) const noexcept;
    bool operator!=(Kwadrat const& k) const noexcept;
    bool operator<(Kwadrat const& k) const noexcept;
    bool operator>(Kwadrat const& k) const noexcept;
    bool operator<=(Kwadrat const& k) const noexcept;
    bool operator>=(Kwadrat const& k) const noexcept;

    // strumienie
    friend std::ostream& operator<<(std::ostream& os, Kwadrat const& k);
    friend std::istream& operator>>(std::istream& is, Kwadrat& k);

};