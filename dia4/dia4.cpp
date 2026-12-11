#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <complex>
#include <cmath>
#include <algorithm>
#include <cctype>

typedef std::complex<double> Complejo;
const double PI = 3.14159265358979323846;

int colorAInt(char c) {
    if (c == 'r') return 0;
    if (c == 'o') return 1;
    if (c == 'y') return 2;
    if (c == 'g') return 3;
    if (c == 'b') return 4;
    if (c == 'v') return 5;
    return -1;
}

// FFT iterativa para calcular conflictos entre posiciones en O(n log n)
void fft(std::vector<Complejo>& a, const std::vector<Complejo>& raices, bool inversa) {
    int m = a.size();

    for (int i = 1, j = 0; i < m; i++) {
        int bit = m >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) {
            std::swap(a[i], a[j]);
        }
    }

    for (int len = 2; len <= m; len *= 2) {
        int mitad = len / 2;
        int paso = m / len;
        for (int i = 0; i < m; i += len) {
            for (int j = 0; j < mitad; j++) {
                Complejo w = inversa ? std::conj(raices[j * paso]) : raices[j * paso];
                Complejo u = a[i + j];
                Complejo v = a[i + j + mitad] * w;
                a[i + j] = u + v;
                a[i + j + mitad] = u - v;
            }
        }
    }

    if (inversa) {
        for (int i = 0; i < m; i++) {
            a[i] /= (double)m;
        }
    }
}

int periodoMinimo(const std::string& codigo) {
    int n = codigo.size();
    if (n == 0) return 0;

    int conocidos = 0;
    for (int i = 0; i < n; i++) {
        if (codigo[i] != '?') conocidos++;
    }
    if (conocidos <= 1) return 1;

    int m = 1;
    while (m < 2 * n) m *= 2;

    std::vector<Complejo> raices(m / 2);
    for (int k = 0; k < m / 2; k++) {
        double ang = 2.0 * PI * k / m;
        raices[k] = Complejo(std::cos(ang), std::sin(ang));
    }

    // Autocorrelacion de todas las letras conocidas
    std::vector<Complejo> buf(m, Complejo(0.0, 0.0));
    for (int i = 0; i < n; i++) {
        if (codigo[i] != '?') buf[i] = Complejo(1.0, 0.0);
    }
    fft(buf, raices, false);

    std::vector<Complejo> espectro(m, Complejo(0.0, 0.0));
    for (int k = 0; k < m; k++) {
        double mag2 = buf[k].real() * buf[k].real() + buf[k].imag() * buf[k].imag();
        espectro[k] = Complejo(mag2, 0.0);
    }

    // Restamos las coincidencias del mismo color para quedarnos solo con conflictos
    for (int col = 0; col < 6; col++) {
        std::fill(buf.begin(), buf.end(), Complejo(0.0, 0.0));
        bool hay = false;
        for (int i = 0; i < n; i++) {
            if (colorAInt(codigo[i]) == col) {
                buf[i] = Complejo(1.0, 0.0);
                hay = true;
            }
        }
        if (!hay) continue;

        fft(buf, raices, false);
        for (int k = 0; k < m; k++) {
            double mag2 = buf[k].real() * buf[k].real() + buf[k].imag() * buf[k].imag();
            espectro[k] -= Complejo(mag2, 0.0);
        }
    }

    fft(espectro, raices, true);

    std::vector<bool> choca(n, false);
    for (int d = 1; d < n; d++) {
        if (std::llround(espectro[d].real()) > 0) {
            choca[d] = true;
        }
    }

    // Probamos cada posible periodo p comprobando sus multiplos
    for (int p = 1; p <= n; p++) {
        bool valido = true;
        for (int mult = p; mult < n; mult += p) {
            if (choca[mult]) {
                valido = false;
                break;
            }
        }
        if (valido) return p;
    }
    return n;
}

int main(int argc, char* argv[]) {
    std::string ruta = (argc > 1) ? argv[1] : "input.txt";
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) {
        std::cerr << "No se pudo abrir " << ruta << "\n";
        return 1;
    }

    std::vector<std::string> codigos;
    std::string linea;
    while (std::getline(archivo, linea)) {
        std::string limpia;
        for (size_t i = 0; i < linea.size(); i++) {
            if (!std::isspace((unsigned char)linea[i])) {
                limpia.push_back(linea[i]);
            }
        }
        if (!limpia.empty()) codigos.push_back(limpia);
    }

    long long sumaParte1 = 0;
    std::string todoJunto;
    for (size_t i = 0; i < codigos.size(); i++) {
        sumaParte1 += periodoMinimo(codigos[i]);
        todoJunto += codigos[i];
    }

    std::cout << "Parte 1: " << sumaParte1 << "\n";
    std::cout << "Parte 2: " << periodoMinimo(todoJunto) << "\n";

    return 0;
}