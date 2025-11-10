#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <cmath>

using namespace std;

// benzer rakam varmı kontrolu
bool benzerRakam(int sayi, int haneSayisi) {
    bool rakamlar[10] = {false}; 
    
    for (int i = 0; i < haneSayisi; i++) {
        int rakam = sayi % 10;
        if (rakamlar[rakam]) {
            return false;  
        }
        rakamlar[rakam] = true;
        sayi /= 10;
    }
    return true;
}

// Benzersiz rakam üretim kontrolu
int benzersizRakam(int haneSayisi) {
    int minSayi = pow(10, haneSayisi - 1);
    int maxSayi = pow(10, haneSayisi) - 1;
    int sayi;
    
    do {
        sayi = rand() % (maxSayi - minSayi + 1) + minSayi;
    } while (!benzerRakam(sayi, haneSayisi));
    
    return sayi;
}

// Tahmin analiz fonksiyonu
void tahminAnalizi(int hedefSayi, int tahmin, int haneSayisi, char artiEksiDizisi[]) {
    
    // dizi oluşturma
    int hedefRakamlar[5];  
    int tahminRakamlar[5];
    bool hedefKullanildi[5] = {false};
    bool tahminKullanildi[5] = {false};
    
    int tempHedef = hedefSayi;
    int tempTahmin = tahmin;
    int index = 0;
    
    // Rakamların dizilere yerleştirilmesi
    for (int i = haneSayisi - 1; i >= 0; i--) {
        hedefRakamlar[i] = tempHedef % 10;
        tahminRakamlar[i] = tempTahmin % 10;
        tempHedef /= 10;
        tempTahmin /= 10;
    }
    
    // doğru rakam doğru yerde
    for (int i = 0; i < haneSayisi; i++) {
        if (hedefRakamlar[i] == tahminRakamlar[i]) {
            artiEksiDizisi[index++] = '+';
            hedefKullanildi[i] = true;
            tahminKullanildi[i] = true;
        }
    }
    
    // doğru rakam yanlış yerde
    for (int i = 0; i < haneSayisi; i++) {

        // Eğer bu tahmin rakamı henüz işlenmediyse (doğru yerde değilse)
        if (!tahminKullanildi[i]) {
            for (int j = 0; j < haneSayisi; j++) {

                // Eğer bu hedef rakamı henüz işlenmediyse ve rakamlar eşleşiyorsa
                if (!hedefKullanildi[j] && tahminRakamlar[i] == hedefRakamlar[j]) {
                    artiEksiDizisi[index++] = '-';
                    hedefKullanildi[j] = true;
                    break;  // Bir sonraki tahmin rakamına geç
                }
            }
        }
    }
    
    // Diziyi sonlandır
    artiEksiDizisi[index] = '\0';
}

int main() {
    srand(time(0));
    
    int haneSayisi;
    int hedefSayi;
    int tahmin;
    int denemeSayisi = 0;
    int MAX_DENEME;
    
    cout << "=== SAYI TAHMIN OYUNU ===" << endl;
    cout << "Kac haneli sayi tahmin etmek istersin?" << endl;
    cout << "3, 4 veya 5'ten birini sec: ";
    cin >> haneSayisi;
    
    // geçerli hane sayısı kontrolü
    while (haneSayisi < 3 || haneSayisi > 5) {
        cout << "Lutfen sadece 3, 4 veya 5 girin: ";
        cin >> haneSayisi;
    }
    
    // hane sayısına göre uclar
    int minSayi = pow(10, haneSayisi - 1);
    int maxSayi = pow(10, haneSayisi) - 1;
    
    // hane sayısına göre tahmin hakkı
    if (haneSayisi == 3) {
        MAX_DENEME = 10;
    } else if (haneSayisi == 4) {
        MAX_DENEME = 15;
    } else {
        MAX_DENEME = 20;
    }
    
    // Benzersiz rakamlardan oluşan rastgele sayı üret
    hedefSayi = benzersizRakam(haneSayisi);

    cout << "\n=== " << haneSayisi << " HANELI SAYI TAHMIN OYUNU ===" << endl;
    cout << minSayi << "-" << maxSayi << " arasinda " << haneSayisi << " haneli rastgele bir sayi secildi." << endl;
    cout << "Tahmin etmek icin " << MAX_DENEME << " hakkin var!" << endl;
    cout << "NOT: Tum rakamlar birbirinden farklidir!" << endl;
    cout << "TUTULAN SAYI: " << hedefSayi << endl;
    cout << "-----------------------------------" << endl;
    
    while (denemeSayisi < MAX_DENEME) {
        denemeSayisi++;
        cout << denemeSayisi << ". tahmininiz: ";
        cin >> tahmin;

        if(denemeSayisi ==4)
        break;

        
        
        // Eğer sayı yerine harf girilirse
        if (cin.fail()) {
            cout << "Lutfen gecerli bir sayi girin!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            denemeSayisi--;
            continue;
        }
        
        // Geçersiz aralık kontrolü
        if (tahmin < minSayi || tahmin > maxSayi) {
            cout << "Lutfen " << minSayi << "-" << maxSayi << " arasinda " << haneSayisi << " haneli bir sayi girin!" << endl;
            denemeSayisi--;
            continue;
        }
        
        // girilen rakamların farklılığı kontorlü.
        if (!benzerRakam(tahmin, haneSayisi)) {
            cout << "⚠️  Lutfen tum rakamlari birbirinden farkli bir sayi gir!" << endl;
            denemeSayisi--;
            continue;
        }
        
        // tahmin doğru çıkarsa.
        if (tahmin == hedefSayi) {
            cout << "\nTEBRIKLER! " << denemeSayisi << ". denemede bildin!" << endl;
            cout << "Sayi: " << hedefSayi << endl;
            
            // Doğru tahminler için + işareti 
            char artiEksiDizisi[6];// Maksimum 5 karakter + null
            for (int i = 0; i < haneSayisi; i++) {
                artiEksiDizisi[i] = '+';
            }
            artiEksiDizisi[haneSayisi] = '\0';
            
            cout << "Karakter dizisi: " << artiEksiDizisi << endl;
            cout << haneSayisi << " rakaminda yeri doğru" << endl;
            break;
        }
        
        // Tahmin analizi yapma
        char artiEksiDizisi[6]; // Maksimum 5 karakter + null
        tahminAnalizi(hedefSayi, tahmin, haneSayisi, artiEksiDizisi);
        
        // + ve - sayılarını hesapla
        int dogruYerde = 0;
        int dogruRakamYanlisYer = 0;
        
        for (int i = 0; artiEksiDizisi[i] != '\0'; i++) {
            if (artiEksiDizisi[i] == '+') {
                dogruYerde++;
            } else if (artiEksiDizisi[i] == '-') {
                dogruRakamYanlisYer++;
            }
        }
        
        // Sonuçları göster
        cout << "+" << dogruYerde << "|-" << dogruRakamYanlisYer << endl;
        cout << "Karakter dizisi: " << artiEksiDizisi << endl;
        
        // Detaylı açıklama
        if (dogruYerde > 0 && dogruRakamYanlisYer > 0) {
            cout << dogruYerde << " rakamın yeri doğru, " << dogruRakamYanlisYer << " rakam doğru ancak yeri yanlış" << endl;
        }
        else if (dogruYerde > 0) {
            cout << dogruYerde << " rakamın yeri doğru" << endl;
        }
        else if (dogruRakamYanlisYer > 0) {
            cout << dogruRakamYanlisYer << " rakam doğru ancak yeri yanlış" << endl;
        }
        else {
            cout << "Hiç bir rakam doğru değil" << endl;
        }
        
        cout << "Kalan hak: " << MAX_DENEME - denemeSayisi << endl;
        cout << "-------------------" << endl;
    }
    
    // tahmin hakkı biterse
    if (denemeSayisi == MAX_DENEME && tahmin != hedefSayi) {
        cout << "Uzgunum, tahmin hakkiniz bitti!" << endl;
        cout << "Tahmin edilecek sayi: " << hedefSayi << " idi." << endl;
    }   

    
    return 0;
}