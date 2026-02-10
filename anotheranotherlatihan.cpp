#include <iostream>
#include <iomanip>
#include <algorithm>
#include <string>
#include <cctype>
#include <vector>

struct Siswa
{
    std ::string nis;
    std ::string nama;
    int matematika, bind, bing, produktif;
    float rerata;
};

std::vector<Siswa> dataSiswa;
const int KKM = 80;

float hitungRerata(const Siswa &s)
{
    return (s.matematika + s.bing + s.bind + s.produktif) / 4.0;
}

bool nisAda(std ::string nis)
{
    for (auto &s : dataSiswa)
        if (s.nis == nis)
            return true;
    return false;
}

bool isNumber(const std::string &s)
{
    if (s.empty())
        return false;

    for (char c : s)
    {
        if (!std ::isdigit(c))
            return false;
    }
    return true;
}

int inputNilai(std ::string mapel)
{
    int nilai;
    do
    {
        std::cout << mapel << "0 - 100 : ";
        std ::cin >> nilai;
    } while (nilai < 0 || nilai > 100);
    return nilai;
}

void tampilData()
{
    std ::cout << "\n=================================================================================\n";
    std ::cout << std ::left << std ::setw(8) << "NIS"
               << std ::setw(20) << "Nama"
               << std ::setw(10) << "Matematika"
               << std ::setw(10) << "Bahasa Indonesia"
               << std ::setw(10) << "Bahasa Inggris"
               << std ::setw(10) << "Produktif"
               << std ::setw(8) << "Rerata" << "\n";
    std ::cout << "\n=================================================================================\n";

    float totalMtk = 0, totalBind = 0, totalBing = 0, totalProduktif = 0;

    for (const auto &s : dataSiswa)
    {

        if (s.rerata < KKM)
        {
            std ::cout << "\033[31m"; // Warna Merah
        }
        std ::cout << std ::left << std ::setw(8) << s.nis
                   << std ::setw(20) << s.nama
                   << std ::setw(10) << s.matematika
                   << std ::setw(10) << s.bind
                   << std ::setw(10) << s.bing
                   << std ::setw(10) << s.produktif
                   << std ::setw(8) << std ::fixed << std ::setprecision(1) << s.rerata
                   << "\033[0m" << "\n";

        totalMtk += s.matematika;
        totalBind += s.bind;
        totalBing += s.bing;
        totalProduktif += s.produktif;
    }
    int n = dataSiswa.size();
    if (n > 0)
    {
        std ::cout << "\n=================================================================================\n";

        std ::cout << std ::left << std ::setw(28) << "Rata-Rata Mapel"
                   << std ::setw(10) << totalMtk / n
                   << std ::setw(10) << totalBind / n
                   << std ::setw(10) << totalBing / n
                   << std ::setw(10) << totalProduktif / n
                   << "\n";

        std ::cout << "\n=================================================================================\n";
    }
}

// Untuk Menghapus Data
void tambahData()
{
    Siswa s;
    do
    {
        std ::cout << "Masukkan NIS : ";
        std ::cin >> s.nis;

        if (!isNumber(s.nis))
        {
            std ::cout << "NIS Harus Berupa Angka \n";
        }
    } while (!isNumber(s.nis));
    if (nisAda(s.nis))
    {
        std ::cout << "NIS Sudah Digunkan \n";
        return;
    }
    std ::cin.ignore(std ::numeric_limits<std ::streamsize>::max(), '\n');
    std ::cout << "Masukkan Nama : ";
    std ::getline(std ::cin, s.nama);

    s.matematika = inputNilai("Matematika");
    s.bing = inputNilai("Bahasa Inggris");
    s.bind = inputNilai("Bahasa Indonesia");
    s.produktif = inputNilai("Produktif");
    s.rerata = hitungRerata(s);
    dataSiswa.push_back(s);

    std ::cout << "Data Berhasil Ditambahkan \n ";
}

// Menghapus Data
void hapusData()
{
    std ::string nis;
    std ::cout << "Masukkan NIS yang ingin dihapus : ";
    std ::cin >> nis;

    for (int i = 0; i < dataSiswa.size(); i++)
    {
        if (dataSiswa[i].nis == nis)
        {
            dataSiswa.erase(dataSiswa.begin() + i);
            std ::cout << "Data Berhasil Dihapus \n";
            return;
        }
    }
    std ::cout << "Data Tidak Ditemukan \n";
}

void editData()
{
    std ::string nis;
    std ::cout << "Masukkan NIS yang ingin diedit : ";
    std ::cin >> nis;

    for (auto &s : dataSiswa)
    {
        if (s.nis == nis)
        {
            std ::cin.ignore(std ::numeric_limits<std ::streamsize>::max(), '\n');
            std ::cout << "Masukkan Nama Baru : ";
            std ::getline(std ::cin, s.nama);

            s.matematika = inputNilai("Matematika");
            s.bind = inputNilai("Bahasa Indonesia");
            s.bing = inputNilai("Bahasa Inggris");
            s.produktif = inputNilai("Produktif");

            s.rerata = hitungRerata(s);
            std ::cout << "Data Berhasil Diedit \n";
            return;
        }
    }
    std ::cout << "Data Tidak Ditemukan \n";
}

void cariData()
{
    std ::string key;
    std ::cout << "Cari (NIS / Nama ): ";
    std ::cin.ignore(std ::numeric_limits<std ::streamsize>::max(), '\n');
    std ::getline(std ::cin, key);

    for (auto &s : dataSiswa)
    {
        if (s.nis == key || s.nama.find(key) != std ::string ::npos)
        {
            std ::cout << "Ditemukan \n";
            std ::cout << "Nis : " << s.nis << "\n";
            std ::cout << "Nama : " << s.nama << "\n";
            std ::cout << "Matematika L " << s.matematika << "n";
            std ::cout << "Bahasa Indonesia : " << s.bind << "\n";
            std ::cout << "Bahasa Inggris : " << s.bing << "\n";
            std ::cout << "Produktif :" << s.produktif << "\n";
            std ::cout << "Rerata : " << s.rerata << "\n";
            return;
        }
    }
    std ::cout << "Data Tidak Ditemukan \n";
}

void sortingRerata()
{
    std ::sort(dataSiswa.begin(), dataSiswa.end(),
               [](const Siswa &a, const Siswa &b)
                {
                     return a.rerata < b.rerata;
                });
    std :: cout << "Data Berhasil Disorting Berdasarkan Rerata Dari Terkecil Ke Terbesar \n";
}

void dataAwal(){
    std :: vector<Siswa> awal ={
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
    for (auto &s : awal){
        s.rerata = hitungRerata(s);
        dataSiswa.push_back(s);
    }
}
