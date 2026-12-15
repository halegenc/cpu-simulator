# C CPU Simülatörü

C dilinde sıfırdan geliştirilmiş, 32 register ve 1024 hücreli RAM belleğe sahip basit assembly komut seti simülatörü.

## Mimari Özellikler
* **Register Sayısı:** 32 adet (`$0` - `$31`, `$0` varsayılan sıfır register'ı)
* **RAM Bellek:** 1024 hücre (`[0]` - `[1023]`, dolaylı adresleme `[$1]` destekli)
* **Etiket (Label) Desteği:** Koşullu zıplamalar ve döngüler için satır etiketleme
* **Güvenlik Koruması:** 10.000 adımlık sonsuz döngü koruması ve eksik parametre kontrolü

## Desteklenen Komut Seti

| Komut | Kullanım | Açıklama |
| :--- | :--- | :--- |
| `LOAD` | `LOAD $1 10` / `LOAD $1 [25]` | Hedef register'a sabit sayı, register veya bellek değeri yükler. |
| `STORE` | `STORE $1 [25]` / `STORE $1 [$2]` | Register değerini belirtilen RAM adresine yazar. |
| `ADD` | `ADD $3 $1 $2` | İki değeri toplar ve hedef register'a yazar. |
| `SUB` | `SUB $3 $1 $2` | Birinci değerden ikinciyi çıkarır ve hedef register'a yazar. |
| `XOR` | `XOR $3 $1 $2` | İki değer üzerinde bitsel XOR işlemi yapar. |
| `PRINT` | `PRINT "Metin"` / `PRINT $1` | Ekrana metin veya register/bellek değeri yazdırır. |
| `JMPIF` | `JMPIF $1 ETIKET` | Belirtilen değer `0` ise ilgili etikete zıplar. |

## Derleme ve Çalıştırma

```bash
gcc main.c -o cpu.exe
./cpu.exe ornek.txt
./cpu.exe carpma.txt
./cpu.exe fibonacci.txt
./cpu.exe edge_test.txt