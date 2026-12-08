# ISA Hesaplayıcı

Verilen irtifada Uluslararası Standart Atmosfer (ISA) değerlerini hesaplayan C++ programı:
sıcaklık, basınç, yoğunluk ve ses hızı.

## Yöntem
- 0-11 km (troposfer): sıcaklık 6,5 K/km azalır, `P = P0 (T/T0)^(g/RL)`
- 11-20 km (alt stratosfer): sıcaklık sabit, `P = P11 exp(-g (h-h11) / RT)`
- Yoğunluk: `rho = P / RT`
- Ses hızı: `a = sqrt(gamma R T)`

## Derleme ve çalıştırma
    g++ -std=c++17 -o isa main.cpp
    ./isa

Windows'ta (MinGW) çalıştırmak için: `isa.exe`

## Örnek (h = 11000 m)
    Sıcaklık : 216.65 K
    Basınç   : yaklaşık 22632 Pa
    Yoğunluk : yaklaşık 0.364 kg/m^3
    Ses hızı : yaklaşık 295.07 m/s

## Sınırlar
- Girilen irtifa jeopotansiyel irtifa kabul edilir.
- Yalnızca 0-20 km arası ve standart gün koşulları.
