#include <iostream>
#include <vector>
#include <string>

using namespace std;

class GapBuffer {
private:
    char* buffer;
    int bufferSize;
    int gapStart;
    int gapEnd;

public:
    // Inisialisasi buffer dengan ukuran tertentu
    GapBuffer(int size) {
        bufferSize = size;
        buffer = new char[bufferSize];
        gapStart = 0;
        gapEnd = size - 1;
    }

    // Memindahkan gap ke posisi yang diinginkan (misal posisi kursor)
    void moveGap(int position) {
        while (position < gapStart) {
            gapStart--;
            gapEnd--;
            buffer[gapEnd + 1] = buffer[gapStart];
        }
        while (position > gapStart) {
            buffer[gapStart] = buffer[gapEnd + 1];
            gapStart++;
            gapEnd++;
        }
    }

    // Menyisipkan karakter di posisi gap
    void insert(string text) {
        for (char c : text) {
            if (gapStart > gapEnd) {
                cout << "Buffer Penuh!" << endl;
                return;
            }
            buffer[gapStart] = c;
            gapStart++;
        }
    }

    // Menghapus karakter sebelum gap (Backspacing)
    void backspace() {
        if (gapStart > 0) {
            gapStart--;
        }
    }

    // Menampilkan isi buffer saat ini (mengabaikan gap)
    void display() {
        cout << "Isi Teks: ";
        for (int i = 0; i < gapStart; i++) cout << buffer[i];
        for (int i = gapEnd + 1; i < bufferSize; i++) cout << buffer[i];
        cout << endl;
    }

    ~GapBuffer() {
        delete[] buffer;
    }
};

int main() {
    GapBuffer gb(20);

    gb.insert("Hello World");
    gb.display(); // Hello World

    // Pindahkan kursor ke indeks 5 (setelah kata 'Hello')
    gb.moveGap(5);
    
    // Tambahkan teks di tengah
    gb.insert(" Gemini");
    gb.display(); // Hello Gemini World

    // Hapus satu karakter (backspace)
    gb.backspace();
    gb.display(); // Hello Gemin World

    return 0;
}
