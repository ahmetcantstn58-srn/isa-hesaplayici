// ISA (Uluslararasi Standart Atmosfer) hesaplayici, 0 - 20 km
#include <cmath>
#include <iostream>

const double T0 = 288.15;     // deniz seviyesi sicakligi [K]
const double P0 = 101325.0;   // deniz seviyesi basinci [Pa]
const double L = 0.0065;      // troposferde sicaklik dususu [K/m]
const double R = 287.05287;   // havanin gaz sabiti [J/(kg K)]
const double G = 9.80665;     // yercekimi ivmesi [m/s^2]
const double GAMMA = 1.4;     // ozgul isi orani
const double H_TROP = 11000.0; // tropopoz irtifasi [m]
const double H_MAX = 20000.0;  // modelin ust siniri [m]

struct Atmosfer {
    double sicaklik;  // K
    double basinc;    // Pa
    double yogunluk;  // kg/m^3
    double sesHizi;   // m/s
};

// h: jeopotansiyel irtifa [m]
Atmosfer hesapla(double h) {
    Atmosfer a;
    // Troposfer: sicaklik dogrusal olarak azalir
    double hAlt = (h < H_TROP) ? h : H_TROP;
    a.sicaklik = T0 - L * hAlt;
    a.basinc = P0 * std::pow(a.sicaklik / T0, G / (R * L));

    // Alt stratosfer: sicaklik sabit, basinc ustel olarak azalir
    if (h > H_TROP) {
        a.basinc *= std::exp(-G * (h - H_TROP) / (R * a.sicaklik));
    }

    a.yogunluk = a.basinc / (R * a.sicaklik);
    a.sesHizi = std::sqrt(GAMMA * R * a.sicaklik);
    return a;
}

int main() {
    double h;
    std::cout << "Irtifa (metre, 0-20000): ";

    if (!(std::cin >> h) || h < 0 || h > H_MAX) {
        std::cout << "Gecersiz deger.\n";
        return 1;
    }

    Atmosfer a = hesapla(h);
    std::cout << "Sicaklik : " << a.sicaklik << " K (" << a.sicaklik - 273.15 << " C)\n";
    std::cout << "Basinc   : " << a.basinc << " Pa\n";
    std::cout << "Yogunluk : " << a.yogunluk << " kg/m^3\n";
    std::cout << "Ses hizi : " << a.sesHizi << " m/s\n";
    return 0;
}
