# MountainTech+ Web Sitesi - Kod & Komponent Analizi Rehberi

## 📚 İçindekiler
1. [Layout ve Sayfa Yapısı](#layout-ve-sayfa-yapısı)
2. [Bileşenler (Components)](#bileşenler)
3. [Utility Fonksiyonlar](#utility-fonksiyonlar)
4. [Uluslararasılaştırma (i18n)](#uluslararasılaştırma)
5. [Stiller ve Tema](#stiller-ve-tema)
6. [Blog Sistemi](#blog-sistemi)
7. [Önemli Kavramlar](#önemli-kavramlar)

---

## Layout ve Sayfa Yapısı

### 🏠 RootLayout - Ana Sayfa Yapısı

**Dosya Yolu:** `src/app/layout.tsx`

```typescript
import type { Metadata } from "next";
import { Inter } from "next/font/google";
import { cookies } from "next/headers";
import "./globals.css";
import { Navbar } from "@/components/layout/Navbar";
import { Footer } from "@/components/layout/Footer";
import { Providers } from "./providers";

const inter = Inter({
  variable: "--font-inter",
  subsets: ["latin"],
  display: "swap",
});

export const metadata: Metadata = {
  metadataBase: new URL("https://mountaintech.plus"),
  title: "MountainTech+ | Yapay Zeka Destekli Otomasyon Sistemleri",
  description: "MountainTech+ - Geleceğin teknolojilerini bugünden inşa ediyoruz.",
  icons: {
    icon: [
      { url: "/icons/mountain-icon.png", type: "image/png" }
    ]
  },
};

export default async function RootLayout({
  children,
}: {
  children: React.ReactNode;
}) {
  const cookieStore = await cookies();
  const consent = cookieStore.get("cookie-consent");
  const isAnalyticsAllowed = consent?.value === "accepted";

  return (
    <html lang="tr" className={`${inter.variable} scroll-smooth dark`}>
      <body className="min-h-screen flex flex-col bg-background text-foreground">
        <Providers>
          <div className="fixed top-0 inset-x-0 h-0.5 z-60 bg-linear-to-r from-orange-500 via-amber-400 to-orange-500" />
          
          <Navbar />
          <main className="flex-1 pt-20 md:pt-24 pb-8 md:pb-16">
            {children}
          </main>
          <Footer />
          <CookieBannerWrapper />
        </Providers>
      </body>
      {isAnalyticsAllowed && <GoogleAnalytics gaId="G-5181EVMBYX" />}
    </html>
  );
}
```

### 📖 Adım Adım Açıklama:

#### 1. Font Ayarları
```typescript
const inter = Inter({
  variable: "--font-inter",      // CSS değişkeni olarak tanımla
  subsets: ["latin"],             // Sadece Latin harfleri indir
  display: "swap",                // Özel font yüklenene kadar fallback kulllan
});
```
- **Font**: Metinlerin görünüşü
- **variable**: CSS'de `font-family: var(--font-inter)` olarak kullan
- **display: swap**: Sayfanın hızlı açılması için

#### 2. Metadata (SEO - Arama Motorları için)
```typescript
export const metadata: Metadata = {
  metadataBase: new URL("https://mountaintech.plus"),
  title: "MountainTech+ | Yapay Zeka Destekli...",  // Google'da görünen başlık
  description: "MountainTech+ - Geleceğin...",      // Google'da görünen açıklama
};
```
- **SEO**: Arama motorlarında daha iyi bulunmak için
- **metadataBase**: Tüm linkler bu URL'ye göre yapılandırılır

#### 3. Cookie Yönetimi
```typescript
const cookieStore = await cookies();
const consent = cookieStore.get("cookie-consent");
const isAnalyticsAllowed = consent?.value === "accepted";
```
- Kullanıcı analitik çerezleri kabul ettiyse Google Analytics etkinleştir
- Kişisel verileri korumak için (KVKK, GDPR)

#### 4. HTML Yapısı
```typescript
<html lang="tr" className="scroll-smooth dark">
  <body className="min-h-screen flex flex-col">
    {children}  {/* Her sayfa buraya yerleştirilir */}
  </body>
</html>
```
- **lang="tr"**: Sayfanın Türkçe olduğunu belirt
- **flex flex-col**: İçeriği dikey olarak sırala
- **min-h-screen**: En az ekran yüksekliği kadar yer kapla

---

### 🏡 Home Page - Ana Sayfa

**Dosya Yolu:** `src/app/page.tsx`

```typescript
import { Hero } from "@/components/home/Hero";
import { ServicesSection } from "@/components/home/ServicesSection";
import { AboutSection } from "@/components/home/AboutSection";
import dynamic from "next/dynamic";

// Dinamik yükleme (sayfa açılışta yüklenmez, ihtiyaç anında yüklen)
const TeamWrapper = dynamic(
  () => import('@/components/home/TeamWrapper').then(mod => mod.TeamWrapper)
);
const BlogPreview = dynamic(
  () => import('@/components/home/BlogPreview').then(mod => mod.BlogPreview)
);

export default function Home() {
  const jsonLd = {
    "@context": "https://schema.org",
    "@type": "Organization",
    "name": "MountainTech+",
    "url": "https://mountaintech.plus",
    "contactPoint": {
      "telephone": "+90-530-069-53-00",
      "contactType": "customer service",
      "email": "info@mountaintech.plus"
    },
    "founder": [
      { "@type": "Person", "name": "Ahmet Enes Tepedağ" },
      { "@type": "Person", "name": "Hamza Yeşilmen" }
    ]
  };

  return (
    <div className="flex flex-col gap-4 relative w-full">
      <script
        type="application/ld+json"
        dangerouslySetInnerHTML={{ __html: JSON.stringify(jsonLd) }}
      />
      <Hero />
      <ServicesSection />
      <AboutSection />
      <TeamWrapper />
      <BlogPreview />
      <ContactSection />
    </div>
  );
}
```

### 📖 Ne Yapıyor?

1. **Dynamic Import** → Bileşenleri sayfa açılışında değil, ihtiyaç anında yükle
   ```typescript
   const TeamWrapper = dynamic(() => import('...'))
   ```
   - **Neden?** Sayfa daha hızlı açılır
   - **Ne zaman?** Kullanıcı aşağı kaydırdığında yükle

2. **JSON-LD (Schema.org)** → Google'a yapı hakkında bilgi ver
   ```json
   {
     "@context": "https://schema.org",
     "@type": "Organization",  // Kuruluş bilgisi
     "name": "MountainTech+",   // İsim
     "founder": [...]            // Kurucular
   }
   ```
   - Google, sosyal ağlar ve arama motorları bu bilgiyi okur
   - İşletme bilgilerini, iletişim bilgilerini, sosyal hesapları anlar

3. **dangerouslySetInnerHTML** → HTML olarak işlenecek içeriği ekle
   - Not: Adı korkutucu ama güvenlidir (kendi yazacağımız JSON'dan geldiği için)

---

## Bileşenler

### 🎨 Component Nedir?

**Component** = Yeniden kullanılabilir UI parçası

Örneğin:
- Navbar (üst navigasyon çubuğu)
- Button (düğme)
- Card (kart şekli)
- Form (form elemanları)

---

### 🎯 Navbar - Üst Navigasyon Çubuğu

**Dosya Yolu:** `src/components/layout/Navbar.tsx`

```typescript
"use client";  // Client component (tarayıcıda çalışır)

import { useState, useEffect } from "react";
import Link from "next/link";
import Image from "next/image";
import { motion, AnimatePresence } from "framer-motion";
import { Menu, X, Sun, Moon } from "lucide-react";
import { useTheme } from "next-themes";
import { useTranslation } from "react-i18next";

export function Navbar() {
  const [scrolled, setScrolled] = useState(false);
  const [mobileMenuOpen, setMobileMenuOpen] = useState(false);
  const [mounted, setMounted] = useState(false);
  
  const { theme, setTheme } = useTheme();
  const { t, i18n } = useTranslation('common');

  // Sayfanın ne kadar kaydırıldığını dinle
  useEffect(() => {
    setMounted(true);
    const handleScroll = () => {
      setScrolled(window.scrollY > 50);  // 50px kaydırıldıysa true
    };
    window.addEventListener("scroll", handleScroll);
    return () => window.removeEventListener("scroll", handleScroll);
  }, []);

  // Dil değiştir
  const changeLanguage = (lng: string) => {
    i18n.changeLanguage(lng);
  };

  // Tema değiştir
  const toggleTheme = () => {
    setTheme(theme === "dark" ? "light" : "dark");
  };

  // Navigasyon bağlantıları
  const navLinks = [
    { name: t("homeTitle"), href: "/" },
    { name: t("services"), href: "/#hizmetler" },
    { name: t("about"), href: "/#hakkimizda" },
    { name: t("blog"), href: "/blog" },
    { name: t("contact"), href: "/#iletisim" },
  ];

  return (
    <header className={`fixed top-0 left-0 right-0 z-50 transition duration-300 ${
      scrolled
        ? "bg-black/35 backdrop-blur-md py-4 shadow-lg"
        : "bg-transparent py-6"
    }`}>
      <div className="container mx-auto px-4 flex items-center justify-between">
        {/* Logo */}
        <Link href="/" className="flex items-center">
          <Image
            src={mounted && theme === 'light' 
              ? "/images/mt-logo-light.webp" 
              : "/images/mt-logo-dark.webp"}
            alt="Mountain Tech Logo"
            width={200}
            height={40}
            className="h-6 sm:h-8 lg:h-10 w-auto"
            priority
          />
        </Link>

        {/* Desktop Navigation */}
        <nav className="hidden md:flex items-center gap-8">
          {navLinks.map((link) => (
            <Link
              key={link.name}
              href={link.href}
              className="text-sm font-medium hover:text-orange-500 transition-colors"
            >
              {link.name}
            </Link>
          ))}

          {/* Tema Değiştirme Düğmesi */}
          {mounted && (
            <button
              onClick={toggleTheme}
              aria-label="Tema değiştir"
              className="p-2 rounded-full border border-card-border hover:border-orange-500/50"
            >
              {theme === "dark" ? <Sun size={16} /> : <Moon size={16} />}
            </button>
          )}

          {/* Dil Seçimi */}
          <div className="flex items-center gap-1.5 text-sm">
            <button
              onClick={() => changeLanguage('tr')}
              className={`transition-colors ${
                i18n.language?.startsWith('tr')
                  ? "text-orange-500 font-bold"
                  : "text-muted hover:text-orange-500"
              }`}
            >
              TR
            </button>
            <span className="text-muted/40">|</span>
            <button
              onClick={() => changeLanguage('en')}
              className={`transition-colors ${
                i18n.language?.startsWith('en')
                  ? "text-orange-500 font-bold"
                  : "text-muted hover:text-orange-500"
              }`}
            >
              EN
            </button>
          </div>

          {/* Teklif Al Düğmesi */}
          <button
            onClick={() => document.getElementById('iletisim')?.scrollIntoView()}
            className="px-6 py-2.5 rounded-full bg-orange-500/10 border border-orange-500/30 text-orange-500 font-semibold hover:bg-orange-500 hover:text-black transition"
          >
            {t("getQuote")}
          </button>
        </nav>
      </div>
    </header>
  );
}
```

### 📖 Açıklama:

#### State (Durum) Nedir?
```typescript
const [scrolled, setScrolled] = useState(false);
```
- **State**: Bileşenin hafızası (değişebilen veri)
- **scrolled**: Değişken adı
- **useState(false)**: Başlangıçta `false` (sayfanın üstündeyiz)
- **setScrolled()**: `scrolled` değerini değiştirmek için fonksiyon

#### useEffect Hook'u
```typescript
useEffect(() => {
  const handleScroll = () => {
    setScrolled(window.scrollY > 50);
  };
  window.addEventListener("scroll", handleScroll);
  return () => window.removeEventListener("scroll", handleScroll);
}, []);
```
- **useEffect**: Sayfa yüklendiğinde veya veri değiştiğinde kod çalıştır
- **window.addEventListener**: Scroll olayını dinle
- **return () => ...**: Temizleme (event listener'ı kaldır)
- **[]**: Boş array = Sadece başlangıçta çalıştır

#### Conditional Rendering (Koşullu Gösterme)
```typescript
{mounted && (
  <button onClick={toggleTheme}>
    {theme === "dark" ? <Sun /> : <Moon />}
  </button>
)}
```
- **mounted && ...**: Eğer `mounted` true ise göster
- **? <Sun /> : <Moon />**: Eğer dark mode ise güneş, değilse ay göster
- **Neden?** SSR (Server Side Rendering) hataları önlemek

---

### 🎞️ Hero Section - Ana Başlık Bölümü

**Dosya Yolu:** `src/components/home/Hero.tsx`

```typescript
"use client";

import { useState, useEffect } from "react";
import { motion } from "framer-motion";
import { YouTubeEmbed } from "@next/third-parties/google";
import { Typewriter } from 'react-simple-typewriter';
import { useTranslation } from "react-i18next";

export function Hero() {
  const [mounted, setMounted] = useState(false);
  const { t, i18n } = useTranslation();
  const typingWords = t("hero.typingWords", { returnObjects: true }) as string[];

  useEffect(() => {
    setMounted(true);
  }, []);

  return (
    <section id="hero" className="relative min-h-[85vh] flex items-center justify-center overflow-hidden pt-0">
      {/* Arka Plan Videosu */}
      <div className="absolute inset-0 z-0 pointer-events-none">
        <video
          autoPlay
          loop
          muted
          playsInline
          className="hidden md:block w-full h-full object-cover"
        >
          <source src="/videos/city-bg.webm" type="video/webm" />
        </video>
        
        {/* Mobil Arka Plan - Resim */}
        <div className="block md:hidden absolute inset-0">
          <Image
            src="/images/city-bg-poster.webp"
            alt="Background"
            fill
            className="object-cover"
            priority
          />
        </div>

        {/* Koyu Overlay (Metin okunabilir olsun) */}
        <div className="absolute inset-0 backdrop-blur-[2px] bg-black/40" />
        
        {/* Alt Fade Efekti */}
        <div className="absolute bottom-0 inset-x-0 h-40 bg-gradient-to-t from-background to-transparent" />
      </div>

      <div className="container relative z-10 mx-auto px-6 max-w-7xl py-8">
        <div className="grid grid-cols-1 lg:grid-cols-2 gap-12 items-center">
          {/* Sol Taraf - Metin */}
          <motion.div
            initial={{ opacity: 0, x: -50 }}      // Başlangıç durumu
            animate={{ opacity: 1, x: 0 }}        // Hedef durum
            transition={{ duration: 0.8 }}        // Geçiş süresi
          >
            <div className="text-orange-500 font-bold mb-4">
              {t("hero.subtitle")}
            </div>
            
            <h1 className="text-5xl font-bold tracking-tight mb-6">
              {!mounted ? (
                // SSR fallback
                <>{t("hero.title1")}</>
              ) : (
                <>
                  <span className="block">{t("hero.title1")}</span>
                  <span className="text-transparent bg-clip-text bg-gradient-to-r from-orange-400 to-orange-600">
                    {/* Yazı yazıyor gibi efekt */}
                    <Typewriter
                      words={typingWords}
                      loop={true}
                      cursor
                      cursorStyle="|"
                      typeSpeed={70}
                      deleteSpeed={50}
                      delaySpeed={1500}
                    />
                  </span>
                  <span className="block">{t("hero.title2")}</span>
                </>
              )}
            </h1>

            <p className="text-lg text-muted mb-8 max-w-xl">
              {t("hero.desc")}
            </p>

            {/* CTA Düğmesi */}
            <button
              onClick={() => document.getElementById('iletisim')?.scrollIntoView({ behavior: 'smooth' })}
              className="flex items-center gap-2 px-8 py-4 rounded-full font-semibold bg-gradient-to-r from-orange-500 to-amber-500 text-black hover:scale-105 transition shadow-lg"
            >
              {t("hero.getQuote")} <ArrowRight size={20} />
            </button>
          </motion.div>

          {/* Sağ Taraf - YouTube Video */}
          <motion.div
            initial={{ opacity: 0, scale: 0.9 }}
            animate={{ opacity: 1, scale: 1 }}
            transition={{ duration: 0.8, delay: 0.2 }}
            className="relative"
          >
            <div className="relative rounded-2xl overflow-hidden shadow-lg border border-white/10">
              <div className="aspect-video">
                <YouTubeEmbed videoid="w9vwIDql_Uo" params="rel=0" />
              </div>
            </div>
          </motion.div>
        </div>
      </div>
    </section>
  );
}
```

### 📖 Açıklama:

#### Framer Motion - Animasyonlar
```typescript
<motion.div
  initial={{ opacity: 0, x: -50 }}      // İlk hali (görünmez, sola kaymış)
  animate={{ opacity: 1, x: 0 }}        // Final hali (görünür, normal yer)
  transition={{ duration: 0.8 }}        // 0.8 saniye içinde geç
>
  İçerik
</motion.div>
```
- **initial**: Başlangıç animasyonu
- **animate**: Hedef durum
- **transition**: Geçişin nasıl olacağı
- **Sonuç**: Sayfa yüklendiğinde soldan gelen, beliren efekt

#### Typewriter Efekti
```typescript
<Typewriter
  words={typingWords}      // Yazılacak kelimeler
  loop={true}              // Sürekli tekrarla
  typeSpeed={70}           // Yazma hızı (ms)
  deleteSpeed={50}         // Silme hızı (ms)
  delaySpeed={1500}        // Kelimeler arasında bekleme
/>
```
- Tıpkı bir daktilodan yazıyormuş gibi efekt
- Kelimeler sırayla yazılır, silinir, yeniden yazılır

#### Grid Layout
```typescript
<div className="grid grid-cols-1 lg:grid-cols-2 gap-12 items-center">
```
- **grid-cols-1**: Mobil'de 1 kolon
- **lg:grid-cols-2**: Büyük ekranda 2 kolon
- **items-center**: Dikey olarak ortala

---

### 📝 Contact Form - İletişim Formu

**Dosya Yolu:** `src/components/form/Form.tsx`

```typescript
"use client";

import { useTranslation } from "react-i18next";
import FormInput from "./FormInput";
import FormTextarea from "./FormTextarea";
import { useState } from "react";
import toast from "react-hot-toast";

export default function ContactForm() {
  const { t } = useTranslation("common");
  const [formData, setFormData] = useState({
    name: "",
    email: "",
    message: "",
  });
  
  // Form alanları tanımı
  const formElements = [
    {
      label: t("formLabels.name"),
      id: "name",
      placeholder: "John Doe",
      type: "text",
    },
    {
      label: t("formLabels.email"),
      id: "email",
      placeholder: "info@mountaintech.plus",
      type: "email",
    },
    {
      label: t("formLabels.message"),
      id: "message",
      placeholder: t("formLabels.messagePlaceholder"),
      type: "textarea",
    },
  ];

  // Gmail URL oluştur
  const recipientEmail = encodeURIComponent("info@mountaintech.plus");

  const createGmailUrl = () => {
    const subject = encodeURIComponent(
      `İletişim Formu: ${formData.name} tarafından`
    );

    const body = encodeURIComponent(
      `İsim: ${formData.name}\n` +
      `E-posta: ${formData.email}\n\n` +
      `Mesaj:\n${formData.message}\n\n` +
      `Bu mesaj web sitesi iletişim formundan gönderilmiştir.`
    );

    return `https://mail.google.com/mail/?view=cm&fs=1&to=${recipientEmail}&su=${subject}&body=${body}`;
  };

  // Form Gönderme
  const handleSubmit = (e: React.FormEvent) => {
    e.preventDefault();  // Sayfanın yenilenmesini engelle

    // Doğrulama
    if (!formData.name || !formData.email || !formData.message) {
      toast.error(t("fillAllFields", "Lütfen tüm alanları doldurun"));
      return;
    }
    
    // Email validasyonu
    const emailRegex = /^[^\s@]+@[^\s@]+\.[^\s@]+$/;
    if (!emailRegex.test(formData.email)) {
      toast.error(t("invalidEmail", "Lütfen geçerli bir e-posta adresi girin"));
      return;
    }

    // Gmail'i aç
    window.open(createGmailUrl(), "_blank");

    // Formu temizle
    setTimeout(() => {
      setFormData({
        name: "",
        email: "",
        message: "",
      });
    }, 100);
  };

  return (
    <form
      onSubmit={handleSubmit}
      className="flex flex-col gap-4 p-6 rounded-2xl bg-bg/5 shadow-sm w-full"
    >
      {/* Form Alanları */}
      {formElements.map((el) =>
        el.type === "textarea" ? (
          <div className="flex flex-col gap-2" key={el.label}>
            <label htmlFor={el.id} className="text-lg font-medium">
              {el.label}
            </label>
            <FormTextarea
              onChange={(e) => {
                setFormData((d) => ({
                  ...d,
                  message: e.target.value
                }));
              }}
              {...el}
            />
          </div>
        ) : (
          <div className="flex flex-col gap-2" key={el.label}>
            <label htmlFor={el.id} className="text-lg font-medium">
              {el.label}
            </label>
            <FormInput
              onChange={(e) => {
                setFormData((d) => ({
                  ...d,
                  [el.id]: e.target.value
                }));
              }}
              {...el}
            />
          </div>
        )
      )}

      <button
        type="submit"
        className="mt-4 w-full bg-primary/80 cursor-pointer text-foreground font-medium 
          hover:bg-primary focus:bg-primary py-2 px-3 rounded-lg transition"
      >
        {t("formLabels.submit")}
      </button>
    </form>
  );
}
```

### 📖 Açıklama:

#### Form State (Durum)
```typescript
const [formData, setFormData] = useState({
  name: "",
  email: "",
  message: "",
});
```
- Form alanlarının değerlerini sakla
- İnsan yazdığında state güncelle

#### Event Handling (Olay İşleme)
```typescript
const handleSubmit = (e: React.FormEvent) => {
  e.preventDefault();  // Sayfanın yenilenmesini engelle
  // ... validasyon ve işlem
};
```
- **preventDefault()**: Sayfayı yenileme (form submit'in varsayılan davranışı)
- **Neden?** Gmail'i aç, sayfayı yenileme

#### Email Validasyonu
```typescript
const emailRegex = /^[^\s@]+@[^\s@]+\.[^\s@]+$/;
if (!emailRegex.test(formData.email)) {
  toast.error("Geçerli e-posta girin");
  return;
}
```
- **Regex**: Karakter deseni (pattern) kullanarak kontrol
- **Test**: Desene uyuyor mu kontrol et

#### Gmail URL Oluşturma
```typescript
const createGmailUrl = () => {
  const subject = encodeURIComponent(`İletişim Formu: ${formData.name}`);
  const body = encodeURIComponent(`İsim: ...\nE-posta: ...`);
  return `https://mail.google.com/mail/?view=cm&to=${recipientEmail}&su=${subject}&body=${body}`;
};
```
- **encodeURIComponent**: Özel karakterleri URL'ye uygun hale getir
- Gmail'i açarken formdaki bilgileri otomatik doldur

---

### 🍪 Cookie Banner - Çerez Bildirimi

**Dosya Yolu:** `src/components/common/CookieBanner.tsx`

```typescript
"use client";

import { useEffect, useState } from "react";
import { useRouter } from "next/navigation";
import Link from "next/link";

export function CookieBanner() {
  const [showBanner, setShowBanner] = useState(false);
  const router = useRouter();

  useEffect(() => {
    // Çerez tercihini kontrol et
    if (!document.cookie.includes("cookie-consent=")) {
      setShowBanner(true);  // Daha önce kabul/reddedilmediyse göster
    }
  }, []);

  const acceptCookies = () => {
    // Çerezi 1 yıl boyunca kaydet
    document.cookie = "cookie-consent=accepted; path=/; max-age=31536000; SameSite=Lax";
    setShowBanner(false);
    router.refresh();  // Google Analytics'i yükle
  };

  const rejectCookies = () => {
    // Çerezi 1 yıl boyunca kaydet
    document.cookie = "cookie-consent=rejected; path=/; max-age=31536000; SameSite=Lax";
    setShowBanner(false);
    router.refresh();
  };

  if (!showBanner) return null;

  return (
    <div className="fixed bottom-0 inset-x-0 z-50 bg-background/95 backdrop-blur-md border-t border-border shadow-2xl p-4 md:p-6">
      <div className="text-sm text-foreground/80 md:pr-8 max-w-4xl">
        <h3 className="font-semibold text-foreground mb-1">
          Çerez Kullanımı Hakkında Bilgilendirme
        </h3>
        <p>
          Ziyaret deneyiminizi iyileştirmek amacıyla çerezler kullanmaktayız. 
          <Link href="/cerez-politikasi" className="text-orange-500 hover:text-orange-600 underline">
            Çerez Politikası
          </Link>'nı inceleyiniz.
        </p>
      </div>

      <div className="flex items-center gap-3 justify-end">
        <button
          onClick={rejectCookies}
          className="px-5 py-2 border border-border rounded-lg hover:bg-muted transition-colors"
        >
          Sadece Zorunlular
        </button>
        <button
          onClick={acceptCookies}
          className="px-5 py-2 bg-gradient-to-r from-orange-500 to-amber-500 text-white rounded-lg hover:from-orange-600 transition"
        >
          Tümünü Kabul Et
        </button>
      </div>
    </div>
  );
}
```

### 📖 Açıklama:

#### Çerez Nedir?
- Tarayıcıda saklanan küçük veri dosyaları
- Kullanıcı tercihlerini, oturum bilgisini vb. kaydetmek için
- GDPR/KVKK: Kullanıcıdan izin almak gerekir

#### Cookie Yazma
```typescript
document.cookie = "cookie-consent=accepted; path=/; max-age=31536000; SameSite=Lax";
```
- **cookie-consent=accepted**: Çerez adı ve değeri
- **path=/**: Tüm sayfalarda geçerli
- **max-age=31536000**: 1 yıl boyunca sakla
- **SameSite=Lax**: Güvenlik ayarı (CSRF saldırılarını engelle)

#### Cookie Kontrolü
```typescript
if (!document.cookie.includes("cookie-consent=")) {
  setShowBanner(true);  // Daha önce seçim yapılmadıysa göster
}
```
- Eğer çerez yoksa banner'ı göster
- Vardırsa gösterme

---

### 🎬 Animated Section - Animasyonlu Bölüm

**Dosya Yolu:** `src/components/common/AnimatedSection.tsx`

```typescript
"use client";

import { motion, HTMLMotionProps } from "framer-motion";
import { cn } from "@/lib/utils";

interface AnimatedSectionProps extends HTMLMotionProps<"section"> {
  className?: string;
  delay?: number;
}

export function AnimatedSection({
  children,
  className,
  delay = 0,
  ...props
}: AnimatedSectionProps) {
  return (
    <motion.section
      initial={{ opacity: 0, y: 50 }}           // Başlangıç: görünmez, aşağıda
      whileInView={{ opacity: 1, y: 0 }}        // Görüş alanında: görünür, yukarı
      viewport={{ once: true, margin: "-100px" }}  // Bir kez animasyonla, 100px erken başla
      transition={{ duration: 0.6, delay, ease: "easeOut" }}  // Animasyon ayarları
      className={cn("w-full", className)}
      {...props}
    >
      {children}
    </motion.section>
  );
}
```

### 📖 Açıklama:

#### whileInView - Kaydırmada Görünen Bölüm
```typescript
whileInView={{ opacity: 1, y: 0 }}        // Görüş alanında başla
viewport={{ once: true, margin: "-100px" }}  // Bir kez yapıldı, 100px erken başla
```
- Kullanıcı bu bölüme kaydırdığında animasyonu başlat
- **once: true**: Sadece bir kez animasyonla
- **margin: "-100px"**: 100px erken (tam görünmeden) başla

#### Ease Function
```typescript
transition={{ ease: "easeOut" }}
```
- **easeOut**: Başlangıçta hızlı, sonunda yavaş (doğal görünen animasyon)

---

## Utility Fonksiyonlar

### 🛠️ cn() - Class Name Birleştirici

**Dosya Yolu:** `src/lib/utils.ts`

```typescript
import { clsx, type ClassValue } from "clsx";
import { twMerge } from "tailwind-merge";

export function cn(...inputs: ClassValue[]) {
  return twMerge(clsx(inputs));
}
```

### 📖 Ne Yapıyor?

```typescript
// Kullanım örneği:
<div className={cn(
  "p-4 bg-blue-500",
  isActive && "bg-red-500",  // Eğer active ise kırmızı yap
  "text-white"
)}>
  İçerik
</div>
```

#### clsx() - Koşullu Classes
```typescript
clsx("base-class", isActive && "active-class")
// Eğer isActive true ise: "base-class active-class"
// Değilse: "base-class"
```

#### twMerge() - Çakışan Tailwind Classes'ı Çöz
```typescript
twMerge("bg-blue-500 bg-red-500")
// Sonuç: "bg-red-500"  (sonuncusu kazanır)
```

#### Neden Her İkisi de Lazım?
- **clsx**: Koşullu class isimleri oluştur
- **twMerge**: Tailwind çakışmalarını çöz
- **cn()**: İkisini birleştir = Güvenli, temiz class isimleri

---

## Uluslararasılaştırma (i18n)

### 🌍 i18n Nedir?

**i18n** = Internationalization (Uluslararasılaştırma)
- Website'yi birden fazla dilde sunmak (TR/EN)
- Metin, tarih formatları, para birimini dile göre değiştir

---

### ⚙️ i18n Yapılandırması

**Dosya Yolu:** `src/lib/i18n.ts`

```typescript
import i18n from 'i18next';
import { initReactI18next } from 'react-i18next';
import trCommon from '../../public/locales/tr/common.json';
import enCommon from '../../public/locales/en/common.json';

// Dil kaynakları
const resources = {
  tr: { common: trCommon },    // Türkçe metinler
  en: { common: enCommon }     // İngilizce metinler
};

i18n
  .use(initReactI18next)
  .init({
    resources,
    lng: 'tr',                    // Varsayılan dil
    fallbackLng: 'tr',            // Çeviri yoksa Türkçe kullan
    defaultNS: 'common',          // Varsayılan namespace
    interpolation: {
      escapeValue: false          // XSS koruması devre dışı (güvenli çünkü statik)
    }
  });

export default i18n;
```

### 📖 Açıklama:

#### Namespace Nedir?
- Gruplandırılmış metinler
- Proje: **common.json** (tüm metinler bir dosyada)

#### Fallback Language
```typescript
fallbackLng: 'tr'  // Eğer çeviri yoksa Türkçe kullan
```
- Acil durum çevirisi (yedek)

#### Dil Değiştirme
```typescript
import { useTranslation } from 'react-i18next';

function MyComponent() {
  const { t, i18n } = useTranslation();
  
  const handleLanguageChange = () => {
    i18n.changeLanguage('en');  // İngilizceye değiştir
  };

  return (
    <div>
      <h1>{t('homeTitle')}</h1>  // common.json'dan oku
      <button onClick={handleLanguageChange}>
        Change to English
      </button>
    </div>
  );
}
```

---

### 📋 Çeviriler Dosyası Örneği

**Dosya Yolu:** `public/locales/tr/common.json`

```json
{
  "homeTitle": "Ana Sayfa",
  "services": "Hizmetler",
  "about": "Hakkımızda",
  "blog": "Blog",
  "contact": "İletişim",
  "getQuote": "Teklif Al",
  
  "hero": {
    "subtitle": "Geleceğin Teknolojileri",
    "title1": "Yapay Zeka ile",
    "title2": "İş Süreçlerini Dönüştür",
    "desc": "Otomasyon ve AI entegrasyonu ile verimliliğinizi artırın",
    "getQuote": "Hemen Başla",
    "typingWords": ["İşlerinizi Otomatize", "Verimliliği Arttır", "Geleceke Adım At"]
  },

  "formLabels": {
    "name": "İsim",
    "email": "E-posta",
    "message": "Mesaj",
    "submit": "Gönder"
  }
}
```

---

## Stiller ve Tema

### 🎨 Globals.css - Global Stiller

**Dosya Yolu:** `src/app/globals.css`

```css
@layer base {
  :root {
    /* Renk Değişkenleri */
    --background: 0 0% 5%;           /* Çok koyu arka plan */
    --foreground: 0 0% 100%;         /* Beyaz metin */
    --card-bg: 0 0% 10%;             /* Kart arka planı */
    --card-border: 0 0% 20%;         /* Kart çerçevesi */
    --muted: 0 0% 60%;               /* Soluk metin */
    --orange-500: 39 100% 50%;       /* Turuncu renk */
    --neon-blue: 200 100% 50%;       /* Neon mavi */
  }

  .dark {
    --background: 0 0% 5%;
    --foreground: 0 0% 100%;
    --card-bg: 0 0% 10%;
  }

  * {
    @apply border-border;
  }

  body {
    @apply bg-background text-foreground antialiased;
  }
}

@layer utilities {
  .glass {
    @apply bg-white/10 backdrop-blur-md;
  }

  .glass-dark {
    @apply bg-black/20 backdrop-blur-md;
  }
}
```

### 📖 Açıklama:

#### CSS Variables (Değişkenler)
```css
:root {
  --background: 0 0% 5%;  /* HSL formatı: Hue, Saturation, Lightness */
}
```
- Renkleri değişkenlere ata
- Tek yerden değiştirebil (DRY - Don't Repeat Yourself)

#### @layer Direktifi
- **base**: Temel stiller (reset, değişkenler)
- **components**: Bileşen stilleri
- **utilities**: Yardımcı stiller
- Cascade (stil önceliği) sorunlarını çöz

#### Tailwind @apply
```css
body {
  @apply bg-background text-foreground antialiased;
}
```
- Tailwind class'larını CSS'de kullan
- **antialiased**: Metni düzgün işle

#### Glass Effect (Buzlu Cam Efekti)
```css
.glass {
  @apply bg-white/10 backdrop-blur-md;
}
```
- **bg-white/10**: 10% opacity white background
- **backdrop-blur-md**: Arka planı bulanıklaştır
- Sonuç: Modern, şeffaf efekt

---

### 🌙 Tema Yönetimi

**Dosya Yolu:** `src/app/providers.tsx`

```typescript
"use client";

import { ThemeProvider } from "next-themes";
import "../lib/i18n";

export function Providers({ children }: { children: React.ReactNode }) {
  return (
    <ThemeProvider
      attribute="class"              // HTML class'ını kullan
      defaultTheme="dark"            // Varsayılan dark mode
      enableSystem={false}           // Sistem teması kullanma
      disableTransitionOnChange={false}  // Tema değiştiğinde animasyon
    >
      {children}
    </ThemeProvider>
  );
}
```

### 📖 Ne Yapıyor?

#### ThemeProvider
```typescript
<ThemeProvider attribute="class">
  {children}
</ThemeProvider>
```
- Tüm uygulamaya tema sağla
- Dark/Light mode geçişini yönet

#### attribute="class"
- `<html class="dark">` veya `<html class="light">`
- CSS: `.dark .element { ... }` kullanarak dark mode'da stil uygula

---

## Blog Sistemi

### 📰 Blog Veri Yapısı

**Dosya Yolu:** `src/constants/blogs.ts`

```typescript
export const staticBlogs = [
  {
    slug: 'ispat-koleji-soru-cozum-uygulamasi',  // URL benzeri ad
    publishedAt: '2026-04-18',                     // Yayınlanma tarihi
    author: 'MountainTech+',                       // Yazar
    readTime: 3,                                   // Okuma süresi (dakika)
    image: null                                    // Kapak resmi (opsiyonel)
  },
  {
    slug: 'yapay-zeka-nedir',
    publishedAt: '2025-05-12',
    author: 'MountainTech+',
    readTime: 4,
    image: null
  }
];
```

### 📖 Açıklama:

#### Slug Nedir?
- URL'de kullanılan benzersiz ad
- `/blog/ispat-koleji-soru-cozum-uygulamasi`
- Boşluk, özel karakter yok; sadece harf, sayı, tire

---

### 📄 Blog List Page

**Dosya Yolu:** `src/app/blog/page.tsx`

```typescript
"use client";

import Link from "next/link";
import { AnimatedSection } from "@/components/common/AnimatedSection";
import { staticBlogs } from "@/constants/blogs";
import { useTranslation } from "react-i18next";
import { Calendar } from "lucide-react";

export default function BlogPage() {
  const { t, i18n } = useTranslation();
  
  // Metinleri çevirilerle birleştir
  const blogsData = t('blogs', { returnObjects: true }) as Record<string, any>;
  const blogs = staticBlogs.map(blog => ({
    ...blog,
    ...(blogsData[blog.slug] || {})  // Çeviri bilgilerini ekle
  }));

  return (
    <div className="pt-32 pb-24 container mx-auto px-6 max-w-7xl min-h-[70vh]">
      <AnimatedSection>
        <h1 className="text-5xl font-bold tracking-tight mb-6">
          {t('blogPage.title')}
        </h1>
        <p className="text-muted text-lg max-w-2xl mb-12">
          {t('blogPage.description')}
        </p>
      </AnimatedSection>

      {blogs.length > 0 ? (
        <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-3 gap-8">
          {blogs.map((blog, index) => (
            <AnimatedSection key={blog.slug} delay={0.1 * (index + 1)}>
              <div className="group relative bg-card-bg backdrop-blur-md border border-card-border rounded-2xl overflow-hidden hover:border-orange-500/50 transition-all duration-300 flex flex-col h-full">
                
                {/* Tarih Badge'i */}
                <div className="bg-gradient-to-r from-orange-500/10 to-orange-600/5 border-b border-card-border px-6 py-4">
                  <div className="text-sm text-orange-400 font-medium flex items-center gap-1.5">
                    <Calendar size={14} />
                    {blog.publishedAt
                      ? new Date(blog.publishedAt).toLocaleDateString(i18n.language, {
                          year: "numeric",
                          month: "long",
                          day: "numeric",
                        })
                      : ""}
                  </div>
                </div>
                
                <div className="p-6 flex flex-col grow">
                  {/* Blog Başlığı */}
                  <h2 className="text-xl font-bold text-foreground mb-3 group-hover:text-orange-400 transition-colors line-clamp-2">
                    <Link href={`/blog/${blog.slug}`} className="focus:outline-none">
                      <span className="absolute inset-0" aria-hidden="true" />
                      {blog.title}
                    </Link>
                  </h2>
                  
                  {/* Özet */}
                  <p className="text-muted text-sm mb-6 grow line-clamp-3">
                    {blog.excerpt}
                  </p>
                  
                  {/* Devamını Oku Butonu */}
                  <div className="mt-auto flex items-center text-orange-500 font-medium text-sm group-hover:text-orange-400">
                    {t('blogPage.readMore')}
                    <svg
                      className="w-4 h-4 ml-2 transform group-hover:translate-x-1 transition-transform"
                      fill="none"
                      stroke="currentColor"
                      viewBox="0 0 24 24"
                    >
                      <path
                        strokeLinecap="round"
                        strokeLinejoin="round"
                        strokeWidth={2}
                        d="M17 8l4 4m0 0l-4 4m4-4H3"
                      />
                    </svg>
                  </div>
                </div>
              </div>
            </AnimatedSection>
          ))}
        </div>
      ) : (
        <div className="text-center py-20 bg-card-bg rounded-2xl border border-card-border">
          <h3 className="text-xl font-medium text-foreground mb-2">
            {t('blogPage.noPosts')}
          </h3>
          <p className="text-muted">{t('blogPage.comingSoon')}</p>
        </div>
      )}
    </div>
  );
}
```

### 📖 Açıklama:

#### Object Spread Operator (...) - Nesneleri Birleştir
```typescript
const blogs = staticBlogs.map(blog => ({
  ...blog,                           // Blog verilerini kopyala
  ...(blogsData[blog.slug] || {})    // Çeviri bilgilerini ekle
}));
```
- **...blog**: Blog'un tüm özelliklerini al
- **...blogsData[blog.slug]**: Çeviri bilgilerini üzerine yazılacak şekilde ekle
- Sonuç: Her blog'da veriler + çeviriler

#### line-clamp - Metin Kesme
```typescript
<h2 className="line-clamp-2">
  {blog.title}
</h2>
```
- **line-clamp-2**: Maksimum 2 satır, sonra "..." ile kes
- Tasarımda tutarlılık (her kart aynı yükseklikte)

---

## Önemli Kavramlar

### 🚀 SSR vs CSR - Rendering Nedir?

#### Server-Side Rendering (SSR)
```typescript
// src/app/layout.tsx
export default async function RootLayout({ children }) {
  // Server'da çalışır
  const cookieStore = await cookies();
}
```
- Sayfayı server'da oluştur, client'a HTML gönder
- **Avantajı**: SEO iyi, hızlı ilk yükleme
- **Dezavantajı**: Server yükü

#### Client-Side Rendering (CSR)
```typescript
"use client";  // Tarayıcıda çalışır

import { useState } from "react";
export function Navbar() {
  const [mounted, setMounted] = useState(false);
}
```
- JavaScript ile tarayıcıda dinamik UI oluştur
- **Avantajı**: İnteraktif, server yükü az
- **Dezavantajı**: İlk yükleme yavaş, SEO sorunları

#### Hybrid Approach (İkisini Karıştır)
- **Layout.tsx**: Server Component (SSR)
- **Navbar.tsx**: Client Component (CSR)
- **Blog Page**: Client Component (CSR)
- **Best Practice**: Mümkün olduğunca Server Component kullan

---

### 📦 Component Props - Bileşen Parametreleri

#### Props Nedir?
Bileşene veri geçişi (fonksiyona parametre gibi):

```typescript
// Tanım
interface FormInputProps {
  label: string;
  id: string;
  placeholder?: string;  // ? = opsiyonel
  type?: string;
  onChange?: (e: React.ChangeEvent<HTMLInputElement>) => void;
}

function FormInput({ label, id, placeholder, type = "text", onChange }: FormInputProps) {
  return (
    <div>
      <label htmlFor={id}>{label}</label>
      <input
        id={id}
        type={type}
        placeholder={placeholder}
        onChange={onChange}
      />
    </div>
  );
}

// Kullanım
<FormInput
  label="İsim"
  id="name"
  placeholder="John Doe"
  onChange={(e) => console.log(e.target.value)}
/>
```

---

### 🔄 State vs Props

| Konsept | State | Props |
|---------|-------|-------|
| **Nedir?** | Bileşenin hafızası | Bileşene gelen veri |
| **Değiştirilebilir?** | Evet (setState) | Hayır (read-only) |
| **Kime ait?** | Component | Parent Component |
| **Örnek** | `const [count, setCount] = useState(0)` | `function Comp({ name })` |

---

### 🎯 Event Handling - Olay İşleme

```typescript
// Click
<button onClick={() => console.log('Tıklandı')}>
  Tıkla
</button>

// Form Submit
<form onSubmit={(e) => {
  e.preventDefault();  // Sayfayı yenileme
  handleSubmit();
}}>

// Input Change
<input
  onChange={(e) => {
    console.log(e.target.value);  // Yazılan metin
  }}
/>

// Hover
<div onMouseEnter={() => setHovered(true)}>
  Üzerine gel
</div>
```

---

### 📱 Responsive Design - Mobil Uyumlu Tasarım

```typescript
<div className="
  grid
  grid-cols-1              // Mobil: 1 kolon
  md:grid-cols-2           // Orta ekran: 2 kolon
  lg:grid-cols-3           // Büyük ekran: 3 kolon
  gap-4                    // Aralar
  p-4                      // Her yerde 16px padding
  md:p-6                   // Orta ekranda 24px
  lg:p-8                   // Büyük ekranda 32px
">
  İçerik
</div>
```

**Breakpoints:**
- **sm**: 640px
- **md**: 768px
- **lg**: 1024px
- **xl**: 1280px
- **2xl**: 1536px

---

### 🎬 Framer Motion - Animasyon Kütüphanesi

#### Temel Animasyonlar

1. **Fade In (Belirme)**
```typescript
<motion.div
  initial={{ opacity: 0 }}
  animate={{ opacity: 1 }}
>
  Beliren metin
</motion.div>
```

2. **Slide In (Kaydırarak Gelme)**
```typescript
<motion.div
  initial={{ x: -100 }}    // Sola 100px uzakta başla
  animate={{ x: 0 }}       // Normal yere gel
>
  Soldan gelen metin
</motion.div>
```

3. **Scale (Büyütme/Küçültme)**
```typescript
<motion.div
  initial={{ scale: 0 }}   // Hiç var olmayan boyutta başla
  animate={{ scale: 1 }}   // Normal boyuta gel
>
  Büyüyen metin
</motion.div>
```

4. **Scroll Animasyonu**
```typescript
<motion.div
  initial={{ opacity: 0, y: 50 }}
  whileInView={{ opacity: 1, y: 0 }}  // Görüş alanında animasyonla
  viewport={{ once: true }}           // Bir kez
>
  Kaydırınca belirir
</motion.div>
```

---

### 🔐 Güvenlik Best Practices

#### 1. dangerouslySetInnerHTML
```typescript
// ❌ Kötü (XSS riski)
<div dangerouslySetInnerHTML={{ __html: userInput }} />

// ✅ İyi (güvenli)
<div dangerouslySetInnerHTML={{ __html: JSON.stringify(staticData) }} />
```

#### 2. URL Encoding
```typescript
// ❌ Kötü
const url = `https://mail.google.com/mail/?to=${email}`;

// ✅ İyi
const url = `https://mail.google.com/mail/?to=${encodeURIComponent(email)}`;
```

#### 3. Input Validasyon
```typescript
const emailRegex = /^[^\s@]+@[^\s@]+\.[^\s@]+$/;
if (!emailRegex.test(email)) {
  alert("Geçerli e-posta girin");
}
```

---

### ⚡ Performance (Hız) İyileştirmeleri

#### 1. Dynamic Imports (Lazy Loading)
```typescript
// Sayfa başında yüklenmez, ihtiyaç anında yükle
const TeamWrapper = dynamic(() => import('@/components/home/TeamWrapper'));
```

#### 2. Image Optimization
```typescript
<Image
  src="/images/logo.webp"
  alt="Logo"
  width={200}
  height={40}
  priority  // LCP (ilk büyük görsel) için
  loading="lazy"  // Diğerleri için
/>
```

#### 3. Code Splitting
- Her sayfa kendi JavaScript bundle'ını yükle
- Kullanıcı sadece ihtiyacı olanı indir

#### 4. Caching (Önbellekleme)
```typescript
// next.config.ts
headers: [
  {
    source: "/videos/:path*",
    headers: [
      {
        key: "Cache-Control",
        value: "public, max-age=31536000",  // 1 yıl cache
      },
    ],
  },
]
```

---

## 🎓 Sınavda Karşılaşabileceğiniz Sorular

### Kod Okuma Soruları

1. **"Bu kodun output'u nedir?"**
```typescript
const [count, setCount] = useState(0);
<button onClick={() => setCount(count + 1)}>
  {count}
</button>
```
**Cevap**: Buton 0'dan başlar, tıklandığında 1 artar (0, 1, 2, 3...)

2. **"Neden 'use client' yazıyoruz?"**
**Cevap**: Bileşenin tarayıcıda (client'ta) çalışması gerektiğini söylemek için. Çünkü useState, onClick gibi interaktif özellikler kullanıyoruz.

3. **"i18n ne işe yarıyor?"**
**Cevap**: Çok dilli website yapmak için. Aynı sayfayı TR ve EN'de gösterebiliriz.

4. **"Framer Motion nedir?"**
**Cevap**: Animasyonları kolay hale getiren kütüphane. Sayfa yüklendiğinde beliren, kaydırmada canlanır vb efektler.

---

## 📚 Öne Çıkan Teknolojiler

| Teknoloji | Nedir | Ne için |
|-----------|-------|---------|
| **Next.js** | React Framework | SSR, routing, hızlı load |
| **React** | UI Library | Bileşen tabanlı UI |
| **TypeScript** | JavaScript üstü | Hata önlemesi |
| **Tailwind CSS** | Utility CSS | Hızlı styling |
| **Framer Motion** | Animation Library | Smooth animasyonlar |
| **i18next** | i18n Library | Çok dil desteği |
| **next-themes** | Theme Manager | Dark/Light mode |

---

## 🎯 Sonuç

Bu site, modern web geliştirme en iyi uygulamalarını kullanarak yapılmıştır:
- ✅ SSR/CSR optimal kombinasyonu
- ✅ Mobile responsive tasarım
- ✅ SEO optimizasyonu
- ✅ Güvenlik standartları
- ✅ Performance optimizasyonu
- ✅ Çok dil desteği

**Başarılar sınavınızda! 🎉**
� Sınavda Sorulabilecek Sorular

### Kod Okuma

1. **"Bu kodun output'u nedir?"**
```typescript
const [count, setCount] = useState(0);
<button onClick={() => setCount(count + 1)}>
  {count}
</button>
```
**Cevap**: Buton 0'dan başlar, tıklandığında 1 artar (0, 1, 2, 3...)

2. **"Neden 'use client' yazıyoruz?"**
**Cevap**: Bileşenin tarayıcıda (client'ta) çalışması gerektiğini söylemek için. Çünkü useState, onClick gibi interaktif özellikler kullanıyoruz.

3. **"i18n ne işe yarıyor?"**
**Cevap**: Çok dilli website yapmak için. Aynı sayfayı TR ve EN'de gösterebiliriz.

4. **"Framer Motion nedir?"**
**Cevap**: Animasyonları kolay hale getiren kütüphane. Sayfa yüklendiğinde beliren, kaydırmada canlanır vb efektler.

---