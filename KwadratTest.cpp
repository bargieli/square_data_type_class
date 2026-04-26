#include "gtest/gtest.h"
#include "../KwadratLib/Kwadrat.h"
#include <sstream>

// ==============================================================================
// 1. KONSTRUKTORY I GETTERY/SETTERY
// ==============================================================================

TEST(KwadratTestConstructor, DefaultConstructor) {
    Kwadrat k;
    EXPECT_DOUBLE_EQ(0.0, k.getS().x);
    EXPECT_DOUBLE_EQ(0.0, k.getS().y);
    EXPECT_DOUBLE_EQ(1.0, k.getA());
}

TEST(KwadratTestConstructor, CustomParameters) {
    Kwadrat k({2.5, -3.5}, 5.0);
    EXPECT_DOUBLE_EQ(2.5, k.getS().x);
    EXPECT_DOUBLE_EQ(-3.5, k.getS().y);
    EXPECT_DOUBLE_EQ(5.0, k.getA());
}

TEST(KwadratTestConstructor, SettersAndGetters) {
    Kwadrat k;
    k.setS({10.0, 10.0});
    k.setA(4.0);
    EXPECT_DOUBLE_EQ(10.0, k.getS().x);
    EXPECT_DOUBLE_EQ(10.0, k.getS().y);
    EXPECT_DOUBLE_EQ(4.0, k.getA());
}

// ==============================================================================
// 2. METODY (Pole, Obwod)
// ==============================================================================

TEST(KwadratTestMet, Pole) {
    Kwadrat k1({0,0}, 4.0);
    Kwadrat k2({0,0}, 0.0);
    Kwadrat k3({0,0}, 1.5);
    EXPECT_DOUBLE_EQ(16.0, k1.pole());
    EXPECT_DOUBLE_EQ(0.0, k2.pole());
    EXPECT_DOUBLE_EQ(2.25, k3.pole());
}

TEST(KwadratTestMet, Obwod) {
    Kwadrat k1({0,0}, 4.0);
    Kwadrat k2({0,0}, 0.0);
    Kwadrat k3({0,0}, 2.5);
    EXPECT_DOUBLE_EQ(16.0, k1.obwod());
    EXPECT_DOUBLE_EQ(0.0, k2.obwod());
    EXPECT_DOUBLE_EQ(10.0, k3.obwod());
}

TEST(KwadratTestMet, Przenies) {
    Kwadrat k({0,0}, 2.0);
    k.przenies({5.0, -5.0});
    EXPECT_DOUBLE_EQ(5.0, k.getS().x);
    EXPECT_DOUBLE_EQ(-5.0, k.getS().y);
    EXPECT_DOUBLE_EQ(2.0, k.getA()); // bok ma zostać ten sam
}

// ==============================================================================
// 3. OPERACJE Z PUNKTEM (Przesunięcia)
// ==============================================================================

TEST(KwadratTestPointMath, AddPointToKwadrat) {
    Kwadrat k({1.0, 1.0}, 2.0);
    Kwadrat wynik = k + Punkt{2.0, -3.0};
    EXPECT_DOUBLE_EQ(3.0, wynik.getS().x);
    EXPECT_DOUBLE_EQ(-2.0, wynik.getS().y);
}

TEST(KwadratTestPointMath, SubtractPointFromKwadrat) {
    Kwadrat k({5.0, 5.0}, 2.0);
    Kwadrat wynik = k - Punkt{2.0, 2.0};
    EXPECT_DOUBLE_EQ(3.0, wynik.getS().x);
    EXPECT_DOUBLE_EQ(3.0, wynik.getS().y);
}

TEST(KwadratTestPointMath, AddPointAssign) {
    Kwadrat k({0.0, 0.0}, 4.0);
    k += Punkt{-1.0, 4.0};
    EXPECT_DOUBLE_EQ(-1.0, k.getS().x);
    EXPECT_DOUBLE_EQ(4.0, k.getS().y);
}

// ==============================================================================
// 4. OPERACJE ZE SKALAREM (Skalowanie)
// ==============================================================================

TEST(KwadratTestScalarMath, MultiplyByScalar) {
    Kwadrat k({2.0, 2.0}, 3.0);
    Kwadrat wynik = k * 2.0;
    EXPECT_DOUBLE_EQ(6.0, wynik.getA());
    EXPECT_DOUBLE_EQ(2.0, wynik.getS().x);
}

TEST(KwadratTestScalarMath, DivideByScalar) {
    Kwadrat k({0.0, 0.0}, 10.0);
    Kwadrat wynik = k / 2.0;
    EXPECT_DOUBLE_EQ(5.0, wynik.getA());
}

TEST(KwadratTestScalarMath, MultiplyAssignScalar) {
    Kwadrat k({1.0, 1.0}, 4.0);
    k *= 0.5; 
    EXPECT_DOUBLE_EQ(2.0, k.getA());
}

// ==============================================================================
// 5. GEOMETRIA: KWADRAT + KWADRAT (Otoczka) i KWADRAT - KWADRAT (Czesc wspolna)
// ==============================================================================

TEST(KwadratTestGeometryMath, AddKwadratyRozlaczne) {
    // k1 srodek(0,0) bok=2 -> krawedzie X:[-1, 1], Y:[-1, 1]
    // k2 srodek(5,0) bok=2 -> krawedzie X:[ 4, 6], Y:[-1, 1]
    // Otoczka X:[-1, 6], Y:[-1, 1]. Szerokosc = 7, Wysokosc = 2. Nowy bok = 7
    Kwadrat k1({0,0}, 2.0);
    Kwadrat k2({5,0}, 2.0);
    Kwadrat wynik = k1 + k2;
    EXPECT_DOUBLE_EQ(7.0, wynik.getA());
    EXPECT_DOUBLE_EQ(2.5, wynik.getS().x); 
    EXPECT_DOUBLE_EQ(0.0, wynik.getS().y);
}

TEST(KwadratTestGeometryMath, SubtractKwadratyPrzecinajaceSie) {
    // k1: srodek(0,0) bok=4 -> X:[-2, 2]
    // k2: srodek(2,0) bok=4 -> X:[ 0, 4]
    // Czesc wspolna X:[0, 2]. Szer=2. Srodek=(1,0)
    Kwadrat k1({0,0}, 4.0);
    Kwadrat k2({2,0}, 4.0);
    Kwadrat wynik = k1 - k2;
    EXPECT_DOUBLE_EQ(2.0, wynik.getA());
    EXPECT_DOUBLE_EQ(1.0, wynik.getS().x);
}

TEST(KwadratTestGeometryMath, SubtractKwadratyBrakPrzeciecia) {
    // Powinien zwrocic kwadrat o boku 0
    Kwadrat k1({0,0}, 2.0);
    Kwadrat k2({10,10}, 2.0);
    Kwadrat wynik = k1 - k2;
    EXPECT_DOUBLE_EQ(0.0, wynik.getA());
}

// ==============================================================================
// 6. ZAWIERA I PRZECINA
// ==============================================================================

TEST(KwadratTestLogic, ZawieraPunkt) {
    Kwadrat k({0,0}, 4.0); 
    EXPECT_TRUE(k.zawiera({1.0, 1.0}));   
    EXPECT_TRUE(k.zawiera({2.0, 2.0}));   // krawedz
    EXPECT_FALSE(k.zawiera({3.0, 0.0}));  
}

TEST(KwadratTestLogic, PrzecinaSieZInnym) {
    Kwadrat k1({0,0}, 4.0); 
    Kwadrat k2({2,0}, 4.0); 
    EXPECT_TRUE(k1.przecina(k2));
}

TEST(KwadratTestLogic, NiePrzecinaSieZInnym) {
    Kwadrat k1({0,0}, 2.0);
    Kwadrat k2({5,0}, 2.0); 
    EXPECT_FALSE(k1.przecina(k2));
}

// ==============================================================================
// 7. OPERATORY PORÓWNAŃ 
// ==============================================================================

TEST(KwadratTestComparisons, EqualOperator) {
    Kwadrat k1({0,0}, 5.0);
    Kwadrat k2({0,0}, 5.0);
    Kwadrat k3({1,1}, 5.0); // Inny srodek
    EXPECT_TRUE(k1 == k2);
    EXPECT_FALSE(k1 == k3);
}

TEST(KwadratTestComparisons, GreaterOperator) {
    Kwadrat k_duzy({0,0}, 10.0);
    Kwadrat k_maly({5,5}, 2.0);
    EXPECT_TRUE(k_duzy > k_maly);
    EXPECT_FALSE(k_maly > k_duzy);
    EXPECT_FALSE(k_duzy > k_duzy);
}

TEST(KwadratTestComparisons, LessOrEqualOperator) {
    Kwadrat k_maly({0,0}, 3.0);
    Kwadrat k_duzy({0,0}, 8.0);
    Kwadrat k_rowny({1,1}, 3.0); // Inny srodek
    EXPECT_TRUE(k_maly <= k_duzy);
    EXPECT_TRUE(k_maly <= k_rowny); // =
}

// ==============================================================================
// 8. STRUMIENIE WE/WY (Ostream / Istream)
// ==============================================================================

TEST(KwadratTestIO, OutputStream) {
    Kwadrat k({1.5, -2.5}, 4.0);
    std::ostringstream os;
    os << k;
    EXPECT_EQ("Kwadrat(s=(1.5,-2.5), a=4)", os.str());
}

TEST(KwadratTestIO, InputStreamCorrect) {
    Kwadrat k;
    std::istringstream is("2.0 3.0 5.5");
    is >> k;
    EXPECT_DOUBLE_EQ(2.0, k.getS().x);
    EXPECT_DOUBLE_EQ(3.0, k.getS().y);
    EXPECT_DOUBLE_EQ(5.5, k.getA());
}

TEST(KwadratTestIO, InputStreamNegativeSideFails) {
    Kwadrat k({0,0}, 5.0); // Pierwotny stan
    std::istringstream is("1.0 1.0 -2.0"); // Ujemny bok!
    is >> k;
    
    // Strumień powinien wejść w fail state, a kwadrat pozostać nienaruszony
    EXPECT_TRUE(is.fail());
    EXPECT_DOUBLE_EQ(0.0, k.getS().x);
    EXPECT_DOUBLE_EQ(5.0, k.getA());
}