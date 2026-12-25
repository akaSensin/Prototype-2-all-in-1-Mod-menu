#pragma once

namespace I18n {

enum Lang : int {
    LANG_EN = 0,
    LANG_AR = 1, // Egyptian Arabic
    LANG_RU = 2, // Russian
    LANG_PT = 3, // Portuguese
    LANG_ES = 4, // Spanish
    LANG_DE = 5, // German
    LANG_TR = 6, // Turkish
    LANG_COUNT = 7
};

enum StrId : int {
    S_TITLE = 0,
    S_TAB_PLAYER,
    S_TAB_WORLD,
    S_TAB_VEHICLE,
    S_TAB_CAMERA,
    S_TAB_POSTCYCLE,
    S_TAB_UPDATE,
    S_GOD_MODE,
    S_JUMP_MULT,
    S_PUNCH_MULT,
    S_BOOST_UNATTR,
    S_NO_POLICE,
    S_NO_VEHICLES,
    S_NO_PEDS,
    S_TIME_OF_DAY,
    S_LOCK_TIME,
    S_TIME_SPEED,
    S_ENTER_VEH_BTN,
    S_EXIT_VEH_BTN,
    S_CAR_SPEED,
    S_TANK_SPEED,
    S_ENTER_RADIUS,
    S_PHOTO_MODE,
    S_WORLD_PAUSE,
    S_DISABLE_HUD,
    S_UNLOCK_FPS,
    S_FPS_CAMERA,
    S_CAM_LEFT_RIGHT,
    S_FPS_HEIGHT,
    S_FPS_FORWARD,
    S_CUSTOM_FOV,
    S_FOV_DEG,
    S_PHOTO_SPEED,
    S_CAPTURE_PNG,
    S_RESET_CAMERA,
    S_POST_ENABLE,
    S_RED,
    S_GREEN,
    S_BLUE,
    S_BRIGHTNESS,
    S_CONTRAST,
    S_SATURATION,
    S_VIGNETTE,
    S_EXPOSURE,
    S_COPY_CODE,
    S_PASTE_CODE,
    S_PRESET_DEFAULT,
    S_PRESET_WARM,
    S_PRESET_NOIR,
    S_PRESET_COLD,
    S_PRESET_INFECTED,
    S_PRESET_VIVID,
    S_UPDATE_MOD,
    S_GITHUB,
    S_LANGUAGE,
    S_COUNT
};

inline bool IsRTL(int lang) {
    return lang == LANG_AR;
}

inline const wchar_t* GetLangCode(int lang) {
    static const wchar_t* kCodes[LANG_COUNT] = {
        L"EN", L"AR", L"RU", L"PT", L"ES", L"DE", L"TR"
    };
    if (lang < 0 || lang >= LANG_COUNT) return L"EN";
    return kCodes[lang];
}

inline const wchar_t* GetLangName(int lang) {
    static const wchar_t* kNames[LANG_COUNT] = {
        L"English",
        L"\u0627\u0644\u0639\u0631\u0628\u064a\u0629 (\u0645\u0635\u0631)",
        L"\u0420\u0443\u0441\u0441\u043a\u0438\u0439",
        L"Portugu\u00eas",
        L"Espa\u00f1ol",
        L"Deutsch",
        L"T\u00fcrk\u00e7e"
    };
    if (lang < 0 || lang >= LANG_COUNT) return L"English";
    return kNames[lang];
}

inline const wchar_t* Tr(int lang, StrId id) {
    if (lang < 0 || lang >= LANG_COUNT) lang = LANG_EN;
    if (id < 0 || id >= S_COUNT) return L"";

    static const wchar_t* kTable[LANG_COUNT][S_COUNT] = {
        // 0: English
        {
            L"Prototype 2 Mod",
            L"Player", L"World", L"Vehicle", L"Camera", L"Postcycle", L"Update",
            L"God Mode", L"Jump Height Multiplier", L"Punch / Attack Multiplier", L"Boost Unattributed Hits",
            L"No Police / Disable Army", L"No Vehicles (Incl. Army)", L"No NPCs / Pedestrians",
            L"Time of Day (Hours)", L"Lock Time of Day", L"Time Speed Multiplier",
            L"Enter Nearest Car / Tank  [F7]", L"Exit Vehicle  [F7]",
            L"Car Max Speed (m/s)", L"Tank Max Speed (m/s)", L"Enter Radius (m)",
            L"Photo Mode (Free Cam + Pause + No HUD)", L"Game World Pause", L"Disable HUD",
            L"Remove 60 FPS Lock",
            L"FPS Camera (First-Person)", L"Camera Left / Right", L"FPS Eye Height", L"FPS Forward",
            L"Custom FOV", L"FOV (Degrees)", L"Photo Camera Move Speed", L"Capture PNG  [F12]", L"Reset Camera",
            L"Enable Postcycle Color Editor",
            L"Red", L"Green", L"Blue", L"Brightness", L"Contrast", L"Saturation", L"Vignette", L"Exposure",
            L"Copy Share Code", L"Paste Share Code",
            L"Default", L"Warm", L"Noir", L"Cold", L"Infected", L"Vivid",
            L"Update mod", L"Github", L"Language"
        },
        // 1: Egyptian Arabic
        {
            L"\u0645\u0648\u062f \u0628\u0631\u0648\u062a\u0648\u062a\u0627\u064a\u0628 2",
            L"\u0627\u0644\u0644\u0627\u0639\u0628",
            L"\u0627\u0644\u0639\u0627\u0644\u0645",
            L"\u0627\u0644\u0639\u0631\u0628\u064a\u0627\u062a",
            L"\u0627\u0644\u0643\u0627\u0645\u064a\u0631\u0627",
            L"\u0627\u0644\u0623\u0644\u0648\u0627\u0646",
            L"\u0627\u0644\u062a\u062d\u062f\u064a\u062b",
            L"\u0639\u062f\u0645 \u0627\u0644\u0645\u0648\u062a",
            L"\u0642\u0648\u0629 \u0627\u0644\u0646\u0637\u0629",
            L"\u0642\u0648\u0629 \u0627\u0644\u0636\u0631\u0628 \u0648\u0627\u0644\u0647\u062c\u0648\u0645",
            L"\u062a\u0642\u0648\u064a\u0629 \u0643\u0644 \u0627\u0644\u0636\u0631\u0628\u0627\u062a",
            L"\u0645\u0641\u064a\u0634 \u062c\u064a\u0634 \u0623\u0648 \u0634\u0631\u0637\u0629",
            L"\u0645\u0641\u064a\u0634 \u0639\u0631\u0628\u064a\u0627\u062a (\u062d\u062a\u0649 \u0627\u0644\u062c\u064a\u0634)",
            L"\u0645\u0641\u064a\u0634 \u0646\u0627\u0633 \u0641\u064a \u0627\u0644\u0634\u0627\u0631\u0639",
            L"\u0648\u0642\u062a \u0627\u0644\u064a\u0648\u0645 (\u0633\u0627\u0639\u0627\u062a)",
            L"\u062a\u062b\u0628\u064a\u062a \u0627\u0644\u0648\u0642\u062a",
            L"\u0633\u0631\u0639\u0629 \u0627\u0644\u0648\u0642\u062a",
            L"\u0627\u0631\u0643\u0628 \u0623\u0642\u0631\u0628 \u0639\u0631\u0628\u064a\u0629 / \u062f\u0628\u0627\u0628\u0629  [F7]",
            L"\u0627\u0646\u0632\u0644 \u0645\u0646 \u0627\u0644\u0639\u0631\u0628\u064a\u0629  [F7]",
            L"\u0633\u0631\u0639\u0629 \u0627\u0644\u0639\u0631\u0628\u064a\u0629",
            L"\u0633\u0631\u0639\u0629 \u0627\u0644\u062f\u0628\u0627\u0628\u0629",
            L"\u0645\u0633\u0627\u0641\u0629 \u0627\u0644\u0631\u0643\u0648\u0628",
            L"\u0648\u0636\u0639 \u0627\u0644\u062a\u0635\u0648\u064a\u0631 (\u0643\u0627\u0645\u064a\u0631\u0627 \u062d\u0631\u0629 + \u0648\u0642\u0641)",
            L"\u0648\u0642\u0641 \u0627\u0644\u0639\u0627\u0644\u0645",
            L"\u0625\u062e\u0641\u0627\u0621 \u0627\u0644\u0648\u0627\u062c\u0647\u0629 (HUD)",
            L"\u0641\u0643 \u0642\u0641\u0644 \u0627\u0644\u0640 60 \u0641\u0631\u064a\u0645 (FPS)",
            L"\u0643\u0627\u0645\u064a\u0631\u0627 \u0645\u0646\u0638\u0648\u0631 \u0623\u0648\u0644 (FPS)",
            L"\u0643\u0627\u0645\u064a\u0631\u0627 \u064a\u0645\u064a\u0646 / \u0634\u0645\u0627\u0644",
            L"\u0627\u0631\u062a\u0641\u0627\u0639 \u0643\u0627\u0645\u064a\u0631\u0627 FPS",
            L"\u062a\u0642\u062f\u064a\u0645 \u0643\u0627\u0645\u064a\u0631\u0627 FPS",
            L"\u062a\u0639\u062f\u064a\u0644 \u0632\u0627\u0648\u064a\u0629 \u0627\u0644\u0631\u0624\u064a\u0629 (FOV)",
            L"\u0632\u0627\u0648\u064a\u0629 \u0627\u0644\u0631\u0624\u064a\u0629",
            L"\u0633\u0631\u0639\u0629 \u0643\u0627\u0645\u064a\u0631\u0627 \u0627\u0644\u062a\u0635\u0648\u064a\u0631",
            L"\u0635\u0648\u0651\u0631 \u0627\u0644\u0634\u0627\u0634\u0629 PNG  [F12]",
            L"\u0625\u0639\u0627\u062f\u0629 \u0636\u0628\u0637 \u0627\u0644\u0643\u0627\u0645\u064a\u0631\u0627",
            L"\u062a\u0634\u063a\u064a\u0644 \u0645\u062d\u0631\u0631 \u0627\u0644\u0623\u0644\u0648\u0627\u0646",
            L"\u0623\u062d\u0645\u0631", L"\u0623\u062e\u0636\u0631", L"\u0623\u0632\u0631\u0642",
            L"\u0627\u0644\u0633\u0637\u0648\u0639", L"\u0627\u0644\u062a\u0628\u0627\u064a\u0646", L"\u0627\u0644\u062a\u0634\u0628\u0639", L"\u0627\u0644\u062d\u0648\u0627\u0641", L"\u0627\u0644\u0625\u0636\u0627\u0621\u0629",
            L"\u0646\u0633\u062e \u0643\u0648\u062f \u0627\u0644\u0623\u0644\u0648\u0627\u0646", L"\u0644\u0635\u0642 \u0643\u0648\u062f \u0627\u0644\u0623\u0644\u0648\u0627\u0646",
            L"\u0639\u0627\u062f\u064a", L"\u062f\u0627\u0641\u064a", L"\u0623\u0633\u0648\u062f", L"\u0628\u0627\u0631\u062f", L"\u0645\u0635\u0627\u0628", L"\u0632\u0627\u0647\u064a",
            L"Update mod", L"Github", L"\u0627\u0644\u0644\u063a\u0629"
        },
        // 2: Russian
        {
            L"\u041c\u043e\u0434 Prototype 2",
            L"\u0418\u0433\u0440\u043e\u043a", L"\u041c\u0438\u0440", L"\u0410\u0432\u0442\u043e", L"\u041a\u0430\u043c\u0435\u0440\u0430", L"\u0426\u0432\u0435\u0442", L"\u041e\u0431\u043d\u043e\u0432.",
            L"\u0411\u0435\u0441\u0441\u043c\u0435\u0440\u0442\u0438\u0435", L"\u041c\u043d\u043e\u0436\u0438\u0442\u0435\u043b\u044c \u043f\u0440\u044b\u0436\u043a\u0430", L"\u041c\u043d\u043e\u0436\u0438\u0442\u0435\u043b\u044c \u0443\u0440\u043e\u043d\u0430", L"\u0423\u0441\u0438\u043b\u0438\u0442\u044c \u0432\u0441\u0435 \u0443\u0434\u0430\u0440\u044b",
            L"\u0411\u0435\u0437 \u0430\u0440\u043c\u0438\u0438 \u0438 \u043f\u043e\u043b\u0438\u0446\u0438\u0438", L"\u0423\u0431\u0440\u0430\u0442\u044c \u0442\u0440\u0430\u043d\u0441\u043f\u043e\u0440\u0442", L"\u0423\u0431\u0440\u0430\u0442\u044c \u043f\u0435\u0448\u0435\u0445\u043e\u0434\u043e\u0432",
            L"\u0412\u0440\u0435\u043c\u044f \u0441\u0443\u0442\u043e\u043a (\u0447\u0430\u0441\u044b)", L"\u0417\u0430\u043c\u043e\u0440\u043e\u0437\u0438\u0442\u044c \u0432\u0440\u0435\u043c\u044f", L"\u0421\u043a\u043e\u0440\u043e\u0441\u0442\u044c \u0432\u0440\u0435\u043c\u0435\u043d\u0438",
            L"\u0421\u0435\u0441\u0442\u044c \u0432 \u0430\u0432\u0442\u043e / \u0442\u0430\u043d\u043a  [F7]", L"\u0412\u044b\u0439\u0442\u0438 \u0438\u0437 \u0430\u0432\u0442\u043e  [F7]",
            L"\u0421\u043a\u043e\u0440\u043e\u0441\u0442\u044c \u0430\u0432\u0442\u043e", L"\u0421\u043a\u043e\u0440\u043e\u0441\u0442\u044c \u0442\u0430\u043d\u043a\u0430", L"\u0420\u0430\u0434\u0438\u0443\u0441 \u043f\u043e\u0441\u0430\u0434\u043a\u0438",
            L"\u0424\u043e\u0442\u043e\u0440\u0435\u0436\u0438\u043c (\u043a\u0430\u043c\u0435\u0440\u0430 + \u043f\u0430\u0443\u0437\u0430)", L"\u041f\u0430\u0443\u0437\u0430 \u043c\u0438\u0440\u0430", L"\u0421\u043a\u0440\u044b\u0442\u044c HUD",
            L"\u0421\u043d\u044f\u0442\u044c \u043b\u0438\u043c\u0438\u0442 60 FPS",
            L"FPS \u041a\u0430\u043c\u0435\u0440\u0430 (\u043e\u0442 1-\u0433\u043e \u043b\u0438\u0446\u0430)", L"\u041a\u0430\u043c\u0435\u0440\u0430 \u0432\u043b\u0435\u0432\u043e / \u0432\u043f\u0440\u0430\u0432\u043e", L"FPS \u0412\u044b\u0441\u043e\u0442\u0430", L"FPS \u0412\u043f\u0435\u0440\u0451\u0434",
            L"\u0421\u0432\u043e\u0439 FOV", L"\u0423\u0433\u043e\u043b \u043e\u0431\u0437\u043e\u0440\u0430 (FOV)", L"\u0421\u043a\u043e\u0440\u043e\u0441\u0442\u044c \u0444\u043e\u0442\u043e\u043a\u0430\u043c\u0435\u0440\u044b", L"\u0421\u043a\u0440\u0438\u043d\u0448\u043e\u0442 PNG  [F12]", L"\u0421\u0431\u0440\u043e\u0441 \u043a\u0430\u043c\u0435\u0440\u044b",
            L"\u0412\u043a\u043b\u044e\u0447\u0438\u0442\u044c \u0440\u0435\u0434\u0430\u043a\u0442\u043e\u0440 \u0446\u0432\u0435\u0442\u0430",
            L"\u041a\u0440\u0430\u0441\u043d\u044b\u0439", L"\u0417\u0435\u043b\u0451\u043d\u044b\u0439", L"\u0421\u0438\u043d\u0438\u0439",
            L"\u042f\u0440\u043a\u043e\u0441\u0442\u044c", L"\u041a\u043e\u043d\u0442\u0440\u0430\u0441\u0442", L"\u041d\u0430\u0441\u044b\u0449.", L"\u0412\u0438\u043d\u044c\u0435\u0442\u043a\u0430", L"\u042d\u043a\u0441\u043f\u043e\u0437.",
            L"\u041a\u043e\u043f\u0438\u0440\u043e\u0432\u0430\u0442\u044c \u043a\u043e\u0434", L"\u0412\u0441\u0442\u0430\u0432\u0438\u0442\u044c \u043a\u043e\u0434",
            L"\u0421\u0442\u0430\u043d\u0434.", L"\u0422\u0451\u043f\u043b\u044b\u0439", L"\u041d\u0443\u0430\u0440", L"\u0425\u043e\u043b\u043e\u0434", L"\u0412\u0438\u0440\u0443\u0441", L"\u042f\u0440\u043a\u0438\u0439",
            L"Update mod", L"Github", L"\u042f\u0437\u044b\u043a"
        },
        // 3: Portuguese
        {
            L"Mod Prototype 2",
            L"Jogador", L"Mundo", L"Ve\u00edculo", L"C\u00e2mera", L"Cores", L"Update",
            L"Modo Deus", L"Multiplicador de Pulo", L"Multiplicador de Ataque", L"Refor\u00e7ar Todos os Golpes",
            L"Sem Pol\u00edcia / Ex\u00e9rcito", L"Sem Ve\u00edculos (Incl. Ex\u00e9rcito)", L"Sem NPCs / Pedestres",
            L"Hora do Dia (Horas)", L"Travar Hora do Dia", L"Velocidade do Tempo",
            L"Entrar no Carro / Tanque  [F7]", L"Sair do Ve\u00edculo  [F7]",
            L"Vel. M\u00e1x. Carro", L"Vel. M\u00e1x. Tanque", L"Raio de Entrada",
            L"Modo Foto (C\u00e2mera Livre + Pausa)", L"Pausar Mundo", L"Ocultar HUD",
            L"Remover Trava de 60 FPS",
            L"C\u00e2mera FPS (1\u00aa Pessoa)", L"C\u00e2mera Esq. / Dir.", L"Altura FPS", L"Frente FPS",
            L"FOV Personalizado", L"FOV (Graus)", L"Velocidade da C\u00e2mera Foto", L"Capturar PNG  [F12]", L"Resetar C\u00e2mera",
            L"Ativar Editor de Cores",
            L"Vermelho", L"Verde", L"Azul", L"Brilho", L"Contraste", L"Satura\u00e7\u00e3o", L"Vinheta", L"Exposi\u00e7\u00e3o",
            L"Copiar C\u00f3digo", L"Colar C\u00f3digo",
            L"Padr\u00e3o", L"Quente", L"Noir", L"Frio", L"Infectado", L"V\u00edvido",
            L"Update mod", L"Github", L"Idioma"
        },
        // 4: Spanish
        {
            L"Mod Prototype 2",
            L"Jugador", L"Mundo", L"Veh\u00edculo", L"C\u00e1mara", L"Colores", L"Update",
            L"Modo Dios", L"Multiplicador de Salto", L"Multiplicador de Ataque", L"Potenciar Todos los Golpes",
            L"Sin Polic\u00eda / Ej\u00e9rcito", L"Sin Veh\u00edculos (Incl. Ej\u00e9rcito)", L"Sin NPCs / Peatones",
            L"Hora del D\u00eda (Horas)", L"Bloquear Hora", L"Velocidad del Tiempo",
            L"Entrar al Coche / Tanque  [F7]", L"Salir del Veh\u00edculo  [F7]",
            L"Vel. M\u00e1x. Coche", L"Vel. M\u00e1x. Tanque", L"Radio de Entrada",
            L"Modo Foto (C\u00e1mara Libre + Pausa)", L"Pausar Mundo", L"Ocultar HUD",
            L"Quitar L\u00edmite de 60 FPS",
            L"C\u00e1mara FPS (1\u00aa Persona)", L"C\u00e1mara Izq. / Der.", L"Altura FPS", L"Adelante FPS",
            L"FOV Personalizado", L"FOV (Grados)", L"Velocidad C\u00e1mara Foto", L"Capturar PNG  [F12]", L"Restablecer C\u00e1mara",
            L"Activar Editor de Colores",
            L"Rojo", L"Verde", L"Azul", L"Brillo", L"Contraste", L"Saturaci\u00f3n", L"Vi\u00f1eta", L"Exposici\u00f3n",
            L"Copiar C\u00f3digo", L"Pegar C\u00f3digo",
            L"Normal", L"C\u00e1lido", L"Noir", L"Fr\u00edo", L"Infectado", L"V\u00edvido",
            L"Update mod", L"Github", L"Idioma"
        },
        // 5: German
        {
            L"Prototype 2 Mod",
            L"Spieler", L"Welt", L"Fahrzeug", L"Kamera", L"Farben", L"Update",
            L"Gott-Modus", L"Sprungh\u00f6he-Multiplikator", L"Angriffs-Multiplikator", L"Alle Treffer verst\u00e4rken",
            L"Keine Polizei / Armee", L"Keine Fahrzeuge (Inkl. Armee)", L"Keine NPCs / Passanten",
            L"Tageszeit (Stunden)", L"Zeit sperren", L"Zeitgeschwindigkeit",
            L"In Auto / Panzer einsteigen  [F7]", L"Fahrzeug verlassen  [F7]",
            L"Auto Max. Tempo", L"Panzer Max. Tempo", L"Einstiegsradius",
            L"Fotomodus (Freie Kamera + Pause)", L"Welt pausieren", L"HUD ausblenden",
            L"60 FPS-Sperre entfernen",
            L"FPS-Kamera (Ego-Perspektive)", L"Kamera Links / Rechts", L"FPS-H\u00f6he", L"FPS-Vorne",
            L"Eigenes FOV", L"FOV (Grad)", L"Fotokamera-Tempo", L"PNG-Screenshot  [F12]", L"Kamera zur\u00fccksetzen",
            L"Postcycle-Farbeditor aktivieren",
            L"Rot", L"Gr\u00fcn", L"Blau", L"Helligkeit", L"Kontrast", L"S\u00e4ttigung", L"Vignette", L"Belichtung",
            L"Code kopieren", L"Code einf\u00fcgen",
            L"Standard", L"Warm", L"Noir", L"Kalt", L"Infiziert", L"Lebhaft",
            L"Update mod", L"Github", L"Sprache"
        },
        // 6: Turkish
        {
            L"Prototype 2 Modu",
            L"Oyuncu", L"D\u00fcnya", L"Ara\u00e7", L"Kamera", L"Renkler", L"Update",
            L"Tanr\u0131 Modu", L"Z\u0131plama \u00c7arpan\u0131", L"Sald\u0131r\u0131 G\u00fcc\u00fc \u00c7arpan\u0131", L"T\u00fcm Vuru\u015flar\u0131 G\u00fc\u00e7lendir",
            L"Polis / Ordu Yok", L"Ara\u00e7 Yok (Ordu Dahil)", L"NPC / Yayalar Yok",
            L"G\u00fcn\u00fcn Saati", L"Saati Kilitle", L"Zaman H\u0131z\u0131 \u00c7arpan\u0131",
            L"En Yak\u0131n Araca / Tanka Bin  [F7]", L"Ara\u00e7tan \u0130n  [F7]",
            L"Araba Maks. H\u0131z", L"Tank Maks. H\u0131z", L"Bini\u015f Mesafesi",
            L"Foto\u011fraf Modu (Serbest Kamera)", L"D\u00fcnyay\u0131 Duraklat", L"HUD Gizle",
            L"60 FPS Kilidini Kald\u0131r",
            L"FPS Kamera (Birinci \u015eah\u0131s)", L"Kamera Sol / Sa\u011f", L"FPS Y\u00fckseklik", L"FPS \u0130leri",
            L"\u00d6zel FOV", L"FOV (Derece)", L"Foto Kamera H\u0131z\u0131", L"PNG Ekran G\u00f6r\u00fcnt\u00fcs\u00fc  [F12]", L"Kameray\u0131 S\u0131f\u0131rla",
            L"Postcycle Renk D\u00fczenleyici",
            L"K\u0131rm\u0131z\u0131", L"Ye\u015fil", L"Mavi", L"Parlakl\u0131k", L"Kontrast", L"Doygunluk", L"Vinyet", L"Pozlama",
            L"Kodu Kopyala", L"Kodu Yap\u0131\u015ft\u0131r",
            L"Varsay\u0131lan", L"S\u0131cak", L"Noir", L"So\u011fuk", L"Enfekte", L"Canl\u0131",
            L"Update mod", L"Github", L"Dil"
        }
    };

    return kTable[lang][id];
}

} // namespace I18n
