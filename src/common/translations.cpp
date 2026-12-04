// Text the recomp adds in French, German, Italian, Spanish and Indonesian: Double Agent recomp's wording where the
// English is the same, in sentence case with German's nouns capitalized; the panel's rows and the game's menu show it
// in capitals. Indonesian has no game strings on any disc, so only this text changes with it.
#include <algorithm>
#include <cctype>
#include <iterator>
#include <map>
#include <mutex>

#include "common/options.h"
#include "common/translations.h"

namespace {

// in game::kLanguages order after int; an empty one (the touch rows the other languages lack) stays English
struct Entry {
    std::string_view english;
    std::u16string_view text[5];
};
constexpr Entry kEntries[] = {
    // options menu pages and the RECOMP SETTINGS sections
    {"RECOMP SETTINGS", {u"Paramètres Recomp", u"Recomp-Einstellungen", u"Impostazioni Recomp", u"Configuración de Recomp", u"Pengaturan Recomp"}},
    {"MOUSE AND KEYBOARD", {u"Souris et clavier", u"Maus und Tastatur", u"Mouse e tastiera", u"Ratón y teclado", u"Mouse dan keyboard"}},
    {"GENERAL", {u"Général", u"Allgemein", u"Generale", u"General", u"Umum"}},
    {"DISPLAY", {u"Affichage", u"Anzeige", u"Video", u"Pantalla", u"Tampilan"}},
    {"GRAPHICS", {u"Graphismes", u"Grafik", u"Grafica", u"Gráficos", u"Grafis"}},
    {"PAGE", {u"Page", u"Seite", u"Pagina", u"Página", u"Halaman"}},
    {"RESTORE DEFAULTS", {u"Rétablir les valeurs par défaut", u"Standard wiederherstellen", u"Ripristina predefiniti", u"Restaurar predeterminados", u"Kembalikan ke bawaan"}},
    {"PRESS A KEY", {u"Appuyez sur une touche", u"Taste drücken", u"Premi un tasto", u"Pulsa una tecla", u"Tekan tombol"}},
    {"UNBOUND", {u"Non assigné", u"Nicht belegt", u"Non assegnato", u"Sin asignar", u"Belum diatur"}},
    {"TOUCH", {{}, {}, {}, {}, u"Sentuh"}},
    {"TOUCH SENSITIVITY", {u"Sensibilité tactile", u"Touch-Empfindlichkeit", u"Sensibilità touch", u"Sensibilidad táctil", u"Sensitivitas sentuh"}},
    {"DRAG TO MOVE, PINCH OR - + TO RESIZE", {{}, {}, {}, {}, u"Seret untuk memindah, cubit atau - + untuk mengubah ukuran"}},
    {"QUALITY", {u"Qualité", u"Qualität", u"Qualità", u"Calidad", u"Kualitas"}},
    {"PERFORMANCE", {u"Performances", u"Leistung", u"Prestazioni", u"Rendimiento", u"Performa"}},
    {"TOUCH CONTROLS", {u"Commandes tactiles", u"Touch-Steuerung", u"Comandi touch", u"Controles táctiles", u"Kontrol sentuh"}},
    {"MOTION CONTROLS", {u"Commandes de mouvement", u"Bewegungssteuerung", u"Comandi di movimento", u"Controles de movimiento", u"Kontrol gerak"}},
    {"CONTROLLER", {u"Manette", u"Controller", u"Controller", u"Mando", u"Kontroler"}},
    {"UPDATES", {u"Mises à jour", u"Updates", u"Aggiornamenti", u"Actualizaciones", u"Pembaruan"}},
    {"WEAPONS", {u"Armes", u"Waffen", u"Armi", u"Armas", u"Senjata"}},
    {"PLAYER", {u"Joueur", u"Spieler", u"Giocatore", u"Jugador", u"Pemain"}},
    {"GAME", {u"Jeu", u"Spiel", u"Gioco", u"Juego", u"Permainan"}},

    // RECOMP SETTINGS rows
    {"MONITOR", {u"Écran", u"Monitor", u"Monitor", u"Monitor", u"Monitor"}},
    {"DISPLAY MODE", {u"Mode d'affichage", u"Anzeigemodus", u"Modalità schermo", u"Modo de pantalla", u"Mode tampilan"}},
    {"RESOLUTION", {u"Résolution", u"Auflösung", u"Risoluzione", u"Resolución", u"Resolusi"}},
    {"RENDER RESOLUTION", {u"Résolution de rendu", u"Render-Auflösung", u"Risoluzione di rendering", u"Resolución de renderizado", u"Resolusi render"}},
    {"FIELD OF VIEW", {u"Champ de vision", u"Sichtfeld", u"Campo visivo", u"Campo de visión", u"Bidang pandang"}},
    {"VIEWMODEL FIELD OF VIEW", {u"Champ de vision de l'arme", u"Waffen-Sichtfeld", u"Campo visivo dell'arma", u"Campo de visión del arma", u"Bidang pandang senjata"}},
    {"VERTICAL SYNC", {u"Synchro verticale", u"V-Sync", u"Sincronia verticale", u"Sincronismo vertical", u"Sinkronisasi vertikal"}},
    {"FMV SCALE", {u"Échelle des cinématiques", u"Videoskalierung", u"Scala dei filmati", u"Escala de vídeos", u"Skala video"}},
    {"FILL", {u"Remplir", u"Füllen", u"Riempi", u"Rellenar", u"Penuh"}},
    {"BRIGHTNESS", {u"Luminosit\u00e9", u"Helligkeit", u"Luminosit\u00e0", u"Brillo", u"Kecerahan"}},
    {"CROSSHAIR", {u"R\u00e9ticule", u"Fadenkreuz", u"Mirino", u"Mira", u"Titik bidik"}},
    {"CROSSHAIR SIZE", {u"Taille du r\u00e9ticule", u"Fadenkreuzgr\u00f6\u00dfe", u"Dimensione mirino", u"Tama\u00f1o de mira", u"Ukuran titik bidik"}},
    {"NEON GREEN DOT", {u"Point vert n\u00e9on", u"Neon-Gr\u00fcn-Punkt", u"Punto verde neon", u"Punto verde ne\u00f3n", u"Titik hijau neon"}},
    {"RED DOT REFLEX", {u"Point rouge reflex", u"Rotpunkt-Reflex", u"Punto rosso reflex", u"Punto rojo reflex", u"Titik merah reflex"}},
    {"CYAN TACTICAL", {u"Cyan tactique", u"Taktisches Cyan", u"Ciano tattico", u"Cian t\u00e1ctico", u"Biru siber taktis"}},
    {"YELLOW HOLO", {u"Holo jaune", u"Gelbes Holo", u"Olo giallo", u"Holo amarillo", u"Holo kuning neon"}},
    {"WHITE PRO CROSS", {u"Croix blanche pro", u"Wei\u00dfes Pro-Kreuz", u"Croce bianca pro", u"Cruz blanca pro", u"Silang putih pro"}},
    {"PURE DOT ONLY", {u"Point pur", u"Nur Punkt", u"Solo punto", u"Solo punto", u"Hanya titik fokus"}},
    {"SCREEN FILTER", {u"Filtre d'écran", u"Bildfilter", u"Filtro schermo", u"Filtro de pantalla", u"Filter layar"}},
    {"CRT LIGHT", {u"CRT léger", u"CRT leicht", u"CRT leggero", u"CRT ligero", u"CRT ringan"}},
    {"CRT STRONG", {u"CRT fort", u"CRT stark", u"CRT forte", u"CRT fuerte", u"CRT kuat"}},
    {"SHARPEN", {u"Netteté", u"Schärfen", u"Nitidezza", u"Nitidez", u"Pertajam"}},
    {"VIBRANT", {u"Éclatant", u"Lebendig", u"Vivace", u"Vívido", u"Cerah"}},
    {"NOIR", {u"Noir", u"Noir", u"Noir", u"Noir", u"Noir"}},
    {"SEPIA", {u"Sépia", u"Sepia", u"Seppia", u"Sepia", u"Sepia"}},
    {"NIGHT VISION", {u"Vision nocturne", u"Nachtsicht", u"Visione notturna", u"Visión nocturna", u"Penglihatan malam"}},
    {"VHS", {u"VHS", u"VHS", u"VHS", u"VHS", u"VHS"}},
    {"CINEMATIC", {u"Cinématique", u"Kinoreif", u"Cinematografico", u"Cinemático", u"Sinematik"}},
    {"THERMAL", {u"Thermique", u"Wärmebild", u"Termico", u"Térmico", u"Termal FLIR"}},
    {"CYBERPUNK", {u"Cyberpunk", u"Cyberpunk", u"Cyberpunk", u"Cyberpunk", u"Cyberpunk"}},
    {"DEVICE PROFILE", {u"Profil de l'appareil", u"Geräteprofil", u"Profilo dispositivo", u"Perfil del dispositivo", u"Profil perangkat"}},
    {"RECOMMENDED FOR PHONE", {u"Recommandé pour l'appareil", u"Empfohlen für Gerät", u"Consigliato per telefono", u"Recomendado para el móvil", u"Rekomendasi HP ini"}},
    {"GRAPHICS PRESET", {u"Préréglage graphique", u"Grafik-Voreinstellung", u"Preset grafico", u"Preajuste gráfico", u"Preset grafis"}},
    {"AUTO (RECOMMENDED)", {u"Auto (recommandé)", u"Auto (empfohlen)", u"Auto (consigliato)", u"Auto (recomendado)", u"Otomatis (rekomendasi)"}},
    {"LOW (BATTERY)", {u"Bas (batterie)", u"Niedrig (Akku)", u"Basso (batteria)", u"Bajo (batería)", u"Rendah (hemat)"}},
    {"MEDIUM (BALANCED)", {u"Moyen (équilibré)", u"Mittel (ausgewogen)", u"Medio (bilanciato)", u"Medio (equilibrado)", u"Sedang (seimbang)"}},
    {"HIGH (GAMING)", {u"Élevé (jeu)", u"Hoch (Gaming)", u"Alto (gaming)", u"Alto (gaming)", u"Tinggi (gaming)"}},
    {"ULTRA (FLAGSHIP)", {u"Ultra (haut de gamme)", u"Ultra (Flaggschiff)", u"Ultra (top di gamma)", u"Ultra (gama alta)", u"Ultra (flagship)"}},
    {"ESPORTS (MAX FPS)", {u"Esports (FPS max.)", u"Esports (Max. FPS)", u"Esports (FPS max)", u"Esports (FPS máx.)", u"Esports (FPS maks.)"}},
    {"LOW", {u"Bas", u"Niedrig", u"Basso", u"Bajo", u"Rendah"}},
    {"MEDIUM", {u"Moyen", u"Mittel", u"Medio", u"Medio", u"Sedang"}},
    {"HIGH", {u"Élevé", u"Hoch", u"Alto", u"Alto", u"Tinggi"}},
    {"ULTRA", {u"Ultra", u"Ultra", u"Ultra", u"Ultra", u"Ultra"}},
    {"WEAPON SKIN", {u"Apparence d'arme", u"Waffen-Skin", u"Skin arma", u"Aspecto de arma", u"Skin senjata"}},
    {"AUTO GOLD BEAST (17)", {u"B\u00eate d'or auto (17)", u"Auto-Goldbestie (17)", u"Bestia d'oro auto", u"Bestia oro auto (17)", u"Otomatis Naga Emas"}},
    {"AK-47 THUNDER DRAGON", {u"AK-47 Dragon tonnerre", u"AK-47 Donnerdrache", u"AK-47 Drago tuono", u"AK-47 Drag\u00f3n trueno", u"AK-47 Naga Petir"}},
    {"M16 GOLDEN KOMODO", {u"M16 Komodo d'or", u"M16 Gold-Komodo", u"M16 Komodo d'oro", u"M16 Komodo dorado", u"M16 Komodo Emas"}},
    {"M16+M203 STORM WYRM", {u"M16+M203 Wyrm orage", u"M16+M203 Sturmwyrm", u"M16+M203 Wyrm tempesta", u"M16+M203 Wyrm rayo", u"M16+M203 Naga Badai"}},
    {"G36C KOMODO CLAW", {u"G36C Griffe Komodo", u"G36C Komodo-Klaue", u"G36C Artiglio Komodo", u"G36C Garra Komodo", u"G36C Cakar Komodo"}},
    {"MP5 IVORY THUNDER", {u"MP5 Ivoire foudre", u"MP5 Elfenbein-Blitz", u"MP5 Avorio lampo", u"MP5 Marfil trueno", u"MP5 Gading Petir"}},
    {"P90 APEX REPTILE", {u"P90 Roi reptile", u"P90 Reptilienk\u00f6nig", u"P90 Re rettile", u"P90 Rey reptil", u"P90 Raja Reptil"}},
    {"MAC-10 VOLT SCALES", {u"MAC-10 \u00c9cailles volt", u"MAC-10 Blitzschuppen", u"MAC-10 Scaglie volt", u"MAC-10 Escamas volt", u"MAC-10 Sisik Petir"}},
    {"UZI KOMODO VENOM", {u"Uzi Venin Komodo", u"Uzi Komodo-Gift", u"Uzi Veleno Komodo", u"Uzi Veneno Komodo", u"Uzi Komodo Ungu"}},
    {"DC3 IMPERIAL IVORY", {u"DC3 Ivoire imp\u00e9rial", u"DC3 Kaiser-Elfenbein", u"DC3 Avorio imperiale", u"DC3 Marfil imperial", u"DC3 Gading Kaisar"}},
    {"GLOCK REPTILE FANG", {u"Glock Croc reptile", u"Glock Reptilzahn", u"Glock Zanna rettile", u"Glock Colmillo oro", u"Glock Taring Emas"}},
    {"MAGNUM THUNDER GOLD", {u"Magnum Or tonnerre", u"Magnum Donnergold", u"Magnum Oro tuono", u"Magnum Oro trueno", u"Magnum Emas Petir"}},
    {"R870 KOMODO TALON", {u"R870 Serre Komodo", u"R870 Komodo-Kralle", u"R870 Sperone Komodo", u"R870 Espol\u00f3n Komodo", u"R870 Cakar Reptil"}},
    {"SPAS-12 LIGHTNING", {u"SPAS-12 Dragon foudre", u"SPAS-12 Blitzdrache", u"SPAS-12 Drago lampo", u"SPAS-12 Drag\u00f3n rayo", u"SPAS-12 Naga Kilat"}},
    {"WA2000 WHITE DRAGON", {u"WA2000 Dragon blanc", u"WA2000 Wei\u00dfer Drache", u"WA2000 Drago bianco", u"WA2000 Drag\u00f3n blanco", u"WA2000 Naga Putih"}},
    {"M249 BEHEMOTH KOMODO", {u"M249 Roi Komodo", u"M249 Riesen-Komodo", u"M249 Re Komodo", u"M249 Rey Komodo", u"M249 Raja Komodo"}},
    {"RPG-7 THUNDER COIL", {u"RPG-7 Canon foudre", u"RPG-7 Blitzspule", u"RPG-7 Bobina lampo", u"RPG-7 Bobina rayo", u"RPG-7 Meriam Petir"}},
    {"M203 REPTILE CORE", {u"M203 C\u0153ur Komodo", u"M203 Komodo-Kern", u"M203 Nucleo Komodo", u"M203 N\u00facleo Komodo", u"M203 Inti Komodo"}},
    {"AUTO TACTICAL (17)", {u"Tactique auto (17)", u"Auto-Taktisch (17)", u"Tattico auto (17)", u"T\u00e1ctico auto (17)", u"Otomatis Taktis (17)"}},
    {"AK-47 POINT DISARRAY", {u"AK-47 Point Disarray", u"AK-47 Point Disarray", u"AK-47 Point Disarray", u"AK-47 Point Disarray", u"AK-47 Prisma Siber"}},
    {"M16 SCORPION SPECOPS", {u"M16 Scorpion SpecOps", u"M16 Skorpion SpecOps", u"M16 Scorpione SpecOps", u"M16 Escorpi\u00f3n SpecOps", u"M16 Kalajengking SF"}},
    {"M16+M203 YELLOW TAG", {u"M16+M203 Graffiti jaune", u"M16+M203 Gelb-Graffiti", u"M16+M203 Graffiti giallo", u"M16+M203 Grafiti amarillo", u"M16+M203 Grafiti"}},
    {"G36C SPECOPS GOLD", {u"G36C Forces sp\u00e9ciales", u"G36C Spezialeinheit", u"G36C Forze speciali", u"G36C Fuerzas especiales", u"G36C Pasukan Khusus"}},
    {"MP5 CYBER PRISM", {u"MP5 Prisme cyber", u"MP5 Cyber-Prisma", u"MP5 Prisma cyber", u"MP5 Prisma ciber", u"MP5 Prisma Merah"}},
    {"P90 URBAN GRAFFITI", {u"P90 Graffiti urbain", u"P90 Urban-Graffiti", u"P90 Graffiti urbano", u"P90 Grafiti urbano", u"P90 Grafiti Urban"}},
    {"MAC-10 STREET YLW", {u"MAC-10 Jaune urbain", u"MAC-10 Stra\u00dfengelb", u"MAC-10 Giallo street", u"MAC-10 Amarillo urbano", u"MAC-10 Kuning Tag"}},
    {"UZI SHARD DISARRAY", {u"Uzi \u00c9clats cyber", u"Uzi Splitter-Prisma", u"Uzi Frammenti cyber", u"Uzi Fragmentos ciber", u"Uzi Pecahan Siber"}},
    {"DC3 SCORPION GOLD", {u"DC3 Scorpion d'or", u"DC3 Goldskorpion", u"DC3 Scorpione d'oro", u"DC3 Escorpi\u00f3n dorado", u"DC3 Kalajengking"}},
    {"GLOCK WHITEOUT TAG", {u"Glock Blanc graffiti", u"Glock Wei\u00df-Graffiti", u"Glock Bianco graffiti", u"Glock Blanco grafiti", u"Glock Putih Grafiti"}},
    {"MAGNUM SF HAZARD", {u"Magnum Forces sp\u00e9ciales", u"Magnum Spezialeinheit", u"Magnum Forze speciali", u"Magnum Fuerzas especiales", u"Magnum Bintang SF"}},
    {"R870 CYBER SHARD", {u"R870 \u00c9clats cyber", u"R870 Cyber-Splitter", u"R870 Schegge cyber", u"R870 Esquirlas ciber", u"R870 Pecahan Prisma"}},
    {"SPAS-12 SF SCORPION", {u"SPAS-12 Scorpion SF", u"SPAS-12 SF-Skorpion", u"SPAS-12 Scorpione SF", u"SPAS-12 Escorpi\u00f3n SF", u"SPAS-12 Scorpion SF"}},
    {"WA2000 PROTO YLW", {u"WA2000 Proto jaune", u"WA2000 Proto-Gelb", u"WA2000 Proto giallo", u"WA2000 Proto amarillo", u"WA2000 Kuning Proto"}},
    {"M249 SPECOPS STARS", {u"M249 \u00c9toiles d'or", u"M249 Goldsterne SF", u"M249 Stelle d'oro", u"M249 Estrellas SF", u"M249 Bintang Emas"}},
    {"RPG-7 HAZARD GRAFF", {u"RPG-7 Graffiti jaune", u"RPG-7 Warn-Graffiti", u"RPG-7 Graffiti giallo", u"RPG-7 Grafiti amarillo", u"RPG-7 Grafiti Kuning"}},
    {"M203 PRISM DISARRAY", {u"M203 Prisme cyber", u"M203 Prisma-Splitter", u"M203 Prisma cyber", u"M203 Prisma ciber", u"M203 Prisma Siber"}},
    {"AUTO MYTHIC (17)", {u"Mythique auto (17)", u"Auto-Mythisch (17)", u"Mitico auto (17)", u"M\u00edtico auto (17)", u"Otomatis Mythic (17)"}},
    {"AK-47 DRAGON LORE", {u"AK-47 Dragon Lore", u"AK-47 Dragon Lore", u"AK-47 Dragon Lore", u"AK-47 Dragon Lore", u"AK-47 Naga Kaisar"}},
    {"M16 FROSTFIRE", {u"M16 Givrefeu", u"M16 Frostfeuer", u"M16 Gelofuoco", u"M16 Pirofr\u00edo", u"M16 Naga Es"}},
    {"M16+M203 RED DRAGON", {u"M16+M203 Dragon rouge", u"M16+M203 Roter Drache", u"M16+M203 Drago rosso", u"M16+M203 Drag\u00f3n rojo", u"M16+M203 Naga Merah"}},
    {"G36C SINGULARITY", {u"G36C Singularit\u00e9", u"G36C Singularit\u00e4t", u"G36C Singolarit\u00e0", u"G36C Singularidad", u"G36C Lubang Hitam"}},
    {"MP5 SOLAR PHOENIX", {u"MP5 Ph\u00e9nix solaire", u"MP5 Sonnenph\u00f6nix", u"MP5 Fenice solare", u"MP5 F\u00e9nix solar", u"MP5 Phoenix Api"}},
    {"P90 VOID VORTEX", {u"P90 Vortex du vide", u"P90 Leeren-Vortex", u"P90 Vortice vuoto", u"P90 V\u00f3rtice vac\u00edo", u"P90 Vortex Kosmik"}},
    {"MAC-10 RUBY PHOENIX", {u"MAC-10 Ph\u00e9nix rubis", u"MAC-10 Rubinph\u00f6nix", u"MAC-10 Fenice rubino", u"MAC-10 F\u00e9nix rub\u00ed", u"MAC-10 Phoenix Rubi"}},
    {"UZI GLACIER DRAGON", {u"Uzi Dragon glacier", u"Uzi Gletscherdrache", u"Uzi Drago glaciale", u"Uzi Drag\u00f3n glaciar", u"Uzi Naga Glasier"}},
    {"DC3 EMPEROR GOLD", {u"DC3 Or imp\u00e9rial", u"DC3 Kaisergold", u"DC3 Oro imperiale", u"DC3 Oro imperial", u"DC3 Emas Kaisar"}},
    {"GLOCK ABYSSAL VOID", {u"Glock Vide abyssal", u"Glock Abgrund-Leere", u"Glock Vuoto abissale", u"Glock Vac\u00edo abisal", u"Glock Void Ungu"}},
    {"MAGNUM BLOOD DRAGON", {u"Magnum Dragon sang", u"Magnum Blutdrache", u"Magnum Drago sangue", u"Magnum Drag\u00f3n sangre", u"Magnum Naga Darah"}},
    {"R870 DRAGONBREATH", {u"R870 Souffle dragon", u"R870 Drachenatem", u"R870 Respiro drago", u"R870 Aliento drag\u00f3n", u"R870 Napas Naga"}},
    {"SPAS-12 FROSTWYRM", {u"SPAS-12 Wyrm givre", u"SPAS-12 Frostwyrm", u"SPAS-12 Wyrm gelo", u"SPAS-12 Wyrm hielo", u"SPAS-12 Leviathan Es"}},
    {"WA2000 JADE DRAGON", {u"WA2000 Dragon jade", u"WA2000 Jadedrache", u"WA2000 Drago giada", u"WA2000 Drag\u00f3n jade", u"WA2000 Naga Giok"}},
    {"M249 IMPERIAL WYRM", {u"M249 Wyrm imp\u00e9rial", u"M249 Kaiserwyrm", u"M249 Wyrm imperiale", u"M249 Wyrm imperial", u"M249 Naga Agung"}},
    {"RPG-7 FIRE PHOENIX", {u"RPG-7 Ph\u00e9nix ardent", u"RPG-7 Feuerph\u00f6nix", u"RPG-7 Fenice fuoco", u"RPG-7 F\u00e9nix fuego", u"RPG-7 Phoenix Neraka"}},
    {"M203 ASTRAL VOID", {u"M203 Vide astral", u"M203 Astralleere", u"M203 Vuoto astrale", u"M203 Vac\u00edo astral", u"M203 Void Astral"}},
    {"HDR OUTPUT", {u"Sortie HDR", u"HDR-Ausgabe", u"Uscita HDR", u"Salida HDR", u"Keluaran HDR"}},
    {"MAX FRAME RATE", {u"Images par seconde max.", u"Max. Bildrate", u"Frame rate massimo", u"Fotogramas por segundo máx.", u"Frame rate maks."}},
    {"FPS COUNTER", {u"Compteur d'images par seconde", u"FPS-Anzeige", u"Contatore FPS", u"Contador de FPS", u"Penghitung FPS"}},
    {"DYNAMIC RESOLUTION", {u"Résolution dynamique", u"Dynamische Auflösung", u"Risoluzione dinamica", u"Resolución dinámica", u"Resolusi dinamis"}},
    {"TARGET FRAME RATE", {u"Images par seconde visées", u"Ziel-Bildrate", u"Frame rate obiettivo", u"Fotogramas por segundo objetivo", u"Target frame rate"}},
    {"MIN RESOLUTION", {u"Résolution min.", u"Min. Auflösung", u"Risoluzione minima", u"Resolución mín.", u"Resolusi minimum"}},
    {"MAX RESOLUTION", {u"Résolution max.", u"Max. Auflösung", u"Risoluzione massima", u"Resolución máx.", u"Resolusi maksimum"}},
    {"HOLD BEFORE RAISING", {u"Délai avant de remonter", u"Wartezeit vor dem Erhöhen", u"Attesa prima di aumentare", u"Espera antes de subir", u"Jeda sebelum naik"}},
    {"ANISOTROPIC FILTERING", {u"Filtrage anisotropique", u"Anisotropische Filterung", u"Filtro anisotropico", u"Filtro anisotrópico", u"Filter anisotropik"}},
    {"DRAW DISTANCE", {u"Distance d'affichage", u"Sichtweite", u"Distanza visiva", u"Distancia de dibujado", u"Jarak pandang"}},
    {"AMBIENT OCCLUSION", {u"Occlusion ambiante", u"Ambient Occlusion", u"Occlusione ambientale", u"Oclusión ambiental", u"Oklusi ambien"}},
    {"RELOAD BLUR", {u"Flou au rechargement", u"Nachlade-Unschärfe", u"Sfocatura in ricarica", u"Desenfoque al recargar", u"Blur saat isi ulang"}},
    {"BLOOM", {u"Flou lumineux", u"Bloom", u"Bloom", u"Resplandor", u"Bloom"}},
    {"FOG", {u"Brouillard", u"Nebel", u"Nebbia", u"Niebla", u"Kabut"}},
    {"ANTI-ALIASING", {u"Anticrénelage", u"Kantenglättung", u"Anti-aliasing", u"Antialiasing", u"Anti-aliasing"}},
    {"SKIP INTROS", {u"Passer les intros", u"Intros überspringen", u"Salta introduzione", u"Saltar introducción", u"Lewati intro"}},
    {"PAUSE ON FOCUS LOSS", {u"Pause en arrière-plan", u"Pause im Hintergrund", u"Pausa in background", u"Pausa en segundo plano", u"Jeda di latar belakang"}},
    {"LANGUAGE", {u"Langue", u"Sprache", u"Lingua", u"Idioma", u"Bahasa"}},
    {"AUDIO OUTPUT", {u"Sortie audio", u"Audioausgabe", u"Uscita audio", u"Salida de audio", u"Keluaran audio"}},
    {"CONTROLS LAYOUT", {{}, {}, {}, {}, u"Tata letak kontrol"}},
    {"CONTROLS OPACITY", {{}, {}, {}, {}, u"Transparansi kontrol"}},
    {"CONTROLS SIZE", {{}, {}, {}, {}, u"Ukuran kontrol"}},
    {"EDIT CONTROLS POSITION", {{}, {}, {}, {}, u"Ubah posisi kontrol"}},
    {"GYROSCOPE", {{}, {}, {}, {}, u"Giroskop"}},
    {"GYRO SENSITIVITY", {{}, {}, {}, {}, u"Sensitivitas giroskop"}},
    {"GYRO INVERT X", {{}, {}, {}, {}, u"Balik sumbu X giroskop"}},
    {"GYRO INVERT Y", {{}, {}, {}, {}, u"Balik sumbu Y giroskop"}},
    {"LEFT STICK DEADZONE", {u"Zone morte du stick gauche", u"Totzone linker Stick", u"Zona morta levetta sinistra", u"Zona muerta del stick izquierdo", u"Zona mati stik kiri"}},
    {"RIGHT STICK DEADZONE", {u"Zone morte du stick droit", u"Totzone rechter Stick", u"Zona morta levetta destra", u"Zona muerta del stick derecho", u"Zona mati stik kanan"}},
    {"LEFT STICK SENSITIVITY", {u"Sensibilité du stick gauche", u"Empfindlichkeit linker Stick", u"Sensibilità levetta sinistra", u"Sensibilidad del stick izquierdo", u"Sensitivitas stik kiri"}},
    {"RIGHT STICK SENSITIVITY", {u"Sensibilité du stick droit", u"Empfindlichkeit rechter Stick", u"Sensibilità levetta destra", u"Sensibilidad del stick derecho", u"Sensitivitas stik kanan"}},
    {"CHEATS", {u"Triches", u"Cheats", u"Trucchi", u"Trucos", u"Cheat"}},
    {"CREDITS", {u"Crédits", u"Mitwirkende", u"Riconoscimenti", u"Créditos", u"Kredit"}},
    {"CONTRIBUTORS", {u"Contributeurs", u"Mitwirkende", u"Collaboratori", u"Colaboradores", u"Kontributor"}},
    {"BUILT WITH", {u"Réalisé avec", u"Erstellt mit", u"Realizzato con", u"Hecho con", u"Dibuat dengan"}},
    {"LINKS", {u"Liens", u"Links", u"Link", u"Enlaces", u"Tautan"}},
    {"ANDROID PORT", {u"Portage Android", u"Android-Portierung", u"Port Android", u"Port de Android", u"Port Android"}},
    {"CUSTOM BUILD & MOD", {u"Build & mod personnalisés", u"Eigener Build & Mod", u"Build e mod personalizzati", u"Build y mod personalizados", u"Build & mod kustom"}},
    {"ANY WEAPON IN ANY LEVEL", {u"Toute arme dans tout niveau", u"Jede Waffe in jedem Level", u"Ogni arma in ogni livello", u"Cualquier arma en cualquier nivel", u"Senjata apa pun di level mana pun"}},
    {"BUTTON SKIN", {u"Apparence des boutons", u"Tasten-Design", u"Aspetto dei pulsanti", u"Diseño de botones", u"Skin tombol"}},
    {"HDR SHADER", {u"Shader HDR", u"HDR-Shader", u"Shader HDR", u"Shader HDR", u"Shader HDR"}},
    {"LIBRARIES", {u"Bibliothèques", u"Bibliotheken", u"Librerie", u"Bibliotecas", u"Pustaka"}},
    {"LIBRARY", {u"Bibliothèque", u"Bibliothek", u"Libreria", u"Biblioteca", u"Pustaka"}},
    {"REFERENCES", {u"Références", u"Referenzen", u"Riferimenti", u"Referencias", u"Referensi"}},
    {"INFINITE AMMO", {u"Munitions infinies", u"Unendliche Munition", u"Munizioni infinite", u"Munición infinita", u"Amunisi tak terbatas"}},
    {"INFINITE GRENADES", {u"Grenades infinies", u"Unendliche Granaten", u"Granate infinite", u"Granadas infinitas", u"Granat tak terbatas"}},
    {"RAPID FIRE", {u"Tir rapide", u"Schnellfeuer", u"Fuoco rapido", u"Disparo rápido", u"Tembak cepat"}},
    {"NO RECOIL", {u"Sans recul", u"Kein Rückstoß", u"Nessun rinculo", u"Sin retroceso", u"Tanpa recoil"}},
    {"GOD MODE", {u"Invincibilité", u"Unverwundbarkeit", u"Invincibilità", u"Invencibilidad", u"Mode dewa"}},
    {"ONE-HIT KILL", {u"Mort en un coup", u"Ein-Treffer-Kill", u"Uccisione con un colpo", u"Muerte de un golpe", u"Sekali tembak mati"}},
    {"ESP LINES", {u"Lignes ESP", u"ESP-Linien", u"Linee ESP", u"Líneas ESP", u"Garis ESP"}},
    {"AIMBOT (WHILE AIMING IN)", {u"Visée automatique (en visant)", u"Zielhilfe (beim Zielen)", u"Mira automatica (mirando)", u"Apuntado automático (al apuntar)", u"Bidik otomatis (saat membidik/scope)"}},
    {"GAME SPEED", {u"Vitesse du jeu", u"Spielgeschwindigkeit", u"Velocità di gioco", u"Velocidad del juego", u"Kecepatan game"}},
    {"UNLOCK ALL MISSIONS", {u"Débloquer toutes les missions", u"Alle Missionen freischalten", u"Sblocca tutte le missioni", u"Desbloquear todas las misiones", u"Buka semua misi"}},
    {"UNLOCK BLACK OPS", {u"Débloquer Black Ops", u"Black Ops freischalten", u"Sblocca Black Ops", u"Desbloquear Black Ops", u"Buka Black Ops"}},

    // their values
    {"FULLSCREEN", {u"Plein écran", u"Vollbild", u"Schermo intero", u"Pantalla completa", u"Layar penuh"}},
    {"WINDOWED", {u"Fenêtré", u"Fenster", u"Finestra", u"Ventana", u"Jendela"}},
    {"BORDERLESS", {u"Fenêtré sans bordure", u"Randloses Fenster", u"Finestra senza bordi", u"Ventana sin bordes", u"Jendela tanpa bingkai"}},
    {"ON", {u"Oui", u"Ein", u"Sì", u"Sí", u"Aktif"}},
    {"OFF", {u"Non", u"Aus", u"No", u"No", u"Mati"}}, 
    {"UNLIMITED", {u"Illimité", u"Unbegrenzt", u"Illimitato", u"Ilimitado", u"Tanpa batas"}},
    {"REFRESH RATE", {u"Fréquence de rafraîchissement", u"Bildwiederholfrequenz", u"Frequenza di aggiornamento", u"Frecuencia de actualización", u"Refresh rate layar"}},
    {"AUTOMATIC", {u"Automatique", u"Automatisch", u"Automatico", u"Automático", u"Otomatis"}},
    {"GAME DEFAULT", {u"Par défaut du jeu", u"Spielstandard", u"Predefinito del gioco", u"Predeterminado del juego", u"Bawaan game"}},
    {"NOT SUPPORTED", {u"Non pris en charge", u"Nicht unterstützt", u"Non supportato", u"No compatible", u"Tidak didukung"}},
    {"MONO", {u"Mono", u"Mono", u"Mono", u"Mono", u"Mono"}},
    {"2.0 STEREO", {u"2.0 Stéréo", u"2.0 Stereo", u"2.0 Stereo", u"2.0 Estéreo", u"2.0 Stereo"}},
    {"5.1 SURROUND", {u"5.1 Surround", u"5.1 Surround", u"5.1 Surround", u"5.1 Envolvente", u"5.1 Surround"}},
    {"(DEFAULT)", {u"(par défaut)", u"(Standard)", u"(predefinito)", u"(por defecto)", u"(bawaan)"}},
    {"(RESTART)", {u"(redémarrage)", u"(Neustart)", u"(riavvio)", u"(reinicio)", u"(mulai ulang)"}},
    {"PRIMARY", {u"Principal", u"Primär", u"Principale", u"Principal", u"Utama"}},
    {"(PRIMARY)", {u"(principal)", u"(primär)", u"(principale)", u"(principal)", u"(utama)"}},
    {"ENGLISH", {u"Anglais", u"Englisch", u"Inglese", u"Inglés", u"Inggris"}},
    {"FRENCH", {u"Français", u"Französisch", u"Francese", u"Francés", u"Prancis"}},
    {"GERMAN", {u"Allemand", u"Deutsch", u"Tedesco", u"Alemán", u"Jerman"}},
    {"ITALIAN", {u"Italien", u"Italienisch", u"Italiano", u"Italiano", u"Italia"}},
    {"SPANISH", {u"Espagnol", u"Spanisch", u"Spagnolo", u"Español", u"Spanyol"}},
    // its own name in every language, so it can be found from any of them
    {"INDONESIAN", {u"Bahasa Indonesia", u"Bahasa Indonesia", u"Bahasa Indonesia", u"Bahasa Indonesia", u"Bahasa Indonesia"}},
    {"ALWAYS", {{}, {}, {}, {}, u"Selalu"}},
    {"WHILE FIRING", {{}, {}, {}, {}, u"Saat menembak"}},
    {"OPEN", {{}, {}, {}, {}, u"Buka"}},
    {"CHECK FOR UPDATES", {u"Rechercher des mises à jour", u"Nach Updates suchen", u"Cerca aggiornamenti", u"Buscar actualizaciones", u"Cek pembaruan"}},
    {"CHECK", {u"Rechercher", u"Suchen", u"Cerca", u"Buscar", u"Cek"}},
    {"BUTTON STYLE", {u"Style des boutons", u"Tastenstil", u"Stile dei pulsanti", u"Estilo de botones", u"Gaya tombol"}},
    {"CLASSIC", {u"Classique", u"Klassisch", u"Classico", u"Clásico", u"Klasik"}},
    {"CLEAN", {u"Épuré", u"Schlicht", u"Pulito", u"Limpio", u"Polos"}},
    {"ANALOG STICK", {u"Stick analogique", u"Analogstick", u"Levetta analogica", u"Stick analógico", u"Analog"}},
    {"FLOATING", {u"Flottant", u"Schwebend", u"Mobile", u"Flotante", u"Mengambang"}},
    {"FIXED", {u"Fixe", u"Fest", u"Fisso", u"Fijo", u"Tetap"}},
    {"CUSTOM", {{}, {}, {}, {}, u"Kustom"}},
    {"XBOX / PS2 PAD", {u"Manette Xbox / PS2", u"Xbox / PS2-Pad", u"Pad Xbox / PS2", u"Mando Xbox / PS2", u"Stik Xbox / PS2"}},
    {"PS2 + XBOX", {u"PS2 + Xbox", u"PS2 + Xbox", u"PS2 + Xbox", u"PS2 + Xbox", u"PS2 + Xbox"}},
    {"PS2", {u"PS2", u"PS2", u"PS2", u"PS2", u"PS2"}},
    {"XBOX PAD", {u"Manette Xbox", u"Xbox-Pad", u"Pad Xbox", u"Mando Xbox", u"Stik Xbox"}},
    {"XBOX ICON", {u"IcÃ´ne Xbox", u"Xbox-Symbol", u"Icona Xbox", u"Icono Xbox", u"Ikon Xbox"}},
    {"DEFAULT", {{}, {}, {}, {}, u"Bawaan"}},
    {"2 FINGER", {{}, {}, {}, {}, u"2 jari"}},
    {"3 FINGER", {{}, {}, {}, {}, u"3 jari"}},
    {"4 FINGER", {{}, {}, {}, {}, u"4 jari"}},

    // MOUSE AND KEYBOARD rows
    {"MOUSE SENSITIVITY", {u"Sensibilité de la souris", u"Mausempfindlichkeit", u"Sensibilità del mouse", u"Sensibilidad del ratón", u"Sensitivitas mouse"}},
    {"INVERT LOOK", {u"Inverser la visée", u"Blick umkehren", u"Inverti visuale", u"Invertir vista", u"Balik arah pandang"}},
    {"HOLD TO AIM", {u"Maintenir pour viser", u"Zum Zielen halten", u"Tieni premuto per mirare", u"Mantener para apuntar", u"Tahan untuk membidik"}},
    {"WALK SPEED", {u"Vitesse de marche", u"Gehgeschwindigkeit", u"Velocità di camminata", u"Velocidad al caminar", u"Kecepatan berjalan"}},
    {"MOVE FORWARD", {u"Avancer", u"Vorwärts bewegen", u"Avanti", u"Avanzar", u"Maju"}},
    {"MOVE BACK", {u"Reculer", u"Rückwärts bewegen", u"Indietro", u"Retroceder", u"Mundur"}},
    {"STRAFE LEFT", {u"Pas latéral à gauche", u"Seitwärts nach links", u"Spostamento laterale a sinistra", u"Desplazamiento lateral a la izquierda", u"Geser ke kiri"}},
    {"STRAFE RIGHT", {u"Pas latéral à droite", u"Seitwärts nach rechts", u"Spostamento laterale a destra", u"Desplazamiento lateral a la derecha", u"Geser ke kanan"}},
    {"WALK", {u"Marcher", u"Gehen", u"Cammina", u"Caminar", u"Berjalan"}},
    {"CROUCH", {u"S'accroupir", u"Ducken", u"Chinati", u"Agacharse", u"Jongkok"}},
    {"FIRE", {u"Tirer", u"Feuern", u"Fuoco", u"Disparar", u"Tembak"}},
    {"AIM", {u"Viser", u"Zielen", u"Mira", u"Apuntar", u"Bidik"}},
    {"MELEE", {u"Corps à corps", u"Nahkampf", u"Corpo a corpo", u"Cuerpo a cuerpo", u"Serangan jarak dekat"}},
    {"RELOAD", {u"Recharger", u"Nachladen", u"Ricarica", u"Recargar", u"Isi ulang"}},
    {"INTERACT", {u"Action", u"Aktion", u"Azione", u"Acción", u"Interaksi"}},
    {"THROW GRENADE", {u"Lancer une grenade", u"Granate werfen", u"Lancia granata", u"Lanzar granada", u"Lempar granat"}},
    {"CHANGE WEAPON UP", {u"Arme suivante", u"Nächste Waffe", u"Arma successiva", u"Arma siguiente", u"Senjata berikutnya"}},
    {"CHANGE WEAPON DOWN", {u"Arme précédente", u"Vorige Waffe", u"Arma precedente", u"Arma anterior", u"Senjata sebelumnya"}},
    {"TOGGLE SUPPRESSOR", {u"Mettre / retirer le silencieux", u"Schalldämpfer an / ab", u"Monta / smonta silenziatore", u"Poner / quitar silenciador", u"Pasang / lepas peredam"}},
    {"FIRING MODE / SCOPE ZOOM", {u"Mode de tir / zoom de la lunette", u"Feuermodus / Zielfernrohr-Zoom", u"Modalità di fuoco / Zoom mirino", u"Modo de disparo / Zoom de la mira", u"Mode tembak / zoom teropong"}},
    {"HEALTH PACK", {u"Trousse de soins", u"Medipack", u"Kit medico", u"Botiquín", u"Kotak medis"}},
    {"NEXT MUSIC TRACK", {u"Morceau suivant", u"Nächster Musiktitel", u"Brano successivo", u"Siguiente pista de música", u"Lagu berikutnya"}},
    {"OBJECTIVES", {u"Objectifs", u"Ziele", u"Obiettivi", u"Objetivos", u"Misi"}},
    {"PAUSE MENU", {u"Menu pause", u"Pausenmenü", u"Menu di pausa", u"Menú de pausa", u"Menu jeda"}},
    {"TOGGLE HUD", {u"Afficher / masquer l'interface", u"HUD ein / aus", u"Mostra / nascondi HUD", u"Mostrar / ocultar HUD", u"Tampilkan / sembunyikan HUD"}},
    {"SETTINGS PANEL", {u"Panneau des paramètres", u"Einstellungsmenü", u"Pannello impostazioni", u"Panel de configuración", u"Panel pengaturan"}},
    {"LOOK UP", {u"Regarder en haut", u"Nach oben sehen", u"Guarda in alto", u"Mirar arriba", u"Lihat ke atas"}},
    {"LOOK DOWN", {u"Regarder en bas", u"Nach unten sehen", u"Guarda in basso", u"Mirar abajo", u"Lihat ke bawah"}},
    {"LOOK LEFT", {u"Regarder à gauche", u"Nach links sehen", u"Guarda a sinistra", u"Mirar a la izquierda", u"Lihat ke kiri"}},
    {"LOOK RIGHT", {u"Regarder à droite", u"Nach rechts sehen", u"Guarda a destra", u"Mirar a la derecha", u"Lihat ke kanan"}},

    // a hint's "PRESS (A) :" with the key in place of the button
    {"PRESS", {u"Appuyez sur", u"Drücke", u"Premi", u"Pulsa", u"Tekan"}},

    // the F10 panel's own
    {"SETTINGS", {u"Paramètres", u"Einstellungen", u"Impostazioni", u"Configuración", u"Pengaturan"}},
    {"BACK", {u"Retour", u"Zurück", u"Indietro", u"Atrás", u"Kembali"}},
    {"DEFAULTS", {u"Par défaut", u"Standard", u"Predefiniti", u"Por defecto", u"Bawaan"}},
    {"APPLY", {u"Appliquer", u"Übernehmen", u"Applica", u"Aplicar", u"Terapkan"}},
    {"MOUSE", {u"Souris", u"Maus", u"Mouse", u"Ratón", u"Mouse"}},
    {"KEYBOARD", {u"Clavier", u"Tastatur", u"Tastiera", u"Teclado", u"Keyboard"}},
    {"Press a key or mouse button to bind, Escape cancels", {u"Appuyez sur une touche ou un bouton de souris, Échap pour annuler", u"Taste oder Maustaste drücken, Escape bricht ab", u"Premi un tasto o un pulsante del mouse, Esc per annullare", u"Pulsa una tecla o un botón del ratón, Escape para cancelar", u"Tekan tombol keyboard atau mouse untuk mengatur, Escape untuk batal"}},
    {"Right click or Delete clears the key", {u"Clic droit ou Suppr pour effacer la touche", u"Rechtsklick oder Entf löscht die Taste", u"Clic destro o Canc per cancellare il tasto", u"Clic derecho o Supr para borrar la tecla", u"Klik kanan atau Delete untuk menghapus tombol"}},

    // the touch layout editor
    {"RESET", {{}, {}, {}, {}, u"Atur ulang"}},
    {"CANCEL", {{}, {}, {}, {}, u"Batal"}},
    {"DONE", {{}, {}, {}, {}, u"Selesai"}},
    {"HIDE", {{}, {}, {}, {}, u"Sembunyikan"}},
    {"SHOW", {{}, {}, {}, {}, u"Tampilkan"}},
    {"TAP A CONTROL, THEN HIDE OR SHOW", {{}, {}, {}, {}, u"Ketuk kontrol, lalu sembunyikan atau tampilkan"}},
    {"DRAG A CONTROL TO MOVE IT", {{}, {}, {}, {}, u"Seret kontrol untuk memindahkannya"}},
};

bool Same(std::string_view a, std::string_view b) {
    auto upper = [](char c) { return char(std::toupper(uint8_t(c))); };
    return a.size() == b.size() && std::equal(a.begin(), a.end(), b.begin(), [&](char x, char y) {
               return upper(x) == upper(y);
           });
}

bool WordChar(char c) { return std::isalnum(uint8_t(c)) != 0; }

// the language the game booted in, -1 for English or one this disc cannot boot in
int Language() {
    static const int language = [] {
        if (!game::LanguageAvailable(game::BootLanguage())) return -1;
        auto at = std::find(std::begin(game::kLanguages), std::end(game::kLanguages), game::BootLanguage());
        return at == std::end(game::kLanguages) ? -1 : int(at - std::begin(game::kLanguages)) - 1;
    }();
    return language;
}

// null where the entry has none in this language, so the English shows
const char16_t* Translation(std::string_view english) {
    for (const Entry& e : kEntries)
        if (Same(e.english, english)) return e.text[Language()].empty() ? nullptr : e.text[Language()].data();
    return nullptr;
}

// the longest phrase with a translation from text[at], at a word start; end set past it
const char16_t* PhraseAt(std::string_view text, size_t at, size_t& end) {
    if (at && WordChar(text[at - 1])) return nullptr;
    for (end = text.size(); end > at; end--) {
        if (end < text.size() && WordChar(text[end])) continue;
        if (const char16_t* found = Translation(text.substr(at, end - at))) return found;
    }
    return nullptr;
}

// latin 1 lower case to upper; 0xF7 is the division sign
char16_t Upper(char16_t c) {
    bool lower = (c >= u'a' && c <= u'z') || (c >= 0xE0 && c <= 0xFE && c != 0xF7);
    return lower ? char16_t(c - 0x20) : c;
}

void AppendUtf8(std::string& out, char16_t c) {
    if (c < 0x80) {
        out += char(c);
    } else if (c < 0x800) {
        out += char(0xC0 | c >> 6);
        out += char(0x80 | (c & 0x3F));
    } else {
        out += char(0xE0 | c >> 12);
        out += char(0x80 | ((c >> 6) & 0x3F));
        out += char(0x80 | (c & 0x3F));
    }
}

}  // namespace

std::string app::Ui(std::string_view text, bool caps) {
    if (Language() < 0) return std::string(text);
    // the panel's thread and the game's
    static std::mutex lock;
    static std::map<std::string, std::string> cache;
    std::lock_guard guard(lock);
    std::string key = std::string(text) + (caps ? "\1" : "\2");
    if (auto it = cache.find(key); it != cache.end()) return it->second;
    std::string out;
    size_t i = 0;
    while (i < text.size()) {
        size_t end = 0;
        const char16_t* found = PhraseAt(text, i, end);
        if (!found) {
            out += text[i++];
            continue;
        }
        for (; *found; found++) AppendUtf8(out, caps ? Upper(*found) : *found);
        i = end;
    }
    return cache[key] = out;
}
