#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <string>
#include <cctype>
#include <limits>

struct Siswa{
    std :: string nis;
    std :: string nama;
    int matematika, bind,bing, produktif;
    float rerata;
};

std :: vector <Siswa> dataSiswa;
const int KKM = 80;

// Hitung Rerata

float hitungRerata (const Siswa &s){
    return (s.matematika + s.bind + s.bing + s.produktif) / 4.0;
}

// Cek Nis Jika Ada

bool nisAda (std :: string nis){
    for (auto &s : dataSiswa)
        if (s.nis == nis)
            return true;
        return false;
}

// Cek Nis Jika Angka
bool isNumber (const std :: string &s){
    if (s.empty()) 
        return false;
    for (char c : s){
        if (!std :: isdigit(c)) 
        return false;
    }
    return true;
}

// Validasi Input Nilai

int inputNilai (std :: string mapel){
    int nilai;
    do {
        std :: cout << mapel << "( 0 - 100 ) :";
        std :: cin >> nilai;
    }
    while (nilai < 0 || nilai > 100);
    return nilai;
};

// Untuk Menghapus Data

void hapusData(){
    std :: string nis;
    std :: cout << "Masukkan Nis Yang Ingin Dihapus : ";
    std :: cin >> nis;
    for (int i = 0;  i < dataSiswa.size(); i++){
        if (dataSiswa[i].nis ==  nis){
            dataSiswa.erase (dataSiswa.begin() + i);
            std :: cout << "Data Berhasil Dihapus : \n";\
            return ;
        }
    }
    std :: cout << "Data Tidak Ditemukan \n";;
}

// Untuk Mengedit Data

void editData(){
    std :: string nis;
    std :: cout << "Masukkan NIS yang ingin diedit :";
    std :: cin >> nis;
    for (auto &s : dataSiswa){
        if (s.nis == nis){
            std :: cin.ignore(std :: numeric_limits<std::streamsize>::max (), '\n');
            std :: cout << "Masukkan Nama Baru : ";
            std :: getline(std :: cin, s.nama);
            std :: cout << "Masukkan Nilai Matematika Baru : ";
            s.matematika = inputNilai("Matematika");
            std :: cout << "Masukkan Nilai B.Indonesia Baru : ";
            s.bind = inputNilai("B.Indonesia");
            std :: cout << "Masukkan Nilai B.inggris Baru : ";
            s.bing = inputNilai("B.inggris");
            std :: cout << "Masukkan Nilai Produktif Baru : ";
            s.produktif = inputNilai("Produktif");
            s.rerata = hitungRerata(s);
            std :: cout << "Data Berhasil Diedit \n";
            return;
        }
    }
}

// Untuk Mencari Data   