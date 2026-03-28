/****************************************************************************

**					SAKARYA ÜNİVERSİTESİ

**			         BİLGİSAYAR VE BİLİŞİM BİLİMLERİ FAKÜLTESİ

**				    BİLGİSAYAR MÜHENDİSLİĞİ BÖLÜMÜ

**				          PROGRAMLAMAYA GİRİŞİ DERSİ

**

**				ÖDEV NUMARASI : 2

**				ÖĞRENCİ ADI: Hansın Evren Taşel

**				ÖĞRENCİ NUMARASI.: g231210080

**				DERS GRUBU…………: B grubu 2. öğretim

****************************************************************************/



#include <iostream>
#include <iomanip>
#include <string>
#include <chrono>
#include <ctime>
#include <cstdlib>
#include <cmath>
#pragma warning(disable : 4996)

using namespace std;
using namespace chrono;

class Hesap
{
public:
    string hesapno;
    double Miktar;
    bool Genel = false, Ozel = false;
    int KriptonunTL_Degeri = 1;
    double YeniMiktar = 0;

public:
    void HesapOlustur()
    {
        cout << "Hesap türünü seçin (G: Genel Hesap, O: Özel Hesap): ";
        char secim;
        cin >> secim;

        if (secim == 'G' || secim == 'g') { //Genel hesap seçimi
            Genel = true;

        }
        else if (secim == 'O' || secim == 'o') { // Özel hesap seçimi
            Ozel = true;

        }
        else {
            cerr << "Geçersiz seçim!" << endl;
        }
        return;
    }

    int TLMiktar()
    {
        cout << "Hesabınıza yüklemek istediğiniz Tl değerini giriniz (Başlangıç için 1 TL = 1 Kripto): ";
        cin >> Miktar;
        if (cin.fail() || Miktar < 0) {  // Geçersiz miktar girilse fonksiyondan çıkılır
            cerr << "Hatalı miktar değeri girişi!" << endl;
            exit(EXIT_FAILURE);
        }
        cout << "Hesabınıza " << Miktar << " TL yatırılmıştır." << endl;
        return Miktar;
    }

    const int HESAP_NUMARA_UZUNLUGU = 26;

    string RastgeleHesapNo()
    {
        // Rastgele sayı üretebilmek için zamanı başlatır
        srand(static_cast<unsigned int>(time(0)));

        // Rastgele hesap numarasını oluştur
        string hesapNo;
        cout << "Hesap Numaranız: ";
        for (int i = 0; i < HESAP_NUMARA_UZUNLUGU; ++i)
        {
            hesapNo += to_string(rand() % 10); // 0-9 arası rastgele sayı
        }
        cout << "Hesap numaranız: " << hesapNo << endl;

        hesapno = hesapNo;

        return hesapno;
    }

    double tarih()
    {
        int gun = 1, ay = 1, yil = 2023;
        string secim;
        int gecengun;
        static int periyot;
        cout << gun << "/" << ay << "/" << yil << endl;

        cout << "Devam etmek için 1, Geri dönmek için 0'ı tuşlayınız: ";
        cin >> secim;

        if (secim == "1")
        {
            cout << "Kaç gün ileri gitmek istersiniz?: ";
            cin >> gecengun;
            //Genel hesap ise
            if (Genel == true)
            {
                for (int gunsayac = 1; gunsayac <= gecengun; gunsayac++)
                {
                    KriptonunTL_Degeri = (Miktar * KriptonunTL_Degeri) / 100 + KriptonunTL_Degeri;  //Genel hesap her gün %1 artar


                    if (gunsayac % 15 == 0) //Genel hesap her 15 günde bir %15 azalır
                    {
                        periyot = gunsayac / 15;
                        for (int i = 0; i < periyot; i++) // Periyot kadar bu işlemi yapar
                        {
                            KriptonunTL_Degeri = KriptonunTL_Degeri - (Miktar * 15 / 100);
                        }
                    }
                }

            }
            //Özel hesap ise
            if (Ozel == true)
            {
                for (int gunsayac = 1; gunsayac <= gecengun; gunsayac++)
                {
                    KriptonunTL_Degeri = (Miktar * KriptonunTL_Degeri * 5) / 100 + KriptonunTL_Degeri;  //Özel hesap her gün %5 artar


                    if (gunsayac % 30 == 0) //Özel hesap her bir ayda rastgele 3 günde %10 düşer.
                    {

                        // Her çalıştırılışında rastgele sayı üretmek için
                        srand(static_cast<unsigned int>(std::time(nullptr)));

                        // 1 ile 30 arasında rastgele gün verir.
                        int rastgelegun1 = rand() % 30 + 1;
                        int rastgelegun2 = rand() % 30 + 1;
                        int rastgelegun3 = rand() % 30 + 1;

                        if (gunsayac == rastgelegun1 || gunsayac == rastgelegun2 || gunsayac == rastgelegun3)
                        {
                            periyot = gunsayac / 30;
                            for (int i = 0; i < periyot; i++) // Periyot kadar bu işlemi yapar
                            {
                                KriptonunTL_Degeri = KriptonunTL_Degeri - (Miktar * KriptonunTL_Degeri * 1 / 10);
                            }
                        }

                    }
                }

            }

            gun = gecengun + gun;
            while (true)
            {
                if (ay == 2 && gun > 28 && yil % 4 == 0) //Artık yılı dönüşürür
                {
                    ay++;
                    gun = gun - 28;
                }
                if ((ay == 1 || ay == 3 || ay == 5 || ay == 7 || ay == 8 || ay == 10) && gun > 31) //Aralık hariç 31 çeken ayları dönüştürür.
                {
                    ay++;
                    gun = gun - 31;
                }
                if ((ay == 4 || ay == 6 || ay == 9) && gun > 30) //Aralık hariç 31 çeken ayları dönüştürür.
                {
                    ay++;
                    gun = gun - 30;
                }
                if (ay == 2 && gun > 30 && yil % 4 != 0) //Artık yıl olmayan şubatı dönüştürür
                {
                    ay++;
                    gun = gun - 30;
                }
                if (ay == 12 && gun > 31) //Aralık ayından sonra seneyi arttırır
                {
                    ay == 1;
                    gun = gun - 31;
                    yil++;
                }
                else if (gun < 28)
                    break;
            }

            cout << "Yeni tarih: " << gun << "/" << ay << "/" << yil << endl;

            return KriptonunTL_Degeri;
        }

        else if (secim == "0")
        {
            return 0;
        }
    }

    double Alim()
    {
        int AlinanKripto;
        cout << "Kaç kripto almak isityorsunuz: ";
        cin >> AlinanKripto;

        YeniMiktar = Miktar + (AlinanKripto * KriptonunTL_Degeri);
        return YeniMiktar;
    }

    double Satim()
    {
        int SatilanKripto;
        cout << "Kaç kripto almak isityorsunuz: ";
        cin >> SatilanKripto;

        YeniMiktar = Miktar - (SatilanKripto * KriptonunTL_Degeri);
        return YeniMiktar;
    }

};

int main()
{
    setlocale(LC_ALL, "Turkish");

    int hesapsayisi;
    cout << "Kaç hesap oluşturmak istersiniz?: ";
    cin >> hesapsayisi;

    Hesap* Kullanici = new Hesap[hesapsayisi]; // Kullanıcı isimli dinamik dizi oluşturdu.

    for (int i = 0; i < hesapsayisi; ++i)
    {
        Kullanici[i].RastgeleHesapNo();
        Kullanici[i].HesapOlustur();
        Kullanici[i].TLMiktar();

        while (true)
        {
            int islem;
            cout << "1- Alım" << endl;
            cout << "2- Satım" << endl;
            cout << "3- Bakiye Görüntüle" << endl;
            cout << "4- Tarih Düzenle" << endl;
            cout << "5- Açılan Hesapları Görüntüle" << endl;
            cout << "0- Çıkış" << endl;


            cin >> islem;
            if (islem == 1)
            {
                Kullanici[i].Alim();
            }
            else if (islem == 2)
            {
                Kullanici[i].Satim();
            }
            else if (islem == 3)
            {
                if (Kullanici[i].YeniMiktar == 0)
                    cout << Kullanici[i].Miktar;
                else
                    cout << Kullanici[i].YeniMiktar;
            }
            else if (islem == 4)
            {
                Kullanici[i].tarih();
            }
            else if (islem == 5)
            {
                for (int i = 0; i < hesapsayisi; ++i)
                {
                    cout << i + 1 << ". Kullanıcının Hesap Numarası: " << Kullanici[i].hesapno << endl;

                }
            }

            else if (islem <= 0)
            {
                break;
            }

        }

    }
    return 0;
}
