#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <string>
#include <cctype>


struct Siswa {
    std :: string nis;
    std :: string nama;
    int matematika, bind, bing, produktif;
    float rerata;
};

float hitungRerata(const Siswa &s){
    return (s.matematika + s.bing + s.bind + s.produktif) / 4.0;
}

std :: vector <Siswa> dataSiswa;
const int KKM = 80;

//Nis Ada
bool nisAda(std :: string nis){
    for (auto &s : dataSiswa)
        if (s.nis == nis)
            return true;
    return false;
}

bool isNumber (std :: string &s){
    if (s.empty()) return false;

    for (char c : s){
        if (!std :: isdigit(c)) return false;
    }
    return true;
}

// Input Nilai
int inputNilai (std :: string mapel){
    int nilai;
    do {
        std :: cout << mapel << " (0 - 100 ) :";
        std :: cin >>  nilai ;
    } while (nilai < 0 || nilai > 100);
    return nilai;
}

void tampilData (){
    std :: cout << "\n === \n";
    std :: cout << std :: left << std :: setw(8) << "NIS"
                << std :: setw(20) << "Nama"
                << std :: setw(10) << "Matematika"
                << std :: setw(10) << "Bind"
                << std :: setw(10) << "Bing"
                << std :: setw(10) << "Produktif"
                << std :: setw(10) << "Rerata" << "\n";
    std :: cout << "\n === \n";

    float totalMtk = 0, totalBind = 0, totalBing = 0, totalProduktif = 0;

    for (const auto &s : dataSiswa){
        
        if (s.rerata < KKM){
            std :: cout << "\033[31m"; // Warna Merah
        }
    std :: cout << std :: left << std :: setw(8) << s.nis
                << std :: setw(20) << s.nama
                << std :: setw(10) << s.matematika
                << std :: setw(10) << s.bind
                << std :: setw(10) << s.bing
                << std :: setw(10) << s.produktif
                << std :: setw(8) << std :: fixed << std :: setprecision(1) << s.rerata 
                << "\033[0m" << "\n";

        totalMtk += s.matematika;
        totalBind += s.bind;
        totalBing += s.bing;
        totalProduktif += s.produktif;
    }
    int n = dataSiswa.size();
    if (n > 0){
        std :: cout << "====\n";
               std::cout << std::left << std::setw(28) << "Rata-rata Mapel"
                  << std::setw(10) << totalMtk / n
                  << std::setw(10) << totalBind / n
                  << std::setw(10) << totalBing / n
                  << std::setw(10) << totalProduktif / n
                  << "\n";
        std :: cout << "====\n";
    }
}

// tambah data 

void tambahData(){
    Siswa s;
    do {
        std :: cout << "NIS : ";
        std :: cin >> s.nis;

        if (!isNumber(s.nis)){
            std :: cout << "NIS harus angka";
        }
    } while (!isNumber(s.nis));

    if (nisAda(s.nis)){
        std :: cout << "Nis Telah Dipakai";
        return ;
    }

    std :: cin.ignore();
    std :: cout << "Nama : ";
    std :: getline (std :: cin , s.nama);

    s.matematika = inputNilai ("Matematika");
    s.bind = inputNilai ("Bahasa Indonesia");
    s.bing = inputNilai ("Bahasa Inggris");
    s.produktif = inputNilai ("Produktif");

    s.rerata = hitungRerata(s);
    dataSiswa.push_back(s);

    std :: cout << "Data Added \n";
}

void hapusData(){
    std :: string nis;
    std :: cout << "Masukkkan Nis yang ingin diganti";
    std :: cin >> nis;

    for (int i = 0; i < dataSiswa.size(); i++){
        if (dataSiswa[i].nis == nis){
            dataSiswa.erase (dataSiswa.begin()+i);
            std :: cout << "Data Terhapus";
            return ;
        }
    }

    std :: cout << "data Tidak ada\n";
}

void editData(){
    std :: string nis;
    std :: cout << "Masukkan Nis Yang Ingin Dirubah : ";
    std :: cin >> nis;

    for (auto &s : dataSiswa){
        if (s.nis == nis){
            std :: cin.ignore();
            std :: cout << "Nama Baru : ";
            std :: getline(std :: cin, s.nama);
            s.matematika = inputNilai("Matematika");
            s.bind = inputNilai("Bahasa Indonesia");
            s.bing = inputNilai("Bahasa Inggris");
            s.produktif = inputNilai("Produktif");
            s.rerata = hitungRerata(s);
            std :: cout << "Data Berhasil Diubah\n";
            return ;
        }
    }
}

void cariData (){
    std :: string key ;
    std :: cout << "cari Nis / Nama :";
    std :: cin.ignore();
    std :: getline (std :: cin , key);

    for (auto &s : dataSiswa){
        if (s.nis == key || s.nama.find (key) !=std :: string::npos){
            std :: cout << "Ditemukan \n";
            std :: cout << "NIS : " << s.nis << "\n";
            std :: cout << "Nama : " << s.nama << "\n";
            std :: cout << "Matematika : " << s.matematika << "\n" ;
            std :: cout << "Bahasa Indonesia : "<< s.bind << "\n";
            std :: cout << "Bahasa Inggris : " << s.bing << "\n";
            std :: cout << "Produktif : " << s.produktif << "\n";
            std :: cout << "Rerata : "<< s.rerata << "\n";
            return ;      
             }
        }
        std :: cout << "Data Tidak ditemukan \n";
}

void urutkanKebawah(){
    std :: sort (dataSiswa.begin(), dataSiswa.end(),
        [] (const Siswa &a , const Siswa &b){
            return a.rerata < b.rerata;
        });
}
void urutkanKeatas(){
    std :: sort (dataSiswa.begin(), dataSiswa.end(),
[] (const Siswa &a , const Siswa &b){
    return a.rerata > b.rerata;
});
}

void dataAwal (){
    std :: vector<Siswa> awal = {

    };
    for (auto &s : awal) {
        hitungRerata(s);
        dataSiswa.push_back(s);
    }
}


int main (){
    dataAwal();

    int pilih;
    do {
        std :: cout << "1. Tampil\n";
        std :: cout << "2. Tambah Data\n";
        std :: cout << "3. Ubah Data\n";
        std :: cout << "4. Hapus Data\n";
        std :: cout << "5. Cari Data\n";
        std :: cout << "6. Urutkan Kebawah\n";
        std :: cout << "7. Urutkan Keatas \n";
        std :: cout << "0. out \n";
        std :: cin >> pilih;

        switch (pilih)
        {
            case 1 : tampilData(); break;
            case 2 : tambahData(); break;   
            case 3 : editData(); break;
            case 4 : hapusData(); break;
            case 5 : cariData(); break;
            case 6 : urutkanKebawah(); break;
            case 7 : urutkanKeatas(); break;
        }
    }while (pilih !=0);
    return 0;
}