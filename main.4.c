#include <stdio.h>
#define MAX 20
#define MAX_BLOK 200


/*define onislemci komutunu dizi boyutunu tek yerden yonetmek icin kullandik, boyutu degistirmek istersen sadece #define satýrýný düzeltirsin.*/

/*Alttaki degiskenler main fonksiyonunun disinda tanimlandi çunku global degýsken kategorisine giriyorlar. C dilinde bir degiskenin nerede tanimlandigi onu kimlerin gorebilecegini belirler. main fonksiyon icindeki tanimlama lokaldir.*/
/* 0= bos anlamýnda 1...n= surec numrasýný ifade etmektedir.*/
int gantt_no[MAX_BLOK];
int gantt_bas[MAX_BLOK];
int gantt_bit[MAX_BLOK];
int gantt_say= 0;
int ctx_say=0;

/* SJF ALGORÝTMA KÝSMÝNÝ YAZAN OGRENCÝ: ELÝF SU CINARCI*/

/* Gantt ve baglam degisimi sayaclarini sifirlar.*/
void sifirla(void) {
	gantt_say = 0;
	ctx_say = 0;
}

/* Gantt'a bir blok ekler. no=0 ise bosta blogu*/
void gantt_ekle(int no, int bas, int bit){
	gantt_no[gantt_say]= no;
	gantt_bas[gantt_say]= bas;
	gantt_bit[gantt_say]= bit;
	gantt_say++;
}

/*Kesintisiz SJF: Gantt'i doldurur ve bitis zamanlarini hesaplar.*/
void sjf(int n, int gelis[], int cpu[], int bitis[]) {
	int t= 0, biten= 0, onceki=0;
	int i, sec, en_erken;
	
	sifirla();
	/* -1 surec henuz bitmedi.*/
	for(i=0; i<n; i++) bitis[i]= -1;
	
	while(biten< n) {
		/*Gelmis ve bitmemis surecler arasindan en kisa isi bulmada kullanilir.*/
	sec = -1;
	for(i=0; i<n; i++){
		if(bitis[i]== -1 && gelis[i]<= t){
			if(sec== -1)
		    	sec=i;
			else if(cpu[i]< cpu[sec])
		    	sec=i;
			else if (cpu[i]== cpu[sec] && gelis[i] < gelis[sec])
		    	sec= i;
		}
	}	
	if(sec== -1) {
	/*Kimse gelmedi saati en erken gelirse ilerlet*/
	en_erken= -1;
	for(i=0; i<n; i++)
	if(bitis[i]== -1 && (en_erken == -1 || gelis[i]<en_erken))
	en_erken= gelis[i];
	gantt_ekle(0, t, en_erken);
	t= en_erken;
	}
	else {
		if(onceki != 0 && onceki!= sec+1) ctx_say++;
		onceki= sec+1;
		gantt_ekle(sec +1, t, t+cpu[sec]);
		t=t + cpu[sec];
		bitis[sec]=t;
		biten++;
	}
	}
}

/*Donus ve bekleme surelerini hesaplar.*/
void hesapla (int n, int gelis[], int cpu[], int bitis[], int donus[], int bekleme[])
{
	int i;
	for(i=0; i<n; i++) {
		donus[i] = bitis[i] - gelis[i];
		bekleme[i]= donus[i] - cpu[i];
	}
}


/*Ortalama bekleme ve donus suresini pointer parametrelerle dondurur.*/
void ortalamalar(int n, int bekleme[], int donus[], double *ort_bek, double *ort_don)
{
	int i, tb=0, td=0;
	for(i=0; i<n; i++) {
		tb=td+ bekleme[i];
		td= td+ donus[i];
	}
	*ort_bek = (double)tb / n;
	*ort_don = (double)td / n;
 } 
/*Gantt'i satirda en fazla 6 blok olacak sekilde yazdirir.*/
void gantt_yazdir(void) {
	int i;
	for(i=0; i< gantt_say; i++) {
	  if(gantt_no[i] == 0)
		printf("[BOS %d-%d]", gantt_no[i], gantt_bit[i]);
	  else
	    printf("[P%d %d-%d]", gantt_no[i], gantt_bas[i], gantt_bit[i]);
	  if((i+1) % 6 ==0 || i== gantt_say - 1)
	    printf("%n");
	}
}
/*Sonuc tablosunu surc numarasi sirasiyla yazdirir.*/
void tablo_yazdir(int n, int gelis[], int cpu[], int  bitis[], int donus[], int bekleme[]) 
{
	int i;
	printf("No\tGelis\tCPU\tBitis\tDonus\tBekleme\n");
	for(i=0; i<n; i++)
	  printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
	}	
	
int main(void) {
	int n, i;
	int gelis[MAX], cpu[MAX], bitis[MAX], donus[MAX], bekleme[MAX];
	double ort_bek, ort_don;
	
	printf("Surec sayisi: ");
	scanf("%d", &n);
	for(i = 0; i < n; i++) {
		printf("P%d gelis ve CPU suresi: ", i + 1);
		scanf("%d %d", &gelis[i], &cpu[i]);
	}
	
	sjf(n, gelis, cpu, bitis);
	hesapla(n, gelis, cpu, bitis, donus, bekleme);
	ortalamalar(n, bekleme, donus, &ort_bek, &ort_don);
	
	printf("\n----SJF---\n");
	gantt_yazdir();
	tablo_yazdir(n, gelis, cpu, bitis, donus, bekleme);
	printf("Ort. bekleme: %.2f  Ort. donus: %.2f Baglam degisimi: %d\n", ort_bek, ort_don, ctx_say);
	
	
	
	/*FCSF ALGORÝTMA KÝSMÝNÝ YAZAN OGRENCÝ: Eslem Elif Kartal*/
	// Kullanicidan surec sayisini, gelis/CPU surelerini ve quantum degerini alir.
void veri_oku(int *n, int gelis[], int cpu[], int *quantum) {
    int i;
    printf("Surec sayisini girin: ");
    scanf("%d", n);

    for (i = 0; i < *n; i++) {
        printf("P%d gelis zamani ve CPU suresi: ", i + 1);
        scanf("%d %d", &gelis[i], &cpu[i]);
    }

    printf("Round Robin quantum suresi: ");
    scanf("%d", quantum);
}

// Yazan: Eslem
// Yeni algoritma baslamadan once eski sonuclari ve sayaci sifirlar.
void sistemi_sifirla(int n, int bitis[], int donus[], int bekleme[], int *baglam) {
    int i;
    for (i = 0; i < n; i++) {
        bitis[i] = 0;
        donus[i] = 0;
        bekleme[i] = 0;
    }
    *baglam = 0;
}

// Yazan: Eslem
// Gantt semasini satir basina en fazla 6 blok olacak sekilde ekrana yazar.
void gantt_yazdir(int p_no, int bas, int bit, int sifirla) {
    static int blok_sayisi = 0;

    if (sifirla == 1) {
        if (blok_sayisi > 0) {
            printf("\n");
        }
        blok_sayisi = 0;
        return;
    }

    if (p_no == -1) {
        printf("[BOS %d-%d] ", bas, bit);
    } else {
        printf("[P%d %d-%d] ", p_no, bas, bit);
    }

    blok_sayisi++;
    if (blok_sayisi == 6) {
        printf("\n");
        blok_sayisi = 0;
    }
}

// Yazan: Eslem
// FCFS algoritmasina gore surecleri siralar ve zaman cizelgesiyle sureleri hesaplar.
void fcfs_calistir(int n, int gelis[], int cpu[], int bitis[], int donus[], int bekleme[], int *baglam) {
    int sira[100];
    int i, j, temp;

    // orijinal diziler bozulmasin diye indeksleri siraliyoruz
    for (i = 0; i < n; i++) {
        sira[i] = i;
    }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            int a = sira[j];
            int b = sira[j + 1];

            if (gelis[a] > gelis[b] || (gelis[a] == gelis[b] && a > b)) {
                temp = sira[j];
                sira[j] = sira[j + 1];
                sira[j + 1] = temp;
            }
        }
    }

    int saat = 0;
    int onceki = -1;
    *baglam = 0;

    printf("\n--- FCFS Gantt Semasi ---\n");

    for (i = 0; i < n; i++) {
        int idx = sira[i];

        // islemci bossa sonraki surecin gelisine atla
        if (saat < gelis[idx]) {
            gantt_yazdir(-1, saat, gelis[idx], 0);
            saat = gelis[idx];
        }

        if (onceki != -1 && onceki != idx) {
            (*baglam)++;
        }

        int baslangic = saat;
        saat += cpu[idx];

        gantt_yazdir(idx + 1, baslangic, saat, 0);

        bitis[idx] = saat;
        donus[idx] = bitis[idx] - gelis[idx];
        bekleme[idx] = donus[idx] - cpu[idx];

        onceki = idx;
    }

    gantt_yazdir(0, 0, 0, 1);
}

int main() {
    int n, quantum;
    int gelis[100], cpu[100];
    int bitis[100], donus[100], bekleme[100];
    int baglam_degisimi;

    veri_oku(&n, gelis, cpu, &quantum);

    sistemi_sifirla(n, bitis, donus, bekleme, &baglam_degisimi);
    fcfs_calistir(n, gelis, cpu, bitis, donus, bekleme, &baglam_degisimi);

    // kendi kismimizi kontrol etmek icin tablo cikti testi
    printf("\nSurec\tGelis\tCPU\tBitis\tDonus\tBekleme\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
    }
    printf("Baglam degisimi: %d\n", baglam_degisimi);
    
    /*ROUND ROBÝN ALGORÝTMASÝNÝ YAZAN OGRENCÝ: Deniz Kivrak */
    
    define MAX_SUREC 20    /* en fazla surec sayisi */
#define MAX_BLOK  500   /* Gantt'a eklenebilecek en fazla blok */
#define BOS       0     /* Gantt'ta bosta blogunu gosteren surec numarasi */


int ganttSurec[MAX_BLOK];   /* blogun surec numarasi (BOS = 0) */
int ganttBas[MAX_BLOK];     /* blogun baslangic zamani */
int ganttBit[MAX_BLOK];     /* blogun bitis zamani */
int ganttSayisi;            /* simdiye kadar eklenen blok sayisi */
int baglamSayisi;           /* baglam degisimi sayaci */
int sonSurec;               /* Gantt'taki son SUREC blogunun numarasi (0 = henuz yok) */


/* Yazan: Deniz
 * Ne yapar: Her algoritmadan once cagrilir. Gantt blok sayisini,
 * baglam degisimi sayacini ve "son surec" bilgisini sifirlar; boylece
 * bir onceki algoritmanin kalintilari yeni algoritmayi etkilemez.
 */
void sistemiSifirla(void)
{
    int i;
    for (i = 0; i < MAX_BLOK; i++) {
        ganttSurec[i] = 0;
        ganttBas[i] = 0;
        ganttBit[i] = 0;
    }
    ganttSayisi = 0;
    baglamSayisi = 0;
    sonSurec = 0;
}


/* Yazan: Deniz
 * Ne yapar: Gantt semasina bir blok ekler (surecNo = 0 ise bosta blogu).
 * Eklenen blok bir surec blogu ise ve kendinden onceki son surec
 * blogundan FARKLI bir surece aitse baglam degisimi sayacini 1 arttirir.
 * Ilk surec blogu ve bosta bloklari sayaca dahil edilmez; ayni surec
 * art arda calisirsa sayac artmaz.
 */
void gantaEkle(int surecNo, int bas, int bit)
{
    if (ganttSayisi >= MAX_BLOK) {
        return;   /* dizi tasmasin diye koruma */
    }

    ganttSurec[ganttSayisi] = surecNo;
    ganttBas[ganttSayisi] = bas;
    ganttBit[ganttSayisi] = bit;
    ganttSayisi++;

    if (surecNo != BOS) {
        if (sonSurec != 0 && sonSurec != surecNo) {
            baglamSayisi++;
        }
        sonSurec = surecNo;
    }
}


/* Yazan: Deniz
 * Ne yapar: Gantt semasini ekrana yazar. Surec bloklari [P1 0-5],
 * bosta bloklari [BOS 18-20] bicimindedir. Her satirda en fazla 6 blok
 * bulunur.
 */
void ganttYazdir(void)
{
    int i;

    printf("Gantt Semasi:\n");
    for (i = 0; i < ganttSayisi; i++) {
        if (ganttSurec[i] == BOS) {
            printf("[BOS %d-%d] ", ganttBas[i], ganttBit[i]);
        } else {
            printf("[P%d %d-%d] ", ganttSurec[i], ganttBas[i], ganttBit[i]);
        }

        /* 6 blokta bir satir sonu; son blokta da satir bitsin */
        if ((i + 1) % 6 == 0 || i == ganttSayisi - 1) {
            printf("\n");
        }
    }
}


/* Yazan: Deniz
 * Ne yapar: Bitmemis sureclerin (kalan > 0) en erken gelis zamanini
 * bulup dondurur. CPU bosta kaldiginda saati nereye ilerletecegimizi
 * belirlemek icin kullanilir. Diziler adresle gectigi icin burada
 * sadece okunur, degistirilmez.
 */
int enErkenGelis(int n, int gelis[], int kalan[])
{
    int i;
    int enErken = -1;

    for (i = 0; i < n; i++) {
        if (kalan[i] > 0) {
            if (enErken == -1 || gelis[i] < enErken) {
                enErken = gelis[i];
            }
        }
    }
    return enErken;
}


/* Yazan: Deniz
 * Ne yapar: Round Robin zamanlamasini simule eder.
 * Sureclar P1..Pn sirasiyla dairesel dolasilir. Sirasi gelen surec
 * gelmisse (gelis <= saat) ve bitmemisse en fazla "zamanDilimi" kadar
 * calisir, aksi halde atlanir. Bir turda hicbir surec calismadiysa CPU
 * bostadir: saat, bitmemis sureclerin en erken gelisine ilerletilir,
 * Gantt'a bosta blogu eklenir ve yeni tur P1'den baslar.
 * Her surecin bitis zamani bitis[] dizisine yazilir (dizi adresle
 * gectigi icin sonuc cagiran fonksiyona (main) ulasir).
 */
void roundRobin(int n, int gelis[], int cpu[], int bitis[], int zamanDilimi)
{
    int kalan[MAX_SUREC];   /* lokal: her surecin kalan CPU suresi */
    int saat = 0;           /* simulasyon saati */
    int bitenSayisi = 0;
    int i;
    int turdaCalisan;       /* bu turda en az bir surec calisti mi? */
    int calismaSuresi;
    int hedef;

    sistemiSifirla();

    for (i = 0; i < n; i++) {
        kalan[i] = cpu[i];
        bitis[i] = 0;
    }

    while (bitenSayisi < n) {
        turdaCalisan = 0;

        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && gelis[i] <= saat) {
                /* en fazla zamanDilimi kadar, kalan sureden fazla degil */
                if (kalan[i] < zamanDilimi) {
                    calismaSuresi = kalan[i];
                } else {
                    calismaSuresi = zamanDilimi;
                }

                gantaEkle(i + 1, saat, saat + calismaSuresi);
                saat += calismaSuresi;
                kalan[i] -= calismaSuresi;
                turdaCalisan = 1;

                if (kalan[i] == 0) {
                    bitis[i] = saat;
                    bitenSayisi++;
                }
            }
        }

        /* Hicbir surec calismadiysa CPU bosta: saati ilerlet */
        if (turdaCalisan == 0 && bitenSayisi < n) {
            hedef = enErkenGelis(n, gelis, kalan);
            gantaEkle(BOS, saat, hedef);
            saat = hedef;
        }
    }
}


/* Yazan: Deniz
 * Ne yapar: Ortalama bekleme ve ortalama donus suresini hesaplar.
 * Donus = bitis - gelis, Bekleme = donus - cpu.
 * Iki sonuc dondurmek gerektigi icin return yetmez (return tek deger
 * dondurur); bu yuzden sonuclar pointer parametrelerle (ortBekleme,
 * ortDonus) cagiranin degiskenlerine yazilir.
 */
void ortalamalar(int n, int gelis[], int cpu[], int bitis[],
                 double *ortBekleme, double *ortDonus)
{
    int i;
    int donus;
    int toplamBekleme = 0;
    int toplamDonus = 0;

    for (i = 0; i < n; i++) {
        donus = bitis[i] - gelis[i];
        toplamDonus += donus;
        toplamBekleme += donus - cpu[i];
    }

    *ortBekleme = (double)toplamBekleme / n;
    *ortDonus = (double)toplamDonus / n;
}


/* Yazan: Deniz
 * Ne yapar: Sonuc tablosunu surec numarasi sirasiyla yazar: numara,
 * gelis, CPU suresi, bitis, donus ve bekleme. Paralel dizilerde ayni
 * indeks ayni surece ait oldugu icin veri tutarlidir.
 */
void sonucTablosuYazdir(int n, int gelis[], int cpu[], int bitis[])
{
    int i;
    int donus;

    printf("\nSonuc Tablosu:\n");
    printf("Surec  Gelis  CPU  Bitis  Donus  Bekleme\n");
    for (i = 0; i < n; i++) {
        donus = bitis[i] - gelis[i];
        printf("P%-5d %-6d %-4d %-6d %-6d %-6d\n",
               i + 1, gelis[i], cpu[i], bitis[i], donus, donus - cpu[i]);
    }
}


/* Yazan: Deniz
 * Ne yapar: Ozeti yazar: ortalama bekleme, ortalama donus (virgulden
 * sonra 2 basamak) ve baglam degisimi sayisi. Ortalamalari hesaplamak
 * icin ortalamalar() fonksiyonunu cagirir.
 */
void ozetYazdir(int n, int gelis[], int cpu[], int bitis[])
{
    double ortBekleme;
    double ortDonus;

    ortalamalar(n, gelis, cpu, bitis, &ortBekleme, &ortDonus);

    printf("\nOzet:\n");
    printf("Ortalama bekleme suresi : %.2f\n", ortBekleme);
    printf("Ortalama donus suresi   : %.2f\n", ortDonus);
    printf("Baglam degisimi sayisi  : %d\n", baglamSayisi);
}


/* Yazan: Deniz
 * Ne yapar: Programin giris noktasi. Surec sayisini, zaman dilimini ve
 * her surecin gelis/CPU surelerini okur, Round Robin'i calistirir ve
 * Gantt semasi, sonuc tablosu ve ozeti yazdirir.
 * NOT: Bu main yalnizca Round Robin bolumunu denemek icindir; grup
 * olarak yazilacak ortak main'e (FCFS, SJF ve karsilastirma ile)
 * yerlestirilirken roundRobin(...) cagrisi aynen kullanilabilir.
 */
int main(void)
{
    int gelis[MAX_SUREC];
    int cpu[MAX_SUREC];
    int bitis[MAX_SUREC];
    int n;
    int zamanDilimi;
    int i;

    printf("Surec sayisi: ");
    scanf("%d", &n);
    printf("Zaman dilimi (quantum): ");
    scanf("%d", &zamanDilimi);

    for (i = 0; i < n; i++) {
        printf("P%d gelis ve CPU suresi: ", i + 1);
        scanf("%d %d", &gelis[i], &cpu[i]);
    }

    printf("\n=== ROUND ROBIN ===\n");
    roundRobin(n, gelis, cpu, bitis, zamanDilimi);
    ganttYazdir();
    sonucTablosuYazdir(n, gelis, cpu, bitis);
    ozetYazdir(n, gelis, cpu, bitis);

	
	return 0;
}
	
