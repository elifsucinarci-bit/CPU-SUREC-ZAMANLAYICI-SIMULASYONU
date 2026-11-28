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
	
	
	return 0;
}
