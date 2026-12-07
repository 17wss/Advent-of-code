#include <algorithm>
#include <array>
#include <cmath>
#include <complex>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using Complex = std::complex<double>;
constexpr double PI = 3.14159265358979323846;

// Iterative Cooley-Tukey FFT
void fft(std::vector<Complex>& a, bool invert) {
    const size_t n = a.size();

    // Bit-reversal permutation
    for (size_t i = 1, j = 0; i < n; ++i) {
        size_t bit = n >> 1;
        for (; j & bit; bit >>= 1) {
            j ^= bit;
        }
        j ^= bit;
        if (i < j) {
            std::swap(a[i], a[j]);
        }
    }

    // Butterfly stages
    for (size_t len = 2; len <= n; len <<= 1) {
        const double ang = 2.0 * PI / static_cast<double>(len) * (invert ? 1.0 : -1.0);
        const Complex wlen(std::cos(ang), std::sin(ang));
        for (size_t i = 0; i < n; i += len) {
            Complex w(1.0, 0.0);
            const size_t half = len >> 1;
            for (size_t j = 0; j < half; ++j) {
                Complex u = a[i + j];
                Complex v = a[i + j + half] * w;
                a[i + j] = u + v;
                a[i + j + half] = u - v;
                w *= wlen;
            }
        }
    }

    if (invert) {
        const double inv_n = 1.0 / static_cast<double>(n);
        for (Complex& x : a) {
            x *= inv_n;
        }
    }
}

// Finds the shortest valid period of s (with '?' as wildcard) in O(N log N) time.
int shortest_period(const std::string& s) {
    const int n = static_cast<int>(s.size());
    if (n <= 1) {
        return n;
    }

    // Map each distinct non-'?' character to 0 .. K-1
    std::array<int, 256> char_id;
    char_id.fill(-1);
    int distinct_colors = 0;
    for (unsigned char ch : s) {
        if (ch != '?' && char_id[ch] == -1) {
            char_id[ch] = distinct_colors++;
        }
    }

    // If there are at most 1 distinct non-'?' characters, period 1 is always valid
    if (distinct_colors <= 1) {
        return 1;
    }

    // Zero-pad to a power of 2 >= 2*n to prevent circular wrap-around
    size_t fft_size = 1;
    while (fft_size < static_cast<size_t>(2 * n)) {
        fft_size <<= 1;
    }

    std::vector<Complex> m(fft_size, Complex(0.0, 0.0));
    std::vector<Complex> z(fft_size, Complex(0.0, 0.0));

    // Precompute K-th roots of unity
    std::vector<Complex> roots(distinct_colors);
    for (int k = 0; k < distinct_colors; ++k) {
        double angle = 2.0 * PI * k / static_cast<double>(distinct_colors);
        roots[k] = Complex(std::cos(angle), std::sin(angle));
    }

    for (int i = 0; i < n; ++i) {
        unsigned char ch = static_cast<unsigned char>(s[i]);
        if (ch != '?') {
            m[i] = Complex(1.0, 0.0);
            z[i] = roots[char_id[ch]];
        }
    }

    // Step 1: Compute conflict(d) = Re(IFFT(|FFT(m)|^2 - |FFT(z)|^2))[d] in O(N log N)
    fft(m, false);
    fft(z, false);

    std::vector<Complex> diff(fft_size);
    for (size_t i = 0; i < fft_size; ++i) {
        diff[i] = Complex(std::norm(m[i]) - std::norm(z[i]), 0.0);
    }
    fft(diff, true);

    // Minimum conflict contribution from a single mismatching pair is 1 - cos(2*pi/K)
    const double min_conflict = 1.0 - std::cos(2.0 * PI / static_cast<double>(distinct_colors));
    const double threshold = 0.5 * min_conflict;

    std::vector<uint8_t> has_conflict(n, 0);
    for (int d = 1; d < n; ++d) {
        if (diff[d].real() > threshold) {
            has_conflict[d] = 1;
        }
    }

    // Step 2: Check multiples for each candidate period p (Harmonic series -> O(N log N))
    for (int p = 1; p <= n; ++p) {
        bool ok = true;
        for (int d = p; d < n; d += p) {
            if (has_conflict[d]) {
                ok = false;
                break;
            }
        }
        if (ok) {
            return p;
        }
    }

    return n;
}

static std::string trim_line(std::string line) {
    while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ' || line.back() == '\t')) {
        line.pop_back();
    }
    size_t start = 0;
    while (start < line.size() && (line[start] == ' ' || line[start] == '\t')) {
        ++start;
    }
    return line.substr(start);
}

int main(int argc, char* argv[]) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::ifstream file;
    std::istream* in = &std::cin;
    if (argc > 1) {
        file.open(argv[1]);
        if (!file) {
            std::cerr << "Error: cannot open file '" << argv[1] << "'\n";
            return 1;
        }
        in = &file;
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(*in, line)) {
        line = trim_line(std::move(line));
        if (!line.empty()) {
            lines.push_back(std::move(line));
        }
    }

    if (lines.empty()) {
        std::cerr << "Error: empty input\n";
        return 1;
    }

    long long part1 = 0;
    std::string combined;
    for (const std::string& barcode : lines) {
        part1 += shortest_period(barcode);
        combined += barcode;
    }

    int part2 = shortest_period(combined);

    std::cout << "Part 1: " << part1 << "\n";
    std::cout << "Part 2: " << part2 << "\n";
    return 0;
}
