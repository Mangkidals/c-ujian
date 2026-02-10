#include <iostream>
#include <cctype>
#include <algorithm>
#include <string>
#include <vector>
#include <iomanip>

struct Siswa
{
    std ::string nis;
    std ::string nama;
    int matematika, bing, bind, produktif;
    float rerata;
};

std ::vector<Siswa> dataSiswa;
const int KKM = 80;

// Hitung Rata Rata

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
        std ::cout << mapel << "0 - 100 : ";
        std ::cin >> nilai;
    } while (nilai < 0 || nilai > 100);
    return nilai;
}

void tampilData()
{
    std ::cout << std ::left << std ::setw(8) << "NIS"
               << std ::setw(20) << "Nama"
               << std ::setw(10) << "Matematika"
               << std::setw(10) << "Bahasa Indonesia"
               << std ::setw(10) << "Bahasa Inggris"
               << std ::setw(10) << "Rata-Rata"
               << std ::endl;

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
        std::cout << "=================================================================================\n";
        std ::cout << std::left << std::setw(28) << "Rata-rata Mapel"
                   << std ::setw(10) << totalMtk / n
                   << std ::setw(10) << totalBind / n
                   << std ::setw(10) << totalBing / n
                   << std ::setw(10) << totalProduktif / n
                   << "\n";
        std::cout << "=================================================================================\n";
    }
}

void tambahData(){
    Siswa s;
    do{
        std :: cout << "\nNIS :";
        std :: cin >> s.nis;
    }while (!isNumber(s.nis))
    {
        
    }
    
}