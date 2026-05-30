# Fama — Türkçe Esinlenilmiş Programlama Dili

## Dönem Projesi — Bölüm 4 (Sebesta)

Bu proje, anahtar kelimeleri Türkçe'den esinlenmiş küçük bir programlama dili için **C** dilinde eksiksiz bir **Sözcüksel Çözümleyici (Lexical Analyser)** ve **Özyinelemeli İniş Ayrıştırıcısı (Recursive-Descent Parser)** uygulamasıdır.

Uygulama, *Robert W. Sebesta – Concepts of Programming Languages* (10. Baskı) ders kitabının Bölüm 4'teki örnekleri (`front.c` sözcüksel çözümleyicisi: `getChar`, `addChar`, `lex` ve `expr()` ayrıştırıcı ailesi) temel alarak oluşturulmuştur.

---

## Proje Yapısı

| Dosya | Amaç |
|-------|------|
| `main.c` | Sürücü program: giriş dosyasını açar ve `program()` çağırır |
| `lexer.h` / `lexer.c` | Sözcüksel çözümleyici (`getChar`, `addChar`, `getNonBlank`, `lex`) |
| `symtab.h` / `symtab.c` | Anahtar kelime ve tanımlayıcı sembol tablosu |
| `parser.h` / `parser.c` | Özyinelemeli iniş ayrıştırıcısı (EBNF-kod eşlemesi) |
| `samples/valid_*.txt` | 4 geçerli örnek program |
| `samples/invalid_syntax.txt` | 1 geçersiz örnek (sözdizimi hatası gösterimi) |
| `README.md` | Bu dosya |
| `REPORT.md` | Tam proje raporu |

---

## Grup Üyeleri

| İsim | Öğrenci No |
|------|------------|
| Yusuf Eren Bozkurt | 220315079 |
| Alper Tekin | 220315042 |
| Uğur Kurt | 220315033 |
| Selim Kara | 220315010 |

---

## Uygulama Dili

**C** (GCC / MinGW ile derlenir)

---

## Dil Özellikleri

- **Türkçe karakter desteği** (UTF-8): tanımlayıcılarda `ç ğ ı ö ş ü Ç Ğ İ Ö Ş Ü`
- **Değişken bildirimi**: `değişken a, b, c;`
- **Atama**: `a = 5;`
- **Aritmetik ifadeler**: `+ - * / ( )`
- **İlişkisel operatörler**: `== != < > <= >=`
- **Koşul yapısı**: `eğer ( … ) { … } değilse { … }`
- **Döngü yapısı**: `döngü ( … ) { … }`
- **Yazdır deyimi**: `yazdır( ifade );`
- **Tamsayı sabitleri**

---

## Derleme

### Windows (MinGW / GCC)

```bash
gcc main.c lexer.c parser.c symtab.c -o compiler.exe
```

### Linux / macOS

```bash
gcc main.c lexer.c parser.c symtab.c -o compiler
```

---

## Çalıştırma

### Geçerli Test Dosyaları

```bash
compiler.exe samples\valid_decl.txt
compiler.exe samples\valid_arith.txt
compiler.exe samples\valid_if.txt
compiler.exe samples\valid_loop.txt
```

### Geçersiz Test Dosyası

```bash
compiler.exe samples\invalid_syntax.txt
```

Program her tanınan token ve lexeme'i yazdırır. Başarılı durumda:

```
=== Ayristirma basariyla tamamlandi. ===
    Sozcuksel veya sozdizimi hatasi bulunamadi.
```

Hata durumunda satır numarası, beklenen token ve bulunan lexeme ile açıklayıcı hata mesajı verir.

---

## Karakter Kodlaması Hakkında Notlar

Sözcüksel çözümleyici kaynak dosyayı **ikili modda** (`"rb"`) işler, böylece UTF-8 bayt dizileri bozulmadan korunur.
- Türkçe harfler 2 baytlık UTF-8 dizileri olarak kodlanır.
- Sözcüksel çözümleyici öncü baytları `0xC3`, `0xC4`, `0xC5` bir harfin başlangıcı olarak tanır ve devamındaki baytı otomatik olarak tüketir.
- Giriş dosyaları **UTF-8** olarak kaydedilmelidir (BOM ile veya BOM'suz; sözcüksel çözümleyici BOM'u otomatik atlar).

---

## Test Dosyaları Özeti

| Dosya | Tür | Açıklama |
|-------|------|----------|
| `samples/valid_decl.txt` | ✅ Geçerli | Değişken bildirimi ve atama |
| `samples/valid_arith.txt` | ✅ Geçerli | Aritmetik ifadeler |
| `samples/valid_if.txt` | ✅ Geçerli | Koşul yapısı (eğer / değilse) |
| `samples/valid_loop.txt` | ✅ Geçerli | Döngü ve yazdır |
| `samples/invalid_syntax.txt` | ❌ Geçersiz | Eksik noktalı virgül hatası |
