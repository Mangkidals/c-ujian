#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <string>


// Tabel Data Siswa
struct Siswa
{
    std::string nis;
    std::string nama;
    int matematika, bind, bing, produktif;
    float rerata;
};

std::vector<Siswa> dataSiswa;
const int KKM = 80;

// Hitung Rata-Rata
float hitungRerata(const Siswa &s)
{
    return (s.matematika + s.bind + s.bing + s.produktif) / 4.0;
}

// Cek Jika Nis Ada
bool nisAda(std :: string nis)
{
    for (auto &s : dataSiswa)
        if (s.nis == nis)
            return true;
    return false;
}

// Cek Jika Nis Angka
bool isNumber(const std :: string &s){
    if (s.empty()) return false;

    for (char c : s){
        if (!std::isdigit(c)) return false;
    }
    return true;

}

// Validasi Input Nilai
int inputNilai(std :: string mapel)
{
    int nilai;
    do
    {
        std :: cout << mapel << " ( 0 - 100 ) : ";
        std ::cin >> nilai;
    } while (nilai < 0 || nilai > 100);
    return nilai;
}


// Untuk Menampilkan Data
void tampilData()
{
    std :: cout << "\n=================================================================================\n";
    std :: cout << std::left << std :: setw(8) << "NIS" 
    << std :: setw(20) << "Nama" 
    << std :: setw(10) << "MTK" 
    << std :: setw(10) << "B.Indo" 
    << std :: setw(10) << "B.Inggris" 
    << std :: setw(10) << "Produktif" 
    << std :: setw(8) << "Rerata" << "\n";
  std :: cout << "\n=================================================================================\n";

  float totalMtk = 0, totalBind = 0, totalBing = 0, totalProduktif = 0;

  for (const auto &s : dataSiswa){

    if (s.rerata < KKM){
        std :: cout << "\033[31m"; // Warna Merah
    }

        std :: cout << std :: left <<std ::  setw(8) << s.nis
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
  if (n > 0) {
        std::cout << "=================================================================================\n";

        std::cout << std::left << std::setw(28) << "Rata-rata Mapel"
                  << std::setw(10) << totalMtk / n
                  << std::setw(10) << totalBind / n
                  << std::setw(10) << totalBing / n
                  << std::setw(10) << totalProduktif / n
                  << "\n";

        std::cout << "=================================================================================\n";
    }
}   

//Untuk Menambahkan Data
void tambahData (){
    Siswa s;
    do{
    std::cout << "\nNIS";
    std::cin >> s.nis;

    if (!isNumber(s.nis)){
        std :: cout << "Nis Harus Brupa Angka";
    }
    }while (!isNumber(s.nis));

    if (nisAda(s.nis)){
        std :: cout << "Nis Sudah Terdaftar \n";
        return ;
    }

     std ::  cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
     std :: cout << "Nama : ";
     std::getline(std::cin, s.nama);

    s.matematika = inputNilai("Matematika");
    s.bind = inputNilai("Bahasa Indonesia");
    s.bing = inputNilai ("Bahasa Inggris");
    s.produktif = inputNilai("Produktif");
    s.rerata = hitungRerata(s);
    dataSiswa.push_back(s);

    std :: cout << "Data Berhasil Ditambahkan \n";
}

//Untuk Menghapus Data
void hapusData(){
    std :: string nis;
    std :: cout << "Masukkan Nis Yang Ingin Dihapus : ";
    std :: cin >> nis;

    for (int i = 0; i < dataSiswa.size() ; i++){
        if (dataSiswa[i].nis == nis){
            dataSiswa.erase(dataSiswa.begin() + i);
            std :: cout << "Data Berhasil Dihapus : \n";
            return ;
        }   
    }
    std :: cout << "Data Tidak Ditemukan \n";
}

// Untuk Mengedit Data
void editData(){
    std :: string nis;
    std :: cout << "Masukkan NIS yang ingin diedit : ";
    std :: cin >> nis;

    for (auto &s : dataSiswa){
        if (s.nis == nis){
            std:: cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std :: cout << "Nama Baru \n";
            std :: getline (std :: cin, s.nama);

            s.matematika = inputNilai ("Matematika");
            s.bind = inputNilai ("Bahasa Indonesia");
            s.bing = inputNilai ("Bahasa Inggris");
            s.produktif = inputNilai ("Produktif");

            s.rerata = hitungRerata(s);
            std :: cout << "Data Berhasil Diubah \n";
            return ;
        }
    }
    std :: cout << "Data Tidak Ditemukan";
}

//Untuk Mencari Data
void cariData(){
    std :: string key;
    std :: cout << "Cari (Nis / Nama) : ";
    std :: cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std :: getline (std :: cin, key);

        for (auto &s : dataSiswa){
        if (s.nis == key || s.nama.find(key) != std :: string::npos){
            std :: cout << "Ditemukan \n";
            std :: cout << "NIS :   " << s.nis << "\n";
            std :: cout << "Nama :  " << s.nama << "\n";
            std :: cout << "Matematika :  " << s.matematika << "\n";
            std :: cout << "Bahasa Indonesia :  " << s.bind << "\n";
            std :: cout << "Bahasa Inggris :  " << s.bing << "\n";
            std :: cout << "Produktif :  " << s.produktif << "\n";
            std :: cout << "Rerata :  " << s.rerata << "\n";
            return ;
        }
    }
        std :: cout << "Data Tidak Ditemukan \n";   
}

// Untuk Mensorting Rerata Dari Urutan Terkecil Menuju Besar
void sortingRerata() {
    std :: sort ( dataSiswa.begin(), dataSiswa.end(),
        [] (const Siswa& a, const Siswa& b){
            return a.rerata < b.rerata;
        });
    std :: cout << "Data Berhasil Diurutkan Dari Nilai Terendah Ke Nilai Tertinggi \n";
}

void dataAwal (){
    std :: vector<Siswa> awal =  {
    {"230001","Andi Pratama",85,78,82,90},
    {"230002","Budi Santoso",74,88,79,84},
    {"230003","Cindy Lestari",92,91,87,95},
    {"230004","Dedi Kurniawan",65,70,72,68},
    {"230005","Eka Wulandari",80,76,81,83},
    {"230006","Farhan Maulana",77,82,75,79},
    {"230007","Gita Maharani",89,90,85,88},
    {"230008","Hendra Wijaya",73,69,70,74},
    {"230009","Intan Permata",91,85,90,93},
    {"230010","Joko Susanto",68,71,73,70}
};
    for (auto &s : awal ){
        s.rerata = hitungRerata(s);
        dataSiswa.push_back(s);
    }
}


int main (){
    dataAwal();
    int pilih;
    
    do {
        std :: cout << "====================\n";
        std :: cout << " APLIKASI DATA SISWA XII PPLG 2 \n";
        std :: cout << "====================\n";
        std :: cout << "1. Tampilkan Data \n";
        std :: cout << "2. Tambah Data\n";
        std :: cout << "3. Ubah Data\n";
        std :: cout << "4. Hapus Data\n";
        std :: cout << "5. Cari Data\n";
        std :: cout << "6. Urutkan Rerata\n";
        std :: cout << "0. Keluar\n";
        std :: cout << "Pilih : ";
        std :: cin >> pilih;
        
        switch (pilih){
               case 1 : tampilData(); break;
               case 2 : tambahData(); break;
               case 3 : editData(); break;
               case 4 : hapusData(); break;
               case 5 : cariData(); break;
               case 6 : sortingRerata(); break;
               }       
        }while (pilih !=0);
        return 0;
    }