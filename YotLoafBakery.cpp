#include <iostream>
#include <iomanip>
#include <stdlib.h>
#include <stdio.h>
using namespace std;

struct dataRoti {
    int id;
    char nama[50];
    int harga;
    int stok;
};

dataRoti roti[100];

struct dataInvoice {
    int idRoti;
    string namaRoti;
    int harga;
    int jumlahBeli;
    int totalHarga;
};

dataInvoice invoList[100];
int jumInvo = 0;

void printGaris(int n, char simbol){
	cout << setfill(simbol) << setw(n) << " " << setfill(' ') << endl;
}

int hitungData() {
    int jumlah = 0;

    FILE *menu = fopen("roti.txt", "r");
    if (menu == NULL) {
        cout << "Error, Aya kasalahan pas muka data!" << endl;
        exit(1);
    }

    while (jumlah < 100 && fscanf(menu, "%d %s %d %d", &roti[jumlah].id, roti[jumlah].nama, &roti[jumlah].harga, &roti[jumlah].stok) == 4) {
        jumlah++;
    }

    fclose(menu);
    return jumlah;
}

void karMenu3(){
	system("cls");

    int total = hitungData();
    int cekID;

    cout << "Edit Menu roti" << endl;
    printGaris(40, '-');
    cout << "Asupkeun ID menu nu hayang diedit : "; cin >> cekID;

    int found = -1;
    for (int i = 0; i < total; i++) {
        if (roti[i].id == cekID) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        cout << "ID teu ditemukeun, nu aya dina menu wae" << endl;
        return;
    }
	cout << endl;
    cout << "Data ditemukeun:" << endl;
    cout << "ID    : " << roti[found].id << endl;
    cout << "Nama  : " << roti[found].nama << endl;
    cout << "Harga : " << roti[found].harga << endl;
    cout << "Stok  : " << roti[found].stok << endl;

    int pilEdit;
    cout << endl;
    cout << "Pilih salah sahiji ti tilu ieu pikeun diédit :" << endl;
    cout << "1. Nama"  << endl;
    cout << "2. Harga" << endl;
    cout << "3. Stok"  << endl;
    cout << "Pilih : "; cin >> pilEdit;

    switch (pilEdit) {
        case 1:
		cout << "Nama baru  : ";
		cin >> roti[found].nama;
		break;
        case 2:
		cout << "Harga baru : ";
		cin >> roti[found].harga;
		break;
        case 3:
		cout << "Stok baru  : ";
		cin >> roti[found].stok;
		break;
        default:
		cout << "Pilihan teu valid!" << endl;
		system("pause");
		return;
    }

    FILE *simpan = fopen("roti.txt", "w");
    if (simpan == NULL) {
        cout << "Error, aya kasalahan pas nyimpen data!" << endl;
        exit(1);
    }

    for (int i = 0; i < total; i++) {
		fprintf(simpan, "%d %s %d %d\n", roti[i].id, roti[i].nama, roti[i].harga, roti[i].stok);
    }
    fclose(simpan);
    
	cout << endl;
    cout << "Data geus diperbarui!" << endl;
    system("pause");
}


void tengah(dataRoti arr[], int kiri, int kanan) {
	int i = kiri;
	int j = kanan;
	int pivot = arr[(kiri + kanan) / 2].harga;

    do {
	while (arr[i].harga > pivot) i++;
	while (arr[j].harga < pivot) j--;

		if (i <= j) {
			swap(arr[i], arr[j]);
			i++;
			j--;
        }
    } while (i <= j);

	if (kiri < j) tengah(arr, kiri, j);
	if (i < kanan) tengah(arr, i, kanan);
}

void ascending() {
    int total = hitungData();

    dataRoti temp[100];
    for (int i = 0; i < total; i++) 
		temp[i] = roti[i];

    for (int i = 0; i < total - 1; i++) {
		for (int j = 0; j < total - i - 1; j++) {
			if (temp[j].harga > temp[j + 1].harga) {
				swap(temp[j], temp[j + 1]);
            }
        }
    }

    cout << "Hasil Sorting Ascending Berdasarkan Harga : " << endl;
    printGaris(50, '-');
    cout << setfill(' ') << setw(6) << "ID" << setw(20) << "Nama" << setw(12) << "Harga" << setw(8) << "Stok" << endl;
    printGaris(50, '-');

    for (int i = 0; i < total; i++) {
		cout << setfill(' ') << setw(6) << temp[i].id << setw(20) << temp[i].nama << setw(12) << temp[i].harga << setw(8) << temp[i].stok << " " << endl;
    }
	system("pause");
}

void descending() {
    int total = hitungData();
    int i = 0;

    FILE *menu = fopen("roti.txt", "r");
    if (menu == NULL) {
        cout << "Error, Aya kasalahan pas muka data!" << endl;
        exit(1);
    }

    dataRoti temp[100];
    while (i < 100 && fscanf(menu, "%d %s %d %d", &temp[i].id, temp[i].nama, &temp[i].harga, &temp[i].stok) == 4) {
        i++;
    }
    tengah(temp, 0, total - 1);

	cout << "Hasil Sorting Descending Berdasarkan Harga : " << endl;
	printGaris(50, '-');
	cout << setfill(' ') << setw(6) << "ID" << setw(20) << "Nama" << setw(12) << "Harga" << setw(8) << "Stok" << endl;
    printGaris(50, '-');

    for (int z = 0; z < total; z++) {
        cout << setfill(' ') << setw(6) << temp[z].id << setw(21) << temp[z].nama << setw(9) << temp[z].harga << setw(11) << temp[z].stok << " " << endl;
    }
    printGaris(46, '-');
	system("pause");
}

void karMenu2(){
	system("cls");
    char pilihSort;
    
    do {
    cout << "Jumlah menu roti : " << hitungData() << endl;
    cout << "1. Ascending"  << endl;
    cout << "2. Descending" << endl;
    cout << "Pilih : "; cin >> pilihSort;

    if (pilihSort == '1') {
        ascending();
    } else if (pilihSort == '2') {
        descending();
    } else {
        cout << "1 atau 2, pilih aku atau dia yang engkau suka~~" << endl;
	}
} while (pilihSort != '1' && pilihSort != '2');
}

void karMenu1() {
    int tambah;
    char decision;
    system("cls");
    
    cout << "Asupkeun jumlah menu nu hayang ditambahkeun : ";
    cin >> tambah;

    FILE *tunjuk = fopen("roti.txt", "a");
    if (tunjuk == NULL) {
        cout << "Aya kasalahan pas muka data" << endl;
        exit(1);
    }

    for (int i = 0; i < tambah; i++) {
		printGaris(20, '-');
        cout << "Menu ke-" << i + 1 << endl;
        cout << "Masukan ID Menu : "; cin >> roti[i].id;
        cout << "Masukan Nama Menu : "; cin >> roti[i].nama;
        cout << "Masukan Harga Menu : "; cin >> roti[i].harga;
        cout << "Masukan Stok : "; cin >> roti[i].stok;
		cout << endl;
        fprintf(tunjuk, "%d %s %d %d\n", roti[i].id, roti[i].nama, roti[i].harga, roti[i].stok);
    }
    fclose(tunjuk);
    cout << "Data geus kasimpen!" << endl;
    do {
    cout << "Balik deui ka menu? (y/n) : "; cin >> decision;
    decision = tolower(decision);
    if (decision == 'y') {
		break;
	} else if (decision == 'n') {
		exit(1);
	} else {
		cout << "Pilihan teu valid, mangga coba deui (y/n) : " << endl;
	}
	} while (decision != 'y'); 
}

void karyawanMainMenu(){
	char pilihan;

	do {
	system("cls");
	printGaris(45,'=');
	cout << "WILUJENG SUMPING KANG ROTI!" << endl;
	printGaris(45,'-');
	cout << "1. Tambahkeun Menu Roti" << endl;
	cout << "2. Tingal Menu Roti (Lihat)" << endl;
	cout << "3. Gentos Menu Roti (Edit)" << endl;
	cout << "4. Kaluar (Logout)" << endl;
	printGaris(45,'-');
	cout << "Pilih: "; cin >> pilihan;
		switch (pilihan) {
		case '1': 
			karMenu1(); 
		break;
        case '2': 
			karMenu2(); 
		break;
        case '3': 
			karMenu3(); 
		break;
        case '4': 
			cout << "Logout dari karyawan..." << endl;
			system("pause");
        break;
        default:
        cout << "\nPilihan tidak valid!" << endl;
        }
    } while (pilihan != '4');
}

void karyawanLoginMenu(){
    system("cls");

    string user = "kry";
    string pw  = "123";
    string pwcek, usercek;
    bool login = false;

    cout << "Halo karyawan! Mangga login pikeun neruskeun" << endl;
    printGaris(45,'=');
	do {
    cout << "Username : "; cin >> usercek;
    cout << "Password : "; cin >> pwcek;

    if (user == usercek && pw == pwcek) {
        karyawanMainMenu();
		login = true;
    } else {
        cout << "Username atawa Sandi teh Salah!" << endl;
        cout << "Mangga dicoba deui." << endl;
    }
} while (!login);
}

int hitung(int a, int b) {
    int totalData = hitungData();
    int beli = 0;
    int totalHarga = 0;
    bool found = false;

    for (int i = 0; i < totalData; i++) {
        if (roti[i].id == a) {
            found = true;
            beli = i;
            break;
        }
    }

    if (found) {
        if (roti[beli].stok >= b) {
            roti[beli].stok -= b;
            totalHarga = roti[beli].harga * b;

            FILE *tunjuk = fopen("roti.txt", "w");
            for (int j = 0; j < totalData; j++) {
                fprintf(tunjuk, "%d %s %d %d\n", roti[j].id, roti[j].nama, roti[j].harga, roti[j].stok);
            }
            fclose(tunjuk);

            invoList[jumInvo].idRoti = roti[beli].id;
            invoList[jumInvo].namaRoti = roti[beli].nama;
            invoList[jumInvo].harga = roti[beli].harga;
            invoList[jumInvo].jumlahBeli = b;
            invoList[jumInvo].totalHarga = totalHarga;
            jumInvo++;

            FILE *tulisInvo = fopen("invoice.txt", "a");
            fprintf(tulisInvo, "%d %s %d %d %d\n", roti[beli].id, roti[beli].nama, roti[beli].harga, b, totalHarga);
            fclose(tulisInvo);

            cout << "Stok Diperbaharui!" << endl;
        } else {
            cout << "stok tidak mencukupi!" << endl;
        }
    }

    return totalHarga;
}

void pembeliMenu3(){
    system("cls");

    FILE *inv = fopen("invoice.txt", "r");
    if (inv == NULL) {
        cout << "Belum ada transaksi!" << endl;
        system("pause");
        return;
    }

    int idRoti, hargaRoti, jum, totHarga;
    char namaRoti[50];
    int grandTotal = 0;

    while (fscanf(inv, "%d %s %d %d %d",
                  &idRoti, namaRoti, &hargaRoti, &jum, &totHarga) == 5) {
        cout << "======= STRUK PEMBELIAN =======" << endl;
        cout << "Nama Roti : " << namaRoti << endl;
        cout << "Harga     : " << hargaRoti << endl;
        cout << "Jumlah    : " << jum << endl;
        cout << "Total     : " << totHarga << endl;
        printGaris(30, '-');

        grandTotal += totHarga;
    }
    fclose(inv);

    if (grandTotal > 0) {
        cout << "GRAND TOTAL : Rp " << grandTotal << endl;
        printGaris(30, '=');
    }

    char pilih;
    cout << endl;
    cout << "kembali ke menu?(y/n)"; cin >> pilih;
    if (pilih == 'n' || pilih == 'N') {
        remove("invoice.txt");
        jumInvo = 0;
        cout << "Invoice dihapus!" << endl;
        system("pause");
    }
}



void pembeliMenu2(){
	system("cls");

    remove("invoice.txt");
    jumInvo = 0;

    int jumBeli, idBeli;
    karMenu2();

    cout << "Masukkan ID yang ingin dibeli : "; cin >> idBeli;
    cout << "Masukkan Jumlah beli          : "; cin >> jumBeli;

    int total = hitung(idBeli, jumBeli);

    if (total > 0) {
		cout << endl;
        cout << "Pembelian berhasil!" << endl;
        cout << "Total Harga : Rp " << total << endl;
        cout << "Silahkan ke menu invoice untuk mencetak" << endl;
    }
	system("pause");
}

void copyString(char tujuan[], char sumber[]) {
    int i = 0;
    while (sumber[i] != '\0') {
        tujuan[i] = sumber[i];
        i++;
    }
    tujuan[i] = '\0';
}

int bandingString(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] < b[i]) return -1;
        if (a[i] > b[i]) return 1;
        i++;
    }

    if (a[i] == '\0' && b[i] == '\0') 
		return 0;
    if (a[i] == '\0') 
		return -1;
    return 1;
}

void partisiNama(int kiri, int kanan) {
    int i = kiri, j = kanan;
    char pivot[30];
    copyString(pivot, roti[(kiri + kanan) / 2].nama); 

    do {
        while (bandingString(roti[i].nama, pivot) < 0) i++;
        while (bandingString(roti[j].nama, pivot) > 0) j--;

        if (i <= j) {
            swap(roti[i], roti[j]);
            i++;
            j--;
        }
    } while (i <= j);

    if (kiri < j) partisiNama(kiri, j);
    if (i < kanan) partisiNama(i, kanan);
}

void binarySearch() {
    int total = hitungData();
    if (total == 0) return;

    partisiNama(0, total - 1);

    char cariNama[30];
    cout << "Masukan Nama Roti: "; cin >> cariNama;

    int awal = 0, akhir = total - 1, mid;
    bool found = false;

    while (awal <= akhir) {
        mid = (awal + akhir) / 2;
        int hasilCek = bandingString(roti[mid].nama, cariNama);

        if (hasilCek == 0) {
            found = true;
            cout << "\nRoti Ditemukan!" << endl;
            cout << "Nama  : " << roti[mid].nama << endl;
            cout << "Harga : " << roti[mid].harga << endl;
            cout << "Stok  : " << roti[mid].stok << endl;
            break;
        } else if (hasilCek < 0) {
            awal = mid + 1;
        } else {
            akhir = mid - 1;
        }
    }

    if (!found) 
		cout << "Data tidak ditemukan." << endl;
    system("pause");
}

bool cekChar(char a[], char b[]) {
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) 
        return false;
        i++;
    }

    return (a[i] == '\0' && b[i] == '\0');
}

void sequentialSearchSentinel() {
    system("cls");

    int total = hitungData();
    char cari[50];

    cout << "Masukan nama roti yang dicari: ";
    cin >> cari;

    roti[total].id = -1;
    int j = 0;

    while (true) {
        if (cekChar(roti[j].nama, cari)) {
            break;
        }
        j++;
    }

    if (j < total) {
        cout << "Roti ditemukan!" << endl;
        cout << "Nama  : " << roti[j].nama << endl;
        cout << "Harga : " << roti[j].harga << endl;
        cout << "Stok  : " << roti[j].stok << endl;
    } else {
        cout << "Roti tidak ditemukan!" << endl;
    }
	system("pause");
}

void pembeliMenu1(){
	char pilih;
    cout << "Pilih Metode Cari" << endl;
    cout << "1. Sequential" << endl;
    cout << "2. Binary" << endl;
    cout << "Pilih : "; cin >> pilih;

    switch (pilih) {
        case '1': 
		sequentialSearchSentinel(); 
		break;
        case '2': 
        binarySearch();     
        break;
        default:
        cout << "1 atau 2, pilih aku atau dia yang engkau suka~~" << endl;
        system("pause");
        return;
    }
}


void pembeliMainMenu(){
	char pilihan;
	do {
		system("cls");
		cout << "Menu Pembeli" << endl;
		printGaris(45, '=');
		cout << "1. Cari Roti" << endl;
		cout << "2. Meuli Roti" << endl;
		cout << "3. Invoice Roti" << endl;
		cout << "4. Kembali" << endl;
		printGaris(45, '-');
		cout << "Pilih : "; cin >> pilihan;

		cin.ignore();

        switch (pilihan) {
            case '1': 
				pembeliMenu1();
            break;
            case '2': 
				pembeliMenu2();    
			break;
            case '3': 
				pembeliMenu3(); 
            break;
            case '4': 
            break;
            default:
                cout << "Pilihan teu valid!" << endl;
			system("pause");
        }
    } while (pilihan != 0);
}


int main(){
	char pilih;
	system("cls");
	
	do {
	printGaris(31,'=');
	cout << "WILUJENG SUMPING TI ROTI ANGET" << endl;
	printGaris(31,'=');
	cout << "1. Masuk sebagai karyawan" << endl;
	cout << "2. Masuk sebagai pembeli" << endl;
	cout << "3. Keluar dari program" << endl;
	printGaris(31,'-');
	cout << "Masukkan menu : "; cin >> pilih;
	switch (pilih){
		case '1':
		karyawanLoginMenu();
		break;
		case '2':
		pembeliMainMenu();
		break;
		case '3':
		cout << "Hatur nuhun parantos ngagunakeun program ieu :D" << endl;
		system("pause");
		exit(1);
		break;
		default:
		system("cls");
		cout << "Pilihan teu valid!" << endl;
		break;
	} 
	} while (pilih != '3');
}
