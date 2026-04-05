#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Struktur isi Node 
struct Node {
    int key;            // nilai elemen array
    int lastIndex;      // buat nyimpan indeks terakhir angka tersebut muncul
    struct Node* next;  // Pointer ke node selanjutnya (jika ada tabrakan/collision/dalam bucket yg sama)
};

// Hash Table
#define SIZE 1000 // Ukuran array hash table
struct Wadah {
    struct Node* wadahRak[SIZE]; // Array yang isinya pointer ke Node
};

// hush function buat nentuin angka masuk ke "rak" nomor berapa
int hashFunction(int key) {
    int hash = key % SIZE;       //rumusnya buat batesin angka yg bisa masuk di array
                                 // ex : Kalau key (angkanya) 1005, maka 1005 mod{1000} = 5. ia akan masuk ke rak nomor 5.
    if (hash < 0) hash += SIZE; // Agar angka negatif tetap jadi indeks positif
    return hash;
}

bool checkJarak(int* nums, int numsSize, int k) {
    struct Wadah* ht = malloc(sizeof(struct Wadah));   //membuat hash table
    for (int i = 0; i < SIZE; i++) {
        ht->wadahRak[i] = NULL;                                //untuk mengosongkan semua isi hash table (rak 0 - rak ke 999 adalah NULL/kosong)
    } 

    // PROSES SEARCH (scanning array nums dari depan ke belakang)
    for (int i = 0; i < numsSize; i++) {                     //dari array num1 - num terakhir
        int val = nums[i];                                   //nums yang lagi dipegang akan menjadi val
        int bucketIndex = hashFunction(val);                 /*bucket index adalah RAK-nya dan di akan memanggil hushFunction untuk bekerja apakah value
                                                             atau nums yg lagi dipegang harus masuk ke RAK mana*/
        
        // mencari apakah angka 'val' sudah ada di rak (bucket) tersebut
        struct Node* temp = ht->wadahRak[bucketIndex];
        while (temp != NULL) {                              //Selama raknya nggak kosong, kita cek satu per satu temp yang digantung di sana
            if (temp->key == val) {                         // jika temp/key sama dengan value yg dimasukin
                if (i - temp->lastIndex <= k) {             /* kita akan mengecek jarak. i (posisi sekarang) & lastindex (posisi terakhir)
                                                            Kalau jaraknya <= k = TRUE */
                    return true; 
                }
                // jika jaraknya kejauhan, perbarui indeks terakhirnya
                temp->lastIndex = i;                        // kalau jarak > k = update posisi angka terakhir
                goto next_element;                         // lanjut ke elemen array berikutnya
            }
            temp = temp->next;
        }

        // PROSES INSERT (jika angka belum pernah ada/kejauhan di hash table & akan dibuat node baru)
        struct Node* newNode = malloc(sizeof(struct Node));   //membuat node baru
        newNode->key = val;                                  //isi newNode akan menyimpan data val yang dibaca dari array nums(data yg dimasukin)
        newNode->lastIndex = i;                             /*untuk mencatat di index keberapa angka itu muncul
                                                            ex: misal val lagi di nums[5], maka i adalah 5 -> angka 5 akan disimpan didalam kantong
                                                            bernama LastIndex */
        newNode->next = ht->wadahRak[bucketIndex];          // disambungkan ke antrean (chaining)
        ht->wadahRak[bucketIndex] = newNode;               // node terbaru akan ditaruh di depan (head)

        next_element:; // label untuk lanjut loop
    }

    return false; // Sampai akhir array tidak ada yang cocok
}

int main() {
    int n, k;                                    //n = jumlah angka yang MAU DICEK & k = syarat jarak
    printf("Masukkan jumlah elemen array: ");
    scanf("%d", &n);

    int nums[n];                                //daftar elemen yang akan DIMASUKKAN
    printf("Masukkan elemen array: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &nums[i]);
    }

    printf("Masukkan nilai k: ");
    scanf("%d", &k);

    if (checkJarak(nums, n, k)) {
        printf("true\n");
    } else {
        printf("false\n");
    }

    return 0;
}
