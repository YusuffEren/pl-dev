# Proje Raporu

## Fama — Türkçe Esinlenilmiş Programlama Dili: Sözcüksel ve Sözdizimi Çözümleyicisi

**Ders:** Programlama Dilleri (Bölüm 4 – Sebesta)  
**Ders Kitabı:** Robert W. Sebesta, *Concepts of Programming Languages*, 10. Baskı  
**Uygulama Dili:** C  
**Tarih:** 23 Mayıs 2026

---

## 1. Kapak Sayfası

**Proje Başlığı:** Fama — Türkçe Esinlenilmiş Mini Programlama Dili için Sözcüksel Çözümleyici ve Özyinelemeli İniş Ayrıştırıcısı Tasarımı ve Uygulaması  
**Ders Sorumlusu:** *Atanan öğretim üyesi*  
**Akademik Dönem:** Bahar 2026

---

## 2. Grup Üyeleri

| İsim | Öğrenci No | Görev / Katkı |
|------|------------|---------------|
| Yusuf Eren Bozkurt | 220315079 | Proje lideri, ayrıştırıcı uygulaması, entegrasyon |
| Alper Tekin | 220315042 | Sözcüksel çözümleyici tasarımı, UTF-8 işleme, test |
| Uğur Kurt | 220315033 | Sembol tablosu, gramer tasarımı, örnek programlar |
| Selim Kara | 220315010 | Rapor yazımı, README, durum diyagramları, hata ayıklama |

---

## 3. Giriş

Bu projenin amacı, küçük bir programlama dili tasarlamak ve ön uç derleyici modüllerini (sözcüksel çözümleyici ve sözdizimi çözümleyicisi) Sebesta'nın Bölüm 4'teki ders kitabı örneklerini kesinlikle takip ederek uygulamaktır.

Dil, **Fama** olarak adlandırılmıştır ve Türkçe esinlenilmiş anahtar kelimeler kullanır. Tanımlayıcılarda Türkçe alfabeye özgü karakterleri (`ç`, `ğ`, `ı`, `ö`, `ş`, `ü`) destekler. Proje, biçimsel bir gramerin (EBNF) elle yazılmış bir sözcüksel çözümleyici ile birlikte çalışan özyinelemeli iniş ayrıştırıcısına nasıl dönüştürüldüğünü göstermektedir.

Fama dili kasıtlı olarak küçük tutulmuştur, böylece sözcüksel çözümleyici ve ayrıştırıcı kısa ve eğitici kalır. Her sözdizimsel yapı, bir EBNF kuralına ve ayrıştırıcıdaki bir C fonksiyonuna bire bir karşılık gelir.

---

## 4. Kullanılan Ders Kitabı Kaynak Kodu

### 4.1 Korunan (Değiştirilmeden Kullanılan) Kısımlar

- **Ön uç mimarisi:** `front.c`'nin global değişken stili (paylaşılan `nextToken`, `nextChar`, `charClass`, `lexeme`) korunmuştur; böylece ayrıştırıcı, karmaşık arayüzlere ihtiyaç duymadan `lex()` aracılığıyla bir sonraki token'ı isteyebilir.
- **Temel sözcüksel çözümleyici fonksiyonları:** `getChar()` bir karakter okur ve sınıflandırır; `addChar()` lexeme'e ekler; `getNonBlank()` boşlukları atlar; `lex()` token oluşturmayı yönetir.
- **Temel ayrıştırıcı fonksiyonları:** Ders kitabının sol ilişkilendirmeli operatörler için while döngüsü deyimini kullanan ifade ayrıştırıcısı (`expr`, `term`, `factor`) aynen korunmuştur.
- **Sürücü deseni:** `main()` bir giriş dosyası açar ve ayrıştırmayı başlatır.

### 4.2 Değiştirilen Kısımlar

- **Karakter sınıflandırması:** `getChar()` artık düz `isalpha()` kullanmıyor. ASCII harflerin *yanı sıra* UTF-8 öncü baytlarını (`0xC3`, `0xC4`, `0xC5`) da `LETTER` sınıfı olarak tanır; böylece Türkçe karakterler tanımlayıcıları başlatabilir veya devam ettirebilir.
- **Operatör tanıma:** `lex()`, temel aritmetik operatörlere ek olarak ilişkisel operatörleri de (`==`, `!=`, `<=`, `>=`, `<`, `>`) işleyecek şekilde genişletilmiştir.
- **Token kümesi:** Süslü parantezler, virgüller, noktalı virgüller, ilişkisel operatörler ve beş Türkçe esinlenilmiş anahtar kelime için yeni token'lar eklenmiştir.
- **BOM işleme:** UTF-8 Byte-Order-Mark'ı varsa şeffaf şekilde atlamak için `initLexer()` eklenmiştir.

### 4.3 Eklenen Kısımlar

- **Sembol / arama tablosu** (`symtab.c`): Anahtar kelimeleri tanımlayıcılardan ayırt etmek ve kullanıcı tarafından tanımlanan değişkenleri kaydetmek için.
- **Üst düzey ayrıştırıcı fonksiyonları** (`program`, `decl`, `stmt`, `assign`, `if_stmt`, `loop_stmt`, `print_stmt`, `condition`): EBNF gramer kurallarına doğrudan eşlenen fonksiyonlar.
- **Hata raporlama:** Satır numaraları, beklenen token'lar ve mevcut lexeme'ler ile.
- **Çoklu kaynak dosyaları** (`lexer`, `parser`, `symtab`, `main`): Tek monolitik dosya yerine modülerlik için.
- **Tanımlayıcı kayıt mekanizması:** `addSymbol()` fonksiyonu ile `değişken` bildirimleri sırasında tanımlayıcıları sembol tablosuna kaydeder.
- **Sembol tablosu çıktısı:** `printSymbolTable()` fonksiyonu ayrıştırma sonunda tüm tabloyu görüntüler.

---

## 5. Tasarlanan Dilin Genel Görünümü

**Dil Adı:** Fama

Fama, Türkçe esinlenilmiş anahtar kelimelere sahip, eğitim amaçlı tasarlanmış minimal bir programlama dilidir. Her sözdizimsel yapı bir EBNF kuralına ve C ayrıştırıcısındaki bir fonksiyona bire bir eşlenir.

### Desteklenen Yapılar

| Yapı | Örnek |
|------|-------|
| Değişken Bildirimi | `değişken x, y, z;` |
| Atama | `x = 5;` |
| Aritmetik | `x = (a + b) * 3 / 2;` |
| Koşul | `eğer (x == 5) { … } değilse { … }` |
| Döngü | `döngü (i < 10) { … }` |
| Yazdır | `yazdır(x + 1);` |

### Tanımlayıcı Kuralları

- Bir ASCII harfi veya Türkçe harf ile başlamalıdır.
- Devamında ASCII harfler, Türkçe harfler veya rakamlar (`0-9`) gelebilir.
- Tanımlayıcılar büyük/küçük harfe duyarlıdır.
- Desteklenen Türkçe harfler: `ç`, `ğ`, `ı`, `ö`, `ş`, `ü`, `Ç`, `Ğ`, `İ`, `Ö`, `Ş`, `Ü`

---

## 6. Anahtar Kelimeler ve Token'lar

### Anahtar Kelimeler (Sembol Tablosu)

| Türkçe Anahtar Kelime | İngilizce Karşılık | Token Kodu | Açıklama |
|------------------------|--------------------|------------|----------|
| `değişken` | variable / declare | `DEGISKEN (40)` | Değişken bildirimi |
| `eğer` | if | `EGER (41)` | Koşullu dallanma |
| `değilse` | else | `DEGILSE (42)` | Alternatif dal |
| `döngü` | loop / while | `DONGU (43)` | Döngü yapısı |
| `yazdır` | print | `YAZDIR (44)` | Çıktı deyimi |

### Diğer Token'lar

| Token | Kod | Lexeme(ler) | Açıklama |
|-------|-----|-------------|----------|
| `INT_LIT` | 10 | rakam dizisi | Tamsayı sabiti |
| `IDENT` | 11 | kullanıcı tanımlı | Tanımlayıcı |
| `ASSIGN_OP` | 20 | `=` | Atama operatörü |
| `ADD_OP` | 21 | `+` | Toplama |
| `SUB_OP` | 22 | `-` | Çıkarma |
| `MULT_OP` | 23 | `*` | Çarpma |
| `DIV_OP` | 24 | `/` | Bölme |
| `LEFT_PAREN` | 25 | `(` | Sol parantez |
| `RIGHT_PAREN` | 26 | `)` | Sağ parantez |
| `LEFT_BRACE` | 27 | `{` | Sol süslü parantez |
| `RIGHT_BRACE` | 28 | `}` | Sağ süslü parantez |
| `SEMICOLON` | 29 | `;` | Noktalı virgül |
| `COMMA` | 30 | `,` | Virgül |
| `EQ_OP` | 31 | `==` | Eşitlik |
| `NE_OP` | 32 | `!=` | Eşit değil |
| `LT_OP` | 33 | `<` | Küçüktür |
| `GT_OP` | 34 | `>` | Büyüktür |
| `LE_OP` | 35 | `<=` | Küçük eşit |
| `GE_OP` | 36 | `>=` | Büyük eşit |
| `EOF_TOKEN` | 98 | dosya sonu | Dosya sonu işareti |

### Anahtar Kelimelerin Tanımlayıcılardan Ayırt Edilmesi

Sözcüksel çözümleyici bir tanımlayıcıyı tamamen okuduğunda, `lookup(lexeme)` fonksiyonunu çağırır. Bu fonksiyon statik anahtar kelime tablosunda arama yapar:
- **Bulursa:** İlgili anahtar kelime token kodu (ör. `DEGISKEN`) `nextToken`'a atanır.
- **Bulamazsa:** Token `IDENT` olarak sınıflandırılır.

Bu mekanizma, kullanıcının bir anahtar kelimeyi değişken adı olarak kullanmasını engeller.

### Geçerli ve Geçersiz Tanımlayıcı Örnekleri

| Giriş | Geçerli mi? | Açıklama |
|-------|-------------|----------|
| `sayı` | ✅ Evet | Türkçe harf içerir |
| `sonuç` | ✅ Evet | Türkçe 'ç' ile biter |
| `x1` | ✅ Evet | Harf + rakam |
| `değişken` | ❌ Anahtar kelime | Tanımlayıcı olarak kullanılamaz |
| `123abc` | ❌ Hayır | Rakamla başlıyor |
| `a b` | ❌ Hayır | Boşluk içeriyor |

---

## 7. BNF / EBNF Gramer

Fama dilinin biçimsel grameri aşağıda EBNF notasyonunda sunulmuştur. Her kural, ayrıştırıcıdaki bir C fonksiyonuna doğrudan eşlenir.

```ebnf
<program>          ::= { <bildirim> | <deyim> }

<bildirim>         ::= 'değişken' <tanımlayıcı> { ',' <tanımlayıcı> } ';'

<deyim>            ::= <atama>
                     |  <koşul_deyimi>
                     |  <döngü_deyimi>
                     |  <yazdır_deyimi>

<atama>            ::= <tanımlayıcı> '=' <ifade> ';'

<ifade>            ::= <terim> { ('+' | '-') <terim> }

<terim>            ::= <çarpan> { ('*' | '/') <çarpan> }

<çarpan>           ::= <tanımlayıcı>
                     |  <tamsayı_sabiti>
                     |  '(' <ifade> ')'

<koşul_deyimi>     ::= 'eğer' '(' <koşul> ')' '{' { <deyim> } '}'
                        [ 'değilse' '{' { <deyim> } '}' ]

<döngü_deyimi>     ::= 'döngü' '(' <koşul> ')' '{' { <deyim> } '}'

<yazdır_deyimi>    ::= 'yazdır' '(' <ifade> ')' ';'

<koşul>            ::= <ifade> <ilişkisel_op> <ifade>

<ilişkisel_op>     ::= '==' | '!=' | '<' | '>' | '<=' | '>='

<tanımlayıcı>      ::= <harf> { <harf> | <rakam> }

<tamsayı_sabiti>   ::= <rakam> { <rakam> }

<harf>             ::= 'a'..'z' | 'A'..'Z' | 'ç' | 'ğ' | 'ı' | 'ö' | 'ş' | 'ü'
                     | 'Ç' | 'Ğ' | 'İ' | 'Ö' | 'Ş' | 'Ü'

<rakam>            ::= '0'..'9'
```

### Gramer Özellikleri

- **LL(1):** Her kural benzersiz bir terminal veya ayırt edilebilir bir ilk küme (first set) ile başlar, bu da özyinelemeli iniş ayrıştırmasını mümkün kılar.
- **Sol ilişkilendirme:** İfadelerdeki aritmetik operatörler, ders kitabındaki while döngüsü deyimi ile sol ilişkilendirmeli olarak işlenir.
- **Operatör önceliği:** `*` ve `/` operatörleri `+` ve `-`'den daha yüksek önceliğe sahiptir (terim ve ifade ayrımı ile sağlanır).

---

## 8. Sözcüksel Çözümleyici Tasarımı

### 8.1 Yapı

Sözcüksel çözümleyici, ders kitabındaki gibi dört birlikte çalışan fonksiyondan oluşur:

1. **`getChar()`** – Sonraki baytı okur ve `LETTER`, `DIGIT`, `SPACE`, `UNKNOWN` veya `EOF_CLASS` olarak sınıflandırır.
2. **`addChar()`** – Mevcut baytı global `lexeme` tamponuna ekler.
3. **`getNonBlank()`** – `SPACE` karakterleri üzerinde döner, yeni satır (`\n`) geçildiğinde `lineno`'yu artırır.
4. **`lex()`** – Ana giriş noktası. `charClass`'a göre dağıtım yapar, lexeme'i oluşturur ve bir token kodu döndürür.

### 8.2 UTF-8 / Türkçe Karakter İşleme

Türkçe harfler UTF-8'de öncü baytı `0xC3`, `0xC4` veya `0xC5` olan iki baytlık dizilerdir. `getChar()`'da bu öncü baytlar `LETTER` olarak sınıflandırılır. `lex()` içinde böyle bir öncü bayt lexeme'e eklendikten sonra, devam baytının aynı tanımlayıcı karakterinin parçası olarak tüketilmesi için hemen ikinci bir `getChar()` / `addChar()` çifti çalıştırılır. Döngü koşulu daha sonra bir sonraki baytı her zamanki gibi inceler.

Aşağıdaki Türkçe harfler ve UTF-8 kodlamaları desteklenir:

| Harf | UTF-8 Baytları | Öncü Bayt |
|------|----------------|-----------|
| ç | `0xC3 0xA7` | `0xC3` |
| ğ | `0xC4 0x9F` | `0xC4` |
| ı | `0xC4 0xB1` | `0xC4` |
| ö | `0xC3 0xB6` | `0xC3` |
| ş | `0xC5 0x9F` | `0xC5` |
| ü | `0xC3 0xBC` | `0xC3` |
| Ç | `0xC3 0x87` | `0xC3` |
| Ğ | `0xC4 0x9E` | `0xC4` |
| İ | `0xC4 0xB0` | `0xC4` |
| Ö | `0xC3 0x96` | `0xC3` |
| Ş | `0xC5 0x9E` | `0xC5` |
| Ü | `0xC3 0x9C` | `0xC3` |

### 8.3 Anahtar Kelime Çözümleme

Bir tanımlayıcı tamamen okunduktan sonra `lookup(lexeme)` çağrılır. Dize statik anahtar kelime tablosunda varsa ilgili anahtar kelime token'ı (ör. `DEGISKEN`) döndürülür; aksi takdirde genel `IDENT` token'ı kullanılır.

### 8.4 Çok Karakterli Operatörler

`lookupOp()` fonksiyonu tek ve çok karakterli operatörleri ayırt eder:
- `=` karakteri okunduğunda, sonraki karakter `=` ise `EQ_OP (==)` olur; değilse `ASSIGN_OP (=)` olarak kalır.
- `!` karakteri okunduğunda, sonraki `=` kontrol edilir: varsa `NE_OP (!=)`, yoksa `UNKNOWN`.
- `<` ve `>` benzer şekilde `<=`, `>=` kontrolü yapar.

### 8.5 BOM (Byte Order Mark) İşleme

`initLexer()` fonksiyonu dosyanın başında UTF-8 BOM (`EF BB BF`) olup olmadığını kontrol eder. Varsa bu 3 baytı tüketir, yoksa okunan baytları `ungetc` ile geri koyar.

---

## 9. Sözdizimi Çözümleyicisi Tasarımı

### 9.1 Strateji

Gramer LL(1) olduğu için **özyinelemeli iniş ayrıştırıcısı** seçilmiştir: her kural benzersiz bir terminal veya ayırt edilebilir bir ilk küme ile başlar. Her non-terminal bir C fonksiyonuna dönüşür.

### 9.2 Ayrıştırma Fonksiyonları

| EBNF Non-Terminal | C Fonksiyonu | Amaç |
|-------------------|-------------|------|
| `<program>` | `program()` | Giriş noktası; EOF'a kadar üst düzey döngüyü yürütür. |
| `<bildirim>` | `decl()` | Değişken bildirimlerini ayrıştırır; tanımlayıcıları sembol tablosuna kaydeder. |
| `<deyim>` | `stmt()` | Atama, koşul, döngü veya yazdır deyimine dağıtım yapar. |
| `<atama>` | `assign()` | `tanımlayıcı = ifade ;` yapısını ayrıştırır. |
| `<ifade>` | `expr()` | Sol ilişkilendirmeli `+` / `-` zinciri. |
| `<terim>` | `term()` | Sol ilişkilendirmeli `*` / `/` zinciri. |
| `<çarpan>` | `factor()` | Tanımlayıcıları, sabitleri veya parantezli ifadeleri ayrıştırır. |
| `<koşul_deyimi>` | `if_stmt()` | İsteğe bağlı değilse bloğuyla koşullu yapıyı ayrıştırır. |
| `<döngü_deyimi>` | `loop_stmt()` | While tarzı döngüyü ayrıştırır. |
| `<yazdır_deyimi>` | `print_stmt()` | Yazdır deyimini ayrıştırır. |
| `<koşul>` | `condition()` | `ifade ilişkisel_op ifade` yapısını ayrıştırır. |

### 9.3 `match()` Yardımcı Fonksiyonu

`match(expected)` fonksiyonu `nextToken`'ı beklenen token ile karşılaştırır. Eşleşirse ilerlemek için `lex()` çağırır; eşleşmezse açıklayıcı bir hata yazdırır ve programı sonlandırır.

```c
static void match(int expected) {
    if (nextToken == expected) {
        lex();
    } else {
        printf("\n>>> SOZDIZIMI HATASI satir %d <<<\n", lineno);
        printf("    Beklenen: %s\n", tokenToString(expected));
        printf("    Bulunan:  '%s' (%s)\n", lexeme, tokenToString(nextToken));
        exit(1);
    }
}
```

### 9.4 Hata Raporlama

Hata mesajları şunları içerir:
- **Satır numarası** (`lineno` ile izlenir).
- **Beklenen ve bulunan** token adları.
- **Sorunlu lexeme.**

Örnek çıktı:
```
>>> SOZDIZIMI HATASI (Syntax Error) satir 3 <<<
    Beklenen: SEMICOLON
    Bulunan:  'eğer' (EGER(eğer))
```

### 9.5 Ayrıştırıcı Akışı

Ayrıştırma süreci şu adımları izler:

1. `program()` çağrılır, `getChar()` ve `lex()` ile ilk token yüklenir.
2. Üst düzey döngüde `nextToken` kontrol edilir:
   - `DEGISKEN` ise → `decl()` çağrılır
   - Diğer durumlarda → `stmt()` çağrılır
3. `stmt()` mevcut token'a göre uygun alt fonksiyonu seçer.
4. Her fonksiyon `match()` ile terminal sembollerini doğrular ve `lex()` ile ilerler.
5. EOF'a ulaşıldığında başarı mesajı ve sembol tablosu yazdırılır.

---

## 10. Durum Diyagramları

### 10.1 Tanımlayıcı Tanıma (Identifier Recognition)

```
                    [a-zA-Z] veya
                    Türkçe öncü bayt
     ┌──────────────────────────────┐
     │                              ▼
  ┌──────┐   [a-zA-Z] veya    ┌─────────────┐
  │Başla │   Türkçe öncü bayt │   Durum 1    │
  │(S0)  │ ─────────────────► │ (Kabul edici)│
  └──────┘                    └─────────────┘
                                    │  ▲
                                    │  │ [a-zA-Z0-9] veya
                                    │  │ Türkçe öncü bayt
                                    └──┘
                                    │
                                    │ [diğer]
                                    ▼
                              ┌─────────────┐
                              │ Token Dönüş │
                              │ IDENT veya  │
                              │ ANAHTAR KEL.│
                              └─────────────┘
```

**Açıklama:** Başlangıç durumunda (S0) bir harf veya Türkçe öncü bayt okunursa Durum 1'e geçilir. Durum 1'de harf, rakam veya Türkçe öncü bayt geldikçe aynı durumda kalınır. Farklı bir karakter geldiğinde tanımlayıcı tamamlanır ve `lookup()` ile anahtar kelime kontrolü yapılır.

### 10.2 Tamsayı Sabiti Tanıma (Integer Literal Recognition)

```
                    [0-9]
     ┌──────────────────────────────┐
     │                              ▼
  ┌──────┐       [0-9]        ┌─────────────┐
  │Başla │ ──────────────────►│   Durum 1    │
  │(S0)  │                    │ (Kabul edici)│
  └──────┘                    └─────────────┘
                                    │  ▲
                                    │  │ [0-9]
                                    └──┘
                                    │
                                    │ [diğer]
                                    ▼
                              ┌─────────────┐
                              │ Token Dönüş │
                              │   INT_LIT   │
                              └─────────────┘
```

**Açıklama:** Bir rakam okunduğunda Durum 1'e geçilir. Ardışık rakamlar gelmeye devam ettiği sürece aynı durumda kalınır. Rakam olmayan bir karakter geldiğinde tamsayı sabiti tamamlanır.

### 10.3 Koşul Yapısı Ayrıştırma (`eğer` / `değilse`)

```
  ┌──────┐  'eğer'   ┌────────┐  '('    ┌────────┐  koşul   ┌────────┐
  │Başla │──────────►│Durum 1 │────────►│Durum 2 │─────────►│Durum 3 │
  └──────┘           └────────┘         └────────┘          └────────┘
                                                                │
                                                           ')'  │
                                                                ▼
                     ┌────────┐  '}'    ┌────────┐  deyim*  ┌────────┐
                     │Durum 6 │◄────────│Durum 5 │◄─────────│Durum 4 │
                     │(Kabul) │         └────────┘     '{'  └────────┘
                     └────────┘
                         │
                         │ 'değilse' (isteğe bağlı)
                         ▼
                     ┌────────┐  '{'    ┌────────┐  deyim*  ┌────────┐
                     │Durum 7 │────────►│Durum 8 │─────────►│Durum 9 │
                     └────────┘         └────────┘     '}'  │(Kabul) │
                                                            └────────┘
```

**Açıklama:** `eğer` anahtar kelimesi okunur, ardından parantez içinde koşul ifadesi ayrıştırılır. Süslü parantezler arasındaki deyim(ler) işlenir. İsteğe bağlı olarak `değilse` bloğu da ayrıştırılabilir.

### 10.4 Döngü Yapısı Ayrıştırma (`döngü`)

```
  ┌──────┐ 'döngü'  ┌────────┐  '('    ┌────────┐  koşul   ┌────────┐
  │Başla │──────────►│Durum 1 │────────►│Durum 2 │─────────►│Durum 3 │
  └──────┘           └────────┘         └────────┘          └────────┘
                                                                │
                                                           ')'  │
                                                                ▼
                     ┌────────┐  '}'    ┌────────┐  deyim*  ┌────────┐
                     │Durum 6 │◄────────│Durum 5 │◄─────────│Durum 4 │
                     │(Kabul) │         └────────┘     '{'  └────────┘
                     └────────┘
```

**Açıklama:** `döngü` anahtar kelimesi okunur, ardından parantez içinde koşul ifadesi ayrıştırılır. Süslü parantezler arasındaki deyim(ler) döngü gövdesi olarak işlenir.

### 10.5 Atama Operatörü ve Eşitlik Operatörü Ayrımı

```
  ┌──────┐   '='    ┌────────┐   '='   ┌────────┐
  │Başla │─────────►│Durum 1 │────────►│Durum 2 │
  └──────┘          └────────┘         │EQ_OP   │
                         │             │(Kabul) │
                         │ [diğer]     └────────┘
                         ▼
                    ┌──────────┐
                    │ASSIGN_OP │
                    │(Kabul)   │
                    └──────────┘
```

**Açıklama:** İlk `=` okunduğunda Durum 1'e geçilir. Sonraki karakter de `=` ise eşitlik operatörü (`==`, EQ_OP) olur; değilse atama operatörü (`=`, ASSIGN_OP) olarak kabul edilir.

---

## 11. Sembol Tablosu / Arama Tablosu

### 11.1 Tasarım

Sembol tablosu iki bölümden oluşur:

1. **Anahtar Kelime Bölümü (Statik):** Derleme zamanında (derleyicinin kendisi derlenirken) beş anahtar kelime ile doldurulur. Bu bölüm hiçbir zaman değişmez.
2. **Tanımlayıcı Bölümü (Dinamik):** Çalışma zamanında, `değişken` bildirimleri sırasında ayrıştırıcı tarafından doldurulur.

### 11.2 Veri Yapısı

```c
typedef struct {
    char *name;   /* anahtar kelime veya tanımlayıcı metni */
    int  token;   /* ilişkili token kodu */
} Symbol;
```

- **Anahtar kelimeler:** `static Symbol keywords[]` dizisinde saklanır (5 eleman).
- **Tanımlayıcılar:** `static Symbol identifiers[256]` dizisinde saklanır (maksimum 256 tanımlayıcı).

### 11.3 Tabloya Ne Zaman Girdi Eklenir?

| Olay | Ekleme Zamanı | Fonksiyon |
|------|---------------|-----------|
| Anahtar kelimeler | Program başlatılırken (derleme zamanı) | Statik başlatma |
| Tanımlayıcılar | `değişken` bildirimi ayrıştırılırken | `addSymbol()` via `decl()` |

### 11.4 Arama Algoritması

- **Anahtar kelime araması:** `lookup()` fonksiyonu doğrusal arama (`O(n)`, `n = 5`) yapar. Tablo küçük ve sabit olduğu için bu yeterlidir.
- **Tanımlayıcı ekleme:** `addSymbol()` fonksiyonu önce mevcut tanımlayıcılar arasında aynı isim var mı kontrol eder (tekrar eklemeyi önler), sonra yeni girdiyi ekler.

### 11.5 Anahtar Kelimelerin Tanımlayıcılardan Ayrılması

`lex()` bir tanımlayıcıyı tamamen okuduğunda:

```c
int kw = lookup(lexeme);
if (kw != -1)
    nextToken = kw;       /* Anahtar kelime token kodu */
else
    nextToken = IDENT;    /* Genel tanımlayıcı */
```

Bu sayede `değişken`, `eğer` gibi anahtar kelimeler asla kullanıcı tanımlı değişken olarak kullanılamaz.

### 11.6 Tabloda Saklanan Bilgiler

| Alan | Açıklama |
|------|----------|
| `name` | Anahtar kelime veya tanımlayıcının metin gösterimi (UTF-8) |
| `token` | İlişkili token kodu (ör. `DEGISKEN = 40`, `IDENT = 11`) |

### 11.7 Örnek Sembol Tablosu Çıktısı

Aşağıdaki tablo, `valid_decl.txt` dosyası ayrıştırıldıktan sonra elde edilen sembol tablosu çıktısıdır:

```
========================================
         SEMBOL TABLOSU (Symbol Table)
========================================
  Isim                  Token Kodu    Tur
  ----                  ----------    ---
  değişken            DEGISKEN(değişken)  Anahtar Kelime
  eğer                 EGER(eğer)   Anahtar Kelime
  değilse              DEGILSE(değilse)  Anahtar Kelime
  döngü               DONGU(döngü)  Anahtar Kelime
  yazdır               YAZDIR(yazdır)  Anahtar Kelime
  sayı                 IDENT         Tanimlayici
  toplam                IDENT         Tanimlayici
========================================
  Toplam: 5 anahtar kelime, 2 tanimlayici
========================================
```

---

## 12. Örnek Programlar

### 12.1 Geçerli Örnek 1 — Bildirimler ve Atamalar (`valid_decl.txt`)

```
değişken sayı, toplam;
sayı = 5;
toplam = 10;
toplam = toplam + sayı;
```

**Amaç:** Türkçe anahtar kelime (`değişken`) ile değişken bildirimi, Türkçe karakter içeren tanımlayıcılar (`sayı`), basit atamalar ve toplama işlemini gösterir.

### 12.2 Geçerli Örnek 2 — Aritmetik İfadeler (`valid_arith.txt`)

```
değişken a, b, sonuç;
a = 10;
b = 20;
sonuç = (a + b) * 3;
sonuç = sonuç / 2;
```

**Amaç:** Dört aritmetik operatörü (`+`, `-`, `*`, `/`) ve parantezli alt ifadeleri gösterir. `sonuç` tanımlayıcısı Türkçe `ç` karakterini içerir.

### 12.3 Geçerli Örnek 3 — Koşul Yapısı (`valid_if.txt`)

```
değişken x;
x = 5;
eğer (x == 5) {
    x = x + 1;
}
değilse {
    x = x - 1;
}
```

**Amaç:** `eğer … değilse` koşullu dallanma yapısını ilişkisel operatör (`==`) ile birlikte gösterir.

### 12.4 Geçerli Örnek 4 — Döngü (`valid_loop.txt`)

```
değişken i, sonuç;
i = 1;
sonuç = 0;
döngü (i < 10) {
    sonuç = sonuç + i;
    i = i + 1;
}
yazdır(sonuç);
```

**Amaç:** `döngü` döngü yapısını, tekrarlı toplama ve değişken artırmayı gösterir. Ayrıca `yazdır` deyimini de sergiler.

### 12.5 Geçersiz Örnek — Sözdizimi Hatası (`invalid_syntax.txt`)

```
değişken x;
x = 10
eğer (x == 10) {
    x = x + 1;
}
```

**Beklenen Hata:** `x = 10` satırından sonra noktalı virgül eksik. Ayrıştırıcı `SEMICOLON` beklerken `EGER(eğer)` buluyor ve 3. satırda hata bildiriyor.

---

## 13. Test Sonuçları

### 13.1 Derleme

```bash
gcc main.c lexer.c parser.c symtab.c -o compiler.exe
```

Sonuç: **Sıfır uyarı, sıfır hata** ile başarıyla derlendi.

### 13.2 Geçerli Test 1 — Bildirimler ve Atamalar (`valid_decl.txt`)

```
$ compiler.exe samples\valid_decl.txt

Token: DEGISKEN(değişken)  Lexeme: değişken
Token: IDENT         Lexeme: sayı
Token: COMMA         Lexeme: ,
Token: IDENT         Lexeme: toplam
Token: SEMICOLON     Lexeme: ;
Token: IDENT         Lexeme: sayı
Token: ASSIGN_OP     Lexeme: =
Token: INT_LIT       Lexeme: 5
Token: SEMICOLON     Lexeme: ;
Token: IDENT         Lexeme: toplam
Token: ASSIGN_OP     Lexeme: =
Token: INT_LIT       Lexeme: 10
Token: SEMICOLON     Lexeme: ;
Token: IDENT         Lexeme: toplam
Token: ASSIGN_OP     Lexeme: =
Token: IDENT         Lexeme: toplam
Token: ADD_OP        Lexeme: +
Token: IDENT         Lexeme: sayı
Token: SEMICOLON     Lexeme: ;
Token: EOF           Lexeme: EOF

=== Ayristirma basariyla tamamlandi. ===
    Sozcuksel veya sozdizimi hatasi bulunamadi.

========================================
         SEMBOL TABLOSU (Symbol Table)
========================================
  Isim                  Token Kodu    Tur
  ----                  ----------    ---
  değişken            DEGISKEN(değişken)  Anahtar Kelime
  eğer                 EGER(eğer)   Anahtar Kelime
  değilse              DEGILSE(değilse)  Anahtar Kelime
  döngü               DONGU(döngü)  Anahtar Kelime
  yazdır               YAZDIR(yazdır)  Anahtar Kelime
  sayı                 IDENT         Tanimlayici
  toplam                IDENT         Tanimlayici
========================================
  Toplam: 5 anahtar kelime, 2 tanimlayici
========================================
```

**Sonuç:** ✅ Başarılı. `değişken` anahtar kelimesi doğru tanınıyor. Türkçe karakter içeren `sayı` tanımlayıcısı doğru işleniyor. Sembol tablosu 2 tanımlayıcı kaydetti.

### 13.3 Geçerli Test 2 — Aritmetik İfadeler (`valid_arith.txt`)

```
$ compiler.exe samples\valid_arith.txt

Token: DEGISKEN(değişken)  Lexeme: değişken
Token: IDENT         Lexeme: a
Token: COMMA         Lexeme: ,
Token: IDENT         Lexeme: b
Token: COMMA         Lexeme: ,
Token: IDENT         Lexeme: sonuç
Token: SEMICOLON     Lexeme: ;
Token: IDENT         Lexeme: a
Token: ASSIGN_OP     Lexeme: =
Token: INT_LIT       Lexeme: 10
Token: SEMICOLON     Lexeme: ;
Token: IDENT         Lexeme: b
Token: ASSIGN_OP     Lexeme: =
Token: INT_LIT       Lexeme: 20
Token: SEMICOLON     Lexeme: ;
Token: IDENT         Lexeme: sonuç
Token: ASSIGN_OP     Lexeme: =
Token: LEFT_PAREN    Lexeme: (
Token: IDENT         Lexeme: a
Token: ADD_OP        Lexeme: +
Token: IDENT         Lexeme: b
Token: RIGHT_PAREN   Lexeme: )
Token: MULT_OP       Lexeme: *
Token: INT_LIT       Lexeme: 3
Token: SEMICOLON     Lexeme: ;
Token: IDENT         Lexeme: sonuç
Token: ASSIGN_OP     Lexeme: =
Token: IDENT         Lexeme: sonuç
Token: DIV_OP        Lexeme: /
Token: INT_LIT       Lexeme: 2
Token: SEMICOLON     Lexeme: ;
Token: EOF           Lexeme: EOF

=== Ayristirma basariyla tamamlandi. ===
    Sozcuksel veya sozdizimi hatasi bulunamadi.

========================================
         SEMBOL TABLOSU (Symbol Table)
========================================
  Isim                  Token Kodu    Tur
  ----                  ----------    ---
  değişken            DEGISKEN(değişken)  Anahtar Kelime
  eğer                 EGER(eğer)   Anahtar Kelime
  değilse              DEGILSE(değilse)  Anahtar Kelime
  döngü               DONGU(döngü)  Anahtar Kelime
  yazdır               YAZDIR(yazdır)  Anahtar Kelime
  a                     IDENT         Tanimlayici
  b                     IDENT         Tanimlayici
  sonuç                IDENT         Tanimlayici
========================================
  Toplam: 5 anahtar kelime, 3 tanimlayici
========================================
```

**Sonuç:** ✅ Başarılı. Tüm token'lar doğru tanındı. `(a + b) * 3` ifadesindeki parantezli alt ifade özyinelemeli `factor` → `term` → `expr` çağrılarıyla ayrıştırıldı. `sonuç` tanımlayıcısındaki Türkçe `ç` karakteri doğru işlendi.

### 13.4 Geçerli Test 3 — Koşul Yapısı (`valid_if.txt`)

```
$ compiler.exe samples\valid_if.txt

Token: DEGISKEN(değişken)  Lexeme: değişken
Token: IDENT         Lexeme: x
Token: SEMICOLON     Lexeme: ;
Token: IDENT         Lexeme: x
Token: ASSIGN_OP     Lexeme: =
Token: INT_LIT       Lexeme: 5
Token: SEMICOLON     Lexeme: ;
Token: EGER(eğer)   Lexeme: eğer
Token: LEFT_PAREN    Lexeme: (
Token: IDENT         Lexeme: x
Token: EQ_OP         Lexeme: ==
Token: INT_LIT       Lexeme: 5
Token: RIGHT_PAREN   Lexeme: )
Token: LEFT_BRACE    Lexeme: {
Token: IDENT         Lexeme: x
Token: ASSIGN_OP     Lexeme: =
Token: IDENT         Lexeme: x
Token: ADD_OP        Lexeme: +
Token: INT_LIT       Lexeme: 1
Token: SEMICOLON     Lexeme: ;
Token: RIGHT_BRACE   Lexeme: }
Token: DEGILSE(değilse)  Lexeme: değilse
Token: LEFT_BRACE    Lexeme: {
Token: IDENT         Lexeme: x
Token: ASSIGN_OP     Lexeme: =
Token: IDENT         Lexeme: x
Token: SUB_OP        Lexeme: -
Token: INT_LIT       Lexeme: 1
Token: SEMICOLON     Lexeme: ;
Token: RIGHT_BRACE   Lexeme: }
Token: EOF           Lexeme: EOF

=== Ayristirma basariyla tamamlandi. ===
    Sozcuksel veya sozdizimi hatasi bulunamadi.

========================================
         SEMBOL TABLOSU (Symbol Table)
========================================
  Isim                  Token Kodu    Tur
  ----                  ----------    ---
  değişken            DEGISKEN(değişken)  Anahtar Kelime
  eğer                 EGER(eğer)   Anahtar Kelime
  değilse              DEGILSE(değilse)  Anahtar Kelime
  döngü               DONGU(döngü)  Anahtar Kelime
  yazdır               YAZDIR(yazdır)  Anahtar Kelime
  x                     IDENT         Tanimlayici
========================================
  Toplam: 5 anahtar kelime, 1 tanimlayici
========================================
```

**Sonuç:** ✅ Başarılı. `eğer` anahtar kelimesi `if_stmt()` fonksiyonunu tetikledi. Ayrıştırıcı doğru şekilde `{ … }` bloğuna girdi, iç atamayı ayrıştırdı, kapanış süslü parantezini eşledi, ardından isteğe bağlı `değilse` bloğunu algılayıp ayrıştırdı.

### 13.5 Geçerli Test 4 — Döngü (`valid_loop.txt`)

```
$ compiler.exe samples\valid_loop.txt

Token: DEGISKEN(değişken)  Lexeme: değişken
Token: IDENT         Lexeme: i
Token: COMMA         Lexeme: ,
Token: IDENT         Lexeme: sonuç
Token: SEMICOLON     Lexeme: ;
Token: IDENT         Lexeme: i
Token: ASSIGN_OP     Lexeme: =
Token: INT_LIT       Lexeme: 1
Token: SEMICOLON     Lexeme: ;
Token: IDENT         Lexeme: sonuç
Token: ASSIGN_OP     Lexeme: =
Token: INT_LIT       Lexeme: 0
Token: SEMICOLON     Lexeme: ;
Token: DONGU(döngü)  Lexeme: döngü
Token: LEFT_PAREN    Lexeme: (
Token: IDENT         Lexeme: i
Token: LT_OP         Lexeme: <
Token: INT_LIT       Lexeme: 10
Token: RIGHT_PAREN   Lexeme: )
Token: LEFT_BRACE    Lexeme: {
Token: IDENT         Lexeme: sonuç
Token: ASSIGN_OP     Lexeme: =
Token: IDENT         Lexeme: sonuç
Token: ADD_OP        Lexeme: +
Token: IDENT         Lexeme: i
Token: SEMICOLON     Lexeme: ;
Token: IDENT         Lexeme: i
Token: ASSIGN_OP     Lexeme: =
Token: IDENT         Lexeme: i
Token: ADD_OP        Lexeme: +
Token: INT_LIT       Lexeme: 1
Token: SEMICOLON     Lexeme: ;
Token: RIGHT_BRACE   Lexeme: }
Token: YAZDIR(yazdır)  Lexeme: yazdır
Token: LEFT_PAREN    Lexeme: (
Token: IDENT         Lexeme: sonuç
Token: RIGHT_PAREN   Lexeme: )
Token: SEMICOLON     Lexeme: ;
Token: EOF           Lexeme: EOF

=== Ayristirma basariyla tamamlandi. ===
    Sozcuksel veya sozdizimi hatasi bulunamadi.

========================================
         SEMBOL TABLOSU (Symbol Table)
========================================
  Isim                  Token Kodu    Tur
  ----                  ----------    ---
  değişken            DEGISKEN(değişken)  Anahtar Kelime
  eğer                 EGER(eğer)   Anahtar Kelime
  değilse              DEGILSE(değilse)  Anahtar Kelime
  döngü               DONGU(döngü)  Anahtar Kelime
  yazdır               YAZDIR(yazdır)  Anahtar Kelime
  i                     IDENT         Tanimlayici
  sonuç                IDENT         Tanimlayici
========================================
  Toplam: 5 anahtar kelime, 2 tanimlayici
========================================
```

**Sonuç:** ✅ Başarılı. `döngü` anahtar kelimesi `loop_stmt()` fonksiyonunu tetikledi. `(i < 10)` koşulu `condition()` tarafından ayrıştırıldı: ilişkisel operatör (`<`) ve her iki alt ifade doğru tüketildi. `yazdır(sonuç);` deyimi de başarıyla işlendi.

### 13.6 Geçersiz Test — Sözdizimi Hatası (`invalid_syntax.txt`)

```
$ compiler.exe samples\invalid_syntax.txt

Token: DEGISKEN(değişken)  Lexeme: değişken
Token: IDENT         Lexeme: x
Token: SEMICOLON     Lexeme: ;
Token: IDENT         Lexeme: x
Token: ASSIGN_OP     Lexeme: =
Token: INT_LIT       Lexeme: 10
Token: EGER(eğer)   Lexeme: eğer

>>> SOZDIZIMI HATASI (Syntax Error) satir 3 <<<
    Beklenen: SEMICOLON
    Bulunan:  'eğer' (EGER(eğer))
```

**Sonuç:** ❌ Hata doğru tespit edildi. Ayrıştırıcı tam olarak noktalı virgülün eksik olduğu yerde durdu (2. satırdaki `x = 10` sonrası) ve 3. satırda beklenen token ile bulunan token'ı açık bir şekilde raporladı.

### 13.7 Test Özet Tablosu

| Test Dosyası | Sonuç | Açıklama |
|-------------|-------|----------|
| `valid_decl.txt` | ✅ Başarılı | Bildirim ve atama doğru ayrıştırıldı |
| `valid_arith.txt` | ✅ Başarılı | Aritmetik ifadeler doğru ayrıştırıldı |
| `valid_if.txt` | ✅ Başarılı | Koşul yapısı doğru ayrıştırıldı |
| `valid_loop.txt` | ✅ Başarılı | Döngü ve yazdır doğru ayrıştırıldı |
| `invalid_syntax.txt` | ❌ Hata Tespit Edildi | Eksik noktalı virgül doğru raporlandı |

---

## 14. Sonuç

Bu proje, küçük bir derleyicinin tüm ön uç sürecini başarıyla göstermiştir: **kaynak metin → token'lar → sözdizimi ağacı doğrulaması**. Uygulama, Sebesta'nın ders kitabı örneklerini (`front.c` sözcüksel çözümleyicisi ve `expr()` ayrıştırıcısı) temel alarak tanıdık bir pedagojik yapıyı korurken, gerçek dünya gereksinimlerini karşılayacak şekilde genişletilmiştir: UTF-8 desteği, anahtar kelime sembol tablosu, çok karakterli operatörler, blok deyimleri, koşullu yapılar, döngüler ve tanımlayıcı takip eden dinamik sembol tablosu.

### Temel Çıkarımlar

1. **Elle yazılan sözcüksel çözümleyiciler** küçük diller için basittir, ancak çok baytlı kodlamaların (UTF-8) dikkatli işlenmesini gerektirir.
2. **Özyinelemeli iniş ayrıştırıcıları**, gramer LL(1) olduğunda EBNF'den zarif bir şekilde eşlenir.
3. **Statik bir sembol tablosu**, küçük ve sabit bir anahtar kelime kümesine sahip bir dilde anahtar kelimeleri tanımlayıcılardan ayırt etmek için yeterlidir. Dinamik bölüm ise çalışma zamanında bildirilen değişkenleri izler.
4. **İyi hata mesajları** (satır numaraları, beklenen ve bulunan token'lar) kullanılabilirlik için çok önemlidir.
5. **Türkçe karakter desteği**, UTF-8 bayt dizilerinin öncü baytlarını sınıflandırarak ve devam baytlarını otomatik tüketerek başarıyla sağlanmıştır.

### Olası Gelecek Geliştirmeler

- **Anlamsal analiz:** Tür denetimi, tanımlanmadan kullanma tespiti.
- **Soyut sözdizimi ağacı (AST):** Sadece doğrulama yerine ağaç yapısı oluşturma.
- **Kod üretimi:** Basit bir yığın tabanlı sanal makineye kod üretimi.
- **Ek veri tipleri:** `string` sabitleri ve `doğru`/`yanlış` mantıksal sabitleri.
- **Hata kurtarma:** Panik modunda hata kurtarma mekanizması.

---

*Rapor Sonu*
