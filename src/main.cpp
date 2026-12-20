#include <M5Unified.h>
#include <Preferences.h>
#include <math.h>

Preferences prefs;

constexpr uint16_t RGB(uint8_t r, uint8_t g, uint8_t b) {
    return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

// ---------- SPRITES ----------
const char* const spr_pistol[12] = {
"..............................",
"..............................",
"..............+###............",
"...........++#####+...........",
".........#################....",
".........+##################..",
".........###########------....",
"..........##--#...............",
"..........##..#...............",
"..........##..#...............",
"..........##--#...............",
".............................."
};

const char* const spr_rifle[12] = {
"..............................",
"..............................",
"..............+###+...........",
"...........+++######++........",
".....++++###############*+....",
"...+++########################",
"..#--##############--------...",
".....##--#....##..............",
"......##..#...##..............",
"......##..#...##..............",
".......#..#...................",
".............................."
};

const char* const spr_sniper[12] = {
"..............................",
"........+++ooo++..............",
".......+#######+..............",
"........+++###++..............",
"......++##########++..........",
"....++##################++++..",
"..++##########################",
"..#--#############--------....",
"....##..#.....##..............",
"....##..#.....##..............",
".....#..#......#..............",
".............................."
};

const char* const spr_smg[12] = {
"..............................",
"..............................",
"...........++++...............",
"........++######++............",
"......++###########+++........",
".....+###############+........",
".....#####------#######.......",
"......##--#....##.............",
".......#..#....##.............",
".......#..#....##.............",
"..............................",
".............................."
};

const char* const spr_shotgun[12] = {
"..............................",
"..............................",
"..............................",
"...........+++++++++..........",
".....+++++##############++++..",
"...++#########################",
"..#--###########------------..",
".....##--#....###.............",
"......##..#....##.............",
".......#..#.....#.............",
"..............................",
".............................."
};

const char* const spr_knife[12] = {
"..............................",
"...............+++............",
".............++###+...........",
"...........++#####*+..........",
".........++######**+..........",
".......++######**+............",
"......+#####**+...............",
".....+###*+...................",
"....+##+......................",
"...+##+.......................",
"...+#+........................",
".............................."
};

const char* const spr_bot[26] = {
".......+++++++........",
".....++#######++......",
"....+###########+.....",
"....+###*###+.....",
"....+###*###+.....",
"....+###########+.....",
".....+#########+......",
"......+#######+.......",
"....+++#######+++.....",
"...+####+###+####+....",
"...+####+###+####+....",
"...+#-##+###+##-#+....",
"...+#-##+###+##-#+....",
"...+#-##+###+##-#+....",
"...+####+###+####+....",
"....+++++###+++++.....",
".........g+g..........",
".........ggg..........",
".........ggg..........",
"........++#++.........",
".......+##+##+........",
".......+##+##+........",
".......+##+##+........",
".......+##+##+........",
".......+##+##+........",
"......++#+++##++......"
};

// ---------- DATA ----------
enum Rarity { COMMON, UNCOMMON, RARE, EPIC, LEGENDARY };
const char* rarityNames[] = {"MIL-SPEC","RESTRICTED","CLASSIFIED","COVERT","GOLD"};

uint16_t rarityColor(Rarity r) {
    switch(r) {
        case COMMON:    return RGB(90,160,240);
        case UNCOMMON:  return RGB(130,90,240);
        case RARE:      return RGB(230,80,220);
        case EPIC:      return RGB(255,70,70);
        case LEGENDARY: return RGB(255,200,50);
    }
    return TFT_WHITE;
}

struct Skin {
    const char* name;
    const char* weapon;
    Rarity rarity;
    int sprId;
    int value;
    uint16_t cBase, cHi, cLo, cAcc;
};

Skin allSkins[] = {
    {"P250 Sand Dune",      "P250",     COMMON,    0, 80,   RGB(180,160,110), RGB(220,200,150), RGB(110,95,60),   RGB(90,80,50)},
    {"Nova Walnut",         "NOVA",     COMMON,    4, 110,  RGB(140,90,45),   RGB(190,130,70),  RGB(85,50,20),    RGB(60,35,15)},
    {"USP-S Kill Confirmed","USP-S",    UNCOMMON,  0, 220,  RGB(70,150,230),  RGB(130,200,255), RGB(35,80,140),   RGB(255,80,80)},
    {"MP9 Storm",           "MP9",      UNCOMMON,  3, 240,  RGB(75,135,210),  RGB(130,190,255), RGB(35,75,130),   RGB(230,230,240)},
    {"AK-47 Redline",       "AK-47",    RARE,      1, 450,  RGB(210,45,45),   RGB(255,95,95),   RGB(110,20,20),   RGB(30,30,35)},
    {"Glock Fade",          "GLOCK",    RARE,      0, 420,  RGB(180,90,250),  RGB(255,150,220), RGB(95,45,150),   RGB(80,180,255)},
    {"M4A4 Asiimov",        "M4A4",     EPIC,      1, 850,  RGB(240,240,245), RGB(255,255,255), RGB(150,150,160), RGB(255,130,30)},
    {"Desert Eagle Blaze",  "DEAGLE",   EPIC,      0, 900,  RGB(240,110,30),  RGB(255,180,60),  RGB(130,50,10),   RGB(255,230,120)},
    {"AWP Dragon Lore",     "AWP",      LEGENDARY, 2, 2500, RGB(235,190,55),  RGB(255,230,120), RGB(130,95,20),   RGB(50,160,90)},
    {"Karambit Doppler",    "KARAMBIT", LEGENDARY, 5, 2800, RGB(240,60,190),  RGB(255,140,240), RGB(130,25,100),  RGB(70,180,255)},
};
const int SKIN_COUNT = 10;

const char* const* getWeaponSprite(int id) {
    switch(id) {
        case 0: return spr_pistol;
        case 1: return spr_rifle;
        case 2: return spr_sniper;
        case 3: return spr_smg;
        case 4: return spr_shotgun;
        default: return spr_knife;
    }
}

struct CaseData {
    const char* name;
    int cost;
    int pool[5];
    int weights[5];
    uint16_t accent;
};

CaseData cases[] = {
    {"DUST CASE",    100, {0,1,2,4,5}, {40,30,20,8,2},  RGB(70,120,180)},
    {"MIRAGE CASE",  250, {2,3,4,6,8}, {35,25,25,10,5}, RGB(160,80,200)},
    {"INFERNO CASE", 500, {4,6,7,8,9}, {30,25,22,15,8}, RGB(220,140,40)},
};
const int CASE_COUNT = 3;

struct Enemy { const char* name; int hp; int dmg; int accuracy; };
Enemy dustEnemies[] = {
    {"ALPHA", 55, 9, 60},
    {"BRAVO", 65, 11, 65},
    {"CHARLIE", 75, 12, 70}
};
Enemy mirageEnemies[] = {
    {"DELTA", 65, 11, 65},
    {"ECHO", 75, 13, 70},
    {"FOXTROT", 85, 14, 75},
    {"GOLF", 95, 15, 75}
};
Enemy infernoEnemies[] = {
    {"HOTEL", 80, 13, 70},
    {"INDIA", 90, 15, 75},
    {"JULIET", 100, 16, 78},
    {"KILO", 110, 18, 80},
    {"LIMA", 130, 20, 82}
};

struct MapData {
    const char* name;
    Enemy* enemies;
    int count;
    int reward;
    uint16_t sky1, sky2, floorCol, wallCol, accent;
};

MapData maps[] = {
    {"DUST II", dustEnemies, 3, 250,
        RGB(55,70,105), RGB(190,165,110), RGB(135,110,65), RGB(90,75,45), RGB(240,200,90)},
    {"MIRAGE", mirageEnemies, 4, 450,
        RGB(90,55,100), RGB(235,160,90), RGB(130,80,45), RGB(85,50,30), RGB(255,150,60)},
    {"INFERNO", infernoEnemies, 5, 700,
        RGB(60,25,25), RGB(200,90,60), RGB(80,40,35), RGB(50,25,25), RGB(255,80,50)},
};
const int MAP_COUNT = 3;

// ---------- STATE ----------
enum Screen {
    SCREEN_MENU, SCREEN_CASES, SCREEN_OPENING,
    SCREEN_INVENTORY, SCREEN_MAPS, SCREEN_BATTLE,
    SCREEN_VICTORY, SCREEN_DEFEAT, SCREEN_SHOP
};
Screen current = SCREEN_MENU;

int menuSel = 0, caseSel = 0, mapSel = 0, invSel = 0, shopSel = 0;
int playerCredits = 800;
int playerHP = 100;
int playerArmor = 50;
int totalKills = 0;
int totalCases = 0;
int bestSkin = -1;
int inventory[20] = {0};
int invCount = 0;

int upArmor = 0, upDamage = 0, upLuck = 0, upMed = 0;
int equippedSkin = 4;

int currentMap = 0, currentEnemyIdx = 0, enemyHP = 0;
int healLeft = 1;

int openResult = 0;
unsigned long openStart = 0;
bool openDone = false;
int lastTickSlot = -1;
unsigned long hitFlashUntil = 0;
unsigned long tracerUntil = 0;
unsigned long popupUntil = 0;
int popupVal = 0;
bool popupHead = false;
bool popupMiss = false;
unsigned long lastFrame = 0;

// ---------- FORWARD DECLARATIONS ----------
void drawMenu();
void drawCases();
void drawInventory();
void drawMaps();
void drawBattle();
void drawShop();
void drawOpeningStatic();
void drawOpeningDynamic();

// ---------- SOUND ----------
void sfx(int freq, int ms) { M5.Speaker.tone(freq, ms); }
void sfxShoot() { sfx(320, 40); }
void sfxHeadshot() { sfx(1200, 40); sfx(1600, 50); }
void sfxHit() { sfx(220, 40); }
void sfxTick() { sfx(900, 10); }
void sfxWin() { sfx(660, 60); sfx(880, 80); sfx(1320, 100); }
void sfxLose() { sfx(300, 80); sfx(180, 120); }
void sfxOpen() { sfx(500, 40); sfx(700, 45); }

// ---------- PERSISTENCE ----------
void loadState() {
    prefs.begin("cs2", true);
    playerCredits = prefs.getInt("cred", 800);
    totalKills = prefs.getInt("kills", 0);
    totalCases = prefs.getInt("cases", 0);
    bestSkin = prefs.getInt("best", -1);
    upArmor = prefs.getInt("uArm", 0);
    upDamage = prefs.getInt("uDmg", 0);
    upLuck = prefs.getInt("uLuck", 0);
    upMed = prefs.getInt("uMed", 0);
    equippedSkin = prefs.getInt("equip", 4);
    if(equippedSkin < 0 || equippedSkin >= SKIN_COUNT) equippedSkin = 4;
    invCount = prefs.getInt("invC", 0);
    if(invCount > 20) invCount = 20;
    if(invCount < 0) invCount = 0;
    for(int i = 0; i < invCount; i++) {
        char k[8]; snprintf(k, sizeof(k), "i%d", i);
        inventory[i] = constrain(prefs.getInt(k, 0), 0, SKIN_COUNT - 1);
    }
    prefs.end();
}

void saveState() {
    prefs.begin("cs2", false);
    prefs.putInt("cred", playerCredits);
    prefs.putInt("kills", totalKills);
    prefs.putInt("cases", totalCases);
    prefs.putInt("best", bestSkin);
    prefs.putInt("uArm", upArmor);
    prefs.putInt("uDmg", upDamage);
    prefs.putInt("uLuck", upLuck);
    prefs.putInt("uMed", upMed);
    prefs.putInt("equip", equippedSkin);
    prefs.putInt("invC", invCount);
    for(int i = 0; i < invCount; i++) {
        char k[8]; snprintf(k, sizeof(k), "i%d", i);
        prefs.putInt(k, inventory[i]);
    }
    prefs.end();
}

void addSkin(int idx) {
    if(invCount < 20) inventory[invCount++] = idx;
    totalCases++;
    if(bestSkin < 0 || allSkins[idx].value > allSkins[bestSkin].value) bestSkin = idx;
    saveState();
}

// ---------- RENDER HELPERS ----------
void drawWeaponSprite(int sprId, int x, int y, int scale, const Skin& s) {
    const char* const* rows = getWeaponSprite(sprId);
    for(int r = 0; r < 12; r++) {
        const char* line = rows[r];
        for(int c = 0; c < 30; c++) {
            char ch = line[c];
            if(!ch) break;
            if(ch == '.') continue;
            uint16_t col = s.cBase;
            if(ch == '+') col = s.cHi;
            else if(ch == '-') col = s.cLo;
            else if(ch == '*') col = s.cAcc;
            else if(ch == 'o') col = RGB(80,220,255);
            M5.Display.fillRect(x + c * scale, y + r * scale, scale, scale, col);
        }
    }
}

void drawBotSprite(int x, int y, int scale, bool flash, uint16_t armorCol, uint16_t visorCol) {
    uint16_t cArm = flash ? TFT_WHITE : armorCol;
    uint16_t cHi  = flash ? TFT_YELLOW : RGB(180,195,210);
    uint16_t cLo  = flash ? TFT_RED : RGB(25,30,40);
    uint16_t cVis = flash ? TFT_RED : visorCol;
    uint16_t cGun = RGB(25,25,28);

    for(int r = 0; r < 26; r++) {
        const char* line = spr_bot[r];
        for(int c = 0; c < 22; c++) {
            char ch = line[c];
            if(!ch) break;
            if(ch == '.') continue;
            uint16_t col = cArm;
            if(ch == '+') col = cHi;
            else if(ch == '-') col = cLo;
            else if(ch == '*') col = cVis;
            else if(ch == 'g') col = cGun;
            M5.Display.fillRect(x + c * scale, y + r * scale, scale, scale, col);
        }
    }
}

void drawGradient(int y0, int y1, uint16_t top, uint16_t bot) {
    int h = max(1, y1 - y0 - 1);
    for(int y = y0; y < y1; y++) {
        float t = (float)(y - y0) / h;
        int r = ((top >> 11) & 31) * (1.0f - t) + ((bot >> 11) & 31) * t;
        int g = ((top >> 5) & 63) * (1.0f - t) + ((bot >> 5) & 63) * t;
        int b = (top & 31) * (1.0f - t) + (bot & 31) * t;
        uint16_t c = (uint16_t)((r << 11) | (g << 5) | b);
        M5.Display.drawFastHLine(0, y, 240, c);
    }
}

void drawHeader(const char* title) {
    M5.Display.fillRect(0, 0, 240, 16, RGB(14,18,26));
    M5.Display.drawFastHLine(0, 15, 240, RGB(70,90,120));
    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.setTextSize(1);
    M5.Display.setCursor(4, 4);
    M5.Display.print(title);
    M5.Display.setTextColor(RGB(90,255,150));
    M5.Display.setCursor(178, 4);
    M5.Display.printf("$%d", playerCredits);
}

void drawFooter(const char* left, const char* right) {
    M5.Display.fillRect(0, 121, 240, 14, RGB(14,18,26));
    M5.Display.setTextColor(RGB(255,220,80));
    M5.Display.setTextSize(1);
    M5.Display.setCursor(4, 124);
    M5.Display.print(left);
    if(right) {
        M5.Display.setCursor(150, 124);
        M5.Display.print(right);
    }
}

// ---------- MENU ----------
void drawMenu() {
    M5.Display.startWrite();
    drawGradient(0, 135, RGB(10,14,26), RGB(40,20,50));
    M5.Display.setTextColor(RGB(255,90,40));
    M5.Display.setTextSize(2);
    M5.Display.setCursor(62, 5);
    M5.Display.print("CS2 MINI");
    M5.Display.drawFastHLine(20, 22, 200, RGB(255,90,40));

    int showcase = (millis() / 1800) % SKIN_COUNT;
    const Skin& s = allSkins[showcase];
    drawWeaponSprite(s.sprId, 60, 27, 2, s);
    M5.Display.setTextColor(rarityColor(s.rarity));
    M5.Display.setCursor(68, 53);
    M5.Display.print(s.name);

    const char* items[] = {"OPEN CASES", "INVENTORY", "PLAY MAPS", "SHOP / UPGRADES"};
    for(int i = 0; i < 4; i++) {
        int y = 66 + i * 14;
        if(i == menuSel) {
            M5.Display.fillRect(50, y - 2, 140, 12, RGB(65,35,85));
            M5.Display.drawRect(50, y - 2, 140, 12, TFT_YELLOW);
            M5.Display.setTextColor(TFT_YELLOW);
        } else {
            M5.Display.setTextColor(TFT_WHITE);
        }
        M5.Display.setCursor(68, y);
        M5.Display.print(items[i]);
    }

    M5.Display.setTextColor(RGB(150,160,180));
    M5.Display.setCursor(160, 124);
    M5.Display.printf("KILLS:%d", totalKills);
    drawFooter("A:CYCLE", "B:SELECT");
    M5.Display.endWrite();
}

// ---------- SHOP ----------
int getShopCost(int idx) {
    switch(idx) {
        case 0: return 300 * (upArmor + 1);
        case 1: return 350 * (upDamage + 1);
        case 2: return 400 * (upLuck + 1);
        case 3: return 250 * (upMed + 1);
    }
    return 9999;
}

int getShopLevel(int idx) {
    switch(idx) {
        case 0: return upArmor;
        case 1: return upDamage;
        case 2: return upLuck;
        case 3: return upMed;
    }
    return 0;
}

int getShopMax(int idx) {
    return (idx == 1) ? 3 : 2;
}

void drawShop() {
    M5.Display.startWrite();
    drawGradient(0, 135, RGB(14,16,28), RGB(28,22,42));
    drawHeader("SHOP / UPGRADES");

    const char* names[] = {"+25 START ARMOR", "+5 BULLET DAMAGE", "+8% RARE LUCK", "+1 MEDKIT / RUN", "< BACK TO MENU"};
    const char* desc[] = {"Vest plating", "Tuned barrel", "Lucky charm", "Extra trauma kit", "Return"};

    for(int i = 0; i < 5; i++) {
        int y = 20 + i *if(i < 4) {
            int lvl = getShopLevel(i);
            int maxLvl = getShopMax(i);
            bool maxed = (lvl >= maxLvl);
            int cost = getShopCost(i);
            M5.Display.setTextColor(maxed ? RGB(90,255,150) : RGB(255,210,80));
            M5.Display.setCursor(165, y + 1);
            if(maxed) M5.Display.print("MAXED");
            else M5.Display.printf("LV%d/%d $%d", lvl, maxLvl, cost);
        }
    }
    drawFooter("A:CYCLE", "B:BUY");
    M5.Display.endWrite();
}

// ---------- CASES ----------
void drawCases() {
    M5.Display.startWrite();
    drawGradient(0, 135, RGB(14,18,30), RGB(25,15,40));
    drawHeader("CASES / STORE");

    for(int i = 0; i < CASE_COUNT; i++) {
        int y = 22 + i * 28;
        bool sel = (i == caseSel);
        M5.Display.fillRect(6, y, 228, 24, sel ? RGB(50,40,85) : RGB(22,26,40));
        M5.Display.drawRect(6, y, 228, 24, sel ? TFT_YELLOW : RGB(65,75,95));

        M5.Display.fillRect(12, y + 4, 20, 16, cases[i].accent);
        M5.Display.drawRect(12, y + 4, 20, 16, TFT_WHITE);
        M5.Display.drawFastHLine(12, y + 11, 20, TFT_BLACK);
        M5.Display.fillRect(20, y + 9, 4, 6, TFT_YELLOW);

        M5.Display.setTextColor(sel ? TFT_YELLOW : TFT_WHITE);
        M5.Display.setCursor(38, y + 4);
        M5.Display.print(cases[i].name);
        M5.Display.setTextColor(RGB(170,180,200));
        M5.Display.setCursor(38, y + 14);
        M5.Display.printf("Blue %d%% | Purple %d%% | Gold %d%%",
            cases[i].weights[0], cases[i].weights[1], cases[i].weights[4]);
        M5.Display.setTextColor(RGB(90,255,150));
        M5.Display.setCursor(185, y + 4);
        M5.Display.printf("$%d", cases[i].cost);
    }
    drawFooter("A:CYCLE", "B:OPEN");
    M5.Display.endWrite();
}

int pickSkin(int caseIdx) {
    int w[5];
    int total = 0;
    for(int i = 0; i < 5; i++) {
        w[i] = cases[caseIdx].weights[i];
        if(i >= 3 && upLuck > 0) w[i] += upLuck * 3;
        total += w[i];
    }
    int r = random(total), acc = 0;
    for(int i = 0; i < 5; i++) {
        acc += w[i];
        if(r < acc) return cases[caseIdx].pool[i];
    }
    return cases[caseIdx].pool[0];
}

// ---------- OPENING ----------
void drawOpeningStatic() {
    M5.Display.startWrite();
    drawGradient(0, 135, RGB(10,12,22), RGB(20,16,32));
    drawHeader("UNBOXING");
    M5.Display.drawRect(0, 25, 240, 74, RGB(70,90,130));
    M5.Display.drawFastVLine(120, 25, 74, TFT_YELLOW);
    M5.Display.fillTriangle(115, 25, 125, 25, 120, 32, TFT_YELLOW);
    M5.Display.fillTriangle(115, 99, 125, 99, 120, 92, TFT_YELLOW);
    M5.Display.endWrite();
}

void drawTicket(int x, int y, int w, int h, int skinIdx) {
    const Skin& s = allSkins[skinIdx];
    uint16_t rc = rarityColor(s.rarity);
    M5.Display.fillRect(x, y, w, h, RGB(22,26,38));
    M5.Display.drawRect(x, y, w, h, rc);
    M5.Display.fillRect(x, y + h - 4, w, 4, rc);
    drawWeaponSprite(s.sprId, x + (w - 60) / 2, y + 8, 2, s);
}

void drawOpeningDynamic() {
    M5.Display.startWrite();
    M5.Display.fillRect(1, 26, 238, 72, RGB(12,14,22));

    unsigned long elapsed = millis() - openStart;
    const float slotW = 78.0f;
    float pos = 0;
    if(elapsed < 1800) {
        float t = (float)elapsed / 1800.0f;
        float ease = 1.0f - powf(1.0f - t, 3.0f);
        pos = ease * 20.0f * slotW;
    } else {
        pos = 20.0f * slotW;
    }

    int centerIdx = (int)(pos / slotW);
    float frac = (pos / slotW) - centerIdx;

    if(!openDone && elapsed < 1800) {
        int slot = (int)(pos / slotW);
        if(slot != lastTickSlot) {
            lastTickSlot = slot;
            sfxTick();
        }
    }

    for(int i = -2; i <= 2; i++) {
        int idx = centerIdx + i;
        int skinIdx = (idx == 20) ? openResult : cases[caseSel].pool[(abs(idx) * 7 + 3) % 5];
        int x = 120 + (int)((i - frac) * slotW) - 36;
        if(x > -72 && x < 240) {
            drawTicket(x, 28, 72, 68, skinIdx);
        }
    }

    if(openDone) {
        const Skin& s = allSkins[openResult];
        M5.Display.fillRect(14, 104, 212, 29, RGB(16,20,30));
        M5.Display.drawRect(14, 104, 212, 29, rarityColor(s.rarity));
        M5.Display.setTextColor(rarityColor(s.rarity));
        M5.Display.setCursor(20, 107);
        M5.Display.print(s.name);
        M5.Display.setTextColor(TFT_GREEN);
        M5.Display.setCursor(20, 118);
        M5.Display.printf("VALUE $%d | A: CONTINUE", s.value);

        if(s.rarity >= EPIC) {
            for(int k = 0; k < 18; k++) {
                int px = (int)((k * 53 + millis() / 7) % 236) + 2;
                int py = 26 + (int)((k * 37 + millis() / 5) % 70);
                uint16_t col = (k % 3 == 0) ? TFT_YELLOW : (k % 3 == 1 ? TFT_CYAN : TFT_MAGENTA);
                M5.Display.fillRect(px, py, 2, 2, col);
            }
        }
    } else {
        M5.Display.setTextColor(RGB(180,190,210));
        M5.Display.setCursor(70, 108);
        M5.Display.print("OPENING...");
    }
    M5.Display.endWrite();
}

// ---------- INVENTORY ----------
void drawInventory() {
    M5.Display.startWrite();
    drawGradient(0, 135, RGB(14,18,28), RGB(22,18,36));
    drawHeader("INVENTORY");

    int totalRows = invCount + 1;
    int start = 0;
    if(invSel >= 4) start = invSel - 3;

    for(int row = 0; row < 4 && start + row < totalRows; row++) {
        int idx = start + row;
        int y = 20 + row * 25;
        bool sel = (idx == invSel);
        M5.Display.fillRect(6, y, 228, 22, sel ? RGB(50,40,80) : RGB(20,24,36));

        if(idx == 0) {
            M5.Display.drawRect(6, y, 228, 22, sel ? TFT_YELLOW : RGB(70,80,100));
            M5.Display.setTextColor(sel ? TFT_YELLOW : TFT_WHITE);
            M5.Display.setCursor(16, y + 7);
            M5.Display.print("< BACK TO MENU");
        } else {
            const Skin& s = allSkins[inventory[idx - 1]];
            uint16_t rc = rarityColor(s.rarity);
            M5.Display.drawRect(6, y, 228, 22, sel ? TFT_YELLOW : rc);
            drawWeaponSprite(s.sprId, 12, y + 4, 1, s);
            M5.Display.setTextColor(rc);
            M5.Display.setCursor(48, y + 3);
            M5.Display.print(s.name);
            M5.Display.setTextColor(RGB(150,160,180));
            M5.Display.setCursor(48, y + 12);
            if(inventory[idx - 1] == equippedSkin) M5.Display.print("EQUIPPED");
            else M5.Display.print(rarityNames[s.rarity]);
            M5.Display.setTextColor(RGB(90,255,150));
            M5.Display.setCursor(185, y + 7);
            M5.Display.printf("$%d", s.value);
        }
    }

    if(invSel == 0) drawFooter("A:SCROLL", "B:BACK");
    else drawFooter("B:EQUIP", "PWR:SELL");
    M5.Display.endWrite();
}

// ---------- MAPS ----------
void drawMaps() {
    M5.Display.startWrite();
    drawGradient(0, 135, RGB(20,18,16), RGB(40,30,22));
    drawHeader("SELECT MAP");

    for(int i = 0; i < MAP_COUNT; i++) {
        int y = 22 + i * 32;
        bool sel = (i == mapSel);
        M5.Display.fillRect(6, y, 228, 28, sel ? RGB(60,45,30) : RGB(26,22,20));
        M5.Display.drawRect(6, y, 228, 28, sel ? TFT_YELLOW : RGB(90,75,60));

        M5.Display.fillRect(12, y + 4, 32, 20, maps[i].sky1);
        M5.Display.fillRect(12, y + 14, 32, 10, maps[i].floorCol);
        M5.Display.fillRect(16, y + 8, 10, 6, maps[i].wallCol);
        M5.Display.fillRect(28, y + 6, 10, 8, maps[i].accent);

        M5.Display.setTextColor(sel ? TFT_YELLOW : TFT_WHITE);
        M5.Display.setCursor(50, y + 4);
        M5.Display.print(maps[i].name);
        M5.Display.setTextColor(RGB(180,185,195));
        M5.Display.setCursor(50, y + 15);
        M5.Display.printf("%d BOTS | REWARD $%d", maps[i].count, maps[i].reward);
    }
    drawFooter("A:CYCLE", "B:DEPLOY");
    M5.Display.endWrite();
}

// ---------- BATTLE ----------
void drawMapBackdrop() {
    const MapData& m = maps[currentMap];
    drawGradient(16, 60, m.sky1, m.sky2);
    M5.Display.fillRect(0, 60, 240, 20, m.floorCol);
    M5.Display.drawFastHLine(0, 60, 240, m.accent);
    M5.Display.fillRect(8, 44, 26, 16, m.wallCol);
    M5.Display.fillRect(206, 40, 26, 20, m.wallCol);;
        bool sel = (i == shopSel);
        M5.Display.fillRect(6, y, 228, 17, sel ? RGB(55,45,85) : RGB(22,26,40));
        M5.Display.drawRect(6, y, 228, 17, sel ? TFT_YELLOW : RGB(65,75,95));

        M5.Display.setTextColor(sel ? TFT_YELLOW : TFT_WHITE);
        M5.Display.setCursor(12, y + 1);
        M5.Display.print(names[i]);

        M5.Display.setTextColor(RGB(160,170,190));
        M5.Display.setCursor(12, y + 9);
        M5.Display.print(desc[i]);
      int rx = 202, ry = 18;
    M5.Display.fillRect(rx, ry, 34, 22, RGB(8,28,16));
    M5.Display.drawRect(rx, ry, 34, 22, RGB(60,210,100));
    M5.Display.fillCircle(rx + 8, ry + 11, 2, TFT_CYAN);
    M5.Display.fillCircle(rx + 18 + (currentEnemyIdx * 4), ry + 8, 2, TFT_RED);
}

void drawBattle() {
    M5.Display.startWrite();
    drawMapBackdrop();
    const MapData& m = maps[currentMap];
    const Enemy& e = m.enemies[currentEnemyIdx];

    M5.Display.fillRect(0, 0, 198, 16, RGB(12,15,22));
    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.setTextSize(1);
    M5.Display.setCursor(4, 4);
    M5.Display.printf("%s | BOT %d/%d", m.name, currentEnemyIdx + 1, m.count);

    M5.Display.setTextColor(RGB(255,170,170));
    M5.Display.setCursor(6, 18);
    M5.Display.printf("%s %d/%d", e.name, enemyHP, e.hp);
    M5.Display.fillRect(105, 19, 78, 7, RGB(45,15,15));
    int ehp = (enemyHP * 76) / max(1, e.hp);
    if(ehp > 0) M5.Display.fillRect(106, 20, ehp, 5, RGB(245,60,60));

    bool flash = millis() < hitFlashUntil;
    int shake = flash ? random(-2, 3) : 0;
    uint16_t armorCol = (currentMap == 0) ? RGB(150,120,70)
                      : (currentMap == 1) ? RGB(130,80,50)
                      : RGB(90,45,40);
    uint16_t visorCol = (currentMap == 2) ? RGB(255,60,40) : RGB(60,230,255);
    drawBotSprite(96 + shake, 24, 2, flash, armorCol, visorCol);

    const Skin& pW = allSkins[equippedSkin];
    drawWeaponSprite(pW.sprId, 150, 46, 2, pW);

    if(millis() < tracerUntil) {
        M5.Display.drawLine(160, 68, 132, 42, TFT_YELLOW);
        M5.Display.fillCircle(162, 68, 4, TFT_ORANGE);
        M5.Display.fillCircle(162, 68, 2, TFT_WHITE);
    }

    int barX = 18, barW = 204, barY = 82, barH = 8;
    M5.Display.fillRect(barX - 2, barY - 2, barW + 4, barH + 4, RGB(18,22,32));
    M5.Display.drawRect(barX - 2, barY - 2, barW + 4, barH + 4, RGB(80,100,140));
    M5.Display.fillRect(120 - 18, barY, 36, barH, RGB(40,130,70));
    M5.Display.drawRect(120 - 18, barY, 36, barH, RGB(90,255,140));

    float phase = 0.5f + 0.5f * sinf(millis() * 0.0085f);
    int cursorX = barX + (int)(phase * (barW - 4));
    cursorX = constrain(cursorX, barX, barX + barW - 4);
    M5.Display.fillRect(cursorX, barY - 3, 4, barH + 6, TFT_YELLOW);

    M5.Display.fillRect(0, 92, 240, 16, RGB(12,15,22));
    M5.Display.setTextColor(RGB(170,255,180));
    M5.Display.setCursor(4, 95);
    M5.Display.printf("HP %d", playerHP);
    M5.Display.fillRect(46, 96, 54, 8, RGB(15,45,20));
    int php = (playerHP * 52) / 100;
    if(php > 0) M5.Display.fillRect(47, 97, php, 6, RGB(60,235,100));

    M5.Display.setTextColor(RGB(130,200,255));
    M5.Display.setCursor(108, 95);
    M5.Display.printf("ARM %d", playerArmor);
    M5.Display.setTextColor(TFT_YELLOW);
    M5.Display.setCursor(168, 95);
    M5.Display.printf("MED:%d", healLeft);

    M5.Display.fillRect(0, 108, 240, 12, RGB(10,12,18));
    if(millis() < popupUntil) {
        if(popupMiss) {
            M5.Display.setTextColor(RGB(180,180,190));
            M5.Display.setCursor(90, 110);
            M5.Display.print("MISSED!");
        } else if(popupHead) {
            M5.Display.setTextColor(TFT_YELLOW);
            M5.Display.setCursor(68, 110);
            M5.Display.printf("HEADSHOT -%d!", popupVal);
        } else {
            M5.Display.setTextColor(TFT_ORANGE);
            M5.Display.setCursor(86, 110);
            M5.Display.printf("HIT -%d", popupVal);
        }
    } else {
        M5.Display.setTextColor(RGB(150,160,180));
        M5.Display.setCursor(6, 110);
        M5.Display.print("A: SHOOT IN GREEN ZONE");
    }

    drawFooter("A:SHOOT", healLeft > 0 ? "B:MEDKIT+25" : "B:--");
    M5.Display.endWrite();
}

void botShootBack() {
    const Enemy& e = maps[currentMap].enemies[currentEnemyIdx];
    sfxShoot();
    if(random(100) < e.accuracy) {
        int dmg = random(e.dmg - 3, e.dmg + 4);
        if(dmg < 2) dmg = 2;
        if(playerArmor > 0) {
            int absb = (dmg * 40) / 100;
            playerArmor -= absb;
            if(playerArmor < 0) playerArmor = 0;
            dmg -= absb;
        }
        playerHP -= dmg;
        if(playerHP < 0) playerHP = 0;
        sfxHit();
    }
}

void drawVictory() {
    M5.Display.startWrite();
    drawGradient(0, 135, RGB(12,42,22), RGB(24,75,36));
    M5.Display.setTextColor(TFT_YELLOW);
    M5.Display.setTextSize(2);
    M5.Display.setCursor(50, 14);
    M5.Display.print("VICTORY!");
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.setCursor(42, 44);
    M5.Display.printf("%s CLEARED!", maps[currentMap].name);
    M5.Display.setCursor(48, 60);
    M5.Display.printf("REWARD: +$%d", maps[currentMap].reward);
    M5.Display.setCursor(48, 76);
    M5.Display.printf("TOTAL KILLS: %d", totalKills);
    const Skin& s = allSkins[equippedSkin];
    drawWeaponSprite(s.sprId, 60, 90, 2, s);
    drawFooter("A/B: RETURN", "");
    M5.Display.endWrite();
}

void drawDefeat() {
    M5.Display.startWrite();
    drawGradient(0, 135, RGB(42,10,10), RGB(70,16,16));
    M5.Display.setTextColor(TFT_RED);
    M5.Display.setTextSize(2);
    M5.Display.setCursor(66, 14);
    M5.Display.print("DEFEAT");
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.setCursor(40, 46);
    M5.Display.print("ELIMINATED IN ACTION");
    M5.Display.setCursor(48, 64);
    M5.Display.printf("BOTS DOWN: %d/%d", currentEnemyIdx, maps[currentMap].count);
    M5.Display.setCursor(48, 82);
    M5.Display.print("ARMOR RESTORED NEXT RUN");
    drawFooter("A/B: RETURN", "");
    M5.Display.endWrite();
}

void startBattle() {
    currentMap = mapSel;
    currentEnemyIdx = 0;
    playerHP = 100;
    playerArmor = 50 + upArmor * 25;
    healLeft = 1 + upMed;
    const Enemy& e = maps[currentMap].enemies[0];
    enemyHP = e.hp;
    hitFlashUntil = tracerUntil = popupUntil = 0;
    current = SCREEN_BATTLE;
    drawBattle();
}

// ---------- SETUP / LOOP ----------
void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Display.setBrightness(150);
    M5.Speaker.setVolume(128);
    randomSeed(millis());
    loadState();
    drawMenu();
}

void loop() {
    M5.update();
    bool btnA = M5.BtnA.wasPressed();
    bool btnB = M5.BtnB.wasPressed();
    bool btnP = M5.BtnPWR.wasPressed();

    switch(current) {
        case SCREEN_MENU:
            if(btnA) { menuSel = (menuSel + 1) % 4; sfxTick(); drawMenu(); }
            if(btnB) {
                sfxOpen();
                if(menuSel == 0) { caseSel = 0; current = SCREEN_CASES; drawCases(); }
                else if(menuSel == 1) { invSel = 0; current = SCREEN_INVENTORY; drawInventory(); }
                else if(menuSel == 2) { mapSel = 0; current = SCREEN_MAPS; drawMaps(); }
                else { shopSel = 0; current = SCREEN_SHOP; drawShop(); }
            }
            break;

        case SCREEN_SHOP:
            if(btnA) { shopSel = (shopSel + 1) % 5; sfxTick(); drawShop(); }
            if(btnB) {
                if(shopSel == 4) {
                    current = SCREEN_MENU;
                    drawMenu();
                } else {
                    int lvl = getShopLevel(shopSel);
                    int maxLvl = getShopMax(shopSel);
                    int cost = getShopCost(shopSel);
                    if(lvl < maxLvl && playerCredits >= cost) {
                        playerCredits -= cost;
                        if(shopSel == 0) upArmor++;
                        else if(shopSel == 1) upDamage++;
                        else if(shopSel == 2) upLuck++;
                        else if(shopSel == 3) upMed++;
                        saveState();
                        sfxWin();
                    } else {
                        sfxLose();
                    }
                    drawShop();
                }
            }
            break;
      case SCREEN_CASES:
            if(btnA) { caseSel = (caseSel + 1) % CASE_COUNT; sfxTick(); drawCases(); }
            if(btnB) {
                if(playerCredits >= cases[caseSel].cost) {
                    playerCredits -= cases[caseSel].cost;
                    openResult = pickSkin(caseSel);
                    openStart = millis();
                    openDone = false;
                    lastTickSlot = -1;
                    sfxOpen();
                    current = SCREEN_OPENING;
                    drawOpeningStatic();
                    drawOpeningDynamic();
                } else {
                    drawCases();
                    M5.Display.fillRect(30, 100, 180, 16, TFT_RED);
                    M5.Display.setTextColor(TFT_WHITE);
                    M5.Display.setCursor(48, 104);
                    M5.Display.print("NOT ENOUGH CREDITS");
                    sfxLose();
                }
            }
            break;

        case SCREEN_OPENING: {
            unsigned long elapsed = millis() - openStart;
            if(!openDone && elapsed >= 1800) {
                openDone = true;
                addSkin(openResult);
                sfxWin();
            }
            drawOpeningDynamic();
            if(openDone && (btnA || btnB)) {
                current = SCREEN_CASES;
                drawCases();
            }
            break;
        }

        case SCREEN_INVENTORY: {
            int totalRows = invCount + 1;
            if(btnA) {
                invSel = (invSel + 1) % totalRows;
                sfxTick();
                drawInventory();
            }
            if(btnB) {
                if(invSel == 0) {
                    current = SCREEN_MENU;
                    drawMenu();
                } else {
                    equippedSkin = inventory[invSel - 1];
                    saveState();
                    sfxWin();
                    drawInventory();
                }
            }
            if(btnP && invSel > 0) {
                int idx = invSel - 1;
                playerCredits += allSkins[inventory[idx]].value;
                for(int i = idx; i < invCount - 1; i++) inventory[i] = inventory[i + 1];
                invCount--;
                if(invSel > invCount) invSel = invCount;
                saveState();
                sfxWin();
                drawInventory();
            }
            break;
        }

        case SCREEN_MAPS:
            if(btnA) { mapSel = (mapSel + 1) % MAP_COUNT; sfxTick(); drawMaps(); }
            if(btnB) { sfxOpen(); startBattle(); }
            break;

        case SCREEN_BATTLE: {
            if(millis() - lastFrame > 33) {
                lastFrame = millis();
                drawBattle();
            }

            if(btnA) {
                float phase = 0.5f + 0.5f * sinf(millis() * 0.0085f);
                float dist = fabsf(phase - 0.5f);
                int bonus = (int)allSkins[equippedSkin].rarity * 2 + upDamage * 5;

                if(dist < 0.09f) {
                    int dmg = random(42, 59) + bonus;
                    enemyHP -= dmg;
                    popupVal = dmg;
                    popupHead = true;
                    popupMiss = false;
                    popupUntil = millis() + 500;
                    hitFlashUntil = millis() + 160;
                    tracerUntil = millis() + 120;
                    sfxHeadshot();
                } else if(dist < 0.24f) {
                    int dmg = random(16, 31) + bonus;
                    enemyHP -= dmg;
                    popupVal = dmg;
                    popupHead = false;
                    popupMiss = false;
                    popupUntil = millis() + 450;
                    hitFlashUntil = millis() + 120;
                    tracerUntil = millis() + 100;
                    sfxShoot();
                } else {
                    popupMiss = true;
                    popupHead = false;
                    popupVal = 0;
                    popupUntil = millis() + 400;
                    tracerUntil = millis() + 90;
                    sfxShoot();
                }

                if(enemyHP <= 0) {
                    enemyHP = 0;
                    currentEnemyIdx++;
                    totalKills++;
                    if(currentEnemyIdx >= maps[currentMap].count) {
                        playerCredits += maps[currentMap].reward;
                        saveState();
                        sfxWin();
                        current = SCREEN_VICTORY;
                        drawVictory();
                        break;
                    } else {
                        const Enemy& e = maps[currentMap].enemies[currentEnemyIdx];
                        enemyHP = e.hp;
                        healLeft = 1 + upMed;
                    }
                } else {
                    botShootBack();
                    if(playerHP <= 0) {
                        sfxLose();
                        current = SCREEN_DEFEAT;
                        drawDefeat();
                        break;
                    }
                }
                drawBattle();
            }

            if(btnB) {
                if(healLeft > 0 && playerHP < 100) {
                    healLeft--;
                    playerHP += 25;
                    if(playerHP > 100) playerHP = 100;
                    sfxWin();
                    botShootBack();
                    if(playerHP <= 0) {
                        sfxLose();
                        current = SCREEN_DEFEAT;
                        drawDefeat();
                        break;
                    }
                    drawBattle();
                }
            }
            break;
        }

        case SCREEN_VICTORY:
        case SCREEN_DEFEAT:
            if(btnA  btnB  btnP) { current = SCREEN_MAPS; drawMaps(); }
            break;
    }
    delay(5);
}
