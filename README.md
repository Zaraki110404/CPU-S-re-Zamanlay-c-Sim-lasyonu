# CPU-Sure-Zamanlayic-Simulasyonu
# CPU Süreç Zamanlayıcı Simülasyonu

## Proje Hakkında

Bu proje, Kırklareli Üniversitesi Yazılım Mühendisliği Bölümü Algoritma ve Programlama dersi kapsamında C programlama dili kullanılarak geliştirilmiştir.

Projenin amacı, tek çekirdekli bir işlemcide farklı CPU zamanlama algoritmalarının çalışma mantığını simüle etmek ve elde edilen sonuçları karşılaştırmaktır.

## Kullanılan Algoritmalar

- **FCFS (First Come First Served):** Süreçleri geliş zamanlarına göre çalıştırır.
- **SJF (Shortest Job First):** Hazır süreçler arasından CPU süresi en kısa olan süreci seçer.
- **Round Robin (RR):** Süreçleri belirli bir zaman dilimi (quantum) içerisinde sırayla çalıştırır.

## Programın Özellikleri

- Kullanıcıdan süreç sayısı, geliş zamanı, CPU süresi ve quantum değeri alınır.
- Üç zamanlama algoritması aynı giriş verileriyle çalıştırılır.
- Süreçlerin bekleme ve dönüş süreleri hesaplanır.
- Ortalama bekleme ve dönüş süreleri hesaplanır.
- Gantt şeması oluşturulur.
- Bağlam değişimi sayıları hesaplanır.
- Algoritmaların sonuçları karşılaştırılır.

## Kullanılan Programlama Teknikleri

- Fonksiyonlar
- Paralel diziler
- Pointer (işaretçi) kullanımı
- Lokal değişkenler
- Değerle ve adres üzerinden veri aktarımı
- Döngüler ve koşullu ifadeler

## Proje Kısıtlamaları

Proje, ödev yönergesine uygun olarak geliştirilmiştir.

- Yalnızca `stdio.h` kütüphanesi kullanılmıştır.
- `struct` kullanılmamıştır.
- `malloc` ve `free` kullanılmamıştır.
- Global değişken kullanılmamıştır.
- Veriler sabit boyutlu paralel dizilerde saklanmıştır.

## Programın Çalıştırılması

1. Kaynak kodu bilgisayarınıza indirin.
2. C dilini destekleyen bir geliştirme ortamında açın.
3. Kodu derleyin ve çalıştırın.
4. İstenen süreç bilgilerini girin.
5. Algoritmaların ürettiği sonuçları inceleyin.

## Projenin Kazanımları

Bu proje sayesinde CPU zamanlama algoritmalarının çalışma mantığı, fonksiyonlar, diziler, pointer kullanımı ve algoritma karşılaştırma yöntemleri uygulamalı olarak öğrenilmiştir.

## Geliştirici

- **Ad Soyad:** Baran Şeren
- **Üniversite:** Kırklareli Üniversitesi
- **Bölüm:** Yazılım Mühendisliği
- **Sınıf:** 1. Sınıf
- **Ders:** Algoritma ve Programlama
- **Akademik Yıl:** 2026–2027
