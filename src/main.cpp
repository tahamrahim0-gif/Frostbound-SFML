#include <cstdlib>
#include <algorithm>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <ctime>
#include <fstream>
#include <sstream>
#include <SFML/Audio.hpp>

using namespace std;

// =====================================================================
//  DATABASE STRUCTS & FILE HANDLING
// =====================================================================
struct PlayerData {
    string username = "";
    string password = "";
    int level = 1;
    int score = 0;
    int lives = 3;
    int gems = 0;
};

bool userExists(const string& user) {
    ifstream file("users.txt");
    string u, p; int lvl, sc, lvs, gms;
    while (file >> u >> p >> lvl >> sc >> lvs >> gms) {
        if (u == user) return true;
    }
    return false;
}

bool loginUser(const string& user, const string& pass, PlayerData& data) {
    ifstream file("users.txt");
    string u, p; int lvl, sc, lvs, gms;
    while (file >> u >> p >> lvl >> sc >> lvs >> gms) {
        if (u == user && p == pass) {
            data = {u, p, lvl, sc, lvs, gms};
            return true;
        }
    }
    return false;
}

bool registerUser(const string& user, const string& pass) {
    if (userExists(user)) return false;
    ofstream file("users.txt", ios::app);
    file << user << " " << pass << " 1 0 3 0\n";
    return true;
}

void saveUserData(const PlayerData& data) {
    const int MAX_USERS = 100;
    PlayerData allUsers[MAX_USERS];
    int userCount = 0;

    ifstream inFile("users.txt");
    string u, p; int lvl, sc, lvs, gms;

    while (inFile >> u >> p >> lvl >> sc >> lvs >> gms && userCount < MAX_USERS) {
        if (u == data.username) allUsers[userCount] = data;
        else allUsers[userCount] = {u, p, lvl, sc, lvs, gms};
        userCount++;
    }
    inFile.close();

    ofstream outFile("users.txt", ios::trunc);
    for (int i = 0; i < userCount; i++) {
        outFile << allUsers[i].username << " " << allUsers[i].password << " "
                << allUsers[i].level << " " << allUsers[i].score << " "
                << allUsers[i].lives << " " << allUsers[i].gems << "\n";
    }
}

// =====================================================================
//  LEADERBOARD FILE HANDLING
// =====================================================================
void saveToLeaderboard(const string& username, int score) {
    const int MAX_ENTRIES = 100;
    string names[MAX_ENTRIES];
    int    scores[MAX_ENTRIES];
    int    count = 0;

    ifstream inFile("leaderboard.txt");
    while (count < MAX_ENTRIES && inFile >> names[count] >> scores[count])
        count++;
    inFile.close();

    // Update existing entry if score is higher, else append
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (names[i] == username) {
            if (score > scores[i]) scores[i] = score;
            found = true;
            break;
        }
    }
    if (!found && count < MAX_ENTRIES) {
        names[count]  = username;
        scores[count] = score;
        count++;
    }

    // Bubble sort descending
    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - i - 1; j++)
            if (scores[j] < scores[j + 1]) {
                swap(scores[j], scores[j + 1]);
                swap(names[j],  names[j + 1]);
            }

    ofstream outFile("leaderboard.txt", ios::trunc);
    for (int i = 0; i < count; i++)
        outFile << names[i] << " " << scores[i] << "\n";
}

// =====================================================================
//  GAME STATE & APP STATE ENUMS
// =====================================================================
enum AppState {
    START_SCREEN,      // <-- ADD THIS
    MENU_MAIN, MENU_LOGIN, MENU_SIGNUP, MENU_MODE_SELECT,
    MENU_P2_LOGIN, MENU_LEADERBOARD, PLAYING_GAME,
    MENU_DEV_PASSWORD, MENU_LEVEL_SELECT, GAME_INTRO
};

enum GameState { LEVEL_1, LEVEL_2, LEVEL_3, LEVEL_4, LEVEL_5, LEVEL_6, LEVEL_7, LEVEL_8, LEVEL_9, LEVEL_10 };

// =====================================================================
//  CONSTANTS
// =====================================================================
const float GRAVITY          = 1000.0f;
const float JUMP_FORCE       = -550.0f;
const float JUMP_FORCE_MP    = -680.0f;
const int   MAX_PROJECTILES  = 3;
const int   MAX_ENEMIES      = 6;
const int   MAX_PLATFORMS    = 10;
const int   MAX_WALK_FRAMES  = 3;
const int   MAX_JUMP_FRAMES  = 7;
const int   MAX_DEATH_FRAMES = 4;
const int   MAX_START_FRAMES = 5;
const int   MAX_FIRE_FRAMES  = 6;
const int   MAX_PUSH_FRAMES  = 3;

const int   MAX_E_WALK        = 3;
const int   MAX_E_WALK_ANGRY  = 2;
const int   MAX_E_JUMP        = 1;
const int   MAX_HIT_TEXTURES  = 6;
const int   MAX_RELIFE_FRAMES = 2;
const int   MAX_STRUGGLE_FRAMES = 2;
const int   MAX_CLEAR_FRAMES  = 7;

const int   MAX_E2_WALK     = 3;
const int   MAX_E2_STRUGGLE = 3;
const int   MAX_E2_DYING    = 3;
const int   MAX_E2_ANGRY    = 6;

const int   MAX_E3_PROJECTILES = 3;
const int   MAX_E3_SHOT_FRAMES = 4;
const int   MAX_E3_WALK        = 3;
const int   MAX_E3_STRUGGLE    = 2;
const int   MAX_E3_DYING       = 9;
const int   MAX_E3_ANGRY       = 6;
const int   MAX_E3_ALT         = 8;
const int   MAX_E3_TRANS       = 2;

const int   MAX_BOSS_FRAMES        = 3;
const float BOSS_JUMP_TIME         = 15.0f;
const int   MAX_BOSS_PROJECTILES   = 3;


const int   MAX_ITEMS      = 1;
const int   MAX_ITEM_TYPES = 29;

const int   MAX_L10_BOSS_FRAMES       = 4;
const int   MAX_L10_BOSS_FLOOR_FRAMES = 3;
const int   MAX_L10_MINIONS           = 3;
const int   MAX_L10_MINION_FRAMES     = 11;
const int   MAX_L10_MINION_DEATH_FRAMES = 7;
const int   L10_MINION_MAX_HEALTH     = 3;
const float L10_MINION_RESPAWN_TIME   = 5.0f;
const int   MAX_L10_BOSS_PROJ         = 4;
const int   MAX_L10_BOSS_PROJ_FRAMES  = 4;
const float L10_BOSS_PROJ_INTERVAL    = 10.0f;
const float L10_BOSS_PROJ_LIFESPAN    = 5.0f;
const int   MAX_L10_BOSS_BOMBS        = 2;
const int   MAX_L10_BOMB_FRAMES       = 4;
const float L10_BOMB_LIFESPAN         = 5.0f;


const int   MAX_G_WALK = 4;
const int   MAX_G_JUMP = 5;
const int   MAX_G_THROW = 5;
const int   MAX_G_DEATH = 6;
const int   MAX_G_CHARGE = 5;
const int   MAX_GS_WALK = 5;
const int   MAX_GS_THROW = 2;

bool isGoku = false;
bool isSuperSaiyan = false;
bool isCharging = false;
int  chargeFrame = 0;
float chargeAnimTimer = 0.0f;
string cheatBuffer = "";

// Goku transform cutscene
bool isTransformCutscene = false;
int transformCutsceneFrame = 0;
float transformCutsceneTimer = 0.0f;
const float TRANSFORM_FRAME_DURATION = 0.15f;
const int TRANSFORM_TOTAL_FRAMES = 7;
const int TRANSFORM_START_IMG = 74;



const int MAX_GSB_WALK   = 5;
const int MAX_GSB_THROW  = 2;
const int MAX_GSB2_WALK  = 6;
const int MAX_GSB2_THROW = 2;
const int MAX_GSB_CHARGE = 5;

bool isSuperSaiyanBlue  = false;
bool isSuperSaiyanBlue2 = false;



const int    SHOP_ITEM_COUNT = 4;

const string SHOP_ITEM_NAMES[SHOP_ITEM_COUNT]  = { "Speed Boost", "Shield", "Extra Life", "Mega Score" };
const int    SHOP_ITEM_PRICES[SHOP_ITEM_COUNT] = { 500, 1000, 2000, 300 };




const int SHOP_ITEM_FRAMES = 4;  // Add this line before

const string SHOP_ITEM_IMAGES[SHOP_ITEM_COUNT][SHOP_ITEM_FRAMES] = {
    { "speed1.png", "speed2.png", "speed3.png", "speed4.png" },
    { "sheild1.png", "sheild1.png", "sheild1.png", "sheild1.png" },
    { "life1.png", "life2.png", "life3.png", "life4.png" },
    { "score1.png", "score2.png", "score3.png", "score4.png" }
};


const int MAX_LIFE_ICON_FRAMES = 5;

const int   MAX_CORNER_ANIM_FRAMES = 7;
const float CORNER_ANIM_SPEED      = 0.12f;
// Helper to load textures on-demand with small cache
class TextureCache {
    sf::Texture cache[3];
    int lastFrame = -1;
    string lastPrefix;
public:
    bool load(const string& prefix, int frameNum, int totalDigits, const string& ext) {
        if (lastFrame == frameNum && lastPrefix == prefix) return true;

        // Format number string
        string numStr;
        if (totalDigits == 3) {
            if (frameNum < 10) numStr = "00" + to_string(frameNum);
            else if (frameNum < 100) numStr = "0" + to_string(frameNum);
            else numStr = to_string(frameNum);
        } else if (totalDigits == 4) {
            if (frameNum < 10) numStr = "000" + to_string(frameNum);
            else if (frameNum < 100) numStr = "00" + to_string(frameNum);
            else if (frameNum < 1000) numStr = "0" + to_string(frameNum);
            else numStr = to_string(frameNum);
        }

        string filename = prefix + numStr + ext;
        if (!cache[1].loadFromFile(filename)) {
            return false; // Keep previous frame
        }
        cache[0] = cache[1];
        lastFrame = frameNum;
        lastPrefix = prefix;
        return true;
    }
    sf::Texture* get() { return &cache[0]; }
};

// Create cache instances
TextureCache startScreenCache, menuCache, introCache;

const int   LEVEL_COUNT = 10;

const string BG_FILES[LEVEL_COUNT] = {
    "background1.png", "background2.png", "background3.png", "background4.png",
    "background5.png", "background6.png", "background7.png", "0backgroun9.png",
    "0backgroun9.png", "background10.png"
};

const string FLOOR_FILES[LEVEL_COUNT] = {
    "0floor1.png","0floor1.png","0floor1.png","0floor1.png","0floor5.png",
    "0floor6.png","0floor6.png","floor8.png","floor8.png","0floor10.png"
};

const string AIR_FILES[LEVEL_COUNT] = {
    "0airpillar1.png","0airpillar1.png","0airpillar1.png","0airpillar1.png","0airpillar5.png",
    "0floor6.png","0floor6.png","00airpillar8.png","00airpillar8.png","0airpillar10.png"
};

// =====================================================================
//  OOP HIERARCHY STRUCTS
// =====================================================================
enum class EnemyState { ALIVE, SNOWBALL, DYING, DEAD };
enum class MinionState { PROJECTILE, WALK, DYING, DEAD };

class Entity {
public:
    sf::RectangleShape shape;
    sf::Vector2f       velocity{ 0.0f, 0.0f };
    bool               active = true;
};

class Enemy : public Entity {
public:
    int        direction     = 1;
    EnemyState state         = EnemyState::ALIVE;
    float      minX          = 0;
    float      maxX          = 800;
    int        health        = 7;
    float      stunTimer     = 0.0f;
    int        currentFrame  = 0;
    int        struggleFrame = 0;
    int        dyingFrame    = 0;
    float      animTimer     = 0.0f;
    bool       isGrounded    = false;
    int        relifeFrame   = 0;
    bool       isAngry       = false;
    bool       isLaunched    = false;
    float      launchVel     = 0.0f;
    int        type              = 0;
    float      behaviorTimer     = 0.0f;
    float      shootTimer        = 0.0f;
    bool       isFlying          = false;
    sf::Vector2f flyCenter;
    float      flyAngle          = 0.0f;
    int        lastBehaviorState = -1;
    int        lastHitBy         = 1;
};

class Item : public Entity {
public:
    int type = 0;
};

struct Platform {
    sf::RectangleShape shape;
    bool oneWay = false;
};

struct Projectile {
    sf::RectangleShape shape;
    sf::Vector2f       velocity;
    bool               active       = false;
    int                currentFrame = 0;
    float              animTimer    = 0.0f;
    bool               isSuperBall  = false;  // ADD THIS
};

struct BossMinion {
    sf::RectangleShape shape;
    sf::Vector2f       velocity;
    bool               active        = false;
    bool               hasHitWall    = false;
    bool               hasHitFloor   = false;
    float              animTimer     = 0.0f;
    int                currentFrame  = 0;
    int                health        = 5;
    bool               isStunned     = false;
    float              stunTimer2    = 0.0f;
};

struct MiniBoss {
    sf::RectangleShape shape;
    sf::Vector2f       velocity{ 0, 0 };
    bool               active       = true;
    bool               isGrounded   = false;
    float              jumpTimer    = 0.0f;
    float              fireTimer    = 0.0f;
    int                health       = 30;
    int                currentFrame = 0;
    float              animTimer    = 0.0f;
    bool               jumpUp       = true;
    bool               isFallingDown = false;
};

struct BossPhase2 {
    sf::RectangleShape shape;
    sf::Vector2f       velocity{ 0, 0 };
    bool               active       = false;
    bool               isGrounded   = false;
    int                health       = 7;
    int                direction    = -1;
    float              animTimer    = 0.0f;
    int                currentFrame = 0;
    float              jumpTimer    = 0.0f;
    float              prevBottomY  = 0.0f;
};

struct L10Boss {
    sf::RectangleShape shape;
    sf::Vector2f       velocity{0, 0};
    bool               active       = false;
    int                health       = 100;
    int                maxHealth    = 100;
    float              minY         = 20;
    float              maxY         = 450;
    int                vDirection   = 1;
    int                bossFrame    = 0;
    float              bossAnimTimer = 0.0f;
    float              hitFlashTimer = 0.0f;
    sf::Sprite         floorSprite;
    int                floorFrame   = 0;
    float              floorAnimTimer = 0.0f;
};

struct L10Minion {
    sf::RectangleShape shape;
    sf::Vector2f       velocity{0, 0};
    bool               active       = false;
    MinionState        state        = MinionState::PROJECTILE;
    int                direction    = 1;
    float              minX = 20.0f, maxX = 780.0f;
    int                health       = L10_MINION_MAX_HEALTH;
    int                currentFrame = 0;
    float              animTimer    = 0.0f;
    bool               isGrounded   = false;
    float              prevBottomY  = 0.0f;
    int                deathFrame   = 0;
    float              stunTimer    = 0.0f;
    bool               isStunned    = false;
    float              respawnTimer = 0.0f;
};

struct L10BossProjectile {
    sf::Sprite   sprite;
    sf::Vector2f velocity;
    bool         active    = false;
    float        lifeTimer = 0.0f;
    int          frame     = 0;
    float        animTimer = 0.0f;
};

struct L10BossBomb {
    sf::Sprite   sprite;
    sf::Vector2f velocity;
    bool         active    = false;
    float        lifeTimer = 0.0f;
    int          frame     = 0;
    float        animTimer = 0.0f;
};

// =====================================================================
//  COLLISION HELPERS
// =====================================================================
bool resolveSolid(sf::RectangleShape& obj, const sf::FloatRect& plat, sf::Vector2f& vel, float objHeight) {
    sf::FloatRect ob = obj.getGlobalBounds();
    if (!ob.intersects(plat)) return false;
    if (ob.top + ob.height - (vel.y * 0.016f) <= plat.top + 10.0f) {
        obj.setPosition(obj.getPosition().x, plat.top - objHeight);
        vel.y = 0.0f;
        return true;
    }
    return false;
}

bool resolveOneWay(sf::RectangleShape& obj, const sf::FloatRect& plat, sf::Vector2f& vel, float objHeight, float prevBottomY) {
    if (vel.y < 0.0f) return false;
    sf::FloatRect ob = obj.getGlobalBounds();
    if (!ob.intersects(plat)) return false;
    if (prevBottomY > plat.top + 2.0f) return false;
    obj.setPosition(obj.getPosition().x, plat.top - objHeight);
    vel.y = 0.0f;
    return true;
}

// =====================================================================
//  MAIN
// =====================================================================
int main() {
    srand(static_cast<unsigned>(time(0)));
    sf::RenderWindow window(sf::VideoMode(800, 600), "Frostbound | Snow Bros - OOP Project");
    // ADD THIS MUSIC OBJECT AND HELPER
    sf::Music bgMusic;
   auto playTrack = [&](string filename, bool loop = true) {
    bgMusic.stop();
    if (bgMusic.openFromFile(filename)) {
        bgMusic.setLoop(loop);
        bgMusic.play();
    }
};
    window.setFramerateLimit(60);


    // ====== FONT LOADING (moved here so it's available early) ======
    sf::Font font;
    font.loadFromFile("arial.ttf");
    sf::Text hud;
    hud.setFont(font);
    hud.setCharacterSize(20);
    hud.setFillColor(sf::Color::White);


// ====== START SCREEN SETUP ======
const int START_SCREEN_FRAMES = 100;
int startScreenFrame = 0;
float startScreenAnimTimer = 0.0f;
const float START_SCREEN_ANIM_SPEED = 0.05f;

// Load first frame
sf::Texture startTex;
startTex.loadFromFile("fina__001.jpg");
sf::Sprite startScreenSprite(startTex);
sf::Vector2u startSz = startTex.getSize();
startScreenSprite.setScale(800.0f / startSz.x, 600.0f / startSz.y);



  sf::Text pressEnterText;
    pressEnterText.setFont(font);
    pressEnterText.setCharacterSize(30);
    pressEnterText.setFillColor(sf::Color(255, 255, 255, 180));
    pressEnterText.setString("Press ENTER to Start");
    sf::FloatRect petBounds = pressEnterText.getLocalBounds();  // This one is FINE - sf::Text has getLocalBounds()
    pressEnterText.setPosition(400 - petBounds.width / 2.0f, 500);

    float blinkTimer = 0.0f;
    bool showPressEnter = true;
    // ================================

    AppState currentAppMode = START_SCREEN;   // <-- This line should be here
    playTrack("start_theme.ogg"); // <-- Add this

    GameState currentState  = LEVEL_1;

    const float HUD_HEIGHT = 52.0f;

const int MENU_FRAME_COUNT = 119;
int menuBgFrame = 0;
float menuBgTimer = 0.0f;
const float MENU_BG_SPEED = 0.08f;

// Load first frame
sf::Texture menuTex;
menuTex.loadFromFile("menu_001.jpg");
sf::Sprite menuBg(menuTex);
menuBg.setScale(800.0f / menuTex.getSize().x, 600.0f / menuTex.getSize().y);

    int    menuSelection  = 0;
    string inputUser = "", inputPass = "", inputPassConfirm = "";
    int    activeInputField = 0;
    string authMessage      = "";

    // Dev mode variables
    string devPasswordInput  = "";
    const char* devCode = std::getenv("FROST_DEV_CODE");

    // ── Leaderboard data ─────────────────────────────────────────────
    string lbNames[10];
    int    lbScores[10];
    int    lbCount = 0;
    // ────────────────────────────────────────────────────────────────

    PlayerData player1Data;
    PlayerData player2Data;
    bool isMultiplayer = false;
    bool isContinuing  = false;

    bool shopForP2 = false;

    // ★ ITEM RAIN SYSTEM
bool isItemRainPhase = false;
float itemRainTimer = 0.0f;
const float ITEM_RAIN_DURATION = 5.0f;
bool itemRainMovementLocked = false;

struct RainItem {
    sf::RectangleShape shape;
    sf::Vector2f velocity;
    bool active = false;
    int type = 0;
};
const int MAX_RAIN_ITEMS = 5;
RainItem rainItems[MAX_RAIN_ITEMS];

// ★ CARRIED SKILL SYSTEM
enum class SkillType { NONE, SPEED, SHIELD, EXTRALIFE, MEGASCORE };
struct CarriedSkill {
    SkillType type = SkillType::NONE;
    bool readyToActivate = false;
    bool active = false;
    float activeTimer = 0.0f;
    int owner = 1;
    void reset() {
        type = SkillType::NONE;
        readyToActivate = false;
        active = false;
        activeTimer = 0.0f;
        owner = 1;
    }
};
const float CARRIED_SKILL_DURATION = 7.0f;
CarriedSkill p1CarriedSkill;
CarriedSkill p2CarriedSkill;

    sf::Texture bgTextures[LEVEL_COUNT];
    sf::Texture floorTextures[LEVEL_COUNT];
    sf::Texture airTextures[LEVEL_COUNT];

// Intro animation variables
const int INTRO_IMAGE_COUNT = 151;
int currentIntroFrame = 0;
float introFrameTimer = 0.0f;
const float INTRO_FRAME_DURATION = 0.25f;
float gameStartingMessageTimer = 0.0f;
const float GAME_STARTING_MSG_DURATION = 2.0f;
bool showGameStartingMessage = false;

// Load first intro frame
sf::Texture introTex;
introTex.loadFromFile("frame_0000.jpg");
sf::Sprite introSprite(introTex);

    for (int i = 0; i < LEVEL_COUNT; i++) {
        bgTextures[i].loadFromFile(BG_FILES[i]);
        floorTextures[i].loadFromFile(FLOOR_FILES[i]);
        airTextures[i].loadFromFile(AIR_FILES[i]);
    }

    auto levelIdx = [&]() -> int { return static_cast<int>(currentState); };

    sf::Sprite background(bgTextures[0]);
    background.setScale(800.0f / background.getLocalBounds().width,
                        600.0f / background.getLocalBounds().height);

    sf::Texture clearScreenTex;
    clearScreenTex.loadFromFile("clear.png");
    sf::Sprite clearScreenSprite(clearScreenTex);
    clearScreenSprite.setScale(600.0f / clearScreenSprite.getLocalBounds().width,
                               400.0f / clearScreenSprite.getLocalBounds().height);
    clearScreenSprite.setOrigin(clearScreenSprite.getLocalBounds().width / 2,
                                clearScreenSprite.getLocalBounds().height / 2);
    clearScreenSprite.setPosition(400, 200);






    sf::Texture idleTex;
    idleTex.loadFromFile("Nick-ezgif.com-crop.png");


    sf::Texture startTextures[MAX_START_FRAMES];
    for (int i = 0; i < MAX_START_FRAMES; i++)  startTextures[i].loadFromFile("start" + to_string(i + 1) + ".png");
    sf::Texture playerDeathTextures[MAX_DEATH_FRAMES];
    for (int i = 0; i < MAX_DEATH_FRAMES; i++)  playerDeathTextures[i].loadFromFile("death" + to_string(i + 1) + ".png");
    sf::Texture fireTextures[MAX_FIRE_FRAMES];
    for (int i = 0; i < MAX_FIRE_FRAMES; i++)   fireTextures[i].loadFromFile("throw" + to_string(i + 1) + ".png");
    sf::Texture pushTextures[MAX_PUSH_FRAMES];
    for (int i = 0; i < MAX_PUSH_FRAMES; i++)   pushTextures[i].loadFromFile("push" + to_string(i + 1) + ".png");
    sf::Texture walkTextures[MAX_WALK_FRAMES];
    for (int i = 0; i < MAX_WALK_FRAMES; i++)   walkTextures[i].loadFromFile("walk" + to_string(i + 1) + ".png");
    sf::Texture jumpTextures[MAX_JUMP_FRAMES];
    for (int i = 0; i < MAX_JUMP_FRAMES; i++)   jumpTextures[i].loadFromFile("jump" + to_string(i + 1) + ".png");

    sf::Texture p2IdleTex;
    p2IdleTex.loadFromFile("p2walk3.png");
    sf::Texture p2StartTextures[MAX_START_FRAMES];
    for (int i = 0; i < MAX_START_FRAMES; i++)  p2StartTextures[i].loadFromFile("p2walk" + to_string(i + 1) + ".png");
    sf::Texture p2DeathTextures[MAX_DEATH_FRAMES];
    for (int i = 0; i < MAX_DEATH_FRAMES; i++)  p2DeathTextures[i].loadFromFile("p2death" + to_string(i + 1) + ".png");
    sf::Texture p2FireTextures[MAX_FIRE_FRAMES];
    for (int i = 0; i < MAX_FIRE_FRAMES; i++)   p2FireTextures[i].loadFromFile("p2throw" + to_string(i + 1) + ".png");
    sf::Texture p2PushTextures[MAX_PUSH_FRAMES];
    for (int i = 0; i < MAX_PUSH_FRAMES; i++)   p2PushTextures[i].loadFromFile("p2walk" + to_string(i + 1) + ".png");
    sf::Texture p2WalkTextures[MAX_WALK_FRAMES];
    for (int i = 0; i < MAX_WALK_FRAMES; i++)   p2WalkTextures[i].loadFromFile("p2walk" + to_string(i + 1) + ".png");
    sf::Texture p2JumpTextures[MAX_JUMP_FRAMES];
    for (int i = 0; i < MAX_JUMP_FRAMES; i++)   p2JumpTextures[i].loadFromFile("p2jump" + to_string(i + 1) + ".png");

    sf::Texture hitTextures[MAX_HIT_TEXTURES];
    for (int i = 0; i < MAX_HIT_TEXTURES; i++)  hitTextures[i].loadFromFile("snow" + to_string(i + 1) + ".png");
    sf::Texture relifeTextures[MAX_RELIFE_FRAMES];
    for (int i = 0; i < MAX_RELIFE_FRAMES; i++) relifeTextures[i].loadFromFile("relife" + to_string(i + 1) + ".png");
    sf::Texture struggleTextures[MAX_STRUGGLE_FRAMES];
    for (int i = 0; i < MAX_STRUGGLE_FRAMES; i++) struggleTextures[i].loadFromFile("struggle" + to_string(i + 1) + ".png");
    sf::Texture eWalkTextures[MAX_E_WALK];
    for (int i = 0; i < MAX_E_WALK; i++)        eWalkTextures[i].loadFromFile("enemy_walking" + to_string(i + 1) + ".png");
    sf::Texture eWalkAngryTextures[MAX_E_WALK_ANGRY];
    for (int i = 0; i < MAX_E_WALK_ANGRY; i++)  eWalkAngryTextures[i].loadFromFile("enemy_angry_walk" + to_string(i + 1) + ".png");
    sf::Texture clearTextures[MAX_CLEAR_FRAMES];
    for (int i = 0; i < MAX_CLEAR_FRAMES; i++)  clearTextures[i].loadFromFile("bottom_blue_dying" + to_string(i + 1) + ".png");

    sf::Texture eWalkTexturesLvl67[MAX_E_WALK];
    sf::Texture eWalkAngryTexturesLvl67[MAX_E_WALK_ANGRY];
    sf::Texture clearTexturesLvl67[MAX_CLEAR_FRAMES];
    sf::Texture struggleTexturesLvl67[MAX_STRUGGLE_FRAMES];
    sf::Texture relifeTexturesLvl67[MAX_RELIFE_FRAMES];

    for (int i = 0; i < MAX_E_WALK; i++)
        eWalkTexturesLvl67[i].loadFromFile("b_enemy_walking" + to_string(i + 1) + ".png");
    for (int i = 0; i < MAX_E_WALK_ANGRY; i++)
        eWalkAngryTexturesLvl67[i].loadFromFile("b_enemy2_angry_walk" + to_string(i + 1) + ".png");
    for (int i = 0; i < MAX_CLEAR_FRAMES; i++)
        clearTexturesLvl67[i].loadFromFile("b_bottom_blue_dying" + to_string(i + 1) + ".png");
    for (int i = 0; i < MAX_STRUGGLE_FRAMES; i++)
        struggleTexturesLvl67[i].loadFromFile("b_struggle" + to_string(i + 1) + ".png");
    for (int i = 0; i < MAX_RELIFE_FRAMES; i++)
        relifeTexturesLvl67[i].loadFromFile("b_relife" + to_string(i + 1) + ".png");

    sf::Texture eWalkTexturesLvl89[MAX_E_WALK];
    sf::Texture eWalkAngryTexturesLvl89[MAX_E_WALK_ANGRY];
    sf::Texture clearTexturesLvl89[MAX_CLEAR_FRAMES];
    sf::Texture struggleTexturesLvl89[MAX_STRUGGLE_FRAMES];
    sf::Texture relifeTexturesLvl89[MAX_RELIFE_FRAMES];

    for (int i = 0; i < MAX_E_WALK; i++)
        eWalkTexturesLvl89[i].loadFromFile("b_enemy_walking" + to_string(i + 1) + ".png");
    for (int i = 0; i < MAX_E_WALK_ANGRY; i++)
        eWalkAngryTexturesLvl89[i].loadFromFile("b_enemy2_angry_walk" + to_string(i + 1) + ".png");
    for (int i = 0; i < MAX_CLEAR_FRAMES; i++)
        clearTexturesLvl89[i].loadFromFile("b_bottom_blue_dying" + to_string(i + 1) + ".png");
    for (int i = 0; i < MAX_STRUGGLE_FRAMES; i++)
        struggleTexturesLvl89[i].loadFromFile("b_struggle" + to_string(i + 1) + ".png");
    for (int i = 0; i < MAX_RELIFE_FRAMES; i++)
        relifeTexturesLvl89[i].loadFromFile("b_relife" + to_string(i + 1) + ".png");

    sf::Texture e2WalkTextures[MAX_E2_WALK];
    for (int i = 0; i < MAX_E2_WALK; i++)       e2WalkTextures[i].loadFromFile("foogaflying" + to_string(i + 1) + ".png");
    sf::Texture e2WalkAngryTextures[MAX_E2_ANGRY];
    for (int i = 0; i < MAX_E2_ANGRY; i++)      e2WalkAngryTextures[i].loadFromFile("foogaflying" + to_string((i % 3) + 1) + ".png");
    sf::Texture e2StruggleTextures[MAX_E2_STRUGGLE];
    for (int i = 0; i < MAX_E2_STRUGGLE; i++)   e2StruggleTextures[i].loadFromFile("foogaflying" + to_string(i + 1) + ".png");
    sf::Texture e2DyingTextures[MAX_E2_DYING];
    for (int i = 0; i < MAX_E2_DYING; i++)      e2DyingTextures[i].loadFromFile("foogadying" + to_string(i + 1) + ".png");

    sf::Texture e2WalkTexturesLvl67[MAX_E2_WALK];
    sf::Texture e2WalkAngryTexturesLvl67[MAX_E2_ANGRY];
    sf::Texture e2StruggleTexturesLvl67[MAX_E2_STRUGGLE];
    sf::Texture e2DyingTexturesLvl67[MAX_E2_DYING];

    for (int i = 0; i < MAX_E2_WALK; i++)
        e2WalkTexturesLvl67[i].loadFromFile("b_foogaflying" + to_string(i + 1) + ".png");
    for (int i = 0; i < MAX_E2_ANGRY; i++)
        e2WalkAngryTexturesLvl67[i].loadFromFile("b_foogaflying" + to_string((i % 3) + 1) + ".png");
    for (int i = 0; i < MAX_E2_STRUGGLE; i++)
        e2StruggleTexturesLvl67[i].loadFromFile("b_foogaflying" + to_string(i + 1) + ".png");
    for (int i = 0; i < MAX_E2_DYING; i++)
        e2DyingTexturesLvl67[i].loadFromFile("b_foogadying" + to_string(i + 1) + ".png");

    sf::Texture e2WalkTexturesLvl89[MAX_E2_WALK];
    sf::Texture e2WalkAngryTexturesLvl89[MAX_E2_ANGRY];
    sf::Texture e2StruggleTexturesLvl89[MAX_E2_STRUGGLE];
    sf::Texture e2DyingTexturesLvl89[MAX_E2_DYING];

    for (int i = 0; i < MAX_E2_WALK; i++)
        e2WalkTexturesLvl89[i].loadFromFile("b_foogaflying" + to_string(i + 1) + ".png");
    for (int i = 0; i < MAX_E2_ANGRY; i++)
        e2WalkAngryTexturesLvl89[i].loadFromFile("b_foogaflying" + to_string((i % 3) + 1) + ".png");
    for (int i = 0; i < MAX_E2_STRUGGLE; i++)
        e2StruggleTexturesLvl89[i].loadFromFile("b_foogaflying" + to_string(i + 1) + ".png");
    for (int i = 0; i < MAX_E2_DYING; i++)
        e2DyingTexturesLvl89[i].loadFromFile("b_foogadying" + to_string(i + 1) + ".png");

    sf::Texture e3ShotTextures[MAX_E3_SHOT_FRAMES];
    for (int i = 0; i < MAX_E3_SHOT_FRAMES; i++) e3ShotTextures[i].loadFromFile("knife" + to_string(i + 1) + ".png");
    sf::Texture e3WalkTextures[MAX_E3_WALK];
    for (int i = 0; i < MAX_E3_WALK; i++)        e3WalkTextures[i].loadFromFile("tornado_blue_running" + to_string(i + 1) + ".png");
    sf::Texture e3WalkAngryTextures[MAX_E3_ANGRY];
    for (int i = 0; i < MAX_E3_ANGRY; i++)       e3WalkAngryTextures[i].loadFromFile("tornado_blue_running" + to_string((i % 3) + 1) + ".png");
    sf::Texture e3StruggleTextures[MAX_E3_STRUGGLE];
    for (int i = 0; i < MAX_E3_STRUGGLE; i++)    e3StruggleTextures[i].loadFromFile("tornado_blue_trapped" + to_string(i + 1) + ".png");
    sf::Texture e3DyingTextures[MAX_E3_DYING];
    for (int i = 0; i < MAX_E3_DYING; i++)       e3DyingTextures[i].loadFromFile("tornado_blue_dying" + to_string(i + 1) + ".png");
    sf::Texture e3AltTextures[MAX_E3_ALT];
    for (int i = 0; i < MAX_E3_ALT; i++)         e3AltTextures[i].loadFromFile("tornado_blue_spinning" + to_string(i + 1) + ".png");
    sf::Texture e3TransTextures[MAX_E3_TRANS];
    for (int i = 0; i < MAX_E3_TRANS; i++)       e3TransTextures[i].loadFromFile("tornado_blue_knife" + to_string(i + 1) + ".png");

   sf::Sprite levelDisplaySprite;
levelDisplaySprite.setPosition(400, 350);


    sf::Texture miniBossTextures[MAX_BOSS_FRAMES];
    for (int i = 0; i < MAX_BOSS_FRAMES; i++)   miniBossTextures[i].loadFromFile("mogera" + to_string(i + 1) + ".png");
    sf::Texture bossHurtTex;
    bossHurtTex.loadFromFile("mogera_last.png");
    sf::Texture minionWalkTextures[MAX_E_WALK];
    for (int i = 0; i < MAX_E_WALK; i++)        minionWalkTextures[i].loadFromFile("minion_walk" + to_string(i + 1) + ".png");
    sf::Texture bossProjTex;
    bossProjTex.loadFromFile("minion1.png");

    sf::Texture l10BossTextures[MAX_L10_BOSS_FRAMES];
    for (int i = 0; i < MAX_L10_BOSS_FRAMES; i++)       l10BossTextures[i].loadFromFile("gamachiki" + to_string(i + 1) + ".png");
    sf::Texture l10BossFloorTextures[MAX_L10_BOSS_FLOOR_FRAMES];
    for (int i = 0; i < MAX_L10_BOSS_FLOOR_FRAMES; i++) l10BossFloorTextures[i].loadFromFile("cloud" + to_string(i + 1) + ".png");
    sf::Texture l10MinionTextures[MAX_L10_MINION_FRAMES];
    for (int i = 0; i < MAX_L10_MINION_FRAMES; i++)     l10MinionTextures[i].loadFromFile("blacbomb" + to_string(i + 1) + ".png");
    sf::Texture l10MinionDeathTextures[MAX_L10_MINION_DEATH_FRAMES];
    for (int i = 0; i < MAX_L10_MINION_DEATH_FRAMES; i++) l10MinionDeathTextures[i].loadFromFile("blacbombdead" + to_string(i + 1) + ".png");
    sf::Texture l10BossProjTextures[MAX_L10_BOSS_PROJ_FRAMES];
    // The submitted artwork does not include the boss projectile frames.
    for (int i = 0; i < MAX_L10_BOSS_PROJ_FRAMES; ++i) {
        sf::Image orb;
        orb.create(24, 24, sf::Color::Transparent);
        for (int y = 0; y < 24; ++y) for (int x = 0; x < 24; ++x) {
            int d = (x-12)*(x-12) + (y-12)*(y-12);
            if (d <= 121) orb.setPixel(x, y, d < 30 + 8*i ? sf::Color::White :
                (d < 90 ? sf::Color(255, 175, 20) : sf::Color(215, 38, 12)));
        }
        l10BossProjTextures[i].loadFromImage(orb);
    }
    sf::Texture l10BombTextures[MAX_L10_BOMB_FRAMES];
    for (int i = 0; i < MAX_L10_BOMB_FRAMES; i++)       l10BombTextures[i].loadFromFile("bomb" + to_string(i + 1) + ".png");

   sf::Texture shopItemTextures[SHOP_ITEM_COUNT][SHOP_ITEM_FRAMES];
    for (int i = 0; i < SHOP_ITEM_COUNT; i++)
    for (int f = 0; f < SHOP_ITEM_FRAMES; f++)
        shopItemTextures[i][f].loadFromFile(SHOP_ITEM_IMAGES[i][f]);

    sf::Texture lifeIconTextures[MAX_LIFE_ICON_FRAMES];
    for (int i = 0; i < MAX_LIFE_ICON_FRAMES; i++)
        lifeIconTextures[i].loadFromFile("life" + to_string(i + 1) + ".png");

    sf::Texture cornerAnimTextures[MAX_CORNER_ANIM_FRAMES];
    for (int i = 0; i < MAX_CORNER_ANIM_FRAMES; i++)
        cornerAnimTextures[i].loadFromFile("coin" + to_string(i + 1) + ".png");

    sf::Texture itemTextures[MAX_ITEM_TYPES];
    for (int i = 0; i < MAX_ITEM_TYPES; i++) itemTextures[i].loadFromFile("item" + to_string(i + 1) + ".png");

    sf::Texture gIdleTex, gsIdleTex, superBallTex;
gIdleTex.loadFromFile("g_idle.png");
gsIdleTex.loadFromFile("gs_idle.png");
superBallTex.loadFromFile("super_ball.png");

sf::Texture gokuBlastTex;
gokuBlastTex.loadFromFile("goku_blast.png");

const int TRANSFORM2_TOTAL_FRAMES = 44;
sf::Texture gWalkTex[MAX_G_WALK];
for (int i = 0; i < MAX_G_WALK; i++) gWalkTex[i].loadFromFile("g_walk" + to_string(i+1) + ".png");

sf::Texture gJumpTex[MAX_G_JUMP];
for (int i = 0; i < MAX_G_JUMP; i++) gJumpTex[i].loadFromFile("g_jump" + to_string(i+1) + ".png");

sf::Texture gThrowTex[MAX_G_THROW];
for (int i = 0; i < MAX_G_THROW; i++) gThrowTex[i].loadFromFile("g_throw" + to_string(i+1) + ".png");

sf::Texture gDeathTex[MAX_G_DEATH];
for (int i = 0; i < MAX_G_DEATH; i++) gDeathTex[i].loadFromFile("g_death" + to_string(i+1) + ".png");

sf::Texture gChargeTex[MAX_G_CHARGE];
for (int i = 0; i < MAX_G_CHARGE; i++) gChargeTex[i].loadFromFile("g_charge" + to_string(i+1) + ".png");

sf::Texture gsWalkTex[MAX_GS_WALK];
for (int i = 0; i < MAX_GS_WALK; i++) gsWalkTex[i].loadFromFile("gs_walk" + to_string(i+1) + ".png");

sf::Texture gsThrowTex[MAX_GS_THROW];
for (int i = 0; i < MAX_GS_THROW; i++) gsThrowTex[i].loadFromFile("gs_throw" + to_string(i+1) + ".png");



sf::Texture gsbIdleTex;
sf::Texture gsbWalkTex[MAX_GSB_WALK];
sf::Texture gsbThrowTex[MAX_GSB_THROW];
sf::Texture gsbBlastTex;
sf::Texture gsbChargeTex[MAX_GSB_CHARGE];

sf::Texture gsb2IdleTex;
sf::Texture gsb2WalkTex[MAX_GSB2_WALK];
sf::Texture gsb2ThrowTex[MAX_GSB2_THROW];
sf::Texture gsb2BlastTex;
sf::Texture gsb2ChargeTex[MAX_GSB_CHARGE];


gsbIdleTex.loadFromFile("1g_idle1.png");
gsbBlastTex.loadFromFile("super_ball.png");
for (int i = 0; i < MAX_GSB_WALK; i++)   gsbWalkTex[i].loadFromFile("1gs_walk" + to_string(i+1) + ".png");
for (int i = 0; i < MAX_GSB_THROW; i++)  gsbThrowTex[i].loadFromFile("1g_throw" + to_string(i+1) + ".png");
for (int i = 0; i < MAX_GSB_CHARGE; i++) gsbChargeTex[i].loadFromFile("1g_charge" + to_string(i+1) + ".png");

gsb2IdleTex.loadFromFile("1g_idle1.png");
gsb2BlastTex.loadFromFile("super_ball.png");
for (int i = 0; i < MAX_GSB2_WALK; i++)  gsb2WalkTex[i].loadFromFile("1gs_walk" + to_string(i+1) + ".png");
for (int i = 0; i < MAX_GSB2_THROW; i++) gsb2ThrowTex[i].loadFromFile("1g_throw" + to_string(i+1) + ".png");
for (int i = 0; i < MAX_GSB_CHARGE; i++) gsb2ChargeTex[i].loadFromFile("2g_charge" + to_string(i+1) + ".png");


    int   cornerAnimFrame = 0;
    float cornerAnimTimer = 0.0f;

    // ── Leaderboard loader lambda ────────────────────────────────────
    auto loadLeaderboard = [&]() {
        lbCount = 0;
        ifstream f("leaderboard.txt");
        while (lbCount < 10 && f >> lbNames[lbCount] >> lbScores[lbCount])
            lbCount++;
    };
    // ────────────────────────────────────────────────────────────────

    // ============================================
    // HELPER FUNCTIONS FOR LEVEL-SPECIFIC TEXTURES
    // ============================================
    auto getEWalkTextures = [&](int level) -> sf::Texture* {
        if (level >= 8 && level <= 9) return eWalkTexturesLvl89;
        if (level >= 6 && level <= 7) return eWalkTexturesLvl67;
        return eWalkTextures;
    };

    auto getEWalkAngryTextures = [&](int level) -> sf::Texture* {
        if (level >= 8 && level <= 9) return eWalkAngryTexturesLvl89;
        if (level >= 6 && level <= 7) return eWalkAngryTexturesLvl67;
        return eWalkAngryTextures;
    };

    auto getClearTextures = [&](int level) -> sf::Texture* {
        if (level >= 8 && level <= 9) return clearTexturesLvl89;
        if (level >= 6 && level <= 7) return clearTexturesLvl67;
        return clearTextures;
    };

    auto getStruggleTextures = [&](int level) -> sf::Texture* {
        if (level >= 8 && level <= 9) return struggleTexturesLvl89;
        if (level >= 6 && level <= 7) return struggleTexturesLvl67;
        return struggleTextures;
    };

    auto getRelifeTextures = [&](int level) -> sf::Texture* {
        if (level >= 8 && level <= 9) return relifeTexturesLvl89;
        if (level >= 6 && level <= 7) return relifeTexturesLvl67;
        return relifeTextures;
    };

    auto getE2WalkTextures = [&](int level) -> sf::Texture* {
        if (level >= 8 && level <= 9) return e2WalkTexturesLvl89;
        if (level >= 6 && level <= 7) return e2WalkTexturesLvl67;
        return e2WalkTextures;
    };

    auto getE2WalkAngryTextures = [&](int level) -> sf::Texture* {
        if (level >= 8 && level <= 9) return e2WalkAngryTexturesLvl89;
        if (level >= 6 && level <= 7) return e2WalkAngryTexturesLvl67;
        return e2WalkAngryTextures;
    };

    auto getE2StruggleTextures = [&](int level) -> sf::Texture* {
        if (level >= 8 && level <= 9) return e2StruggleTexturesLvl89;
        if (level >= 6 && level <= 7) return e2StruggleTexturesLvl67;
        return e2StruggleTextures;
    };

    auto getE2DyingTextures = [&](int level) -> sf::Texture* {
        if (level >= 8 && level <= 9) return e2DyingTexturesLvl89;
        if (level >= 6 && level <= 7) return e2DyingTexturesLvl67;
        return e2DyingTextures;
    };

    // ---------------------------------------------------------------
    //  GAME STATE VARIABLES
    // ---------------------------------------------------------------
    int   score1 = 0, score2 = 0;
    int   lives1 = 3, lives2 = 3;
    int   enemiesKilled = 0;
    bool  gameOver = false, isStageCleared = false;
    float transitionTimer = 0.0f;
    const float TRANSITION_DELAY = 3.0f;
    bool showHitboxes = false; // <-- ADD THIS LINE

    bool pauseMenuOpen    = false;
    int  pauseMenuSelection = 0;

    bool   shopOpen         = false;
    int    shopSelection    = 0;
    string shopMessage      = "";
    float  shopMessageTimer = 0.0f;

int    shopItemFrame[SHOP_ITEM_COUNT] = {0};
float  shopItemAnimTimer[SHOP_ITEM_COUNT] = {0.0f};

    // --- PLAYER 1 STATE ---
    sf::RectangleShape player(sf::Vector2f(50, 70));
    player.setTexture(&idleTex);
    player.setOrigin(25, 0);
    player.setPosition(400, 480);
    sf::Vector2f pVel(0, 0);

    bool  isGrounded = false;
    int   pDir = 1, walkFrame = 0, jumpFrame = 0, deathFrame = 0, startFrame = 0, pushFrame = 0, victoryFrame = 0;
    bool  isFiring = false, isPushing = false, isDying = false, isSpawning = true;
    int   fireFrame = 0;
    float fireAnimTimer = 0.0f, animTimer = 0.0f;
    const float animSpeed = 0.1f;
    float prevPlayerBottomY = 0.0f;
    bool  isInvincible = false;
    float invincibilityTimer = 0.0f;
    const float INVINCIBILITY_DURATION = 5.0f;
    float speedMultiplier = 1.0f, speedTimer = 0.0f;
    bool deathSoundPlayed = false;  // ADD THIS LINE

    // --- PLAYER 2 STATE ---
    sf::RectangleShape player2(sf::Vector2f(50, 70));
    player2.setTexture(&p2IdleTex);
    player2.setOrigin(25, 0);
    player2.setPosition(450, 480);
    sf::Vector2f pVel2(0, 0);

    bool  isGrounded2 = false;
    int   pDir2 = 1, walkFrame2 = 0, jumpFrame2 = 0, deathFrame2 = 0, startFrame2 = 0, pushFrame2 = 0;
    bool  isFiring2 = false, isPushing2 = false, isDying2 = false, isSpawning2 = true;
    int   fireFrame2 = 0;
    float fireAnimTimer2 = 0.0f, animTimer2 = 0.0f;
    float prevPlayerBottomY2 = 0.0f;
    bool  isInvincible2 = false;
    float invincibilityTimer2 = 0.0f;
    float speedMultiplier2 = 1.0f, speedTimer2 = 0.0f;




    // ---------------------------------------------------------------
    //  PLATFORMS
    // ---------------------------------------------------------------
    Platform platforms[MAX_PLATFORMS];

    auto refreshPlatformTextures = [&]() {
        int li = levelIdx();
        for (int i = 0; i < MAX_PLATFORMS; i++) {
            sf::Vector2f sz = platforms[i].shape.getSize();
            if (sz.x == 0) continue;
            if (i == 0) {
                floorTextures[li].setSmooth(true);
                floorTextures[li].setRepeated(true);
                platforms[i].shape.setTexture(&floorTextures[li]);
                platforms[i].shape.setTextureRect(sf::IntRect(0, 0, 800, floorTextures[li].getSize().y));
            } else {
                platforms[i].shape.setTexture(&airTextures[li]);
            }
        }
    };

    auto hidePlatform = [&](int idx) {
        platforms[idx].shape.setSize({ 0, 0 });
        platforms[idx].shape.setPosition(-9999, -9999);
        platforms[idx].oneWay = true;
    };

    auto setupFloorPlatform = [&](int li) {
        floorTextures[li].setSmooth(true);
        floorTextures[li].setRepeated(true);
        platforms[0].shape.setSize({ 800, 40 });
        platforms[0].shape.setPosition(0, 560);
        platforms[0].shape.setTexture(&floorTextures[li]);
        platforms[0].shape.setTextureRect(sf::IntRect(0, 0, 800, floorTextures[li].getSize().y));
        platforms[0].oneWay = false;
    };

    auto setupLevel1Platforms = [&]() {
        int li = levelIdx();
        setupFloorPlatform(li);
        float pPos[5][3] = { {0,430,280},{520,430,280},{300,310,200},{50,190,250},{500,190,250} };
        for (int i = 1; i <= 5; i++) { platforms[i].shape.setSize({ pPos[i-1][2], 35 }); platforms[i].shape.setPosition(pPos[i-1][0], pPos[i-1][1]); platforms[i].shape.setTexture(&airTextures[li]); platforms[i].oneWay = true; }
        hidePlatform(6); hidePlatform(7); hidePlatform(8); hidePlatform(9);
    };

    auto setupLevel2Platforms = [&]() {
        int li = levelIdx();
        setupFloorPlatform(li);
        float pPos[4][3] = { {0,430,580},{180,310,600},{50,190,250},{500,190,250} };
        for (int i = 1; i <= 4; i++) { platforms[i].shape.setSize({ pPos[i-1][2], 35 }); platforms[i].shape.setPosition(pPos[i-1][0], pPos[i-1][1]); platforms[i].shape.setTexture(&airTextures[li]); platforms[i].oneWay = true; }
        hidePlatform(5); hidePlatform(6); hidePlatform(7); hidePlatform(8); hidePlatform(9);
    };

    auto setupLevel3Platforms = [&]() {
        int li = levelIdx();
        setupFloorPlatform(li);
        float pPos[5][3] = { {0,430,350},{450,430,350},{210,310,400},{50,190,250},{500,190,250} };
        for (int i = 1; i <= 5; i++) { platforms[i].shape.setSize({ pPos[i-1][2], 35 }); platforms[i].shape.setPosition(pPos[i-1][0], pPos[i-1][1]); platforms[i].shape.setTexture(&airTextures[li]); platforms[i].oneWay = true; }
        hidePlatform(6); hidePlatform(7); hidePlatform(8); hidePlatform(9);
    };

    auto setupLevel4Platforms = [&]() {
        int li = levelIdx();
        setupFloorPlatform(li);
        float pPos[6][3] = { {0,430,350},{450,430,350},{210,310,400},{50,190,250},{500,190,250},{300,100,200} };
        for (int i = 1; i <= 6; i++) { platforms[i].shape.setSize({ pPos[i-1][2], 35 }); platforms[i].shape.setPosition(pPos[i-1][0], pPos[i-1][1]); platforms[i].shape.setTexture(&airTextures[li]); platforms[i].oneWay = true; }
        hidePlatform(7); hidePlatform(8); hidePlatform(9);
    };

    auto setupLevel5Platforms = [&]() {
        int li = levelIdx();
        setupFloorPlatform(li);
        float pPos[5][3] = { {0,430,280},{520,300,280},{300,310,200},{50,190,250},{520,330,280} };
        for (int i = 1; i <= 5; i++) { platforms[i].shape.setSize({ pPos[i-1][2], 35 }); platforms[i].shape.setPosition(pPos[i-1][0], pPos[i-1][1]); platforms[i].shape.setTexture(&airTextures[li]); platforms[i].oneWay = true; }
        hidePlatform(6); hidePlatform(7); hidePlatform(8); hidePlatform(9);
    };

    auto setupLevel6Platforms = [&]() {
        int li = levelIdx();
        setupFloorPlatform(li);
        float pPos[7][3] = { {0,450,200},{600,450,200},{180,340,440},{0,230,340},{460,230,340},{0,120,250},{550,120,250} };
        for (int i = 1; i <= 7; i++) { platforms[i].shape.setSize({ pPos[i-1][2], 30 }); platforms[i].shape.setPosition(pPos[i-1][0], pPos[i-1][1]); platforms[i].shape.setTexture(&airTextures[li]); platforms[i].oneWay = true; }
        hidePlatform(8); hidePlatform(9);
    };

    auto setupLevel7Platforms = [&]() {
        int li = levelIdx();
        setupFloorPlatform(li);
        float pPos[7][3] = { {0,440,320},{480,440,320},{160,340,480},{160,260,480},{0,160,240},{560,160,240},{200,40,400} };
        for (int i = 1; i <= 7; i++) { platforms[i].shape.setSize({ pPos[i-1][2], 30 }); platforms[i].shape.setPosition(pPos[i-1][0], pPos[i-1][1]); platforms[i].shape.setTexture(&airTextures[li]); platforms[i].oneWay = false; }
    };

    auto setupLevel8Platforms = [&]() {
        int li = levelIdx();
        setupFloorPlatform(li);
        float pPos[9][3] = { {120,460,560},{0,380,180},{620,380,180},{120,300,560},{0,220,180},{620,220,180},{120,140,560},{0,60,240},{560,60,240} };
        for (int i = 1; i <= 9; i++) { platforms[i].shape.setSize({ pPos[i-1][2], 25 }); platforms[i].shape.setPosition(pPos[i-1][0], pPos[i-1][1]); platforms[i].shape.setTexture(&airTextures[li]); platforms[i].oneWay = true; }
    };

    auto setupLevel9Platforms = [&]() {
        int li = levelIdx();
        setupFloorPlatform(li);
        float pPos[7][3] = { {200,480,400},{0,400,150},{650,400,150},{120,310,220},{460,310,220},{130,220,530},{290,140,200} };
        for (int i = 1; i <= 7; i++) { platforms[i].shape.setSize({ pPos[i-1][2], 30 }); platforms[i].shape.setPosition(pPos[i-1][0], pPos[i-1][1]); platforms[i].shape.setTexture(&airTextures[li]); platforms[i].oneWay = true; }
        hidePlatform(8); hidePlatform(9);
    };

    auto setupLevel10Platforms = [&]() {
        int li = levelIdx();
        setupFloorPlatform(li);
        float pPos[9][3] = { {0,480,160},{640,480,160},{200,400,400},{0,310,200},{600,310,200},{200,220,400},{0,130,240},{560,130,240},{270,50,260} };
        for (int i = 1; i <= 9; i++) { platforms[i].shape.setSize({ pPos[i-1][2], 25 }); platforms[i].shape.setPosition(pPos[i-1][0], pPos[i-1][1]); platforms[i].shape.setTexture(&airTextures[li]); platforms[i].oneWay = true; }
    };

    // ---------------------------------------------------------------
    //  ENEMIES
    // ---------------------------------------------------------------
    Enemy enemies[MAX_ENEMIES];
    Projectile e3Projectiles[MAX_E3_PROJECTILES];

    auto initEnemyBase = [&](int i) {
        enemies[i].shape.setSize({ 60, 75 }); enemies[i].shape.setOrigin(30, 0); enemies[i].state = EnemyState::ALIVE;
        enemies[i].health = 7; enemies[i].active = true; enemies[i].stunTimer = 0.0f; enemies[i].dyingFrame = 0;
        enemies[i].isAngry = false; enemies[i].isLaunched = false; enemies[i].velocity = {0, 0};
        enemies[i].direction = (i % 2 == 0) ? 1 : -1; enemies[i].behaviorTimer = 0.0f; enemies[i].shootTimer = 0.0f;
        enemies[i].isFlying = false; enemies[i].lastBehaviorState = -1; enemies[i].currentFrame = 0;
        enemies[i].struggleFrame = 0; enemies[i].animTimer = 0.0f; enemies[i].relifeFrame = 0;
        enemies[i].lastHitBy = 1;
    };

    auto resetLevel1Enemies = [&]() {
        for (int i = 0; i < MAX_ENEMIES; i++) enemies[i].active = false;
        for (int i = 0; i < 4; i++) {
            initEnemyBase(i); enemies[i].type = 0;
            if (i == 0) { enemies[i].shape.setPosition(150, 115); enemies[i].minX = 20;  enemies[i].maxX = 260; }
            if (i == 1) { enemies[i].shape.setPosition(600, 115); enemies[i].minX = 520; enemies[i].maxX = 750; }
            if (i == 2) { enemies[i].shape.setPosition(400, 235); enemies[i].minX = 320; enemies[i].maxX = 480; }
            if (i == 3) { enemies[i].shape.setPosition(100, 485); enemies[i].minX = 20;  enemies[i].maxX = 780; }
        }
    };

    auto resetLevel2Enemies = [&]() {
        enemiesKilled = 0; for (int i = 0; i < MAX_ENEMIES; i++) enemies[i].active = false;
        for (int i = 0; i < 4; i++) {
            initEnemyBase(i); enemies[i].type = (i % 2 == 0) ? 0 : 1;
            if (i == 0) { enemies[i].shape.setPosition(150, 115); enemies[i].minX = 20;  enemies[i].maxX = 260; }
            if (i == 1) { enemies[i].shape.setPosition(600, 115); enemies[i].minX = 520; enemies[i].maxX = 750; }
            if (i == 2) { enemies[i].shape.setPosition(400, 235); enemies[i].minX = 320; enemies[i].maxX = 480; }
            if (i == 3) { enemies[i].shape.setPosition(100, 485); enemies[i].minX = 20;  enemies[i].maxX = 780; }
        }
    };

    auto resetLevel3Enemies = [&]() {
        enemiesKilled = 0;
        for (int i = 0; i < MAX_ENEMIES; i++) {
            initEnemyBase(i);
            if      (i == 0) { enemies[i].type = 0; enemies[i].shape.setPosition(150, 115); enemies[i].minX = 20;  enemies[i].maxX = 260; }
            else if (i == 1) { enemies[i].type = 1; enemies[i].shape.setPosition(600, 115); enemies[i].minX = 520; enemies[i].maxX = 750; }
            else if (i == 2) { enemies[i].type = 0; enemies[i].shape.setPosition(400, 235); enemies[i].minX = 320; enemies[i].maxX = 480; }
            else if (i == 3) { enemies[i].type = 1; enemies[i].shape.setPosition(100, 485); enemies[i].minX = 20;  enemies[i].maxX = 780; }
            else if (i == 4) { enemies[i].type = 2; enemies[i].shape.setPosition(650, 355); enemies[i].minX = 520; enemies[i].maxX = 780; }
            else if (i == 5) { enemies[i].type = 2; enemies[i].shape.setPosition(250, 115); enemies[i].minX = 20;  enemies[i].maxX = 490; }
        }
        for (int i = 0; i < MAX_E3_PROJECTILES; i++) e3Projectiles[i].active = false;
    };

    auto resetLevel4Enemies = [&]() {
        enemiesKilled = 0;
        for (int i = 0; i < MAX_ENEMIES; i++) {
            initEnemyBase(i);
            if      (i == 0) { enemies[i].type = 0; enemies[i].shape.setPosition(150, 115); enemies[i].minX = 20;  enemies[i].maxX = 260; }
            else if (i == 1) { enemies[i].type = 1; enemies[i].shape.setPosition(600, 115); enemies[i].minX = 520; enemies[i].maxX = 750; }
            else if (i == 2) { enemies[i].type = 0; enemies[i].shape.setPosition(400, 235); enemies[i].minX = 320; enemies[i].maxX = 480; }
            else if (i == 3) { enemies[i].type = 1; enemies[i].shape.setPosition(100, 485); enemies[i].minX = 20;  enemies[i].maxX = 780; }
            else if (i == 4) { enemies[i].type = 2; enemies[i].shape.setPosition(650, 355); enemies[i].minX = 520; enemies[i].maxX = 780; }
            else if (i == 5) { enemies[i].type = 2; enemies[i].shape.setPosition(250, 115); enemies[i].minX = 20;  enemies[i].maxX = 490; }
        }
        for (int i = 0; i < MAX_E3_PROJECTILES; i++) e3Projectiles[i].active = false;
    };

    auto resetLevel5Enemies = [&]() {
        enemiesKilled = 0; for (int i = 0; i < MAX_ENEMIES; i++) enemies[i].active = false;
        for (int i = 0; i < 4; i++) {
            initEnemyBase(i); enemies[i].type = 0;
            if (i == 0) { enemies[i].shape.setPosition(150, 115); enemies[i].minX = 20;  enemies[i].maxX = 260; }
            if (i == 1) { enemies[i].shape.setPosition(600, 115); enemies[i].minX = 520; enemies[i].maxX = 750; }
            if (i == 2) { enemies[i].shape.setPosition(400, 235); enemies[i].minX = 320; enemies[i].maxX = 480; }
            if (i == 3) { enemies[i].shape.setPosition(100, 485); enemies[i].minX = 20;  enemies[i].maxX = 780; }
        }
        for (int i = 0; i < MAX_E3_PROJECTILES; i++) e3Projectiles[i].active = false;
    };

    auto resetLevel6Enemies = [&]() {
        enemiesKilled = 0;
        for (int i = 0; i < MAX_ENEMIES; i++) {
            initEnemyBase(i);
            if      (i == 0) { enemies[i].type = 0; enemies[i].shape.setPosition(125, 45);  enemies[i].minX = 10;  enemies[i].maxX = 220; }
            else if (i == 1) { enemies[i].type = 1; enemies[i].shape.setPosition(675, 45);  enemies[i].minX = 560; enemies[i].maxX = 790; }
            else if (i == 2) { enemies[i].type = 0; enemies[i].shape.setPosition(400, 265); enemies[i].minX = 200; enemies[i].maxX = 600; }
            else if (i == 3) { enemies[i].type = 1; enemies[i].shape.setPosition(100, 485); enemies[i].minX = 20;  enemies[i].maxX = 780; }
            else if (i == 4) { enemies[i].type = 2; enemies[i].shape.setPosition(630, 155); enemies[i].minX = 470; enemies[i].maxX = 790; }
            else if (i == 5) { enemies[i].type = 2; enemies[i].shape.setPosition(170, 155); enemies[i].minX = 10;  enemies[i].maxX = 330; }
        }
        for (int i = 0; i < MAX_E3_PROJECTILES; i++) e3Projectiles[i].active = false;
    };

    auto resetLevel7Enemies = [&]() {
        enemiesKilled = 0;
        for (int i = 0; i < MAX_ENEMIES; i++) {
            initEnemyBase(i);
            if      (i == 0) { enemies[i].type = 0; enemies[i].shape.setPosition(160, 365); enemies[i].minX = 10;  enemies[i].maxX = 290; }
            else if (i == 1) { enemies[i].type = 1; enemies[i].shape.setPosition(640, 365); enemies[i].minX = 490; enemies[i].maxX = 790; }
            else if (i == 2) { enemies[i].type = 0; enemies[i].shape.setPosition(400, 265); enemies[i].minX = 170; enemies[i].maxX = 630; }
            else if (i == 3) { enemies[i].type = 1; enemies[i].shape.setPosition(300, 185); enemies[i].minX = 170; enemies[i].maxX = 630; }
            else if (i == 4) { enemies[i].type = 2; enemies[i].shape.setPosition(500, -35); enemies[i].minX = 210; enemies[i].maxX = 590; }
            else if (i == 5) { enemies[i].type = 2; enemies[i].shape.setPosition(120, 85);  enemies[i].minX = 10;  enemies[i].maxX = 230; }
        }
        for (int i = 0; i < MAX_E3_PROJECTILES; i++) e3Projectiles[i].active = false;
    };

    auto resetLevel8Enemies = [&]() {
        enemiesKilled = 0;
        for (int i = 0; i < MAX_ENEMIES; i++) {
            initEnemyBase(i);
            if      (i == 0) { enemies[i].type = 1; enemies[i].shape.setPosition(60,  300); enemies[i].minX = 10;  enemies[i].maxX = 150; }
            else if (i == 1) { enemies[i].type = 1; enemies[i].shape.setPosition(740, 300); enemies[i].minX = 650; enemies[i].maxX = 780; }
            else if (i == 2) { enemies[i].type = 0; enemies[i].shape.setPosition(400, 380); enemies[i].minX = 150; enemies[i].maxX = 650; }
            else if (i == 3) { enemies[i].type = 0; enemies[i].shape.setPosition(100, 485); enemies[i].minX = 20;  enemies[i].maxX = 780; }
            else if (i == 4) { enemies[i].type = 2; enemies[i].shape.setPosition(650,  60); enemies[i].minX = 580; enemies[i].maxX = 780; }
            else if (i == 5) { enemies[i].type = 2; enemies[i].shape.setPosition(150,  60); enemies[i].minX = 20;  enemies[i].maxX = 220; }
        }
        for (int i = 0; i < MAX_E3_PROJECTILES; i++) e3Projectiles[i].active = false;
    };

    auto resetLevel9Enemies = [&]() {
        enemiesKilled = 0;
        for (int i = 0; i < MAX_ENEMIES; i++) {
            initEnemyBase(i);
            if      (i == 0) { enemies[i].type = 0; enemies[i].shape.setPosition(250,  65); enemies[i].minX = 200; enemies[i].maxX = 550; }
            else if (i == 1) { enemies[i].type = 1; enemies[i].shape.setPosition(500,  65); enemies[i].minX = 200; enemies[i].maxX = 550; }
            else if (i == 2) { enemies[i].type = 0; enemies[i].shape.setPosition(200, 235); enemies[i].minX = 120; enemies[i].maxX = 300; }
            else if (i == 3) { enemies[i].type = 1; enemies[i].shape.setPosition(550, 235); enemies[i].minX = 460; enemies[i].maxX = 640; }
            else if (i == 4) { enemies[i].type = 2; enemies[i].shape.setPosition( 60, 325); enemies[i].minX =   0; enemies[i].maxX = 120; }
            else if (i == 5) { enemies[i].type = 2; enemies[i].shape.setPosition(720, 325); enemies[i].minX = 650; enemies[i].maxX = 780; }
        }
        for (int i = 0; i < MAX_E3_PROJECTILES; i++) e3Projectiles[i].active = false;
    };

    auto resetLevel10Enemies = [&]() {
        enemiesKilled = 0; for (int i = 0; i < MAX_ENEMIES; i++) enemies[i].active = false;
        for (int i = 0; i < 4; i++) {
            initEnemyBase(i); enemies[i].type = 0;
            if (i == 0) { enemies[i].shape.setPosition(150, 115); enemies[i].minX = 20;  enemies[i].maxX = 260; }
            if (i == 1) { enemies[i].shape.setPosition(600, 115); enemies[i].minX = 520; enemies[i].maxX = 750; }
            if (i == 2) { enemies[i].shape.setPosition(400, 235); enemies[i].minX = 320; enemies[i].maxX = 480; }
            if (i == 3) { enemies[i].shape.setPosition(100, 485); enemies[i].minX = 20;  enemies[i].maxX = 780; }
        }
        for (int i = 0; i < MAX_E3_PROJECTILES; i++) e3Projectiles[i].active = false;
    };

    // ---------------------------------------------------------------
    //  LEVEL 5 BOSS
    // ---------------------------------------------------------------
    MiniBoss boss;
    auto resetBoss = [&]() {
        boss.shape.setSize({ 80, 100 }); boss.shape.setOrigin(40, 0); boss.shape.setPosition(400, 360); boss.shape.setScale(1.5f, 1.5f);
        boss.shape.setTexture(&miniBossTextures[0]); boss.active = true;
        boss.health = 100;
        boss.fireTimer = 0.0f; boss.jumpTimer = 0.0f;
        boss.velocity = {0, 0}; boss.jumpUp = true; boss.isFallingDown = false;
        boss.isGrounded = false; boss.currentFrame = 0; boss.animTimer = 0.0f;
    };

    BossPhase2 bossP2;
    auto resetBossP2 = [&]() {
        bossP2.shape.setSize({ 90, 110 }); bossP2.shape.setOrigin(45, 0); bossP2.shape.setScale(1.0f, 1.0f); bossP2.shape.setTexture(&bossHurtTex);
        bossP2.active = false; bossP2.health = 7; bossP2.direction = -1; bossP2.velocity = {0, 0}; bossP2.jumpTimer = 0.0f;
        bossP2.animTimer = 0.0f; bossP2.currentFrame = 0; bossP2.isGrounded = false; bossP2.prevBottomY = 0.0f;
    };

    BossMinion bossProjectiles[MAX_BOSS_PROJECTILES];
    auto resetBossMinions = [&]() {
        for (int i = 0; i < MAX_BOSS_PROJECTILES; i++) {
            bossProjectiles[i].active = false; bossProjectiles[i].hasHitFloor = false; bossProjectiles[i].isStunned = false;
            bossProjectiles[i].stunTimer2 = 0.0f; bossProjectiles[i].health = 5;
        }
    };

    resetBoss(); resetBossP2(); resetBossMinions();

    // ---------------------------------------------------------------
    //  LEVEL 10 BOSS
    // ---------------------------------------------------------------
    L10Boss l10Boss;
    L10Minion l10Minions[MAX_L10_MINIONS];
    float l10MinionSpawnTimer = 0.0f;
    L10BossProjectile l10BossProjs[MAX_L10_BOSS_PROJ];
    float l10BossProjSpawnTimer = 0.0f;
    L10BossBomb l10Bombs[MAX_L10_BOSS_BOMBS];
    float l10BombSpawnTimer   = 0.0f;
    float l10BombNextInterval = 5.0f + static_cast<float>(rand() % 11);

    auto resetL10Boss = [&]() {
        l10Boss.shape.setSize({300, 220}); l10Boss.shape.setOrigin(150, 0); l10Boss.shape.setPosition(400, 300); l10Boss.active = true;
        l10Boss.health = 100; l10Boss.maxHealth = 100; l10Boss.minY = 20; l10Boss.maxY = 450; l10Boss.vDirection = 1;
        l10Boss.bossFrame = 0; l10Boss.bossAnimTimer = 0.0f; l10Boss.hitFlashTimer = 0.0f; l10Boss.shape.setTexture(&l10BossTextures[0]);
        l10Boss.floorFrame = 0; l10Boss.floorAnimTimer = 0.0f; l10Boss.floorSprite.setTexture(l10BossFloorTextures[0]); l10Boss.floorSprite.setScale(2.0f, 0.85f);
    };

    auto resetL10Minions = [&]() {
        for (int i = 0; i < MAX_L10_MINIONS; i++) {
            l10Minions[i].active = false; l10Minions[i].state = MinionState::PROJECTILE; l10Minions[i].health = L10_MINION_MAX_HEALTH;
            l10Minions[i].currentFrame = 0; l10Minions[i].deathFrame = 0; l10Minions[i].animTimer = 0.0f; l10Minions[i].velocity = {0, 0};
            l10Minions[i].isStunned = false; l10Minions[i].stunTimer = 0.0f; l10Minions[i].respawnTimer = 0.0f;
        }
        l10MinionSpawnTimer = 0.0f;
    };

    auto resetL10BossProjs = [&]() { for (int i = 0; i < MAX_L10_BOSS_PROJ; i++) l10BossProjs[i].active = false; l10BossProjSpawnTimer = 0.0f; };
    auto resetL10Bombs     = [&]() { for (int i = 0; i < MAX_L10_BOSS_BOMBS; i++) l10Bombs[i].active = false; l10BombSpawnTimer = 0.0f; l10BombNextInterval = 5.0f + static_cast<float>(rand() % 11); };

    resetL10Boss(); resetL10Minions(); resetL10BossProjs(); resetL10Bombs();

    // ---------------------------------------------------------------
    //  ITEM & PROJECTILES
    // ---------------------------------------------------------------
    Item gameItem;
    auto spawnItem = [&]() {
        gameItem.active = true; gameItem.shape.setSize({ 35, 35 }); gameItem.shape.setOrigin(17.5f, 0); gameItem.type = rand() % MAX_ITEM_TYPES;
        gameItem.shape.setTexture(&itemTextures[gameItem.type]); float randX = static_cast<float>(rand() % 700 + 50);
        gameItem.shape.setPosition(randX, -50); gameItem.velocity = { 0, 0 };
    };

    // ★ Spawn 5 rain items
auto spawnItemRain = [&]() {
    isItemRainPhase = true;
    itemRainTimer = ITEM_RAIN_DURATION;
    itemRainMovementLocked = false;
    for (int i = 0; i < MAX_RAIN_ITEMS; i++) {
        rainItems[i].active = true;
        rainItems[i].type = rand() % MAX_ITEM_TYPES;
        rainItems[i].shape.setSize({ 35, 35 });
        rainItems[i].shape.setOrigin(17.5f, 0);
        rainItems[i].shape.setTexture(&itemTextures[rainItems[i].type]);
        float spreadX = 120.0f + i * 130.0f;
        rainItems[i].shape.setPosition(spreadX, -50.0f - i * 60.0f);
        rainItems[i].velocity = { 0, 0 };
    }
};

// ★ Reset rain items
auto resetRainItems = [&]() {
    for (int i = 0; i < MAX_RAIN_ITEMS; i++) rainItems[i].active = false;
    isItemRainPhase = false;
    itemRainTimer = 0.0f;
    itemRainMovementLocked = false;
};


    Projectile snowballs[MAX_PROJECTILES];
    Projectile snowballs2[MAX_PROJECTILES];

    setupLevel1Platforms();
    resetLevel1Enemies();

    // ── Helper lambda: fully reset game state to a chosen level ─────
    auto jumpToLevel = [&](int chosenLevel) {
        if (chosenLevel < 0) chosenLevel = 0;
        if (chosenLevel > 9) chosenLevel = 9;

        // --- ADD MUSIC LOGIC HERE ---
        string levelTracks[10] = {
            "level1.ogg", "level2.ogg", "level3.ogg", "level4.ogg", "boss5.ogg",
            "level6.ogg", "level7.ogg", "level8.ogg", "level9.ogg", "boss10.ogg"
        };
        playTrack(levelTracks[chosenLevel]);
        // ----------------------------


        currentState = static_cast<GameState>(chosenLevel);

        int li = chosenLevel;
        background.setTexture(bgTextures[li]);
        background.setScale(800.0f / bgTextures[li].getSize().x,
                            600.0f / bgTextures[li].getSize().y);

        switch (chosenLevel) {
            case 0: setupLevel1Platforms();  resetLevel1Enemies();  break;
            case 1: setupLevel2Platforms();  resetLevel2Enemies();  break;
            case 2: setupLevel3Platforms();  resetLevel3Enemies();  break;
            case 3: setupLevel4Platforms();  resetLevel4Enemies();  break;
            case 4: setupLevel5Platforms();  resetLevel5Enemies();
                    resetBoss(); resetBossP2(); resetBossMinions();
                    player.setPosition(550, 480); player2.setPosition(600, 480); break;
            case 5: setupLevel6Platforms();  resetLevel6Enemies();  break;
            case 6: setupLevel7Platforms();  resetLevel7Enemies();  break;
            case 7: setupLevel8Platforms();  resetLevel8Enemies();  break;
            case 8: setupLevel9Platforms();  resetLevel9Enemies();  break;
           case 9: setupLevel10Platforms(); resetLevel10Enemies();
            resetL10Boss(); resetL10Minions(); resetL10BossProjs(); resetL10Bombs();
            isInvincible = true; invincibilityTimer = 5.0f;
            if (isMultiplayer) { isInvincible2 = true; invincibilityTimer2 = 5.0f; }
            break;
        }
        if (chosenLevel != 4) {
            player.setPosition(400, 480);
            player2.setPosition(450, 480);
        }
        pVel = {0, 0}; pVel2 = {0, 0};
        player.setSize(sf::Vector2f(50, 70));  player.setOrigin(25, 0);
        player2.setSize(sf::Vector2f(50, 70)); player2.setOrigin(25, 0);

        score1 = 0; score2 = 0;
        lives1 = 3; lives2 = 3;
        enemiesKilled = 0;
        gameOver = false;
        isStageCleared = false;
        transitionTimer = 0.0f;
        pauseMenuOpen = false;
        shopOpen = false;
        shopMessage = "";
        shopForP2 = false;
        isDying = false;    isDying2 = false;
        isSpawning = true;  isSpawning2 = true;
        startFrame = 0;     startFrame2 = 0;
        deathFrame = 0;     deathFrame2 = 0;
        animTimer = 0;      animTimer2 = 0;
        isInvincible2 = false; invincibilityTimer2 = 0.0f;
        speedMultiplier = 1.0f; speedMultiplier2 = 1.0f;
        speedTimer = 0.0f;  speedTimer2 = 0.0f;
        isFiring = false;   isFiring2 = false;
        fireFrame = 0;      fireFrame2 = 0;
        gameItem.active = false;
        resetRainItems();
        p1CarriedSkill.reset();
        p2CarriedSkill.reset();
        isMultiplayer = false;


        player1Data.level  = chosenLevel + 1;
        player1Data.score  = 0;
        player1Data.lives  = 3;
    };
    // ────────────────────────────────────────────────────────────────

    sf::Clock clock;

    // =====================================================================
    //  GAME LOOP
    // =====================================================================
    while (window.isOpen()) {
        float ds = clock.restart().asSeconds();

        cornerAnimTimer += ds;
        if (cornerAnimTimer >= CORNER_ANIM_SPEED) {
            cornerAnimTimer = 0.0f;
            cornerAnimFrame = (cornerAnimFrame + 1) % MAX_CORNER_ANIM_FRAMES;
        }

        sf::Event event;

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();

                        // ====== HANDLE START SCREEN ======
            if (currentAppMode == START_SCREEN) {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                    currentAppMode = MENU_MAIN;
                    playTrack("menu_theme.ogg"); // <-- Add this to switch from Start to Menu
                    menuSelection = 0;
                }
                continue;
            }
            // ==================================

             // Handle intro skip
    if (currentAppMode == GAME_INTRO && event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Space) {
            if (!showGameStartingMessage) {
                showGameStartingMessage = true;
                gameStartingMessageTimer = 0.0f;
            }
        }
    }

            // =====================================================================
            //  MENU INPUT
            // =====================================================================
            if (currentAppMode != PLAYING_GAME) {
                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Up)   { menuSelection--; activeInputField--; }
                    else if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::Tab) { menuSelection++; activeInputField++; }
                    else if (event.key.code == sf::Keyboard::Escape) {
                        if (currentAppMode == MENU_DEV_PASSWORD || currentAppMode == MENU_LEVEL_SELECT
                            || currentAppMode == MENU_LEADERBOARD) {
                            currentAppMode = MENU_MAIN;
                            devPasswordInput = "";
                            authMessage = "";
                            menuSelection = 0;
                        } else {
                            currentAppMode = MENU_MAIN; authMessage = ""; inputUser = ""; inputPass = ""; inputPassConfirm = "";
                        }
                    }
                    else if (event.key.code == sf::Keyboard::Return) {
                        // ── MAIN MENU ──────────────────────────────────────────
                        if (currentAppMode == MENU_MAIN) {
                            if      (menuSelection == 0) { isContinuing = false; currentAppMode = MENU_LOGIN; activeInputField = 0; }
                            else if (menuSelection == 1) { isContinuing = true;  currentAppMode = MENU_LOGIN; activeInputField = 0; }
                            else if (menuSelection == 2) { loadLeaderboard(); currentAppMode = MENU_LEADERBOARD; }
                            else if (menuSelection == 3) { devPasswordInput = ""; authMessage = ""; currentAppMode = MENU_DEV_PASSWORD; menuSelection = 0; }
                            else if (menuSelection == 4) { window.close(); }
                        }
                        // ── LOGIN ──────────────────────────────────────────────
                        else if (currentAppMode == MENU_LOGIN) {
                            if (menuSelection == 2) {
                                if (loginUser(inputUser, inputPass, player1Data)) {
                                    authMessage = "Login Successful!"; currentAppMode = MENU_MODE_SELECT; menuSelection = 0;
                                    if (!isContinuing) { player1Data.level = 1; player1Data.score = 0; player1Data.lives = 3; score1 = 0; lives1 = 3; }
                                    else { score1 = player1Data.score; lives1 = player1Data.lives; }
                                    currentState = static_cast<GameState>(player1Data.level - 1);
                                } else { authMessage = "Error: Invalid username or password."; }
                            } else if (menuSelection == 3) {
                                currentAppMode = MENU_SIGNUP; inputUser = ""; inputPass = ""; authMessage = "";
                            }
                        }
                        // ── SIGNUP ─────────────────────────────────────────────
                        else if (currentAppMode == MENU_SIGNUP) {
                            if (menuSelection == 3) {
                                if (inputPass != inputPassConfirm) { authMessage = "Error: Passwords do not match!"; }
                                else if (inputUser.empty() || inputPass.empty()) { authMessage = "Error: Fields cannot be empty!"; }
                                else if (registerUser(inputUser, inputPass)) {
                                    authMessage = "Registration Success! Please Log In."; currentAppMode = MENU_LOGIN;
                                    inputUser = ""; inputPass = ""; inputPassConfirm = "";
                                } else { authMessage = "Error: Username already exists."; }
                            }
                        }
                        // ── MODE SELECT ────────────────────────────────────────
                                            // ── MODE SELECT ────────────────────────────────────────
                        else if (currentAppMode == MENU_MODE_SELECT) {
                            if (menuSelection == 0) {
                                isMultiplayer = false;
                                currentIntroFrame = 0;
                                introFrameTimer = 0.0f;
                                showGameStartingMessage = false;
                                gameStartingMessageTimer = 0.0f;
                                currentAppMode = GAME_INTRO;
                            }
                            else if (menuSelection == 1) {
                                isMultiplayer = true;
                                currentIntroFrame = 0;
                                introFrameTimer = 0.0f;
                                showGameStartingMessage = false;
                                gameStartingMessageTimer = 0.0f;
                                currentAppMode = GAME_INTRO;
                                inputUser = ""; inputPass = ""; authMessage = ""; activeInputField = 0;
                            }
                        }

                        // ── P2 LOGIN ───────────────────────────────────────────
                     // ── P2 LOGIN ───────────────────────────────────────────
                    else if (currentAppMode == MENU_P2_LOGIN) {
                        if (menuSelection == 2) {
                            if (inputUser == player1Data.username) { authMessage = "Error: Cannot use Player 1's account."; }
                            else if (loginUser(inputUser, inputPass, player2Data)) {
                                currentIntroFrame = 0;
                                introFrameTimer = 0.0f;
                                showGameStartingMessage = false;
                                gameStartingMessageTimer = 0.0f;
                                currentAppMode = GAME_INTRO;
                                if (!isContinuing) { player2Data.level = 1; player2Data.score = 0; player2Data.lives = 3; score2 = 0; lives2 = 3; }
                                else { score2 = player2Data.score; lives2 = player2Data.lives; }
                            } else { authMessage = "Error: Invalid P2 credentials."; }
                        }
                    }

                        // ── DEV PASSWORD ───────────────────────────────────────
                        else if (currentAppMode == MENU_DEV_PASSWORD) {
                            if (devCode && *devCode && devPasswordInput == devCode) {
                                authMessage = "";
                                devPasswordInput = "";
                                currentAppMode = MENU_LEVEL_SELECT;
                                menuSelection = 0;
                            } else {
                                authMessage = "Wrong password! Try again.";
                                devPasswordInput = "";
                            }
                        }
                        // ── LEVEL SELECT ───────────────────────────────────────
                        else if (currentAppMode == MENU_LEVEL_SELECT) {
                            jumpToLevel(menuSelection);
                            currentAppMode = PLAYING_GAME;
                        }
                    }

                    // ── CLAMP menu selections ──────────────────────────────────
                    if (currentAppMode == MENU_MAIN)        { if (menuSelection < 0) menuSelection = 0; if (menuSelection > 4) menuSelection = 4; }
                    if (currentAppMode == MENU_LOGIN)       { if (menuSelection < 0) menuSelection = 0; if (menuSelection > 3) menuSelection = 3; if (activeInputField < 0) activeInputField = 0; if (activeInputField > 1) activeInputField = 1; }
                    if (currentAppMode == MENU_SIGNUP)      { if (menuSelection < 0) menuSelection = 0; if (menuSelection > 3) menuSelection = 3; if (activeInputField < 0) activeInputField = 0; if (activeInputField > 2) activeInputField = 2; }
                    if (currentAppMode == MENU_MODE_SELECT) { if (menuSelection < 0) menuSelection = 0; if (menuSelection > 1) menuSelection = 1; }
                    if (currentAppMode == MENU_P2_LOGIN)    { if (menuSelection < 0) menuSelection = 0; if (menuSelection > 2) menuSelection = 2; if (activeInputField < 0) activeInputField = 0; if (activeInputField > 1) activeInputField = 1; }
                    if (currentAppMode == MENU_DEV_PASSWORD){ menuSelection = 0; }
                    if (currentAppMode == MENU_LEVEL_SELECT){ if (menuSelection < 0) menuSelection = 0; if (menuSelection > 9) menuSelection = 9; }
                }

                if (event.type == sf::Event::TextEntered) {
                    if (currentAppMode == MENU_LOGIN || currentAppMode == MENU_SIGNUP || currentAppMode == MENU_P2_LOGIN) {
                        string* activeString = nullptr;
                        if      (activeInputField == 0) activeString = &inputUser;
                        else if (activeInputField == 1) activeString = &inputPass;
                        else if (activeInputField == 2) activeString = &inputPassConfirm;

                        if (activeString) {
                            if (event.text.unicode == '\b') { if (!activeString->empty()) activeString->pop_back(); }
                            else if (event.text.unicode < 128 && event.text.unicode > 31) { *activeString += static_cast<char>(event.text.unicode); }
                        }
                    }
                    if (currentAppMode == MENU_DEV_PASSWORD) {
                        if (event.text.unicode == '\b') { if (!devPasswordInput.empty()) devPasswordInput.pop_back(); }
                        else if (event.text.unicode < 128 && event.text.unicode > 31) { devPasswordInput += static_cast<char>(event.text.unicode); }
                    }
                }
                continue;
            }

            // =====================================================================
            //  GAME INPUT
            // =====================================================================
            if (currentAppMode == PLAYING_GAME) {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {

                    if (!gameOver && !isDying && !isSpawning && !isStageCleared && !shopOpen) {
                        pauseMenuOpen = !pauseMenuOpen; pauseMenuSelection = 0; shopForP2 = false; cheatBuffer = "";
                    }
                    else if (shopOpen) { shopOpen = false; pauseMenuOpen = true; pauseMenuSelection = 1; }

                }
                // --- ADD THIS HITBOX TOGGLE ---
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::F1) {
                    showHitboxes = !showHitboxes;
                }
                // --
                                        // ADD THIS RIGHT HERE
                        if (event.type == sf::Event::TextEntered && pauseMenuOpen && !shopOpen) {
                            char c = static_cast<char>(event.text.unicode);
                            if (c >= 'A' && c <= 'Z') c = c + ('a' - 'A');
                            if (c >= 'a' && c <= 'z') {
                                cheatBuffer += c;
                                if (cheatBuffer.length() > 7) cheatBuffer.erase(0, 1);
                                if (cheatBuffer == "kakarot") {
                                    isGoku = true;
                                    cheatBuffer = "";
                                }
                            }
                        }

              if (event.type == sf::Event::KeyPressed && isMultiplayer &&
                    (event.key.code == sf::Keyboard::Num0 || event.key.code == sf::Keyboard::Numpad0)) {
                    if (!isItemRainPhase && !p2CarriedSkill.readyToActivate && !p2CarriedSkill.active) {
                        if (!gameOver && !isDying2 && !isSpawning2 && !isStageCleared && !shopOpen && !pauseMenuOpen) {
                            pauseMenuOpen = true; pauseMenuSelection = 0; shopForP2 = true;
                        }
                        else if (shopOpen && shopForP2) { shopOpen = false; pauseMenuOpen = true; pauseMenuSelection = 1; }
                    }
                }

                if (pauseMenuOpen && !shopOpen && event.type == sf::Event::KeyPressed) {

                    if (event.key.code == sf::Keyboard::Up)        pauseMenuSelection = (pauseMenuSelection + 2) % 3;
                    else if (event.key.code == sf::Keyboard::Down)  pauseMenuSelection = (pauseMenuSelection + 1) % 3;
                    else if (event.key.code == sf::Keyboard::Return) {
                        // ── Leaderboard from pause ─────────────────────────────
                        if (pauseMenuSelection == 0) {
                            loadLeaderboard();
                            currentAppMode = MENU_LEADERBOARD;
                            pauseMenuOpen = false;
                        }
                        else if (pauseMenuSelection == 1) { shopOpen = true; shopSelection = 0; shopMessage = ""; shopMessageTimer = 0.0f;
                           // Reset animations
    for (int i = 0; i < SHOP_ITEM_COUNT; i++) {
        shopItemFrame[i] = 0;
        shopItemAnimTimer[i] = 0.0f;
    }}
                        else if (pauseMenuSelection == 2) {
                            // ── Save & save to leaderboard ─────────────────────
                            player1Data.level = currentState + 1; player1Data.score = score1; player1Data.lives = lives1;
                            saveUserData(player1Data);
                            saveToLeaderboard(player1Data.username, score1);
                            if (isMultiplayer) {
                                player2Data.level = currentState + 1; player2Data.score = score2; player2Data.lives = lives2;
                                saveUserData(player2Data);
                                saveToLeaderboard(player2Data.username, score2);
                            }
                            currentAppMode = MENU_MAIN; pauseMenuOpen = false; shopForP2 = false; menuSelection = 0;
                            playTrack("menu_theme.ogg");
                            inputUser = ""; inputPass = ""; authMessage = "";
                            score1 = 0; score2 = 0; lives1 = 3; lives2 = 3; enemiesKilled = 0;
                            gameOver = false; isStageCleared = false; transitionTimer = 0.0f;
                            shopOpen = false; shopMessage = ""; shopMessageTimer = 0.0f;
                            isDying = false; isDying2 = false; isSpawning = true; isSpawning2 = true;
                            isInvincible = false; isInvincible2 = false;
                            invincibilityTimer = 0.0f; invincibilityTimer2 = 0.0f;
                            speedMultiplier = 1.0f; speedMultiplier2 = 1.0f; speedTimer = 0.0f; speedTimer2 = 0.0f;
                            isFiring = false; isFiring2 = false; gameItem.active = false;
                             resetRainItems();
                            p1CarriedSkill.reset();
                            p2CarriedSkill.reset();


                            currentState = LEVEL_1; setupLevel1Platforms(); resetLevel1Enemies();
                            resetBoss(); resetBossP2(); resetBossMinions();
                            resetL10Boss(); resetL10Minions(); resetL10BossProjs(); resetL10Bombs();
                            player.setPosition(400, 480); pVel = {0, 0};
                            player.setSize(sf::Vector2f(50, 70)); player.setOrigin(25, 0);
                            player2.setPosition(450, 480); pVel2 = {0, 0};
                            player2.setSize(sf::Vector2f(50, 70)); player2.setOrigin(25, 0);
                            background.setTexture(bgTextures[0]);
                            background.setScale(800.0f / bgTextures[0].getSize().x, 600.0f / bgTextures[0].getSize().y);
                        }
                    }
                }

                if (shopOpen && event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Left)       shopSelection = (shopSelection + SHOP_ITEM_COUNT - 1) % SHOP_ITEM_COUNT;
                    else if (event.key.code == sf::Keyboard::Right)  shopSelection = (shopSelection + 1) % SHOP_ITEM_COUNT;
                    else if (event.key.code == sf::Keyboard::Return) {
                        int price = SHOP_ITEM_PRICES[shopSelection];
                        if (!shopForP2) {
                            if (score1 >= price) {
                                score1 -= price;
                                switch (shopSelection) {
                                    case 0: speedMultiplier = 2.0f; speedTimer = 10.0f; shopMessage = "P1 Speed Boost activated!"; break;
                                    case 1: isInvincible = true; invincibilityTimer = 8.0f; shopMessage = "P1 Shield activated!"; break;
                                    case 2: lives1++; shopMessage = "P1 Extra Life gained!"; break;
                                    case 3: score1 += 3000; shopMessage = "P1 Mega Score! +3000 pts!"; break;
                                }
                                shopMessageTimer = 2.5f;
                            } else { shopMessage = "P1: Not enough score! Need " + to_string(price) + " pts."; shopMessageTimer = 2.5f; }
                        } else {
                            if (score2 >= price) {
                                score2 -= price;
                                switch (shopSelection) {
                                    case 0: speedMultiplier2 = 2.0f; speedTimer2 = 10.0f; shopMessage = "P2 Speed Boost activated!"; break;
                                    case 1: isInvincible2 = true; invincibilityTimer2 = 8.0f; shopMessage = "P2 Shield activated!"; break;
                                    case 2: lives2++; shopMessage = "P2 Extra Life gained!"; break;
                                    case 3: score2 += 3000; shopMessage = "P2 Mega Score! +3000 pts!"; break;
                                }
                                shopMessageTimer = 2.5f;
                            } else { shopMessage = "P2: Not enough score! Need " + to_string(price) + " pts."; shopMessageTimer = 2.5f; }
                        }
                    }
                }

                if (gameOver && event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R) {
                    lives1 = 3; score1 = 0;
                    if (isMultiplayer) { lives2 = 3; score2 = 0; }
                    enemiesKilled = 0; gameOver = false; isDying = false; isDying2 = false;
                    isSpawning = true; isSpawning2 = true; isInvincible = false; isInvincible2 = false;
                    invincibilityTimer = 0; invincibilityTimer2 = 0;
                    speedMultiplier = 1.0f; speedMultiplier2 = 1.0f; speedTimer = 0.0f; speedTimer2 = 0.0f;
                    startFrame = 0; deathFrame = 0; startFrame2 = 0; deathFrame2 = 0; animTimer = 0; animTimer2 = 0;
                    isFiring = false; isFiring2 = false; fireFrame = 0; fireFrame2 = 0; gameItem.active = false;
                    resetRainItems();
                    p1CarriedSkill.reset();
                    p2CarriedSkill.reset();

                   isStageCleared = false; currentState = LEVEL_1; transitionTimer = 0.0f;
                   playTrack("level1.ogg");
                    pauseMenuOpen = false; shopOpen = false; shopMessage = ""; shopForP2 = false;
                    setupLevel1Platforms(); resetLevel1Enemies(); resetBoss(); resetBossP2(); resetBossMinions();
                    resetL10Boss(); resetL10Minions(); resetL10BossProjs(); resetL10Bombs();
                    player.setPosition(400, 480); pVel = { 0, 0 };
                    player.setSize(sf::Vector2f(50, 70)); player.setOrigin(25, 0);
                    player2.setSize(sf::Vector2f(50, 70)); player2.setOrigin(25, 0);
                    player2.setPosition(450, 480); pVel2 = { 0, 0 };
                    background.setTexture(bgTextures[0]);
                    background.setScale(800.0f / bgTextures[0].getSize().x, 600.0f / bgTextures[0].getSize().y);
                    player1Data.level = 1; player1Data.score = 0; player1Data.lives = 3;
                    if (isMultiplayer) { player2Data.level = 1; player2Data.score = 0; player2Data.lives = 3; }
                    isGoku = false; isSuperSaiyan = false; isSuperSaiyanBlue = false; isSuperSaiyanBlue2 = false; isCharging = false; chargeFrame = 0; chargeAnimTimer = 0.0f; cheatBuffer = "";
isTransformCutscene = false; transformCutsceneFrame = 0; transformCutsceneTimer = 0.0f;
                }

                if (event.type == sf::Event::KeyPressed && !gameOver && !isStageCleared && !pauseMenuOpen && !shopOpen) {
                    // ★ Press 0 to activate P1 carried skill (single player)
                    if (!isMultiplayer && event.key.code == sf::Keyboard::Num0) {
                        if (p1CarriedSkill.readyToActivate && !p1CarriedSkill.active) {
                            p1CarriedSkill.readyToActivate = false;
                            p1CarriedSkill.active = true;
                            p1CarriedSkill.activeTimer = CARRIED_SKILL_DURATION;
                            switch (p1CarriedSkill.type) {
                                case SkillType::SPEED:     speedMultiplier = 2.0f; speedTimer = CARRIED_SKILL_DURATION; break;
                                case SkillType::SHIELD:    isInvincible = true; invincibilityTimer = CARRIED_SKILL_DURATION; break;
                                case SkillType::EXTRALIFE: lives1++; p1CarriedSkill.active = false; break;
                                case SkillType::MEGASCORE: score1 += 5000; p1CarriedSkill.active = false; break;
                                default: break;
                            }
                        }
                    }
                    // ★ Press Numpad0 to activate P2 carried skill (multiplayer)
                    if (isMultiplayer && event.key.code == sf::Keyboard::Numpad0) {
                        if (p2CarriedSkill.readyToActivate && !p2CarriedSkill.active) {
                            p2CarriedSkill.readyToActivate = false;
                            p2CarriedSkill.active = true;
                          p2CarriedSkill.activeTimer = CARRIED_SKILL_DURATION;
                            switch (p2CarriedSkill.type) {
                              case SkillType::SPEED:     speedMultiplier = 2.0f; speedTimer = CARRIED_SKILL_DURATION; break;
                                case SkillType::SHIELD:    isInvincible = true; invincibilityTimer = CARRIED_SKILL_DURATION; break;
                                case SkillType::EXTRALIFE: lives2++; p2CarriedSkill.active = false; break;
                                case SkillType::MEGASCORE: score2 += 5000; p2CarriedSkill.active = false; break;
                                default: break;
                            }
                        }
                    }


                  sf::Keyboard::Key fireKey1 = isMultiplayer ? sf::Keyboard::F : sf::Keyboard::Space;
                    if (event.key.code == fireKey1 && lives1 > 0 && !isDying && !isSpawning && !isCharging) {
                        isFiring = true; fireFrame = 0; fireAnimTimer = 0.0f;
                        for (int i = 0; i < MAX_PROJECTILES; i++) {
                      if (!snowballs[i].active) {
    snowballs[i].active = true;
    snowballs[i].isSuperBall = isSuperSaiyan || isSuperSaiyanBlue || isSuperSaiyanBlue2;
    snowballs[i].shape.setFillColor(sf::Color::White);
snowballs[i].shape.setSize(
    isSuperSaiyanBlue2 ? sf::Vector2f(55, 35) :
    isSuperSaiyanBlue  ? sf::Vector2f(65, 42) :
    isSuperSaiyan      ? sf::Vector2f(55, 35) :
    isGoku             ? sf::Vector2f(40, 26) :
                         sf::Vector2f(15, 15)
);
    float gokuHandX = player.getPosition().x + (pDir * (isSuperSaiyanBlue2 ? 45 : isSuperSaiyanBlue ? 38 : isSuperSaiyan ? 35 : 28));
    float gokuHandY = player.getPosition().y + (isSuperSaiyanBlue2 ? 35 : isSuperSaiyanBlue ? 30 : isSuperSaiyan ? 28 : 25);
    snowballs[i].shape.setPosition(isGoku ? gokuHandX : player.getPosition().x + (pDir * 25), isGoku ? gokuHandY : player.getPosition().y + 20);
    snowballs[i].velocity = { (float)pDir * (isSuperSaiyanBlue2 ? 1000.0f : (isSuperSaiyanBlue || isSuperSaiyan) ? 800.0f : 600.0f), 0 }; break;
}
                        }
                    }
                    if (isMultiplayer && event.key.code == sf::Keyboard::Space && lives2 > 0 && !isDying2 && !isSpawning2) {
                        isFiring2 = true; fireFrame2 = 0; fireAnimTimer2 = 0.0f;
                        for (int i = 0; i < MAX_PROJECTILES; i++) {
                            if (!snowballs2[i].active) {
                                snowballs2[i].active = true; snowballs2[i].shape.setSize({15, 15}); snowballs2[i].shape.setFillColor(sf::Color::White);
                                snowballs2[i].shape.setPosition(player2.getPosition().x + (pDir2 * 25), player2.getPosition().y + 20);
                                snowballs2[i].velocity = { (float)pDir2 * 600.0f, 0 }; break;
                            }
                        }

                    }
                     // ADD THESE 4 LINES HERE
                if (isGoku && event.key.code == sf::Keyboard::C
                        && isGrounded && !isFiring && lives1 > 0 && !isDying && !isCharging
                        && !isTransformCutscene
                        && (!isSuperSaiyan || (isSuperSaiyan && !isSuperSaiyanBlue) || (isSuperSaiyanBlue && !isSuperSaiyanBlue2))) {
                        isCharging = true;
                        pVel.x = 0;
                    }
                }

            }
        }

                        // Intro logic
                        if (currentAppMode == GAME_INTRO) {
                            if (!showGameStartingMessage) {
                                introFrameTimer += ds;
                                if (introFrameTimer >= INTRO_FRAME_DURATION) {
                                    introFrameTimer = 0.0f;
                                    currentIntroFrame++;
                                    if (currentIntroFrame >= INTRO_IMAGE_COUNT) {
                                        showGameStartingMessage = true;
                                        gameStartingMessageTimer = 0.0f;
                                    }
                                }
                            } else {
                                gameStartingMessageTimer += ds;
                                if (gameStartingMessageTimer >= GAME_STARTING_MSG_DURATION) {
                                    currentAppMode = PLAYING_GAME;
                                    playTrack("level1.ogg");


                                    // Initialize fresh game state
                                    score1 = 0; score2 = 0;
                                    lives1 = 3; lives2 = 3;
                                    enemiesKilled = 0;
                                    gameOver = false;
                                    isStageCleared = false;
                                    transitionTimer = 0.0f;
                                    pauseMenuOpen = false;
                                    shopOpen = false;
                                    shopMessage = "";
                                    shopForP2 = false;
                                    isDying = false; isDying2 = false;
                                    isSpawning = true; isSpawning2 = true;
                                    startFrame = 0; startFrame2 = 0;
                                    deathFrame = 0; deathFrame2 = 0;
                                    animTimer = 0; animTimer2 = 0;
                                    isInvincible = false; isInvincible2 = false;
                                    invincibilityTimer = 0.0f; invincibilityTimer2 = 0.0f;
                                    speedMultiplier = 1.0f; speedMultiplier2 = 1.0f;
                                    speedTimer = 0.0f; speedTimer2 = 0.0f;
                                    isFiring = false; isFiring2 = false;
                                    fireFrame = 0; fireFrame2 = 0;
                                    gameItem.active = false;

                                    currentState = LEVEL_1;
                                    setupLevel1Platforms();
                                    resetLevel1Enemies();
                                    resetBoss(); resetBossP2(); resetBossMinions();
                                    resetL10Boss(); resetL10Minions(); resetL10BossProjs(); resetL10Bombs();

                                    player.setPosition(400, 480); pVel = {0, 0};
                                    player.setSize(sf::Vector2f(50, 70)); player.setOrigin(25, 0);
                                    player2.setPosition(450, 480); pVel2 = {0, 0};
                                    player2.setSize(sf::Vector2f(50, 70)); player2.setOrigin(25, 0);

                                    background.setTexture(bgTextures[0]);
                                    background.setScale(800.0f / bgTextures[0].getSize().x, 600.0f / bgTextures[0].getSize().y);
                                    player1Data.level = 1; player1Data.score = 0; player1Data.lives = 3;
                                    if (isMultiplayer) { player2Data.level = 1; player2Data.score = 0; player2Data.lives = 3; }
                                }
                            }
                        }

        // ==============================================================
        //  GAME LOGIC
if (currentAppMode == PLAYING_GAME && !gameOver && !pauseMenuOpen && !shopOpen) {

            // ── TRANSFORM CUTSCENE UPDATE - FREEZES ALL GAME LOGIC ──
if (isTransformCutscene) {
                transformCutsceneTimer += ds;
                if (transformCutsceneTimer >= TRANSFORM_FRAME_DURATION) {
                    transformCutsceneTimer = 0.0f;
                    transformCutsceneFrame++;
                    int totalFrames = isSuperSaiyanBlue ? TRANSFORM2_TOTAL_FRAMES : TRANSFORM_TOTAL_FRAMES;
                    if (transformCutsceneFrame >= totalFrames) {
                        isTransformCutscene = false;
                        transformCutsceneFrame = 0;
                        if (!isSuperSaiyan)           isSuperSaiyan = true;
                        else if (!isSuperSaiyanBlue)  isSuperSaiyanBlue = true;
                        else if (!isSuperSaiyanBlue2) isSuperSaiyanBlue2 = true;
                        float spawnScale = isSuperSaiyanBlue2 ? 2.0f :
                                           isSuperSaiyanBlue  ? 1.8f : 1.5f;
                        player.setScale((float)pDir * spawnScale, spawnScale);
                    }
                }
            } else {
            // ── ALL NORMAL GAME LOGIC GOES INSIDE THIS ELSE ─────────

            isPushing = false; isPushing2 = false;
            if (speedTimer > 0) { speedTimer  -= ds; if (speedTimer  <= 0) speedMultiplier  = 1.0f; }

            if (speedTimer2 > 0) { speedTimer2 -= ds; if (speedTimer2 <= 0) speedMultiplier2 = 1.0f; }

            // ★ Carried skill countdown
            if (p1CarriedSkill.active) {
                p1CarriedSkill.activeTimer -= ds;
                if (p1CarriedSkill.activeTimer <= 0.0f) {
                    p1CarriedSkill.active = false;
                    p1CarriedSkill.type = SkillType::NONE;
                }
            }
            if (p2CarriedSkill.active) {
                p2CarriedSkill.activeTimer -= ds;
                if (p2CarriedSkill.activeTimer <= 0.0f) {
                    p2CarriedSkill.active = false;
                    p2CarriedSkill.type = SkillType::NONE;
                }
            }

            // P1 Spawning/Dying
            if (lives1 > 0) {
                if (isSpawning) {
                    animTimer += ds;
                    player.setSize(sf::Vector2f(50, 70));
                    player.setScale(1.0f, 1.5f); player.setOrigin(25, 25);
                    if (animTimer >= 0.12f) {
                        animTimer = 0;
                        if (startFrame < MAX_START_FRAMES - 1) startFrame++;
                       isSpawning = false; startFrame = 0;
                        player.setSize(sf::Vector2f(50, 70)); player.setOrigin(25, 0);
                        float spawnScale = isSuperSaiyanBlue2 ? 2.0f : isSuperSaiyanBlue ? 1.8f : isSuperSaiyan ? 1.5f : isGoku ? 1.2f : 1.0f;
                        player.setScale((float)pDir * spawnScale, spawnScale);
                    }
                    if (isGoku)
        player.setTexture(&gIdleTex);
    else
        player.setTexture(&startTextures[startFrame]);
                }
else if (isDying) {
    player.setSize(sf::Vector2f(50, 70));
    player.setOrigin(25, 0);
    player.setScale(0.8f, 0.8f);
    if (!deathSoundPlayed) {
        deathSoundPlayed = true;
        // Play death sound using a separate sound approach
        bgMusic.stop();
        bgMusic.openFromFile("death.ogg");
        bgMusic.setLoop(false);
        bgMusic.play();
    }
    // Check if death sound finished, restart bg music
    if (deathSoundPlayed && bgMusic.getStatus() == sf::Music::Stopped) {
        deathSoundPlayed = false;
        string levelTracks[10] = {
            "level1.ogg", "level2.ogg", "level3.ogg", "level4.ogg", "boss5.ogg",
            "level6.ogg", "level7.ogg", "level8.ogg", "level9.ogg", "boss10.ogg"
        };
        bgMusic.openFromFile(levelTracks[static_cast<int>(currentState)]);
        bgMusic.setLoop(true);
        bgMusic.play();
    }
    animTimer += ds;
    if (animTimer >= 0.1f) {
        animTimer = 0;
        if (deathFrame < MAX_DEATH_FRAMES - 1) deathFrame++;
        else {
            isDying = false; deathFrame = 0; lives1--;
            deathSoundPlayed = false;
            if (lives1 <= 0 && (!isMultiplayer || lives2 <= 0)) gameOver = true;
            else if (lives1 > 0) {
                player.setPosition(400, 480); pVel = { 0, 0 };
                player.setSize(sf::Vector2f(50, 70)); player.setOrigin(25, 0);
                isSpawning = true; startFrame = 0; animTimer = 0;
                isInvincible = true; invincibilityTimer = INVINCIBILITY_DURATION;
            }
        }
    }
                    if (isGoku)
        player.setTexture(&gDeathTex[deathFrame % MAX_G_DEATH]);
    else
        player.setTexture(&playerDeathTextures[deathFrame]);
                }
            }

            // P2 Spawning/Dying
            if (isMultiplayer && lives2 > 0) {
                if (isSpawning2) {
                    animTimer2 += ds;
                    player2.setSize(sf::Vector2f(50, 70));
                    player2.setScale(2.0f, 3.0f); player2.setOrigin(25, 25);
                    if (animTimer2 >= 0.12f) {
                        animTimer2 = 0;
                        if (startFrame2 < MAX_START_FRAMES - 1) startFrame2++;
                        else {
                            isSpawning2 = false; startFrame2 = 0;
                            player2.setSize(sf::Vector2f(50, 70)); player2.setOrigin(25, 0);
                            player2.setScale((float)pDir2, 1.0f);
                        }
                    }
                    player2.setTexture(&p2StartTextures[startFrame2]);
                }
                else if (isDying2) {
                    animTimer2 += ds;
                    if (animTimer2 >= 0.1f) {
                        animTimer2 = 0;
                        if (deathFrame2 < MAX_DEATH_FRAMES - 1) deathFrame2++;
                        else {
                            isDying2 = false; deathFrame2 = 0; lives2--;
                            if (lives1 <= 0 && lives2 <= 0) gameOver = true;
                            else if (lives2 > 0) {
                                player2.setPosition(450, 480); pVel2 = { 0, 0 };
                                player2.setSize(sf::Vector2f(50, 70)); player2.setOrigin(25, 0);
                                isSpawning2 = true; startFrame2 = 0; animTimer2 = 0;
                                isInvincible2 = true; invincibilityTimer2 = INVINCIBILITY_DURATION;
                            }
                        }
                    }
                    player2.setTexture(&p2DeathTextures[deathFrame2]);
                }
            }

            if (isStageCleared) {
                pVel.x = 0; pVel2.x = 0; transitionTimer -= ds;
                if (transitionTimer <= 0.0f) {
                   if      (currentState == LEVEL_1) { currentState = LEVEL_2;  playTrack("level2.ogg");  setupLevel2Platforms();  resetLevel2Enemies(); }
else if (currentState == LEVEL_2) { currentState = LEVEL_3;  playTrack("level3.ogg");  setupLevel3Platforms();  resetLevel3Enemies(); }
else if (currentState == LEVEL_3) { currentState = LEVEL_4;  playTrack("level4.ogg");  setupLevel4Platforms();  resetLevel4Enemies(); }
else if (currentState == LEVEL_4) { currentState = LEVEL_5;  playTrack("boss5.ogg");   setupLevel5Platforms();  resetLevel5Enemies(); resetBoss(); resetBossP2(); resetBossMinions(); player.setPosition(550, 480); player2.setPosition(600, 480); }
else if (currentState == LEVEL_5) { currentState = LEVEL_6;  playTrack("level6.ogg");  setupLevel6Platforms();  resetLevel6Enemies(); }
else if (currentState == LEVEL_6) { currentState = LEVEL_7;  playTrack("level7.ogg");  setupLevel7Platforms();  resetLevel7Enemies(); }
else if (currentState == LEVEL_7) { currentState = LEVEL_8;  playTrack("level8.ogg");  setupLevel8Platforms();  resetLevel8Enemies(); }
else if (currentState == LEVEL_8) { currentState = LEVEL_9;  playTrack("level9.ogg");  setupLevel9Platforms();  resetLevel9Enemies(); }
else if (currentState == LEVEL_9) {
    currentState = LEVEL_10; playTrack("boss10.ogg"); setupLevel10Platforms(); resetLevel10Enemies();
    resetL10Boss(); resetL10Minions(); resetL10BossProjs(); resetL10Bombs();
    isInvincible = true; invincibilityTimer = 5.0f;
    if (isMultiplayer) { isInvincible2 = true; invincibilityTimer2 = 5.0f; }
}

                    int li = levelIdx();
                    background.setTexture(bgTextures[li]);
                    background.setScale(800.0f / bgTextures[li].getSize().x, 600.0f / bgTextures[li].getSize().y);

                    if (currentState != LEVEL_5) { player.setPosition(400, 480); pVel = { 0, 0 }; player2.setPosition(450, 480); pVel2 = { 0, 0 }; }
                    itemRainMovementLocked = false;
                    isStageCleared = false; isSpawning = true; isSpawning2 = true;
                    startFrame = 0; startFrame2 = 0; animTimer = 0; animTimer2 = 0;
                    victoryFrame = 0; gameItem.active = false; transitionTimer = 0.0f;
                   player.setSize(sf::Vector2f(50, 70));  player.setOrigin(25, 0);
float transScale = isSuperSaiyanBlue2 ? 2.0f : isSuperSaiyanBlue ? 1.8f : isSuperSaiyan ? 1.5f : isGoku ? 1.2f : 1.0f;
player.setScale((float)pDir * transScale, transScale);
player2.setSize(sf::Vector2f(50, 70)); player2.setOrigin(25, 0);

                    player1Data.level = currentState + 1; player1Data.score = score1; player1Data.lives = lives1;
                    saveUserData(player1Data);
                    if (isMultiplayer) { player2Data.level = currentState + 1; player2Data.score = score2; player2Data.lives = lives2; saveUserData(player2Data); }
                }

                player.setTexture(isGoku ? (isSuperSaiyanBlue2 ? &gsb2IdleTex : isSuperSaiyanBlue ? &gsbIdleTex : isSuperSaiyan ? &gsIdleTex : &gIdleTex) : &idleTex);
                if (isMultiplayer) player2.setTexture(&p2IdleTex);
            }
            else {
                // -------------------------------------------------------
                // P1 CONTROLS
                // -------------------------------------------------------
                if (lives1 > 0 && !isDying && !isSpawning) {
                    float transformBoost = isSuperSaiyanBlue2 ? 1.8f :
                       isSuperSaiyanBlue  ? 1.4f :
                       isSuperSaiyan      ? 1.2f : 1.0f;

float baseSpd = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) ? 520.0f : 350.0f;
float spd = baseSpd * speedMultiplier * transformBoost;
                    bool isMoving = false;

                   if (!itemRainMovementLocked) {
                        if (isMultiplayer) {
                            if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))      { pVel.x = -spd; pDir = -1; player.setScale(1, 1);  isMoving = true; }
                            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) { pVel.x =  spd; pDir =  1; player.setScale(-1, 1); isMoving = true; }
                            else pVel.x = 0;
                            if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && isGrounded) { pVel.y = JUMP_FORCE_MP; isGrounded = false; }
                        } else {
                            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))      { pVel.x = -spd; pDir = -1; player.setScale(1, 1);  isMoving = true; }
                            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) { pVel.x =  spd; pDir =  1; player.setScale(-1, 1); isMoving = true; }
                            else pVel.x = 0;
                            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && isGrounded) { pVel.y = JUMP_FORCE; isGrounded = false; }
                        }
                    } else { pVel.x = 0; }


                    if (isFiring) {
                        fireAnimTimer += ds;
                        int fireLimit = isGoku ? (isSuperSaiyanBlue2 ? MAX_GSB2_THROW : isSuperSaiyanBlue ? MAX_GSB_THROW : isSuperSaiyan ? MAX_GS_THROW : MAX_G_THROW) : MAX_FIRE_FRAMES;
                        if (fireAnimTimer >= 0.08f) { fireAnimTimer = 0; fireFrame++; if (fireFrame >= fireLimit) { isFiring = false; fireFrame = 0; } }
                    }

                    animTimer += ds;

if (isCharging) {
    chargeAnimTimer += ds;
    if (chargeAnimTimer >= 0.15f) {
        chargeAnimTimer = 0; chargeFrame++;
        if (chargeFrame >= MAX_G_CHARGE) {
            isCharging = false;
            // TRIGGER CUTSCENE INSTEAD OF IMMEDIATE TRANSFORM
            isTransformCutscene = true;
            transformCutsceneFrame = 0;
            transformCutsceneTimer = 0.0f;
            chargeFrame = 0;
        }
    }
    if (isCharging) {
        if (isSuperSaiyanBlue)
            player.setTexture(&gsb2ChargeTex[chargeFrame]);
        else if (isSuperSaiyan)
            player.setTexture(&gsbChargeTex[chargeFrame]);
        else
            player.setTexture(&gChargeTex[chargeFrame]);
        player.setScale((float)pDir * 1.2f, 1.2f);
    }
}
else if (isGoku) {
    if (isSuperSaiyanBlue2) {
        if (!isGrounded) {
            player.setTexture(&gsb2IdleTex);
            player.setScale(pDir > 0 ? 2.0f : -2.0f, 2.0f);
        }
        else if (isFiring) {
            player.setTexture(&gsb2ThrowTex[fireFrame % MAX_GSB2_THROW]);
            player.setScale(pDir > 0 ? 2.0f : -2.0f, 2.0f);
        }
        else if (isMoving) {
            if (animTimer >= 0.1f) { animTimer = 0; walkFrame = (walkFrame + 1) % MAX_GSB2_WALK; }
            player.setTexture(&gsb2WalkTex[walkFrame]);
            player.setScale(pDir > 0 ? 2.0f : -2.0f, 2.0f);
        }
        else {
            jumpFrame = 0; walkFrame = 0;
            player.setTexture(&gsb2IdleTex);
            player.setScale(pDir > 0 ? 2.0f : -2.0f, 2.0f);
        }
    }
    else if (isSuperSaiyanBlue) {
        if (!isGrounded) {
            player.setTexture(&gsbIdleTex);
            player.setScale(pDir > 0 ? 1.8f : -1.8f, 1.8f);
        }
        else if (isFiring) {
            player.setTexture(&gsbThrowTex[fireFrame % MAX_GSB_THROW]);
            player.setScale(pDir > 0 ? 1.8f : -1.8f, 1.8f);
        }
        else if (isMoving) {
            if (animTimer >= 0.1f) { animTimer = 0; walkFrame = (walkFrame + 1) % MAX_GSB_WALK; }
            player.setTexture(&gsbWalkTex[walkFrame]);
            player.setScale(pDir > 0 ? 1.8f : -1.8f, 1.8f);
        }
        else {
            jumpFrame = 0; walkFrame = 0;
            player.setTexture(&gsbIdleTex);
            player.setScale(pDir > 0 ? 1.8f : -1.8f, 1.8f);
        }
    }
    else if (isSuperSaiyan) {
        if (!isGrounded) {
            player.setTexture(&gsIdleTex);
            player.setScale(pDir > 0 ? 1.5f : -1.5f, 1.5f);
        }
        else if (isFiring) {
            player.setTexture(&gsThrowTex[fireFrame % MAX_GS_THROW]);
            player.setScale(pDir > 0 ? 1.5f : -1.5f, 1.5f);
        }
        else if (isMoving) {
            if (animTimer >= 0.1f) { animTimer = 0; walkFrame = (walkFrame + 1) % MAX_GS_WALK; }
            player.setTexture(&gsWalkTex[walkFrame]);
            player.setScale(pDir > 0 ? 1.5f : -1.5f, 1.5f);
        }
        else {
            jumpFrame = 0; walkFrame = 0;
            player.setTexture(&gsIdleTex);
            player.setScale(pDir > 0 ? 1.5f : -1.5f, 1.5f);
        }
    }
    else {
        if (!isGrounded) {
            if (animTimer >= animSpeed && jumpFrame < MAX_G_JUMP - 1) { jumpFrame++; animTimer = 0; }
            player.setTexture(&gJumpTex[jumpFrame]);
            if (pDir == 1) player.setScale(-1.2f, 1.2f);
            else player.setScale(1.2f, 1.2f);
        }
        else if (isFiring) {
            player.setTexture(&gThrowTex[fireFrame % MAX_G_THROW]);
            if (pDir == 1) player.setScale(-1.2f, 1.2f);
            else player.setScale(1.2f, 1.2f);
        }
        else if (isMoving) {
            if (animTimer >= 0.1f) { animTimer = 0; walkFrame = (walkFrame + 1) % MAX_G_WALK; }
            player.setTexture(&gWalkTex[walkFrame]);
            if (pDir == 1) player.setScale(-1.2f, 1.2f);
            else player.setScale(1.2f, 1.2f);
        }
        else {
            jumpFrame = 0; walkFrame = 0;
            player.setTexture(&gIdleTex);
            if (pDir == 1) player.setScale(-1.2f, 1.2f);
            else player.setScale(1.2f, 1.2f);
        }
    }
}
                    else {
                        if (!isGrounded) { if (animTimer >= animSpeed && jumpFrame < MAX_JUMP_FRAMES - 1) { jumpFrame++; animTimer = 0; } player.setTexture(&jumpTextures[jumpFrame]); }
                        else if (isFiring) player.setTexture(&fireTextures[fireFrame]);
                        else if (isPushing) { if (animTimer >= 0.1f) { animTimer = 0; pushFrame = (pushFrame + 1) % MAX_PUSH_FRAMES; } player.setTexture(&pushTextures[pushFrame]); }
                        else if (isMoving) { if (animTimer >= 0.1f) { animTimer = 0; walkFrame = (walkFrame + 1) % MAX_WALK_FRAMES; } player.setTexture(&walkTextures[walkFrame]); }
                        else { jumpFrame = 0; pushFrame = 0; player.setTexture(&idleTex); }
                    }

                    if (isInvincible) { invincibilityTimer -= ds; if (invincibilityTimer <= 0) { isInvincible = false; player.setFillColor(sf::Color::White); } else { int alpha = (static_cast<int>(invincibilityTimer * 10) % 2 == 0) ? 100 : 255; player.setFillColor(sf::Color(255, 255, 255, alpha)); } }
                }

                // -------------------------------------------------------
                // P2 CONTROLS
                // -------------------------------------------------------
                if (isMultiplayer && lives2 > 0 && !isDying2 && !isSpawning2) {
                    float baseSpd2 = sf::Keyboard::isKeyPressed(sf::Keyboard::RShift) ? 450.0f : 280.0f;
                    float spd2 = baseSpd2 * speedMultiplier2;
                    bool isMoving2 = false;

                    if (!itemRainMovementLocked) {
                        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))      { pVel2.x = -spd2; pDir2 = -1; player2.setScale(1, 1);  isMoving2 = true; }
                        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) { pVel2.x =  spd2; pDir2 =  1; player2.setScale(-1, 1); isMoving2 = true; }
                        else pVel2.x = 0;
                        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && isGrounded2) { pVel2.y = JUMP_FORCE_MP; isGrounded2 = false; }
                    } else { pVel2.x = 0; }

                    if (isFiring2) {
                        fireAnimTimer2 += ds;
                        if (fireAnimTimer2 >= 0.08f) { fireAnimTimer2 = 0; fireFrame2++; if (fireFrame2 >= MAX_FIRE_FRAMES) { isFiring2 = false; fireFrame2 = 0; } }
                    }

                    animTimer2 += ds;
                    if (!isGrounded2) { if (animTimer2 >= animSpeed && jumpFrame2 < MAX_JUMP_FRAMES - 1) { jumpFrame2++; animTimer2 = 0; } player2.setTexture(&p2JumpTextures[jumpFrame2]); }
                    else if (isFiring2) player2.setTexture(&p2FireTextures[fireFrame2]);
                    else if (isPushing2) { if (animTimer2 >= 0.1f) { animTimer2 = 0; pushFrame2 = (pushFrame2 + 1) % MAX_PUSH_FRAMES; } player2.setTexture(&p2PushTextures[pushFrame2]); }
                    else if (isMoving2) { if (animTimer2 >= 0.1f) { animTimer2 = 0; walkFrame2 = (walkFrame2 + 1) % MAX_WALK_FRAMES; } player2.setTexture(&p2WalkTextures[walkFrame2]); }
                    else { jumpFrame2 = 0; pushFrame2 = 0; player2.setTexture(&p2IdleTex); }

                    if (isInvincible2) { invincibilityTimer2 -= ds; if (invincibilityTimer2 <= 0) { isInvincible2 = false; player2.setFillColor(sf::Color::White); } else { int alpha = (static_cast<int>(invincibilityTimer2 * 10) % 2 == 0) ? 100 : 255; player2.setFillColor(sf::Color(255, 255, 255, alpha)); } }
                }
            }

            // P1 Physics
            if (lives1 > 0) {
                // Reset player rect to canonical size so collision is always correct
                if (isGoku) {
                    player.setSize(sf::Vector2f(50, 70));
                    player.setOrigin(25, 0);
                    player.setScale(1.0f, 1.0f);
                }
                pVel.y += GRAVITY * ds; prevPlayerBottomY = player.getPosition().y + 70;
                if (!isSpawning && !isDying && !isStageCleared) player.move(pVel * ds);
                sf::Vector2f pos = player.getPosition();
                if (pos.x < 25.0f) pos.x = 25.0f; if (pos.x > 775.0f) pos.x = 775.0f; player.setPosition(pos);
                isGrounded = false;
                for (int i = 0; i < MAX_PLATFORMS; i++) {
                    sf::FloatRect pb = platforms[i].shape.getGlobalBounds();
                    if (!platforms[i].oneWay) { if (resolveSolid(player, pb, pVel, 70)) isGrounded = true; }
                    else if (!isDying && !isSpawning) { if (resolveOneWay(player, pb, pVel, 70, prevPlayerBottomY)) isGrounded = true; }
                }
            }

            // P2 Physics
            if (isMultiplayer && lives2 > 0) {
                pVel2.y += GRAVITY * ds; prevPlayerBottomY2 = player2.getPosition().y + 70;
                if (!isSpawning2 && !isDying2 && !isStageCleared) player2.move(pVel2 * ds);
                sf::Vector2f pos2 = player2.getPosition();
                if (pos2.x < 25.0f) pos2.x = 25.0f; if (pos2.x > 775.0f) pos2.x = 775.0f; player2.setPosition(pos2);
                isGrounded2 = false;
                for (int i = 0; i < MAX_PLATFORMS; i++) {
                    sf::FloatRect pb = platforms[i].shape.getGlobalBounds();
                    if (!platforms[i].oneWay) { if (resolveSolid(player2, pb, pVel2, 70)) isGrounded2 = true; }
                    else if (!isDying2 && !isSpawning2) { if (resolveOneWay(player2, pb, pVel2, 70, prevPlayerBottomY2)) isGrounded2 = true; }
                }
            }

            bool anyEnemyActive = false;
            int currentLevelNum = static_cast<int>(currentState) + 1;

            for (int i = 0; i < MAX_ENEMIES; i++) {
                if (!enemies[i].active) continue;
                anyEnemyActive = true;

                if (currentState <= LEVEL_2) {
                    if (i == 2 && !enemies[3].active) { enemies[i].minX = 0; enemies[i].maxX = 800; }
                    else if ((i == 0 || i == 1) && !enemies[2].active) { enemies[i].minX = 0; enemies[i].maxX = 800; }
                }
                else if (currentState == LEVEL_3 || currentState == LEVEL_4 || currentState == LEVEL_6 || currentState >= LEVEL_7) {
                    if      (i == 3 && !enemies[2].active) { enemies[i].minX = 0; enemies[i].maxX = 800; }
                    else if (i == 2 && !enemies[3].active) { enemies[i].minX = 0; enemies[i].maxX = 800; }
                    else if ((i == 0 || i == 1) && !enemies[2].active) { enemies[i].minX = 0; enemies[i].maxX = 800; }
                    else if (i == 4 && !enemies[5].active) { enemies[i].minX = 0; enemies[i].maxX = 800; }
                    else if (i == 5 && !enemies[4].active) { enemies[i].minX = 0; enemies[i].maxX = 800; }
                }
                else if (currentState == LEVEL_5) {
                    if      (i == 2 && !enemies[3].active) { enemies[i].minX = 0; enemies[i].maxX = 800; }
                    else if ((i == 0 || i == 1) && !enemies[2].active) { enemies[i].minX = 0; enemies[i].maxX = 800; }
                }

                if (enemies[i].state == EnemyState::DYING) {
                    enemies[i].animTimer += ds;
                    if (enemies[i].animTimer >= 0.12f) {
                        enemies[i].animTimer = 0; enemies[i].dyingFrame++;
                        int maxDeath = (enemies[i].type == 0) ? MAX_CLEAR_FRAMES : (enemies[i].type == 1) ? MAX_E2_DYING : MAX_E3_DYING;
                        if (enemies[i].dyingFrame >= maxDeath) {
                            enemies[i].active = false; enemies[i].state = EnemyState::DEAD; enemiesKilled++;
                            if (enemiesKilled == 2) spawnItem();
                        }
                    }
                    if (enemies[i].active) {
                        if      (enemies[i].type == 0) enemies[i].shape.setTexture(&getClearTextures(currentLevelNum)[enemies[i].dyingFrame]);
                        else if (enemies[i].type == 1) enemies[i].shape.setTexture(&getE2DyingTextures(currentLevelNum)[enemies[i].dyingFrame]);
                        else                           enemies[i].shape.setTexture(&e3DyingTextures[enemies[i].dyingFrame]);
                    }
                    continue;
                }

                if (enemies[i].isLaunched) {
                    enemies[i].velocity.x = enemies[i].launchVel; enemies[i].velocity.y += GRAVITY * ds; enemies[i].shape.move(enemies[i].velocity * ds);
                    for (auto& p : platforms) resolveSolid(enemies[i].shape, p.shape.getGlobalBounds(), enemies[i].velocity, 75);
                    for (int j = 0; j < MAX_ENEMIES; j++) {
                        if (i != j && enemies[j].active && enemies[j].state == EnemyState::ALIVE) {
                            if (enemies[i].shape.getGlobalBounds().intersects(enemies[j].shape.getGlobalBounds())) {
                                enemies[j].state = EnemyState::DYING; enemies[j].dyingFrame = 0; enemies[j].animTimer = 0;
                                if (enemies[i].lastHitBy == 1) score1 += 500; else score2 += 500;
                            }
                        }
                    }
                    if (enemies[i].shape.getPosition().x <= 5 || enemies[i].shape.getPosition().x >= 795) {
                        enemies[i].state = EnemyState::DYING; enemies[i].dyingFrame = 0; enemies[i].animTimer = 0; enemies[i].isLaunched = false;
                        if (enemies[i].lastHitBy == 1) score1 += 500; else score2 += 500;
                    }
                    continue;
                }

                if (enemies[i].health <= 1 && enemies[i].state == EnemyState::ALIVE) {
                    enemies[i].velocity.x = 0;
                    sf::FloatRect pushCheck1 = player.getGlobalBounds(); pushCheck1.width += 4; pushCheck1.left -= 2;
                    sf::FloatRect pushCheck2 = player2.getGlobalBounds(); pushCheck2.width += 4; pushCheck2.left -= 2;
                    bool p1Pushing = lives1 > 0 && pushCheck1.intersects(enemies[i].shape.getGlobalBounds());
                    bool p2Pushing = isMultiplayer && lives2 > 0 && pushCheck2.intersects(enemies[i].shape.getGlobalBounds());
                    if (p1Pushing || p2Pushing) {
                        float pushSpeed = 300.0f;
                        if (p1Pushing) {
                            if (sf::Keyboard::isKeyPressed(isMultiplayer ? sf::Keyboard::A : sf::Keyboard::Left) ||
                                sf::Keyboard::isKeyPressed(isMultiplayer ? sf::Keyboard::D : sf::Keyboard::Right)) isPushing = true;
                            if (player.getPosition().x < enemies[i].shape.getPosition().x) { enemies[i].shape.move(pushSpeed * ds, 0); enemies[i].direction = 1; }
                            else { enemies[i].shape.move(-pushSpeed * ds, 0); enemies[i].direction = -1; }
                            enemies[i].lastHitBy = 1;
                        } else if (p2Pushing) {
                            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) isPushing2 = true;
                            if (player2.getPosition().x < enemies[i].shape.getPosition().x) { enemies[i].shape.move(pushSpeed * ds, 0); enemies[i].direction = 1; }
                            else { enemies[i].shape.move(-pushSpeed * ds, 0); enemies[i].direction = -1; }
                            enemies[i].lastHitBy = 2;
                        }
                        if (enemies[i].shape.getPosition().x <= enemies[i].minX + 5 || enemies[i].shape.getPosition().x >= enemies[i].maxX - 5) {
                            enemies[i].state = EnemyState::DYING; enemies[i].dyingFrame = 0; enemies[i].animTimer = 0;
                            if (enemies[i].lastHitBy == 1) score1 += 200; else score2 += 200;
                        }
                    }
                }
                else if (enemies[i].stunTimer > 0) {
                    enemies[i].stunTimer -= ds; enemies[i].velocity.x = 0; enemies[i].animTimer += ds;
                    int maxStruggle = (enemies[i].type == 0) ? MAX_STRUGGLE_FRAMES : (enemies[i].type == 1) ? MAX_E2_STRUGGLE : MAX_E3_STRUGGLE;
                    if (enemies[i].animTimer >= 0.2f) { enemies[i].animTimer = 0; enemies[i].struggleFrame = (enemies[i].struggleFrame + 1) % maxStruggle; }
                    if      (enemies[i].type == 0) enemies[i].shape.setTexture(&getStruggleTextures(currentLevelNum)[enemies[i].struggleFrame]);
                    else if (enemies[i].type == 1) enemies[i].shape.setTexture(&getE2StruggleTextures(currentLevelNum)[enemies[i].struggleFrame]);
                    else                           enemies[i].shape.setTexture(&e3StruggleTextures[enemies[i].struggleFrame]);
                }
                else {
                    enemies[i].behaviorTimer += ds;
                    if (enemies[i].type == 2 && enemies[i].behaviorTimer >= 20.0f) enemies[i].behaviorTimer = 0.0f;

                    if (enemies[i].type == 1 && !enemies[i].isFlying && enemies[i].health == 7) {
                        if (enemies[i].behaviorTimer >= 5.0f) { enemies[i].isFlying = true; enemies[i].flyAngle = 0.0f; enemies[i].flyCenter = enemies[i].shape.getPosition(); }
                    }
                    if (enemies[i].type == 1 && enemies[i].isFlying && enemies[i].health == 7) {
                        float radius = 150.0f; enemies[i].flyAngle += 2.0f * ds;
                        float x = enemies[i].flyCenter.x + radius * cos(enemies[i].flyAngle);
                        float y = enemies[i].flyCenter.y + radius * sin(enemies[i].flyAngle);
                        if (x < 40) x = 40; if (x > 760) x = 760; if (y < 20) y = 20; if (y > 500) y = 500;
                        enemies[i].shape.setPosition(x, y);
                        if (enemies[i].flyAngle >= 6.28f) { enemies[i].isFlying = false; enemies[i].behaviorTimer = 0.0f; enemies[i].velocity.y = 0; }
                    } else {
                        if (enemies[i].type == 2 && enemies[i].behaviorTimer >= 15.0f && enemies[i].behaviorTimer < 20.0f) {
                            enemies[i].shootTimer += ds;
                            if (enemies[i].shootTimer >= 1.0f) {
                                enemies[i].shootTimer = 0;
                                for (int s = 0; s < MAX_E3_PROJECTILES; s++) {
                                    if (!e3Projectiles[s].active) {
                                        e3Projectiles[s].active = true; e3Projectiles[s].currentFrame = 0; e3Projectiles[s].animTimer = 0;
                                        e3Projectiles[s].shape.setSize({30, 30}); e3Projectiles[s].shape.setTexture(&e3ShotTextures[0]);
                                        e3Projectiles[s].shape.setPosition(enemies[i].shape.getPosition().x, enemies[i].shape.getPosition().y + 20);
                                        e3Projectiles[s].velocity = { (float)enemies[i].direction * 450.0f, 0 }; break;
                                    }
                                }
                            }
                        }

                        if (enemies[i].health < 7) {
                            enemies[i].animTimer += ds;
                            if (enemies[i].animTimer >= 0.6f) {
                                enemies[i].relifeFrame = (enemies[i].relifeFrame + 1) % MAX_RELIFE_FRAMES;
                                if      (enemies[i].type == 0) enemies[i].shape.setTexture(&getRelifeTextures(currentLevelNum)[enemies[i].relifeFrame]);
                                else if (enemies[i].type == 1) enemies[i].shape.setTexture(&getE2StruggleTextures(currentLevelNum)[enemies[i].relifeFrame % MAX_E2_STRUGGLE]);
                                else                           enemies[i].shape.setTexture(&e3StruggleTextures[enemies[i].relifeFrame % MAX_E3_STRUGGLE]);
                                if (enemies[i].relifeFrame == 0) { enemies[i].health++; if (enemies[i].health == 7) { enemies[i].isAngry = true; enemies[i].currentFrame = 0; } }
                                enemies[i].animTimer = 0;
                            }
                            enemies[i].velocity.x = 0;
                        } else {
                            float baseESpd = enemies[i].isAngry ? 180.0f : 120.0f;
                            if (enemies[i].type == 2 && enemies[i].behaviorTimer >= 5.0f && enemies[i].behaviorTimer < 15.0f) baseESpd = 250.0f;
                            enemies[i].velocity.x = (float)enemies[i].direction * baseESpd;
                        }
                        enemies[i].velocity.y += GRAVITY * ds;
                        if (enemies[i].health > 1) {
                            float cx = enemies[i].shape.getPosition().x;
                            if (cx < enemies[i].minX) { enemies[i].direction = 1;  enemies[i].shape.setPosition(enemies[i].minX, enemies[i].shape.getPosition().y); }
                            else if (cx > enemies[i].maxX) { enemies[i].direction = -1; enemies[i].shape.setPosition(enemies[i].maxX, enemies[i].shape.getPosition().y); }
                        }
                        enemies[i].shape.move(enemies[i].velocity * ds);
                        for (auto& p : platforms) resolveSolid(enemies[i].shape, p.shape.getGlobalBounds(), enemies[i].velocity, 75);
                    }
                }

                if ((enemies[i].velocity.x != 0 || enemies[i].isFlying) && enemies[i].health == 7) {
                    enemies[i].animTimer += ds;
                    if (enemies[i].animTimer >= 0.15f) {
                        enemies[i].animTimer = 0;
                        if (enemies[i].type == 2) {
                            int curMax, newState = 0;
                            if      (enemies[i].behaviorTimer >= 15.0f) { curMax = MAX_E3_TRANS; newState = 2; }
                            else if (enemies[i].behaviorTimer >= 5.0f)  { curMax = MAX_E3_ALT;   newState = 1; }
                            else                                         { curMax = MAX_E3_WALK;  newState = 0; }
                            if (enemies[i].lastBehaviorState != newState) { enemies[i].currentFrame = 0; enemies[i].lastBehaviorState = newState; }
                            else enemies[i].currentFrame = (enemies[i].currentFrame + 1) % curMax;
                            if      (enemies[i].behaviorTimer >= 15.0f) enemies[i].shape.setTexture(&e3TransTextures[enemies[i].currentFrame % MAX_E3_TRANS]);
                            else if (enemies[i].behaviorTimer >= 5.0f)  enemies[i].shape.setTexture(&e3AltTextures[enemies[i].currentFrame % MAX_E3_ALT]);
                            else                                         enemies[i].shape.setTexture(&e3WalkTextures[enemies[i].currentFrame % MAX_E3_WALK]);
                        } else if (enemies[i].type == 1) {
                            int maxW = enemies[i].isAngry ? MAX_E2_ANGRY : MAX_E2_WALK;
                            enemies[i].currentFrame = (enemies[i].currentFrame + 1) % maxW;
                            if (enemies[i].isAngry) enemies[i].shape.setTexture(&getE2WalkAngryTextures(currentLevelNum)[enemies[i].currentFrame]);
                            else                    enemies[i].shape.setTexture(&getE2WalkTextures(currentLevelNum)[enemies[i].currentFrame]);
                        } else {
                            if (enemies[i].isAngry) {
                                enemies[i].currentFrame = (enemies[i].currentFrame + 1) % MAX_E_WALK_ANGRY;
                                enemies[i].shape.setTexture(&getEWalkAngryTextures(currentLevelNum)[enemies[i].currentFrame]);
                            } else {
                                enemies[i].currentFrame = (enemies[i].currentFrame + 1) % MAX_E_WALK;
                                enemies[i].shape.setTexture(&getEWalkTextures(currentLevelNum)[enemies[i].currentFrame]);
                            }
                        }
                    }
                }

                enemies[i].shape.setScale((enemies[i].direction > 0) ? -1.0f : 1.0f, 1.0f);

              for (int s = 0; s < MAX_PROJECTILES; s++) {
                    if (snowballs[s].active && snowballs[s].shape.getGlobalBounds().intersects(enemies[i].shape.getGlobalBounds())) {
                        snowballs[s].active = false; enemies[i].lastHitBy = 1;
                        if (snowballs[s].isSuperBall) {
                            enemies[i].health = 0; enemies[i].state = EnemyState::DYING;
                            enemies[i].dyingFrame = 0; enemies[i].animTimer = 0; score1 += 1000;
                        }
                        else {
                            if (enemies[i].health > 1) { enemies[i].health--; enemies[i].stunTimer = 2.0f; enemies[i].animTimer = 0; enemies[i].isFlying = false; }
                            else { enemies[i].isLaunched = true; enemies[i].launchVel = (snowballs[s].velocity.x > 0) ? 800.0f : -800.0f; }
                        }
                    }
                    if (isMultiplayer && snowballs2[s].active && snowballs2[s].shape.getGlobalBounds().intersects(enemies[i].shape.getGlobalBounds())) {
                        snowballs2[s].active = false; enemies[i].lastHitBy = 2;
                        if (snowballs2[s].isSuperBall) {
                            enemies[i].health = 0; enemies[i].state = EnemyState::DYING;
                            enemies[i].dyingFrame = 0; enemies[i].animTimer = 0; score2 += 1000;
                        }
                        else {
                            if (enemies[i].health > 1) { enemies[i].health--; enemies[i].stunTimer = 2.0f; enemies[i].animTimer = 0; enemies[i].isFlying = false; }
                            else { enemies[i].isLaunched = true; enemies[i].launchVel = (snowballs2[s].velocity.x > 0) ? 800.0f : -800.0f; }
                        }
                    }
                }

                if (enemies[i].state == EnemyState::ALIVE && enemies[i].health == 7) {
                    if (lives1 > 0 && !isDying && !isSpawning && !isInvincible && player.getGlobalBounds().intersects(enemies[i].shape.getGlobalBounds())) { isDying = true; deathFrame = 0; animTimer = 0; }
                    if (isMultiplayer && lives2 > 0 && !isDying2 && !isSpawning2 && !isInvincible2 && player2.getGlobalBounds().intersects(enemies[i].shape.getGlobalBounds())) { isDying2 = true; deathFrame2 = 0; animTimer2 = 0; }
                }
            }

            if (currentState >= LEVEL_3) {
                for (int s = 0; s < MAX_E3_PROJECTILES; s++) {
                    if (!e3Projectiles[s].active) continue;
                    e3Projectiles[s].shape.move(e3Projectiles[s].velocity * ds); e3Projectiles[s].animTimer += ds;
                    if (e3Projectiles[s].animTimer >= 0.1f) {
                        e3Projectiles[s].animTimer = 0; e3Projectiles[s].currentFrame = (e3Projectiles[s].currentFrame + 1) % MAX_E3_SHOT_FRAMES;
                        e3Projectiles[s].shape.setTexture(&e3ShotTextures[e3Projectiles[s].currentFrame]);
                    }
                    if (e3Projectiles[s].shape.getPosition().x < 0 || e3Projectiles[s].shape.getPosition().x > 800) e3Projectiles[s].active = false;
                    if (lives1 > 0 && !isDying && !isSpawning && !isInvincible && e3Projectiles[s].shape.getGlobalBounds().intersects(player.getGlobalBounds())) { isDying = true; deathFrame = 0; animTimer = 0; e3Projectiles[s].active = false; }
                    else if (isMultiplayer && lives2 > 0 && !isDying2 && !isSpawning2 && !isInvincible2 && e3Projectiles[s].shape.getGlobalBounds().intersects(player2.getGlobalBounds())) { isDying2 = true; deathFrame2 = 0; animTimer2 = 0; e3Projectiles[s].active = false; }
                }
            }

            if (currentState == LEVEL_5 && !isStageCleared) {
                if (boss.active) {
                    float bossHeight = boss.shape.getGlobalBounds().height; boss.jumpTimer += ds;
                    if (boss.jumpTimer >= BOSS_JUMP_TIME && boss.isGrounded) {
                        if (boss.jumpUp) { boss.velocity.y = JUMP_FORCE * 1.8f; boss.jumpUp = false; }
                        else { boss.velocity.y = -200.0f; boss.isFallingDown = true; boss.jumpUp = true; }
                        boss.isGrounded = false; boss.jumpTimer = 0.0f;
                    }
                    boss.fireTimer += ds;
                    if (boss.fireTimer >= 10.0f) {
                        bool anyMinionAlive = false;
                        for (int i = 0; i < MAX_BOSS_PROJECTILES; i++) if (bossProjectiles[i].active) anyMinionAlive = true;
                        if (!anyMinionAlive) {
                            boss.fireTimer = 0.0f;
                            for (int i = 0; i < MAX_BOSS_PROJECTILES; i++) {
                                bossProjectiles[i].active = true; bossProjectiles[i].hasHitWall = false; bossProjectiles[i].hasHitFloor = false;
                                bossProjectiles[i].isStunned = false; bossProjectiles[i].stunTimer2 = 0.0f; bossProjectiles[i].health = 5;
                                bossProjectiles[i].shape.setSize({40, 40}); bossProjectiles[i].shape.setOrigin(20.0f, 20.0f); bossProjectiles[i].shape.setScale(1.8f, 1.8f);
                                bossProjectiles[i].shape.setPosition(boss.shape.getPosition().x, boss.shape.getPosition().y + 40);
                                bossProjectiles[i].shape.setTexture(&bossProjTex); float spread = (i - 1) * 150.0f; bossProjectiles[i].velocity = { -400.0f, spread };
                            }
                        }
                    }
                    boss.velocity.y += GRAVITY * ds; float prevBossBottomY = boss.shape.getGlobalBounds().top + boss.shape.getGlobalBounds().height;
                    boss.shape.move(0, boss.velocity.y * ds); if (boss.shape.getPosition().y > 450) boss.isFallingDown = false; boss.isGrounded = false;
                    for (int i = 0; i < MAX_PLATFORMS; i++) {
                        sf::FloatRect pb = platforms[i].shape.getGlobalBounds(); sf::FloatRect bb = boss.shape.getGlobalBounds();
                        if (i == 0) { if (bb.intersects(pb) && boss.velocity.y >= 0.0f) { boss.shape.setPosition(boss.shape.getPosition().x, pb.top - bossHeight); boss.velocity.y = 0.0f; boss.isGrounded = true; boss.isFallingDown = false; } }
                        else if (!boss.isFallingDown) { if (bb.intersects(pb) && boss.velocity.y >= 0.0f && prevBossBottomY <= pb.top + 2.0f) { boss.shape.setPosition(boss.shape.getPosition().x, pb.top - bossHeight); boss.velocity.y = 0.0f; boss.isGrounded = true; } }
                    }
                    boss.animTimer += ds; if (boss.animTimer >= 0.15f) { boss.animTimer = 0; boss.currentFrame = (boss.currentFrame + 1) % MAX_BOSS_FRAMES; boss.shape.setTexture(&miniBossTextures[boss.currentFrame]); }

                    for (int s = 0; s < MAX_PROJECTILES; s++) {
                        if (snowballs[s].active && snowballs[s].shape.getGlobalBounds().intersects(boss.shape.getGlobalBounds())) { snowballs[s].active = false; boss.health--; }
                        if (isMultiplayer && snowballs2[s].active && snowballs2[s].shape.getGlobalBounds().intersects(boss.shape.getGlobalBounds())) { snowballs2[s].active = false; boss.health--; }
                    }
                    if (boss.health < 20 && !bossP2.active) {
                        boss.active = false; bossP2.active = true; bossP2.health = 6; bossP2.direction = -1; bossP2.velocity = {0,0}; bossP2.jumpTimer = 0.0f; bossP2.animTimer = 0.0f; bossP2.currentFrame = 0;
                        bossP2.isGrounded = false; bossP2.shape.setPosition(boss.shape.getPosition().x, 450); bossP2.shape.setScale(1.0f, 1.0f); bossP2.shape.setTexture(&bossHurtTex);
                    }
                    if (boss.health <= 0) boss.active = false;
                    if (lives1 > 0 && !isDying && !isSpawning && !isInvincible && player.getGlobalBounds().intersects(boss.shape.getGlobalBounds())) { isDying = true; deathFrame = 0; animTimer = 0; }
                    if (isMultiplayer && lives2 > 0 && !isDying2 && !isSpawning2 && !isInvincible2 && player2.getGlobalBounds().intersects(boss.shape.getGlobalBounds())) { isDying2 = true; deathFrame2 = 0; animTimer2 = 0; }
                }

                for (int i = 0; i < MAX_BOSS_PROJECTILES; i++) {
                    if (!bossProjectiles[i].active) continue;
                    if (!bossProjectiles[i].hasHitWall) {
                        bossProjectiles[i].shape.move(bossProjectiles[i].velocity * ds);
                        if (bossProjectiles[i].shape.getPosition().x <= 10 || bossProjectiles[i].shape.getPosition().x >= 790) {
                            bossProjectiles[i].hasHitWall = true; bossProjectiles[i].hasHitFloor = false; bossProjectiles[i].isStunned = false; bossProjectiles[i].stunTimer2 = 0.0f; bossProjectiles[i].velocity = {150.0f, 0};
                        }
                    } else {
                        if (bossProjectiles[i].isStunned) {
                            bossProjectiles[i].stunTimer2 -= ds;
                            if (bossProjectiles[i].stunTimer2 <= 0.0f) { bossProjectiles[i].isStunned = false; bossProjectiles[i].shape.setFillColor(sf::Color::White); bossProjectiles[i].velocity.x = (bossProjectiles[i].shape.getPosition().x < 400.0f) ? 150.0f : -150.0f; }
                            for (int s = 0; s < MAX_PROJECTILES; s++) {
                                if (snowballs[s].active && snowballs[s].shape.getGlobalBounds().intersects(bossProjectiles[i].shape.getGlobalBounds())) {
                                    snowballs[s].active = false; bossProjectiles[i].health--;
                                    if (bossProjectiles[i].health <= 0) { bossProjectiles[i].active = false; score1 += 200; } else { bossProjectiles[i].stunTimer2 = 2.0f; }
                                }
                                if (isMultiplayer && snowballs2[s].active && snowballs2[s].shape.getGlobalBounds().intersects(bossProjectiles[i].shape.getGlobalBounds())) {
                                    snowballs2[s].active = false; bossProjectiles[i].health--;
                                    if (bossProjectiles[i].health <= 0) { bossProjectiles[i].active = false; score2 += 200; } else { bossProjectiles[i].stunTimer2 = 2.0f; }
                                }
                            }
                            if (lives1 > 0 && !isDying && !isInvincible && player.getGlobalBounds().intersects(bossProjectiles[i].shape.getGlobalBounds())) { isDying = true; deathFrame = 0; animTimer = 0; }
                            if (isMultiplayer && lives2 > 0 && !isDying2 && !isInvincible2 && player2.getGlobalBounds().intersects(bossProjectiles[i].shape.getGlobalBounds())) { isDying2 = true; deathFrame2 = 0; animTimer2 = 0; }
                            continue;
                        }
                        bossProjectiles[i].velocity.y += GRAVITY * ds; float prevMinionBottomY = bossProjectiles[i].shape.getGlobalBounds().top + bossProjectiles[i].shape.getGlobalBounds().height;
                        bossProjectiles[i].shape.move(bossProjectiles[i].velocity * ds);
                        for (int pi = 0; pi < MAX_PLATFORMS; pi++) {
                            sf::FloatRect pb = platforms[pi].shape.getGlobalBounds(); sf::FloatRect mb = bossProjectiles[i].shape.getGlobalBounds();
                            if (mb.intersects(pb) && bossProjectiles[i].velocity.y >= 0.0f) {
                                bool solid = !platforms[pi].oneWay; bool oneWayOk = platforms[pi].oneWay && (prevMinionBottomY <= pb.top + 2.0f);
                                if (solid || oneWayOk) { bossProjectiles[i].shape.setPosition(bossProjectiles[i].shape.getPosition().x, pb.top - 40); if (!bossProjectiles[i].hasHitFloor) { bossProjectiles[i].velocity.y = -220.0f; bossProjectiles[i].hasHitFloor = true; } else { bossProjectiles[i].velocity.y = 0.0f; } }
                            }
                        }
                        if (bossProjectiles[i].shape.getPosition().x < 10)  bossProjectiles[i].velocity.x =  150.0f;
                        if (bossProjectiles[i].shape.getPosition().x > 760) bossProjectiles[i].velocity.x = -150.0f;
                        float flipX = (bossProjectiles[i].velocity.x > 0) ? -1.8f : 1.8f; bossProjectiles[i].shape.setScale(flipX, 1.8f);
                        bossProjectiles[i].animTimer += ds;
                        if (bossProjectiles[i].animTimer >= 0.15f) { bossProjectiles[i].animTimer = 0; bossProjectiles[i].currentFrame = (bossProjectiles[i].currentFrame + 1) % MAX_E_WALK; bossProjectiles[i].shape.setTexture(&minionWalkTextures[bossProjectiles[i].currentFrame]); }
                        for (int s = 0; s < MAX_PROJECTILES; s++) {
                            if (snowballs[s].active && snowballs[s].shape.getGlobalBounds().intersects(bossProjectiles[i].shape.getGlobalBounds())) {
                                snowballs[s].active = false; bossProjectiles[i].health--;
                                if (bossProjectiles[i].health <= 0) { bossProjectiles[i].active = false; score1 += 200; } else { bossProjectiles[i].isStunned = true; bossProjectiles[i].stunTimer2 = 2.0f; bossProjectiles[i].velocity.x = 0.0f; bossProjectiles[i].velocity.y = 0.0f; }
                            }
                            if (isMultiplayer && snowballs2[s].active && snowballs2[s].shape.getGlobalBounds().intersects(bossProjectiles[i].shape.getGlobalBounds())) {
                                snowballs2[s].active = false; bossProjectiles[i].health--;
                                if (bossProjectiles[i].health <= 0) { bossProjectiles[i].active = false; score2 += 200; } else { bossProjectiles[i].isStunned = true; bossProjectiles[i].stunTimer2 = 2.0f; bossProjectiles[i].velocity.x = 0.0f; bossProjectiles[i].velocity.y = 0.0f; }
                            }
                        }
                        if (lives1 > 0 && !isDying && !isInvincible && player.getGlobalBounds().intersects(bossProjectiles[i].shape.getGlobalBounds())) { isDying = true; deathFrame = 0; animTimer = 0; }
                        if (isMultiplayer && lives2 > 0 && !isDying2 && !isInvincible2 && player2.getGlobalBounds().intersects(bossProjectiles[i].shape.getGlobalBounds())) { isDying2 = true; deathFrame2 = 0; animTimer2 = 0; }
                    }
                }

                if (bossP2.active) {
                    float p2Height = bossP2.shape.getGlobalBounds().height;
                     bossP2.velocity.x = 0.0f; bossP2.velocity.y += GRAVITY * ds;
                    bossP2.prevBottomY = bossP2.shape.getGlobalBounds().top + p2Height; bossP2.shape.move(0.0f, bossP2.velocity.y * ds); bossP2.isGrounded = false;
                    for (int i = 0; i < MAX_PLATFORMS; i++) {
                        sf::FloatRect pb = platforms[i].shape.getGlobalBounds(); sf::FloatRect bb = bossP2.shape.getGlobalBounds();
                        if (i == 0) { if (bb.intersects(pb) && bossP2.velocity.y >= 0.0f) { bossP2.shape.setPosition(bossP2.shape.getPosition().x, pb.top - p2Height); bossP2.velocity.y = 0.0f; bossP2.isGrounded = true; } }
                        else { if (bb.intersects(pb) && bossP2.velocity.y >= 0.0f && bossP2.prevBottomY <= pb.top + 2.0f) { bossP2.shape.setPosition(bossP2.shape.getPosition().x, pb.top - p2Height); bossP2.velocity.y = 0.0f; bossP2.isGrounded = true; } }
                    }
                    bossP2.animTimer += ds; if (bossP2.animTimer >= 0.2f) { bossP2.animTimer = 0.0f; bossP2.shape.setTexture(&bossHurtTex); }
                    for (int s = 0; s < MAX_PROJECTILES; s++) {
                        if (snowballs[s].active && snowballs[s].shape.getGlobalBounds().intersects(bossP2.shape.getGlobalBounds())) { snowballs[s].active = false; bossP2.health--; if (bossP2.health <= 0) { bossP2.active = false; score1 += 5000; } }
                        if (isMultiplayer && snowballs2[s].active && snowballs2[s].shape.getGlobalBounds().intersects(bossP2.shape.getGlobalBounds())) { snowballs2[s].active = false; bossP2.health--; if (bossP2.health <= 0) { bossP2.active = false; score2 += 5000; } }
                    }
                    if (lives1 > 0 && !isDying && !isSpawning && !isInvincible && player.getGlobalBounds().intersects(bossP2.shape.getGlobalBounds())) { isDying = true; deathFrame = 0; animTimer = 0; }
                    if (isMultiplayer && lives2 > 0 && !isDying2 && !isSpawning2 && !isInvincible2 && player2.getGlobalBounds().intersects(bossP2.shape.getGlobalBounds())) { isDying2 = true; deathFrame2 = 0; animTimer2 = 0; }
                }
            }

            if (currentState == LEVEL_10 && !isStageCleared) {
                if (l10Boss.active) {
                    if (l10Boss.hitFlashTimer > 0) { l10Boss.hitFlashTimer -= ds; l10Boss.shape.setFillColor(sf::Color::Red); } else { l10Boss.shape.setFillColor(sf::Color::White); }
                    l10Boss.shape.move(0, l10Boss.vDirection * 120.0f * ds); float y = l10Boss.shape.getPosition().y;
                    if (y <= l10Boss.minY) l10Boss.vDirection = 1; else if (y >= l10Boss.maxY) l10Boss.vDirection = -1;
                    l10Boss.bossAnimTimer += ds;
                    if (l10Boss.bossAnimTimer >= 0.15f) {
                        l10Boss.bossAnimTimer = 0; l10Boss.bossFrame = (l10Boss.bossFrame + 1) % MAX_L10_BOSS_FRAMES; l10Boss.shape.setTexture(&l10BossTextures[l10Boss.bossFrame]);
                        sf::FloatRect b = l10Boss.shape.getLocalBounds(); l10Boss.shape.setOrigin(b.width / 2.f, b.height / 2.f);
                    }
                    l10Boss.floorAnimTimer += ds;
                    if (l10Boss.floorAnimTimer >= 0.2f) { l10Boss.floorAnimTimer = 0; l10Boss.floorFrame = (l10Boss.floorFrame + 1) % MAX_L10_BOSS_FLOOR_FRAMES; l10Boss.floorSprite.setTexture(l10BossFloorTextures[l10Boss.floorFrame]); }
                    sf::FloatRect bb = l10Boss.shape.getGlobalBounds(); l10Boss.floorSprite.setPosition(bb.left + bb.width / 2.f - 200.0f, bb.top + bb.height - 100.0f);
                    for (int s = 0; s < MAX_PROJECTILES; s++) {
                        if (snowballs[s].active && snowballs[s].shape.getGlobalBounds().intersects(l10Boss.shape.getGlobalBounds())) { snowballs[s].active = false; l10Boss.health--; l10Boss.hitFlashTimer = 1.0f; if (l10Boss.health <= 0) { l10Boss.active = false; score1 += 5000; } }
                        if (isMultiplayer && snowballs2[s].active && snowballs2[s].shape.getGlobalBounds().intersects(l10Boss.shape.getGlobalBounds())) { snowballs2[s].active = false; l10Boss.health--; l10Boss.hitFlashTimer = 1.0f; if (l10Boss.health <= 0) { l10Boss.active = false; score2 += 5000; } }
                    }
                    if (lives1 > 0 && !isDying && !isSpawning && !isInvincible && player.getGlobalBounds().intersects(bb)) { isDying = true; deathFrame = 0; animTimer = 0; }
                    if (isMultiplayer && lives2 > 0 && !isDying2 && !isSpawning2 && !isInvincible2 && player2.getGlobalBounds().intersects(bb)) { isDying2 = true; deathFrame2 = 0; animTimer2 = 0; }
                }

                l10MinionSpawnTimer += ds;
                if (l10MinionSpawnTimer >= 10.0f && l10Boss.active) {
                    l10MinionSpawnTimer = 0.0f; float spawnVels[MAX_L10_MINIONS] = {-250.0f, -400.0f, 250.0f};
                    for (int i = 0; i < MAX_L10_MINIONS; i++) {
                        if (!l10Minions[i].active || l10Minions[i].state == MinionState::DEAD) {
                            l10Minions[i].active = true; l10Minions[i].state = MinionState::PROJECTILE; l10Minions[i].health = L10_MINION_MAX_HEALTH;
                            l10Minions[i].currentFrame = 0; l10Minions[i].deathFrame = 0; l10Minions[i].animTimer = 0.0f;
                            l10Minions[i].isStunned = false; l10Minions[i].stunTimer = 0.0f; l10Minions[i].respawnTimer = 0.0f;
                            l10Minions[i].shape.setSize({50, 50}); l10Minions[i].shape.setOrigin(25, 25);
                            l10Minions[i].shape.setPosition(l10Boss.shape.getPosition()); l10Minions[i].shape.setTexture(&l10MinionTextures[0]);
                            l10Minions[i].velocity = {spawnVels[i], -200.0f}; l10Minions[i].direction = (spawnVels[i] > 0) ? 1 : -1;
                        }
                    }
                }

                if (l10Boss.active) {
                    float vels[MAX_L10_MINIONS] = {-250.0f, -400.0f, 250.0f};
                    for (int i = 0; i < MAX_L10_MINIONS; i++) {
                        if (l10Minions[i].state == MinionState::DEAD && !l10Minions[i].active) {
                            l10Minions[i].respawnTimer += ds;
                            if (l10Minions[i].respawnTimer >= L10_MINION_RESPAWN_TIME) {
                                l10Minions[i].active = true; l10Minions[i].state = MinionState::PROJECTILE; l10Minions[i].health = L10_MINION_MAX_HEALTH;
                                l10Minions[i].currentFrame = 0; l10Minions[i].deathFrame = 0; l10Minions[i].animTimer = 0.0f;
                                l10Minions[i].isStunned = false; l10Minions[i].stunTimer = 0.0f; l10Minions[i].respawnTimer = 0.0f;
                                l10Minions[i].shape.setSize({50, 50}); l10Minions[i].shape.setOrigin(25, 25);
                                l10Minions[i].shape.setPosition(l10Boss.shape.getPosition()); l10Minions[i].shape.setTexture(&l10MinionTextures[0]);
                                l10Minions[i].velocity = {vels[i], -200.0f}; l10Minions[i].direction = (vels[i] > 0) ? 1 : -1;
                            }
                        }
                    }
                }

                for (int i = 0; i < MAX_L10_MINIONS; i++) {
                    if (!l10Minions[i].active) continue;
                    if (l10Minions[i].state == MinionState::PROJECTILE) {
                        l10Minions[i].velocity.y += GRAVITY * ds; l10Minions[i].prevBottomY = l10Minions[i].shape.getGlobalBounds().top + 50.0f;
                        l10Minions[i].shape.move(l10Minions[i].velocity * ds); l10Minions[i].shape.setTexture(&l10MinionTextures[0]);
                        sf::FloatRect bounds = l10Minions[i].shape.getGlobalBounds(); bool hit = false;
                        if (bounds.left <= 0.0f || bounds.left + bounds.width >= 800.0f) { hit = true; l10Minions[i].shape.setPosition((bounds.left <= 0.0f) ? 25.0f : 775.0f, l10Minions[i].shape.getPosition().y); }
                        for (int p = 0; p < MAX_PLATFORMS; p++) { sf::FloatRect pb = platforms[p].shape.getGlobalBounds(); if (!platforms[p].oneWay) { if (resolveSolid(l10Minions[i].shape, pb, l10Minions[i].velocity, 50)) { hit = true; l10Minions[i].isGrounded = true; } } else { if (resolveOneWay(l10Minions[i].shape, pb, l10Minions[i].velocity, 50, l10Minions[i].prevBottomY)) { hit = true; l10Minions[i].isGrounded = true; } } }
                        if (hit) { l10Minions[i].state = MinionState::WALK; l10Minions[i].currentFrame = 0; l10Minions[i].animTimer = 0.0f; l10Minions[i].velocity = {0, 0}; l10Minions[i].direction = (l10Minions[i].shape.getPosition().x < 400) ? 1 : -1; }
                    }
                    else if (l10Minions[i].state == MinionState::WALK) {
                        if (l10Minions[i].isStunned) {
                            l10Minions[i].stunTimer -= ds; if (l10Minions[i].stunTimer <= 0.0f) { l10Minions[i].isStunned = false; l10Minions[i].velocity = {0.0f, 0.0f}; }
                            l10Minions[i].velocity.y += GRAVITY * ds; l10Minions[i].prevBottomY = l10Minions[i].shape.getGlobalBounds().top + 50.0f; l10Minions[i].shape.move(0.0f, l10Minions[i].velocity.y * ds);
                            for (int p = 0; p < MAX_PLATFORMS; p++) { sf::FloatRect pb = platforms[p].shape.getGlobalBounds(); if (!platforms[p].oneWay) resolveSolid(l10Minions[i].shape, pb, l10Minions[i].velocity, 50); else resolveOneWay(l10Minions[i].shape, pb, l10Minions[i].velocity, 50, l10Minions[i].prevBottomY); }
                            for (int s = 0; s < MAX_PROJECTILES; s++) {
                                if (snowballs[s].active && snowballs[s].shape.getGlobalBounds().intersects(l10Minions[i].shape.getGlobalBounds())) { snowballs[s].active = false; l10Minions[i].health--; l10Minions[i].isStunned = true; l10Minions[i].stunTimer = 1.0f; if (l10Minions[i].health <= 0) { l10Minions[i].state = MinionState::DYING; l10Minions[i].deathFrame = 0; l10Minions[i].animTimer = 0.0f; l10Minions[i].velocity = {0, 0}; l10Minions[i].isStunned = false; score1 += 300; } }
                                if (isMultiplayer && snowballs2[s].active && snowballs2[s].shape.getGlobalBounds().intersects(l10Minions[i].shape.getGlobalBounds())) { snowballs2[s].active = false; l10Minions[i].health--; l10Minions[i].isStunned = true; l10Minions[i].stunTimer = 1.0f; if (l10Minions[i].health <= 0) { l10Minions[i].state = MinionState::DYING; l10Minions[i].deathFrame = 0; l10Minions[i].animTimer = 0.0f; l10Minions[i].velocity = {0, 0}; l10Minions[i].isStunned = false; score2 += 300; } }
                            }
                            if (lives1 > 0 && !isDying && !isSpawning && !isInvincible && player.getGlobalBounds().intersects(l10Minions[i].shape.getGlobalBounds())) { isDying = true; deathFrame = 0; animTimer = 0; }
                            if (isMultiplayer && lives2 > 0 && !isDying2 && !isSpawning2 && !isInvincible2 && player2.getGlobalBounds().intersects(l10Minions[i].shape.getGlobalBounds())) { isDying2 = true; deathFrame2 = 0; animTimer2 = 0; }
                            continue;
                        }
                        const float MINION_WALK_SPEED = 140.0f; l10Minions[i].velocity.x = (float)l10Minions[i].direction * MINION_WALK_SPEED;
                        l10Minions[i].velocity.y += GRAVITY * ds; l10Minions[i].prevBottomY = l10Minions[i].shape.getGlobalBounds().top + 50.0f; l10Minions[i].shape.move(l10Minions[i].velocity * ds);
                        for (int p = 0; p < MAX_PLATFORMS; p++) { sf::FloatRect pb = platforms[p].shape.getGlobalBounds(); if (!platforms[p].oneWay) resolveSolid(l10Minions[i].shape, pb, l10Minions[i].velocity, 50); else resolveOneWay(l10Minions[i].shape, pb, l10Minions[i].velocity, 50, l10Minions[i].prevBottomY); }
                        float mx = l10Minions[i].shape.getPosition().x;
                        if (mx <= l10Minions[i].minX) { l10Minions[i].direction = 1; l10Minions[i].shape.setPosition(l10Minions[i].minX, l10Minions[i].shape.getPosition().y); }
                        else if (mx >= l10Minions[i].maxX) { l10Minions[i].direction = -1; l10Minions[i].shape.setPosition(l10Minions[i].maxX, l10Minions[i].shape.getPosition().y); }
                        l10Minions[i].shape.setScale((l10Minions[i].direction > 0) ? -1.0f : 1.0f, 1.0f); l10Minions[i].animTimer += ds;
                        if (l10Minions[i].animTimer >= 0.12f) { l10Minions[i].animTimer = 0; l10Minions[i].currentFrame = (l10Minions[i].currentFrame + 1) % MAX_L10_MINION_FRAMES; }
                        l10Minions[i].shape.setTexture(&l10MinionTextures[l10Minions[i].currentFrame]);
                        for (int s = 0; s < MAX_PROJECTILES; s++) {
                            if (snowballs[s].active && snowballs[s].shape.getGlobalBounds().intersects(l10Minions[i].shape.getGlobalBounds())) { snowballs[s].active = false; l10Minions[i].health--; l10Minions[i].isStunned = true; l10Minions[i].stunTimer = 1.0f; l10Minions[i].velocity = {0, 0}; if (l10Minions[i].health <= 0) { l10Minions[i].state = MinionState::DYING; l10Minions[i].deathFrame = 0; l10Minions[i].animTimer = 0; l10Minions[i].velocity = {0, 0}; l10Minions[i].isStunned = false; score1 += 300; } }
                            if (isMultiplayer && snowballs2[s].active && snowballs2[s].shape.getGlobalBounds().intersects(l10Minions[i].shape.getGlobalBounds())) { snowballs2[s].active = false; l10Minions[i].health--; l10Minions[i].isStunned = true; l10Minions[i].stunTimer = 1.0f; l10Minions[i].velocity = {0, 0}; if (l10Minions[i].health <= 0) { l10Minions[i].state = MinionState::DYING; l10Minions[i].deathFrame = 0; l10Minions[i].animTimer = 0; l10Minions[i].velocity = {0, 0}; l10Minions[i].isStunned = false; score2 += 300; } }
                        }
                        if (lives1 > 0 && !isDying && !isSpawning && !isInvincible && player.getGlobalBounds().intersects(l10Minions[i].shape.getGlobalBounds())) { isDying = true; deathFrame = 0; animTimer = 0; }
                        if (isMultiplayer && lives2 > 0 && !isDying2 && !isSpawning2 && !isInvincible2 && player2.getGlobalBounds().intersects(l10Minions[i].shape.getGlobalBounds())) { isDying2 = true; deathFrame2 = 0; animTimer2 = 0; }
                    }
                    else if (l10Minions[i].state == MinionState::DYING) {
                        l10Minions[i].velocity.y += GRAVITY * ds; l10Minions[i].shape.move(0, l10Minions[i].velocity.y * ds);
                        for (int p = 0; p < MAX_PLATFORMS; p++) { sf::FloatRect pb = platforms[p].shape.getGlobalBounds(); if (!platforms[p].oneWay) resolveSolid(l10Minions[i].shape, pb, l10Minions[i].velocity, 50); else resolveOneWay(l10Minions[i].shape, pb, l10Minions[i].velocity, 50, l10Minions[i].prevBottomY); }
                        l10Minions[i].animTimer += ds;
                        if (l10Minions[i].animTimer >= 0.12f) { l10Minions[i].animTimer = 0; l10Minions[i].deathFrame++; if (l10Minions[i].deathFrame >= MAX_L10_MINION_DEATH_FRAMES) { l10Minions[i].state = MinionState::DEAD; l10Minions[i].active = false; l10Minions[i].respawnTimer = 0.0f; } }
                        if (l10Minions[i].state == MinionState::DYING) l10Minions[i].shape.setTexture(&l10MinionDeathTextures[l10Minions[i].deathFrame]);
                    }
                }

                l10BossProjSpawnTimer += ds;
                if (l10BossProjSpawnTimer >= L10_BOSS_PROJ_INTERVAL && l10Boss.active) {
                    l10BossProjSpawnTimer = 0.0f; sf::FloatRect bh = l10Boss.shape.getGlobalBounds();
                    float headX = bh.left + bh.width / 2.0f; float headY = bh.top;
                    float hSpeeds[MAX_L10_BOSS_PROJ] = {-180.0f, -60.0f, 60.0f, 180.0f}; int spawned = 0;
                    for (int i = 0; i < MAX_L10_BOSS_PROJ && spawned < MAX_L10_BOSS_PROJ; i++) {
                        if (!l10BossProjs[i].active) {
                            l10BossProjs[i].active = true; l10BossProjs[i].lifeTimer = L10_BOSS_PROJ_LIFESPAN;
                            l10BossProjs[i].frame = 0; l10BossProjs[i].animTimer = 0.0f;
                            l10BossProjs[i].velocity = {hSpeeds[spawned], -150.0f};
                            l10BossProjs[i].sprite.setTexture(l10BossProjTextures[0]);
                            l10BossProjs[i].sprite.setOrigin(l10BossProjTextures[0].getSize().x / 2.0f, l10BossProjTextures[0].getSize().y / 2.0f);
                            l10BossProjs[i].sprite.setPosition(headX, headY); spawned++;
                        }
                    }
                }

                for (int i = 0; i < MAX_L10_BOSS_PROJ; i++) {
                    if (!l10BossProjs[i].active) continue;
                    l10BossProjs[i].lifeTimer -= ds; if (l10BossProjs[i].lifeTimer <= 0.0f) { l10BossProjs[i].active = false; continue; }
                    l10BossProjs[i].velocity.y += GRAVITY * ds; l10BossProjs[i].sprite.move(l10BossProjs[i].velocity * ds);
                    if (l10BossProjs[i].sprite.getPosition().y > 650.0f || l10BossProjs[i].sprite.getPosition().x < -50.0f || l10BossProjs[i].sprite.getPosition().x > 850.0f) { l10BossProjs[i].active = false; continue; }
                    l10BossProjs[i].animTimer += ds;
                    if (l10BossProjs[i].animTimer >= 0.1f) { l10BossProjs[i].animTimer = 0; l10BossProjs[i].frame = (l10BossProjs[i].frame + 1) % MAX_L10_BOSS_PROJ_FRAMES; l10BossProjs[i].sprite.setTexture(l10BossProjTextures[l10BossProjs[i].frame]); }
                    if (lives1 > 0 && !isDying && !isSpawning && !isInvincible && player.getGlobalBounds().intersects(l10BossProjs[i].sprite.getGlobalBounds())) { isDying = true; deathFrame = 0; animTimer = 0; l10BossProjs[i].active = false; }
                    if (isMultiplayer && lives2 > 0 && !isDying2 && !isSpawning2 && !isInvincible2 && player2.getGlobalBounds().intersects(l10BossProjs[i].sprite.getGlobalBounds())) { isDying2 = true; deathFrame2 = 0; animTimer2 = 0; l10BossProjs[i].active = false; }
                }

                l10BombSpawnTimer += ds;
                if (l10BombSpawnTimer >= l10BombNextInterval && l10Boss.active) {
                    l10BombSpawnTimer = 0.0f; l10BombNextInterval = 5.0f + static_cast<float>(rand() % 11);
                    sf::FloatRect bh = l10Boss.shape.getGlobalBounds(); float headX = bh.left + bh.width / 2.0f; float headY = bh.top; int spawned = 0;
                    for (int i = 0; i < MAX_L10_BOSS_BOMBS && spawned < MAX_L10_BOSS_BOMBS; i++) {
                        if (!l10Bombs[i].active) {
                            l10Bombs[i].active = true; l10Bombs[i].lifeTimer = L10_BOMB_LIFESPAN; l10Bombs[i].frame = 0; l10Bombs[i].animTimer = 0.0f;
                            float speed = 150.0f + static_cast<float>(rand() % 151); float dirX = (rand() % 2 == 0) ? 1.0f : -1.0f;
                            float upVel = -(150.0f + static_cast<float>(rand() % 151)); l10Bombs[i].velocity = {dirX * speed, upVel};
                            l10Bombs[i].sprite.setTexture(l10BombTextures[0]);
                            l10Bombs[i].sprite.setOrigin(l10BombTextures[0].getSize().x / 2.0f, l10BombTextures[0].getSize().y / 2.0f);
                            l10Bombs[i].sprite.setScale(0.15f, 0.15f); l10Bombs[i].sprite.setPosition(headX, headY); spawned++;
                        }
                    }
                }


                for (int i = 0; i < MAX_L10_BOSS_BOMBS; i++) {
                    if (!l10Bombs[i].active) continue;
                    l10Bombs[i].lifeTimer -= ds; if (l10Bombs[i].lifeTimer <= 0.0f) { l10Bombs[i].active = false; continue; }
                    if (l10Bombs[i].velocity.x != 0.0f || l10Bombs[i].velocity.y != 0.0f) {
                        l10Bombs[i].velocity.y += GRAVITY * ds; l10Bombs[i].sprite.move(l10Bombs[i].velocity * ds);
                        sf::Vector2f bpos = l10Bombs[i].sprite.getPosition();
                        if (bpos.x <= 15.0f) { l10Bombs[i].sprite.setPosition(15.0f, bpos.y); l10Bombs[i].velocity = {0.0f, 0.0f}; }
                        else if (bpos.x >= 785.0f) { l10Bombs[i].sprite.setPosition(785.0f, bpos.y); l10Bombs[i].velocity = {0.0f, 0.0f}; }
                        if (l10Bombs[i].velocity.x != 0.0f || l10Bombs[i].velocity.y != 0.0f) {
                            sf::FloatRect bsb = l10Bombs[i].sprite.getGlobalBounds();
                            for (int p = 0; p < MAX_PLATFORMS; p++) { sf::FloatRect pb = platforms[p].shape.getGlobalBounds(); if (!bsb.intersects(pb)) continue; if (l10Bombs[i].velocity.y > 0.0f && bsb.top + bsb.height - l10Bombs[i].velocity.y * ds <= pb.top + 10.0f) { l10Bombs[i].sprite.setPosition(l10Bombs[i].sprite.getPosition().x, pb.top - bsb.height); l10Bombs[i].velocity = {0.0f, 0.0f}; break; } }
                        }
                    }
                    if (l10Bombs[i].sprite.getPosition().y > 650.0f) { l10Bombs[i].active = false; continue; }
                    l10Bombs[i].animTimer += ds;
                    if (l10Bombs[i].animTimer >= 0.1f) { l10Bombs[i].animTimer = 0; l10Bombs[i].frame = (l10Bombs[i].frame + 1) % MAX_L10_BOMB_FRAMES; l10Bombs[i].sprite.setTexture(l10BombTextures[l10Bombs[i].frame]); }
                    if (lives1 > 0 && !isDying && !isSpawning && !isInvincible && player.getGlobalBounds().intersects(l10Bombs[i].sprite.getGlobalBounds())) { isDying = true; deathFrame = 0; animTimer = 0; l10Bombs[i].active = false; }
                    if (isMultiplayer && lives2 > 0 && !isDying2 && !isSpawning2 && !isInvincible2 && player2.getGlobalBounds().intersects(l10Bombs[i].sprite.getGlobalBounds())) { isDying2 = true; deathFrame2 = 0; animTimer2 = 0; l10Bombs[i].active = false; }
                }
            }

            if (!anyEnemyActive && !isStageCleared && !isItemRainPhase) {
                if (currentState == LEVEL_5) {
                    bool bossAllDead = !boss.active && !bossP2.active; bool minionsAllDead = true;
                    for (int i = 0; i < MAX_BOSS_PROJECTILES; i++) if (bossProjectiles[i].active) minionsAllDead = false;
                    if (bossAllDead && minionsAllDead) { isStageCleared = true; transitionTimer = TRANSITION_DELAY; }
                } else if (currentState == LEVEL_10) {
                    if (!l10Boss.active) { isStageCleared = true; transitionTimer = TRANSITION_DELAY; }
                } else if (currentState == LEVEL_4 || currentState == LEVEL_9) {
                    // ★ Trigger item rain for levels 4 and 9
                    spawnItemRain();
                } else {
                    isStageCleared = true; transitionTimer = TRANSITION_DELAY;
                }
            }

            // ★ ITEM RAIN PHASE UPDATE
            if (isItemRainPhase && !isStageCleared) {
                itemRainTimer -= ds;
                if (itemRainTimer <= 0.0f) {
                    itemRainMovementLocked = true;
                    pVel.x = 0; pVel2.x = 0;
                    isItemRainPhase = false;
                    isStageCleared = true;
                    transitionTimer = TRANSITION_DELAY;
                    resetRainItems();
                } else {
                    for (int i = 0; i < MAX_RAIN_ITEMS; i++) {
                        if (!rainItems[i].active) continue;
                        rainItems[i].velocity.y += GRAVITY * ds;
                        rainItems[i].shape.move(rainItems[i].velocity * ds);
                        for (int j = 0; j < MAX_PLATFORMS; j++) {
                            sf::FloatRect pb = platforms[j].shape.getGlobalBounds();
                            if (rainItems[i].shape.getGlobalBounds().intersects(pb) && rainItems[i].velocity.y > 0) {
                                rainItems[i].shape.setPosition(rainItems[i].shape.getPosition().x, pb.top - 35);
                                rainItems[i].velocity.y = 0;
                            }
                        }
                        // ★ P1 collects
                        if (lives1 > 0 && !isDying && !isSpawning &&
                            player.getGlobalBounds().intersects(rainItems[i].shape.getGlobalBounds())) {
                            rainItems[i].active = false;
                            int effect = rand() % 4;
                            p1CarriedSkill.type = (effect == 0) ? SkillType::SPEED
                                                : (effect == 1) ? SkillType::SHIELD
                                                : (effect == 2) ? SkillType::EXTRALIFE
                                                :                  SkillType::MEGASCORE;
                            p1CarriedSkill.readyToActivate = true;
                            p1CarriedSkill.active = false;
                            p1CarriedSkill.activeTimer = 0.0f;
                            score1 += 500;
                        }
                        // ★ P2 collects
                        if (isMultiplayer && lives2 > 0 && !isDying2 && !isSpawning2 &&
                            player2.getGlobalBounds().intersects(rainItems[i].shape.getGlobalBounds())) {
                            rainItems[i].active = false;
                            int effect = rand() % 4;
                            p2CarriedSkill.type = (effect == 0) ? SkillType::SPEED
                                                : (effect == 1) ? SkillType::SHIELD
                                                : (effect == 2) ? SkillType::EXTRALIFE
                                                :                  SkillType::MEGASCORE;
                            p2CarriedSkill.readyToActivate = true;
                            p2CarriedSkill.active = false;
                            p2CarriedSkill.activeTimer = 0.0f;
                            score2 += 500;
                        }
                    }
                }
            }

            if (gameItem.active) {
                gameItem.velocity.y += GRAVITY * ds; gameItem.shape.move(gameItem.velocity * ds);
                for (int j = 0; j < MAX_PLATFORMS; j++) { sf::FloatRect pb = platforms[j].shape.getGlobalBounds(); if (gameItem.shape.getGlobalBounds().intersects(pb) && gameItem.velocity.y > 0) { gameItem.shape.setPosition(gameItem.shape.getPosition().x, pb.top - 35); gameItem.velocity.y = 0; } }
                if (lives1 > 0 && !isDying && !isSpawning && player.getGlobalBounds().intersects(gameItem.shape.getGlobalBounds())) {
                    gameItem.active = false; int effect = rand() % 4;
                    switch (effect) { case 0: speedMultiplier = 1.7f; speedTimer = 5.0f; score1 += 1000; break; case 1: isInvincible = true; invincibilityTimer = 5.0f; score1 += 1000; break; case 2: lives1++; score1 += 2000; break; case 3: score1 += 5000; break; }
                }
                else if (isMultiplayer && lives2 > 0 && !isDying2 && !isSpawning2 && player2.getGlobalBounds().intersects(gameItem.shape.getGlobalBounds())) {
                    gameItem.active = false; int effect = rand() % 4;
                    switch (effect) { case 0: speedMultiplier2 = 1.7f; speedTimer2 = 5.0f; score2 += 1000; break; case 1: isInvincible2 = true; invincibilityTimer2 = 5.0f; score2 += 1000; break; case 2: lives2++; score2 += 2000; break; case 3: score2 += 5000; break; }
                }
            }

if (shopMessageTimer > 0.0f) shopMessageTimer -= ds;

            } // end else (!isTransformCutscene)
        }


    // ==============================================================
    //  INTRO DRAWING
    // ==============================================================
    if (currentAppMode == GAME_INTRO) {
        window.clear();

    if (!showGameStartingMessage && currentIntroFrame < INTRO_IMAGE_COUNT) {
  // Load current intro frame on-demand
  introCache.load("frame_", currentIntroFrame, 4, ".jpg");
  introSprite.setTexture(*introCache.get());
float scaleX = 800.0f / introCache.get()->getSize().x;
float scaleY = 600.0f / introCache.get()->getSize().y;
introSprite.setScale(scaleX, scaleY);
window.draw(introSprite);

            float dotY = 560.0f;
            float startX = 400.0f - (INTRO_IMAGE_COUNT * 30.0f) / 2.0f;
            for (int i = 0; i < INTRO_IMAGE_COUNT; i++) {
                sf::CircleShape dot(8);
                dot.setOrigin(8, 8);
                dot.setPosition(startX + i * 30.0f + 15.0f, dotY);
                if (i == currentIntroFrame) dot.setFillColor(sf::Color(255, 255, 255, 255));
                else if (i < currentIntroFrame) dot.setFillColor(sf::Color(150, 150, 150, 200));
                else dot.setFillColor(sf::Color(80, 80, 80, 150));
                window.draw(dot);
            }

            hud.setCharacterSize(16);
            hud.setFillColor(sf::Color(200, 200, 200, 180));
            hud.setString("Press ENTER or SPACE to skip");
            sf::FloatRect skipBounds = hud.getLocalBounds();
            hud.setPosition(400.0f - skipBounds.width / 2.0f, 520.0f);
            window.draw(hud);
        }
        else if (showGameStartingMessage) {
            sf::RectangleShape blackBg(sf::Vector2f(800, 600));
            blackBg.setFillColor(sf::Color::Black);
            window.draw(blackBg);

            hud.setCharacterSize(50);
            hud.setFillColor(sf::Color(255, 255, 255, 255));
            hud.setString("Game is Starting...");
            sf::FloatRect msgBounds = hud.getLocalBounds();
            hud.setPosition(400.0f - msgBounds.width / 2.0f, 250.0f);
            window.draw(hud);

            hud.setCharacterSize(20);
            hud.setFillColor(sf::Color(100, 200, 255, 200));
            string welcomeMsg = "Welcome, " + player1Data.username + "!";
            if (isMultiplayer) welcomeMsg += " and Player 2!";
            hud.setString(welcomeMsg);
            sf::FloatRect welcomeBounds = hud.getLocalBounds();
            hud.setPosition(400.0f - welcomeBounds.width / 2.0f, 320.0f);
            window.draw(hud);
        }

        window.display();
        continue;
    }

        // ==============================================================
        //  DRAWING
        // ==============================================================


        window.clear(sf::Color(20, 20, 40));

         // ====== START SCREEN DRAWING ======
  if (currentAppMode == START_SCREEN) {
    window.clear();

    startScreenAnimTimer += ds;
    if (startScreenAnimTimer >= START_SCREEN_ANIM_SPEED) {
        startScreenAnimTimer = 0.0f;
        startScreenFrame = (startScreenFrame + 1) % START_SCREEN_FRAMES;
        // Load current frame on-demand
        startScreenCache.load("fina__", startScreenFrame + 1, 3, ".jpg");
        startScreenSprite.setTexture(*startScreenCache.get());
        sf::Vector2u sz = startScreenCache.get()->getSize();
        startScreenSprite.setScale(800.0f / sz.x, 600.0f / sz.y);
    }

    window.draw(startScreenSprite);


            // Blinking "Press Enter" text
            blinkTimer += ds;
            if (blinkTimer >= 0.5f) {
                blinkTimer = 0.0f;
                showPressEnter = !showPressEnter;
            }

            if (showPressEnter) {
                window.draw(pressEnterText);
            }

            // Draw game title
            hud.setCharacterSize(50);
            hud.setFillColor(sf::Color(255, 255, 255, 200));
            sf::FloatRect titleBounds = hud.getLocalBounds();
            hud.setPosition(400 - titleBounds.width / 2.0f, 80);
            window.draw(hud);

            window.display();
            continue;
        }
        // ==================================

        if (currentAppMode != PLAYING_GAME) {
            menuBgTimer += ds;
if (menuBgTimer >= MENU_BG_SPEED) {
    menuBgTimer = 0.0f;
    menuBgFrame = (menuBgFrame + 1) % MENU_FRAME_COUNT;
    // Load current frame on-demand
    menuCache.load("menu_", menuBgFrame + 1, 3, ".jpg");
    menuBg.setTexture(*menuCache.get());
    menuBg.setScale(800.0f / menuCache.get()->getSize().x,
                    600.0f / menuCache.get()->getSize().y);
}
window.draw(menuBg);

            sf::RectangleShape overlay(sf::Vector2f(800, 600)); overlay.setFillColor(sf::Color(0, 0, 0, 180)); window.draw(overlay);
            hud.setCharacterSize(40);

            auto drawOption = [&](string text, int index, float yPos, bool isInput = false) {
                if (menuSelection == index && !isInput) hud.setFillColor(sf::Color(255, 215, 0));
                else if (activeInputField == index && isInput) hud.setFillColor(sf::Color(255, 215, 0));
                else hud.setFillColor(sf::Color::White);
                hud.setString(text); sf::FloatRect bounds = hud.getLocalBounds();
                hud.setPosition(400 - bounds.width / 2.0f, yPos); window.draw(hud);
            };

            // ── MAIN MENU ──────────────────────────────────────────────
            if (currentAppMode == MENU_MAIN) {
                hud.setFillColor(sf::Color(100, 200, 255)); hud.setString("SNOW BROS");
                hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 80); window.draw(hud);
                hud.setCharacterSize(22);
                drawOption("Start New Game",    0, 220);
                drawOption("Continue Game",     1, 262);
                drawOption("Leaderboard",       2, 304);
                if (menuSelection == 3) hud.setFillColor(sf::Color(255, 100, 100));
                else                    hud.setFillColor(sf::Color(160, 80, 80));
                hud.setString("[Dev] Level Select");
                hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 346); window.draw(hud);
                drawOption("Quit",              4, 388);
            }
            // ── LOGIN / P2 LOGIN ───────────────────────────────────────
            else if (currentAppMode == MENU_LOGIN || currentAppMode == MENU_P2_LOGIN) {
                hud.setFillColor(sf::Color(100, 200, 255)); hud.setString(currentAppMode == MENU_LOGIN ? "PLAYER 1 LOGIN" : "PLAYER 2 LOGIN"); hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 100); window.draw(hud);
                hud.setCharacterSize(20);
                drawOption("Username: " + inputUser + (activeInputField == 0 ? "_" : ""), 0, 220, true);
                string maskedPass(inputPass.length(), '*'); drawOption("Password: " + maskedPass + (activeInputField == 1 ? "_" : ""), 1, 280, true);
                drawOption("[ LOGIN ]", 2, 360); if (currentAppMode == MENU_LOGIN) drawOption("[ Go to Sign Up ]", 3, 420);
                hud.setFillColor(sf::Color::Red); hud.setString(authMessage); hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 500); window.draw(hud);
            }
            // ── SIGN UP ────────────────────────────────────────────────
            else if (currentAppMode == MENU_SIGNUP) {
                hud.setFillColor(sf::Color(100, 200, 255)); hud.setString("REGISTER ACCOUNT"); hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 100); window.draw(hud);
                hud.setCharacterSize(20);
                drawOption("Username: " + inputUser + (activeInputField == 0 ? "_" : ""), 0, 220, true);
                string maskedPass(inputPass.length(), '*'); drawOption("Password: " + maskedPass + (activeInputField == 1 ? "_" : ""), 1, 280, true);
                string maskedConfirm(inputPassConfirm.length(), '*'); drawOption("Confirm Password: " + maskedConfirm + (activeInputField == 2 ? "_" : ""), 2, 340, true);
                drawOption("[ REGISTER ]", 3, 420);
                hud.setFillColor(sf::Color::Red); hud.setString(authMessage); hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 500); window.draw(hud);
            }
            // ── MODE SELECT ────────────────────────────────────────────
            else if (currentAppMode == MENU_MODE_SELECT) {
                hud.setFillColor(sf::Color(100, 200, 255)); hud.setString("SELECT MODE"); hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 150); window.draw(hud);
                hud.setCharacterSize(24); drawOption("1 Player", 0, 280); drawOption("2 Players (Local Co-Op)", 1, 340);
            }
            // ── LEADERBOARD ────────────────────────────────────────────
            else if (currentAppMode == MENU_LEADERBOARD) {
                // Title banner
                sf::RectangleShape hdrBg(sf::Vector2f(360, 52));
                hdrBg.setFillColor(sf::Color(20, 50, 120, 220));
                hdrBg.setOutlineColor(sf::Color(80, 160, 255));
                hdrBg.setOutlineThickness(2.f);
                hdrBg.setPosition(220, 15);
                window.draw(hdrBg);

                hud.setCharacterSize(28); hud.setFillColor(sf::Color(255, 215, 60));
                hud.setString("LEADERBOARD  TOP 10");
                hud.setPosition(400 - hud.getLocalBounds().width / 2.f, 22);
                window.draw(hud);

                if (lbCount == 0) {
                    hud.setCharacterSize(18); hud.setFillColor(sf::Color(160, 160, 200));
                    hud.setString("No scores yet. Save a game to appear here!");
                    hud.setPosition(400 - hud.getLocalBounds().width / 2.f, 300);
                    window.draw(hud);
                }

                for (int i = 0; i < lbCount; i++) {
                    float rowY = 80.f + i * 46.f;
                    bool isTop3 = (i < 3);

                    // Row background
                    sf::RectangleShape row(sf::Vector2f(500, 38));
                    row.setPosition(150, rowY);
                    sf::Color rowCol = (i == 0) ? sf::Color(180, 140,  0, 90)
                                     : (i == 1) ? sf::Color(140, 140, 140, 60)
                                     : (i == 2) ? sf::Color(140,  80,  30, 60)
                                     :             sf::Color( 30,  40,  80, 60);
                    row.setFillColor(rowCol);
                    row.setOutlineColor(sf::Color(60, 80, 160, 120));
                    row.setOutlineThickness(1.f);
                    window.draw(row);

                    // Rank medal / number badge
                    sf::CircleShape medal(15);
                    medal.setOrigin(15, 15);
                    medal.setPosition(178, rowY + 19);
                    medal.setFillColor(i == 0 ? sf::Color(220, 180,   0)
                                     : i == 1 ? sf::Color(160, 160, 160)
                                     : i == 2 ? sf::Color(160, 100,  40)
                                     :           sf::Color( 40,  60, 120));
                    medal.setOutlineColor(sf::Color(255, 255, 255, 80));
                    medal.setOutlineThickness(1.5f);
                    window.draw(medal);

                    hud.setCharacterSize(13);
                    hud.setFillColor(sf::Color::White);
                    hud.setString(to_string(i + 1));
                    sf::FloatRect nb = hud.getLocalBounds();
                    hud.setPosition(178 - nb.width / 2.f, rowY + 10);
                    window.draw(hud);

                    // Username
                    hud.setCharacterSize(isTop3 ? 18 : 16);
                    hud.setFillColor(i == 0 ? sf::Color(255, 230,  80)
                                   : i == 1 ? sf::Color(220, 220, 220)
                                   : i == 2 ? sf::Color(210, 140,  80)
                                   :           sf::Color(180, 190, 220));
                    hud.setString(lbNames[i]);
                    hud.setPosition(210, rowY + (isTop3 ? 8 : 10));
                    window.draw(hud);

                    // Score (right-aligned inside row)
                    hud.setCharacterSize(isTop3 ? 18 : 16);
                    hud.setFillColor(sf::Color(255, 215, 60));
                    hud.setString(to_string(lbScores[i]));
                    sf::FloatRect sb = hud.getLocalBounds();
                    hud.setPosition(638 - sb.width, rowY + (isTop3 ? 8 : 10));
                    window.draw(hud);

                    // Animated coin icon next to score
                    sf::Sprite cs(cornerAnimTextures[cornerAnimFrame]);
                    sf::Vector2u sz = cornerAnimTextures[cornerAnimFrame].getSize();
                    if (sz.x > 0 && sz.y > 0) cs.setScale(18.f / sz.x, 18.f / sz.y);
                    cs.setPosition(641, rowY + 8);
                    window.draw(cs);
                }

                // Footer hint
                hud.setCharacterSize(14); hud.setFillColor(sf::Color(100, 120, 180));
                hud.setString("Press Esc to go back");
                hud.setPosition(400 - hud.getLocalBounds().width / 2.f, 562);
                window.draw(hud);
            }
            // ── DEV PASSWORD SCREEN ────────────────────────────────────
            else if (currentAppMode == MENU_DEV_PASSWORD) {
                sf::RectangleShape banner(sf::Vector2f(320, 52));
                banner.setFillColor(sf::Color(120, 10, 10, 230));
                banner.setOutlineColor(sf::Color(255, 60, 60));
                banner.setOutlineThickness(2.f);
                banner.setPosition(240, 110);
                window.draw(banner);

                hud.setCharacterSize(30); hud.setFillColor(sf::Color(255, 80, 80));
                hud.setString("DEV ACCESS");
                hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 118); window.draw(hud);

                hud.setCharacterSize(18); hud.setFillColor(sf::Color(200, 200, 200));
                hud.setString("Enter Developer Password:");
                hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 205); window.draw(hud);

                sf::RectangleShape inputBox(sf::Vector2f(300, 38));
                inputBox.setFillColor(sf::Color(30, 30, 60));
                inputBox.setOutlineColor(sf::Color(200, 80, 80));
                inputBox.setOutlineThickness(2.f);
                inputBox.setPosition(250, 240);
                window.draw(inputBox);

                string masked(devPasswordInput.length(), '*');
                hud.setCharacterSize(22); hud.setFillColor(sf::Color(255, 215, 60));
                hud.setString(masked + "_");
                hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 246); window.draw(hud);

                sf::RectangleShape confirmBtn(sf::Vector2f(200, 36));
                confirmBtn.setFillColor(sf::Color(160, 30, 30));
                confirmBtn.setOutlineColor(sf::Color(255, 100, 100));
                confirmBtn.setOutlineThickness(2.f);
                confirmBtn.setPosition(300, 310);
                window.draw(confirmBtn);

                hud.setCharacterSize(18); hud.setFillColor(sf::Color(255, 220, 220));
                hud.setString("[ Press Enter ]");
                hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 317); window.draw(hud);

                if (!authMessage.empty()) {
                    hud.setCharacterSize(16); hud.setFillColor(sf::Color(255, 80, 80));
                    hud.setString(authMessage);
                    hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 370); window.draw(hud);
                }

                hud.setCharacterSize(13); hud.setFillColor(sf::Color(100, 100, 140));
                hud.setString("Esc to go back");
                hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 430); window.draw(hud);
            }
            // ── LEVEL SELECT SCREEN ────────────────────────────────────
            else if (currentAppMode == MENU_LEVEL_SELECT) {
                sf::RectangleShape hdrBg(sf::Vector2f(340, 46));
                hdrBg.setFillColor(sf::Color(20, 50, 120, 220));
                hdrBg.setOutlineColor(sf::Color(80, 160, 255));
                hdrBg.setOutlineThickness(2.f);
                hdrBg.setPosition(230, 30);
                window.draw(hdrBg);

                hud.setCharacterSize(26); hud.setFillColor(sf::Color(100, 200, 255));
                hud.setString("DEV — SELECT LEVEL");
                hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 36); window.draw(hud);

                const string levelNames[10] = {
                    "Level 1  — Tutorial",
                    "Level 2  — Duo Types",
                    "Level 3  — Wind Intro",
                    "Level 4  — Full Mix",
                    "Level 5  — BOSS FIGHT",
                    "Level 6  — Dark World",
                    "Level 7  — Chaos",
                    "Level 8  — Ladder",
                    "Level 9  — Gauntlet",
                    "Level 10 — FINAL BOSS"
                };

                for (int i = 0; i < 10; i++) {
                    float yPos = 95.0f + i * 46.0f;
                    bool sel = (i == menuSelection);

                    if (sel) {
                        sf::RectangleShape bar(sf::Vector2f(380, 38));
                        bar.setFillColor(sf::Color(50, 100, 200, 120));
                        bar.setOutlineColor(sf::Color(80, 180, 255));
                        bar.setOutlineThickness(1.5f);
                        bar.setPosition(210, yPos - 2);
                        window.draw(bar);
                    }

                    sf::CircleShape badge(16);
                    badge.setFillColor(sel ? sf::Color(60, 120, 220) : sf::Color(30, 50, 100));
                    badge.setOutlineColor(sel ? sf::Color(150, 220, 255) : sf::Color(60, 80, 140));
                    badge.setOutlineThickness(1.5f);
                    badge.setOrigin(16, 16);
                    badge.setPosition(238, yPos + 17);
                    window.draw(badge);

                    hud.setCharacterSize(12);
                    hud.setFillColor(sel ? sf::Color::White : sf::Color(160, 180, 220));
                    hud.setString(to_string(i + 1));
                    sf::FloatRect nb = hud.getLocalBounds();
                    hud.setPosition(238 - nb.width / 2.0f, yPos + 8); window.draw(hud);

                    hud.setCharacterSize(sel ? 19 : 17);
                    hud.setFillColor(sel ? sf::Color(255, 255, 255) : sf::Color(160, 180, 210));
                    if ((i == 4 || i == 9) && sel)  hud.setFillColor(sf::Color(255, 120, 120));
                    else if (i == 4 || i == 9)       hud.setFillColor(sf::Color(180, 80,  80));
                    hud.setString(levelNames[i]);
                    hud.setPosition(265, yPos + (sel ? 5 : 7)); window.draw(hud);

                    if (sel) {
                        hud.setCharacterSize(18); hud.setFillColor(sf::Color(80, 200, 255));
                        hud.setString(">");
                        hud.setPosition(220, yPos + 5); window.draw(hud);
                    }
                }

                hud.setCharacterSize(13); hud.setFillColor(sf::Color(100, 120, 180));
                hud.setString("Up/Down: select    Enter: launch    Esc: back");
                hud.setPosition(400 - hud.getLocalBounds().width / 2.0f, 558); window.draw(hud);
            }

            window.display();
            continue;
        }

        // ---------------------------------------------------------------
        //  PLAYING_GAME DRAWING
        // ---------------------------------------------------------------
        window.draw(background);
        for (auto& p : platforms) window.draw(p.shape);

        for (int i = 0; i < MAX_PROJECTILES; i++) {
    if (snowballs[i].active) {
        snowballs[i].shape.move(snowballs[i].velocity * ds);
if (snowballs[i].isSuperBall && isSuperSaiyan && !isSuperSaiyanBlue && !isSuperSaiyanBlue2) {
    sf::Sprite sbSprite(superBallTex);
    sf::Vector2u bsz = superBallTex.getSize();
    if (bsz.x > 0 && bsz.y > 0) {
        sbSprite.setOrigin(bsz.x / 2.0f, bsz.y / 2.0f);
        sbSprite.setPosition(snowballs[i].shape.getPosition());
        float bW = 100.0f, bH = 65.0f;
        sbSprite.setScale(snowballs[i].velocity.x > 0 ? bW/bsz.x : -bW/bsz.x, bH/bsz.y);
        window.draw(sbSprite);
    }
}
else if (isGoku && isSuperSaiyanBlue2) {
    sf::Sprite gBlastSprite(gsb2BlastTex);
    sf::Vector2u bsz = gsb2BlastTex.getSize();
    if (bsz.x > 0 && bsz.y > 0) {
        gBlastSprite.setOrigin(bsz.x / 2.0f, bsz.y / 2.0f);
        gBlastSprite.setPosition(snowballs[i].shape.getPosition());
        float bW = 140.0f, bH = 90.0f;
        gBlastSprite.setScale(snowballs[i].velocity.x > 0 ? bW/bsz.x : -bW/bsz.x, bH/bsz.y);
        window.draw(gBlastSprite);
    }
}
else if (isGoku && isSuperSaiyanBlue) {
    sf::Sprite gBlastSprite(gsbBlastTex);
    sf::Vector2u bsz = gsbBlastTex.getSize();
    if (bsz.x > 0 && bsz.y > 0) {
        gBlastSprite.setOrigin(bsz.x / 2.0f, bsz.y / 2.0f);
        gBlastSprite.setPosition(snowballs[i].shape.getPosition());
        float bW = 120.0f, bH = 80.0f;
        gBlastSprite.setScale(snowballs[i].velocity.x > 0 ? bW/bsz.x : -bW/bsz.x, bH/bsz.y);
        window.draw(gBlastSprite);
    }
}
else if (isGoku && !isSuperSaiyan) {
    sf::Sprite gBlastSprite(gokuBlastTex);
    sf::Vector2u bsz = gokuBlastTex.getSize();
    if (bsz.x > 0 && bsz.y > 0) {
        gBlastSprite.setOrigin(bsz.x / 2.0f, bsz.y / 2.0f);
        gBlastSprite.setPosition(snowballs[i].shape.getPosition());
        float bW = 80.0f, bH = 50.0f;
        gBlastSprite.setScale(snowballs[i].velocity.x > 0 ? bW/bsz.x : -bW/bsz.x, bH/bsz.y);
        window.draw(gBlastSprite);
    }
}
        else {
            window.draw(snowballs[i].shape);
        }
                if (snowballs[i].shape.getPosition().x < 0 || snowballs[i].shape.getPosition().x > 800) snowballs[i].active = false;
            }
            if (isMultiplayer && snowballs2[i].active) {
                snowballs2[i].shape.move(snowballs2[i].velocity * ds);
                window.draw(snowballs2[i].shape);
                if (snowballs2[i].shape.getPosition().x < 0 || snowballs2[i].shape.getPosition().x > 800) snowballs2[i].active = false;
            }
        }

        if (currentState >= LEVEL_3) { for (int i = 0; i < MAX_E3_PROJECTILES; i++) if (e3Projectiles[i].active) window.draw(e3Projectiles[i].shape); }

        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (!enemies[i].active) continue;
            if (enemies[i].state == EnemyState::DYING) { enemies[i].shape.setScale(1.0f, 1.0f); enemies[i].shape.setFillColor(sf::Color::White); }
            else { int hitsTaken = 7 - enemies[i].health; int alpha = 255 - (hitsTaken * 20); enemies[i].shape.setFillColor(sf::Color(255, 255, 255, (alpha < 100 ? 100 : alpha))); }
            window.draw(enemies[i].shape);
            if (enemies[i].state == EnemyState::ALIVE && enemies[i].health < 7) {
                int idx = 6 - enemies[i].health;
                if (idx >= 0 && idx < MAX_HIT_TEXTURES) {
                    sf::Sprite hitS(hitTextures[idx]); hitS.setScale(0.35f, 0.35f); hitS.setOrigin(hitS.getLocalBounds().width / 2, hitS.getLocalBounds().height / 2);
                    hitS.setPosition(enemies[i].shape.getPosition().x, enemies[i].shape.getPosition().y + 35); window.draw(hitS);
                }
            }
        }

        if (currentState == LEVEL_5) {
            if (boss.active) window.draw(boss.shape);
            if (bossP2.active) window.draw(bossP2.shape);
            for (int i = 0; i < MAX_BOSS_PROJECTILES; i++) {
                if (!bossProjectiles[i].active) continue;
                bossProjectiles[i].shape.setFillColor(sf::Color::White); window.draw(bossProjectiles[i].shape);
                sf::Vector2f mp = bossProjectiles[i].shape.getPosition(); float barW = 50.0f, barH = 7.0f; float barX = mp.x - barW / 2.0f, barY = mp.y - 22.0f;
                sf::RectangleShape hpBg(sf::Vector2f(barW, barH)); hpBg.setPosition(barX, barY); hpBg.setFillColor(sf::Color(100, 0, 0, 210)); window.draw(hpBg);
                float hpFrac = (float)bossProjectiles[i].health / 5.0f; sf::RectangleShape hpFill(sf::Vector2f(barW * hpFrac, barH)); hpFill.setPosition(barX, barY);
                sf::Color barCol; if (hpFrac > 0.6f) barCol = sf::Color(50, 220, 80); else if (hpFrac > 0.3f) barCol = sf::Color(240, 200, 0); else barCol = sf::Color(255, 60, 60);
                hpFill.setFillColor(barCol); window.draw(hpFill);
                sf::RectangleShape hpBorder(sf::Vector2f(barW, barH)); hpBorder.setPosition(barX, barY); hpBorder.setFillColor(sf::Color::Transparent); hpBorder.setOutlineColor(sf::Color(255, 255, 255, 180)); hpBorder.setOutlineThickness(1.0f); window.draw(hpBorder);
            }
            if (boss.active) {
                float hpPct = (float)boss.health / 100.0f; if (hpPct < 0) hpPct = 0;
                sf::RectangleShape bg(sf::Vector2f(300, 15)); bg.setFillColor(sf::Color(50, 50, 50)); bg.setPosition(250, HUD_HEIGHT + 5);
                sf::RectangleShape hp(sf::Vector2f(300 * hpPct, 15)); hp.setFillColor(sf::Color(255, 140, 0)); hp.setPosition(250, HUD_HEIGHT + 5);
                sf::RectangleShape border(sf::Vector2f(300, 15)); border.setFillColor(sf::Color::Transparent); border.setOutlineColor(sf::Color(255, 200, 80)); border.setOutlineThickness(1.5f); border.setPosition(250, HUD_HEIGHT + 5);
                window.draw(bg); window.draw(hp); window.draw(border);
                hud.setCharacterSize(10); hud.setFillColor(sf::Color(255, 200, 80)); hud.setString("BOSS HP"); hud.setPosition(252, HUD_HEIGHT + 6); window.draw(hud);
            }
        }

        if (currentState == LEVEL_10) {
            if (l10Boss.active) { window.draw(l10Boss.floorSprite); window.draw(l10Boss.shape); }
            for (int i = 0; i < MAX_L10_MINIONS; i++) {
                if (!l10Minions[i].active) continue; window.draw(l10Minions[i].shape);
                if (l10Minions[i].state == MinionState::WALK && !l10Minions[i].isStunned) {
                    sf::FloatRect mb = l10Minions[i].shape.getGlobalBounds(); float bw = 40, bh = 5, bx = mb.left + mb.width / 2 - bw / 2, by = mb.top - 10;
                    sf::RectangleShape bg(sf::Vector2f(bw, bh)); bg.setFillColor(sf::Color(60, 60, 60)); bg.setPosition(bx, by); window.draw(bg);
                    float pct = (float)l10Minions[i].health / (float)L10_MINION_MAX_HEALTH;
                    sf::RectangleShape hp(sf::Vector2f(bw * pct, bh)); hp.setFillColor(pct > 0.5f ? sf::Color::Green : pct > 0.25f ? sf::Color::Yellow : sf::Color::Red); hp.setPosition(bx, by); window.draw(hp);
                }
            }
            for (int i = 0; i < MAX_L10_BOSS_PROJ; i++) if (l10BossProjs[i].active) window.draw(l10BossProjs[i].sprite);
            for (int i = 0; i < MAX_L10_BOSS_BOMBS; i++) if (l10Bombs[i].active) window.draw(l10Bombs[i].sprite);
            if (l10Boss.active) {
                float hpPct = (float)l10Boss.health / (float)l10Boss.maxHealth; if (hpPct < 0) hpPct = 0;
                sf::RectangleShape bg(sf::Vector2f(300, 15)); bg.setFillColor(sf::Color(50, 50, 50)); bg.setPosition(250, HUD_HEIGHT + 5);
                sf::RectangleShape hp(sf::Vector2f(300 * hpPct, 15)); hp.setFillColor(sf::Color::Red); hp.setPosition(250, HUD_HEIGHT + 5);
                window.draw(bg); window.draw(hp);
            }
        }

        if (gameItem.active) window.draw(gameItem.shape);
        // ★ Draw rain items
        if (isItemRainPhase)
            for (int i = 0; i < MAX_RAIN_ITEMS; i++)
                if (rainItems[i].active) window.draw(rainItems[i].shape);
      if (lives1 > 0) {
    if (isGoku) {
        const sf::Texture* curTex = player.getTexture();
        if (curTex) {
            sf::Sprite gokuSprite(*curTex);
            sf::Vector2u sz = curTex->getSize();
            if (sz.x > 0 && sz.y > 0) {
            float targetW = isSuperSaiyanBlue2 ? 100.0f : isSuperSaiyanBlue ? 85.0f : (isSuperSaiyan && !isSuperSaiyanBlue && !isSuperSaiyanBlue2) ? 75.0f : 60.0f;
float targetH = isSuperSaiyanBlue2 ? 130.0f : isSuperSaiyanBlue ? 110.0f : (isSuperSaiyan && !isSuperSaiyanBlue && !isSuperSaiyanBlue2) ? 100.0f : 80.0f;

                float scaleX = targetW / sz.x;
                float scaleY = targetH / sz.y;

                // Always use pDir for direction, never rely on player.getScale()
                if (pDir < 0) scaleX = -scaleX;

                // Anchor to bottom of player feet, not top
                gokuSprite.setOrigin(sz.x / 2.0f, sz.y);
                gokuSprite.setPosition(
                    player.getPosition().x,
                    player.getPosition().y + 70.0f  // 70 = player height
                );
                gokuSprite.setScale(scaleX, scaleY);
                gokuSprite.setColor(player.getFillColor());
                window.draw(gokuSprite);
            }
        }
    } else {
        window.draw(player);
    }
}

        if (isMultiplayer && lives2 > 0) window.draw(player2);



        // ==============================================================
        //  DEBUG: HIT-BOX DRAWING
        // ==============================================================
        if (showHitboxes && currentAppMode == PLAYING_GAME) {
            // Helper lambda to easily draw a colored box over any FloatRect
            auto drawBox = [&](const sf::FloatRect& bounds, sf::Color color) {
                sf::RectangleShape box;
                box.setSize(sf::Vector2f(bounds.width, bounds.height));
                box.setPosition(bounds.left, bounds.top);
                box.setFillColor(sf::Color::Transparent); // Invisible center
                box.setOutlineColor(color);
                box.setOutlineThickness(1.5f);
                window.draw(box);
            };

            // 1. Platforms (Blue)
            for (int i = 0; i < MAX_PLATFORMS; i++) {
                if (platforms[i].shape.getSize().x > 0) { // Only draw active platforms
                    drawBox(platforms[i].shape.getGlobalBounds(), sf::Color::Blue);
                }
            }

            // 2. Players (Green)
            if (lives1 > 0) drawBox(player.getGlobalBounds(), sf::Color::Green);
            if (isMultiplayer && lives2 > 0) drawBox(player2.getGlobalBounds(), sf::Color::Green);

            // 3. Projectiles (Yellow)
            for (int i = 0; i < MAX_PROJECTILES; i++) {
                if (snowballs[i].active) drawBox(snowballs[i].shape.getGlobalBounds(), sf::Color::Yellow);
                if (snowballs2[i].active) drawBox(snowballs2[i].shape.getGlobalBounds(), sf::Color::Yellow);
            }
            if (currentState >= LEVEL_3) {
                for (int i = 0; i < MAX_E3_PROJECTILES; i++)
                    if (e3Projectiles[i].active) drawBox(e3Projectiles[i].shape.getGlobalBounds(), sf::Color::Yellow);
            }

            // 4. Enemies & Bosses (Red)
            for (int i = 0; i < MAX_ENEMIES; i++) {
                if (enemies[i].active && enemies[i].state != EnemyState::DYING)
                    drawBox(enemies[i].shape.getGlobalBounds(), sf::Color::Red);
            }
            if (currentState == LEVEL_5 && !isStageCleared) {
                if (boss.active) drawBox(boss.shape.getGlobalBounds(), sf::Color::Red);
                if (bossP2.active) drawBox(bossP2.shape.getGlobalBounds(), sf::Color::Red);
                for (int i = 0; i < MAX_BOSS_PROJECTILES; i++)
                    if (bossProjectiles[i].active) drawBox(bossProjectiles[i].shape.getGlobalBounds(), sf::Color::Red);
            }
            if (currentState == LEVEL_10 && !isStageCleared) {
                if (l10Boss.active) drawBox(l10Boss.shape.getGlobalBounds(), sf::Color::Red);
                for (int i = 0; i < MAX_L10_MINIONS; i++)
                    if (l10Minions[i].active) drawBox(l10Minions[i].shape.getGlobalBounds(), sf::Color::Red);
                for (int i = 0; i < MAX_L10_BOSS_PROJ; i++)
                    if (l10BossProjs[i].active) drawBox(l10BossProjs[i].sprite.getGlobalBounds(), sf::Color::Red);
                for (int i = 0; i < MAX_L10_BOSS_BOMBS; i++)
                    if (l10Bombs[i].active) drawBox(l10Bombs[i].sprite.getGlobalBounds(), sf::Color::Red);
            }

            // 5. Items (Magenta)
            for (int i = 0; i < MAX_ITEMS; i++) {
                // 5. Items (Magenta)
if (gameItem.active) drawBox(gameItem.shape.getGlobalBounds(), sf::Color::Magenta);
            }
        }


        // ==============================================================
        //  HUD BAR
        // ==============================================================
        sf::RectangleShape hudBar(sf::Vector2f(800, HUD_HEIGHT));
        hudBar.setFillColor(sf::Color(8, 12, 35, 230)); hudBar.setPosition(0, 0); window.draw(hudBar);
        sf::RectangleShape hudLine(sf::Vector2f(800, 2));
        hudLine.setFillColor(sf::Color(80, 160, 255, 180)); hudLine.setPosition(0, HUD_HEIGHT - 2); window.draw(hudLine);

        {
            string lvlStr;
            switch (currentState) {
                case LEVEL_1: lvlStr="1"; break; case LEVEL_2: lvlStr="2"; break; case LEVEL_3: lvlStr="3"; break;
                case LEVEL_4: lvlStr="4"; break; case LEVEL_5: lvlStr="BOSS"; break; case LEVEL_6: lvlStr="6"; break;
                case LEVEL_7: lvlStr="7"; break; case LEVEL_8: lvlStr="8"; break; case LEVEL_9: lvlStr="9"; break;
                case LEVEL_10: lvlStr="FINAL"; break;
            }
            sf::CircleShape badge(22); badge.setFillColor(sf::Color(30, 50, 130)); badge.setOutlineColor(sf::Color(80, 160, 255));
            badge.setOutlineThickness(2.0f); badge.setOrigin(22, 22); badge.setPosition(400, HUD_HEIGHT / 2.0f); window.draw(badge);
            hud.setCharacterSize(lvlStr.size() > 1 ? 10 : 16); hud.setFillColor(sf::Color(180, 220, 255)); hud.setString(lvlStr);
            sf::FloatRect lb = hud.getLocalBounds(); hud.setPosition(400 - lb.width / 2.0f, HUD_HEIGHT / 2.0f - lb.height / 2.0f - 2.0f); window.draw(hud);
            hud.setCharacterSize(8); hud.setFillColor(sf::Color(100, 140, 200)); hud.setString("LVL");
            lb = hud.getLocalBounds(); hud.setPosition(400 - lb.width / 2.0f, HUD_HEIGHT / 2.0f + 8.0f); window.draw(hud);
        }

        {
            sf::RectangleShape div(sf::Vector2f(1, HUD_HEIGHT - 8)); div.setFillColor(sf::Color(60, 100, 200, 120));
            div.setPosition(375, 4); window.draw(div); div.setPosition(424, 4); window.draw(div);
        }

        auto drawHeart = [&](float cx, float cy, float r, bool filled) {
            sf::Color col = filled ? sf::Color(255, 60, 90) : sf::Color(80, 50, 60);
            sf::CircleShape lobe(r); lobe.setFillColor(col); lobe.setOrigin(r, r);
            lobe.setPosition(cx - r * 0.55f, cy - r * 0.2f); window.draw(lobe);
            lobe.setPosition(cx + r * 0.55f, cy - r * 0.2f); window.draw(lobe);
            sf::ConvexShape tri(3); tri.setFillColor(col);
            tri.setPoint(0, {cx - r * 1.4f, cy + r * 0.3f}); tri.setPoint(1, {cx + r * 1.4f, cy + r * 0.3f}); tri.setPoint(2, {cx, cy + r * 1.7f});
            window.draw(tri);
        };

        auto drawCoinIcon = [&](float x, float y) {
            sf::Sprite cs(cornerAnimTextures[cornerAnimFrame]);
            sf::Vector2u sz = cornerAnimTextures[cornerAnimFrame].getSize();
            if (sz.x > 0 && sz.y > 0) cs.setScale(18.0f / sz.x, 18.0f / sz.y);
            cs.setPosition(x, y); window.draw(cs);
        };

        // P1 HUD
        {
            hud.setCharacterSize(13); hud.setFillColor(sf::Color(100, 200, 255));
            string p1name = "P1: " + (player1Data.username.empty() ? "DevMode" : player1Data.username);
            hud.setString(p1name); hud.setPosition(8, 4); window.draw(hud);
            if (isInvincible) { hud.setCharacterSize(10); hud.setFillColor(sf::Color(100, 255, 200)); hud.setString("[SHIELD]"); hud.setPosition(8 + hud.getLocalBounds().width + 6, 5); window.draw(hud); }
            else if (speedMultiplier > 1.0f) { hud.setCharacterSize(10); hud.setFillColor(sf::Color(255, 220, 60)); hud.setString("[SPEED]"); sf::FloatRect nb = hud.getLocalBounds(); hud.setPosition(8 + nb.width + 6, 5); window.draw(hud); }
            drawCoinIcon(8, HUD_HEIGHT - 22);
            hud.setCharacterSize(13); hud.setFillColor(sf::Color(255, 215, 60)); hud.setString(to_string(score1)); hud.setPosition(30, HUD_HEIGHT - 21); window.draw(hud);
            float heartStartX = 120.0f; const int MAX_DISPLAY_LIVES = 5;
            for (int h = 0; h < MAX_DISPLAY_LIVES; h++) drawHeart(heartStartX + h * 22.0f, HUD_HEIGHT / 2.0f + 2.0f, 6.0f, h < lives1);
        }

        // P2 HUD
        if (isMultiplayer) {
            hud.setCharacterSize(13); hud.setFillColor(sf::Color(255, 160, 80));
            string p2name = (player2Data.username.empty() ? "Player2" : player2Data.username) + " :P2";
            hud.setString(p2name); sf::FloatRect p2nb = hud.getLocalBounds(); hud.setPosition(792 - p2nb.width, 4); window.draw(hud);
            if (isInvincible2) { hud.setCharacterSize(10); hud.setFillColor(sf::Color(100, 255, 200)); hud.setString("[SHIELD]"); sf::FloatRect nb2 = hud.getLocalBounds(); hud.setPosition(792 - p2nb.width - nb2.width - 6, 5); window.draw(hud); }
            else if (speedMultiplier2 > 1.0f) { hud.setCharacterSize(10); hud.setFillColor(sf::Color(255, 220, 60)); hud.setString("[SPEED]"); sf::FloatRect nb2 = hud.getLocalBounds(); hud.setPosition(792 - p2nb.width - nb2.width - 6, 5); window.draw(hud); }
            hud.setCharacterSize(9); hud.setFillColor(sf::Color(120, 120, 160)); hud.setString("[0]=P2 Pause");
            sf::FloatRect ph2 = hud.getLocalBounds(); hud.setPosition(792 - ph2.width, HUD_HEIGHT - 13); window.draw(hud);
            hud.setCharacterSize(13); hud.setFillColor(sf::Color(255, 215, 60)); hud.setString(to_string(score2));
            sf::FloatRect sc2b = hud.getLocalBounds(); hud.setPosition(774 - sc2b.width, HUD_HEIGHT - 21); window.draw(hud);
            drawCoinIcon(774, HUD_HEIGHT - 22);
            float heartEndX = 660.0f; const int MAX_DISPLAY_LIVES = 5;
            for (int h = 0; h < MAX_DISPLAY_LIVES; h++) drawHeart(heartEndX - h * 22.0f, HUD_HEIGHT / 2.0f + 2.0f, 6.0f, h < lives2);
        } else {
            hud.setCharacterSize(10); hud.setFillColor(sf::Color(60, 80, 140)); hud.setString("ESC = pause");
            sf::FloatRect hb = hud.getLocalBounds(); hud.setPosition(792 - hb.width, HUD_HEIGHT / 2.0f - 5.0f); window.draw(hud);
        }



        // ★ Item rain countdown banner
        if (isItemRainPhase) {
            sf::RectangleShape rainBanner(sf::Vector2f(340, 36));
            rainBanner.setFillColor(sf::Color(20, 60, 10, 210));
            rainBanner.setOutlineColor(sf::Color(100, 255, 80));
            rainBanner.setOutlineThickness(2.0f);
            rainBanner.setPosition(230, 70);
            window.draw(rainBanner);
            hud.setCharacterSize(15);
            hud.setFillColor(sf::Color(180, 255, 140));
            hud.setString("Collect items!  " + to_string((int)ceil(itemRainTimer)) + "s remaining  [press 0 to use skill next level]");
            sf::FloatRect rb = hud.getLocalBounds();
            hud.setPosition(400 - rb.width / 2.0f, 79);
            window.draw(hud);
        }

        // ★ P1 carried skill badge (shown below HUD bar)
        if (p1CarriedSkill.readyToActivate || p1CarriedSkill.active) {
            string sn;
            switch (p1CarriedSkill.type) {
                case SkillType::SPEED:     sn = "SPEED";      break;
                case SkillType::SHIELD:    sn = "SHIELD";     break;
                case SkillType::EXTRALIFE: sn = "EXTRA LIFE"; break;
                case SkillType::MEGASCORE: sn = "MEGA SCORE"; break;
                default: sn = "?";
            }
            sf::RectangleShape badge(sf::Vector2f(140, 20));
            badge.setFillColor(p1CarriedSkill.active ? sf::Color(30, 130, 30, 210) : sf::Color(40, 40, 150, 210));
            badge.setOutlineColor(sf::Color(120, 255, 120)); badge.setOutlineThickness(1.5f);
            badge.setPosition(8, HUD_HEIGHT + 3); window.draw(badge);
            hud.setCharacterSize(11); hud.setFillColor(sf::Color(210, 255, 210));
            hud.setString(p1CarriedSkill.active
                ? "[" + sn + " " + to_string((int)ceil(p1CarriedSkill.activeTimer)) + "s]"
                : "[0] USE: " + sn);
            hud.setPosition(12, HUD_HEIGHT + 5); window.draw(hud);
        }

        // ★ P2 carried skill badge
        if (isMultiplayer && (p2CarriedSkill.readyToActivate || p2CarriedSkill.active)) {
            string sn2;
            switch (p2CarriedSkill.type) {
                case SkillType::SPEED:     sn2 = "SPEED";      break;
                case SkillType::SHIELD:    sn2 = "SHIELD";     break;
                case SkillType::EXTRALIFE: sn2 = "EXTRA LIFE"; break;
                case SkillType::MEGASCORE: sn2 = "MEGA SCORE"; break;
                default: sn2 = "?";
            }
            sf::RectangleShape badge2(sf::Vector2f(140, 20));
            badge2.setFillColor(p2CarriedSkill.active ? sf::Color(30, 130, 30, 210) : sf::Color(40, 40, 150, 210));
            badge2.setOutlineColor(sf::Color(120, 255, 120)); badge2.setOutlineThickness(1.5f);
            badge2.setPosition(652, HUD_HEIGHT + 3); window.draw(badge2);
            hud.setCharacterSize(11); hud.setFillColor(sf::Color(210, 255, 210));
            string lbl2 = p2CarriedSkill.active
                ? "[" + sn2 + " " + to_string((int)ceil(p2CarriedSkill.activeTimer)) + "s]"
                : "[0] USE: " + sn2;
            hud.setString(lbl2);
            sf::FloatRect lb2 = hud.getLocalBounds();
            hud.setPosition(790 - lb2.width, HUD_HEIGHT + 5); window.draw(hud);
        }
        // ==============================================================
        //  OVERLAYS
        // ==============================================================
        hud.setCharacterSize(20); hud.setFillColor(sf::Color::White);

        if (gameOver) {
            sf::RectangleShape darken(sf::Vector2f(800, 600)); darken.setFillColor(sf::Color(0, 0, 0, 140)); window.draw(darken);
            hud.setCharacterSize(36); hud.setFillColor(sf::Color(255, 80, 80)); hud.setString("GAME OVER");
            sf::FloatRect gb = hud.getLocalBounds(); hud.setPosition((800 - gb.width) / 2.0f, 240); window.draw(hud);
            hud.setCharacterSize(20); hud.setFillColor(sf::Color::White); hud.setString("Press R to Restart");
            gb = hud.getLocalBounds(); hud.setPosition((800 - gb.width) / 2.0f, 300); window.draw(hud);
        }

        auto drawCountdown = [&](const string& msg, sf::Color col) {
            int secs = (int)ceil(transitionTimer);
            hud.setCharacterSize(60); hud.setFillColor(col); hud.setString(to_string(secs));
            sf::FloatRect tb = hud.getLocalBounds(); hud.setPosition((800 - tb.width) / 2, 260); window.draw(hud);
            hud.setCharacterSize(22); hud.setString(msg);
            tb = hud.getLocalBounds(); hud.setPosition((800 - tb.width) / 2, 340); window.draw(hud);
            hud.setFillColor(sf::Color::White); hud.setCharacterSize(20);
        };

        if (isStageCleared && currentState == LEVEL_1)  drawCountdown("Level 2 starting...",          sf::Color(255, 220,  50));
        if (isStageCleared && currentState == LEVEL_2)  drawCountdown("Level 3 starting...",          sf::Color(100, 220, 255));
        if (isStageCleared && currentState == LEVEL_3)  drawCountdown("Level 4 starting...",          sf::Color(255, 220,  50));
        if (isStageCleared && currentState == LEVEL_4)  drawCountdown("Level 5 - BOSS! Get ready...", sf::Color(255,  80,  80));
        if (isStageCleared && currentState == LEVEL_5)  drawCountdown("Level 6 starting...",          sf::Color(180, 255, 120));
        if (isStageCleared && currentState == LEVEL_6)  drawCountdown("Level 7 starting...",          sf::Color(255, 160, 220));
        if (isStageCleared && currentState == LEVEL_7)  drawCountdown("Level 8 starting...",          sf::Color(120, 200, 255));
        if (isStageCleared && currentState == LEVEL_8)  drawCountdown("Level 9 starting...",          sf::Color(255, 180,  80));
        if (isStageCleared && currentState == LEVEL_9)  drawCountdown("Level 10 - FINAL STAGE!",      sf::Color(255,  80,  80));

        if (isStageCleared && currentState == LEVEL_10) {
            window.draw(clearScreenSprite); window.draw(levelDisplaySprite);
            hud.setCharacterSize(30); hud.setFillColor(sf::Color(255, 215, 0));
            hud.setString("YOU WIN!  Final Score: " + to_string(score1 + score2));
            sf::FloatRect tb = hud.getLocalBounds(); hud.setPosition((800 - tb.width) / 2, 420); window.draw(hud);
            hud.setFillColor(sf::Color::White); hud.setCharacterSize(20);
        }

        // Pause Menu
        if (pauseMenuOpen && !shopOpen) {
            sf::RectangleShape overlay(sf::Vector2f(800, 600)); overlay.setFillColor(sf::Color(0, 0, 0, 160)); window.draw(overlay);
            sf::RectangleShape menuBox(sf::Vector2f(320, 240)); menuBox.setFillColor(sf::Color(15, 15, 45, 245)); menuBox.setOutlineColor(sf::Color(80, 130, 255, 200)); menuBox.setOutlineThickness(2.0f); menuBox.setPosition(240, 180); window.draw(menuBox);
            hud.setCharacterSize(26); hud.setFillColor(sf::Color(255, 215, 60));
            hud.setString(shopForP2 ? "P2 PAUSED" : "PAUSED");
            sf::FloatRect titleBounds = hud.getLocalBounds(); hud.setPosition(400 - titleBounds.width / 2.0f, 192); window.draw(hud);
            sf::RectangleShape divider(sf::Vector2f(280, 1)); divider.setFillColor(sf::Color(80, 130, 255, 120)); divider.setPosition(260, 232); window.draw(divider);
            const string menuOptions[3] = { "Leaderboard", shopForP2 ? "P2 Shop" : "Shop", "Save & Quit" };
            for (int i = 0; i < 3; i++) {
                bool selected = (i == pauseMenuSelection); float optY = 248.0f + i * 52.0f;
                if (selected) {
                    sf::RectangleShape highlight(sf::Vector2f(280, 38)); highlight.setFillColor(sf::Color(60, 90, 200, 110)); highlight.setPosition(260, optY - 4); window.draw(highlight);
                    hud.setCharacterSize(18); hud.setFillColor(sf::Color(80, 160, 255)); hud.setString(">"); hud.setPosition(268, optY + 2); window.draw(hud);
                }
                hud.setCharacterSize(selected ? 22 : 19); hud.setFillColor(selected ? sf::Color(255, 255, 255) : sf::Color(150, 150, 190)); hud.setString(menuOptions[i]);
                sf::FloatRect optBounds = hud.getLocalBounds(); hud.setPosition(400 - optBounds.width / 2.0f, optY + (selected ? 0 : 2)); window.draw(hud);
            }
          hud.setCharacterSize(12); hud.setFillColor(sf::Color(100, 100, 150)); hud.setString("Up/Down: navigate     Enter: select     Esc: resume");
            sf::FloatRect hintBounds = hud.getLocalBounds(); hud.setPosition(400 - hintBounds.width / 2.0f, 414); window.draw(hud);

            // ADD THESE 3 LINES
            hud.setCharacterSize(12); hud.setFillColor(sf::Color(255, 255, 100));
            hud.setString(cheatBuffer); hud.setPosition(10, 570); window.draw(hud);

            hud.setCharacterSize(20); hud.setFillColor(sf::Color::White);
        }

        // Shop
        if (shopOpen) {
              // UPDATE ANIMATIONS
    for (int i = 0; i < SHOP_ITEM_COUNT; i++) {
        shopItemAnimTimer[i] += ds;
        if (shopItemAnimTimer[i] >= 0.15f) {
            shopItemAnimTimer[i] = 0.0f;
            shopItemFrame[i] = (shopItemFrame[i] + 1) % SHOP_ITEM_FRAMES;
        }
    }
            int shopScore = shopForP2 ? score2 : score1;
            sf::RectangleShape shopBg(sf::Vector2f(800, 600)); shopBg.setFillColor(sf::Color(60, 15, 10, 245)); window.draw(shopBg);
            sf::RectangleShape bannerBg(sf::Vector2f(260, 45)); bannerBg.setFillColor(sf::Color(140, 80, 20)); bannerBg.setOutlineColor(sf::Color(200, 140, 50)); bannerBg.setOutlineThickness(2.f); bannerBg.setPosition(270, 18); window.draw(bannerBg);
            hud.setCharacterSize(26); hud.setFillColor(sf::Color(255, 240, 180)); hud.setString(shopForP2 ? "P2 SHOP" : "SHOP");
            sf::FloatRect titleR = hud.getLocalBounds(); hud.setPosition(400 - titleR.width / 2.f, 24); window.draw(hud);
            sf::CircleShape coinBg(18); coinBg.setFillColor(sf::Color(200, 160, 0)); coinBg.setOutlineColor(sf::Color(255, 220, 50)); coinBg.setOutlineThickness(2.f); coinBg.setPosition(714, 16); window.draw(coinBg);
            hud.setCharacterSize(14); hud.setFillColor(sf::Color(60, 30, 0)); hud.setString("$"); hud.setPosition(728, 22); window.draw(hud);
            hud.setCharacterSize(18); hud.setFillColor(sf::Color(255, 240, 100)); hud.setString(to_string(shopScore));
            sf::FloatRect scoreR = hud.getLocalBounds(); hud.setPosition(755 - scoreR.width / 2.f, 22); window.draw(hud);

            const float CARD_W = 160.f, CARD_H = 300.f, CARD_GAP = 20.f;
            float totalW = SHOP_ITEM_COUNT * CARD_W + (SHOP_ITEM_COUNT - 1) * CARD_GAP; float startX = (800.f - totalW) / 2.f; float cardY = 80.f;

            for (int i = 0; i < SHOP_ITEM_COUNT; i++) {
                float cx = startX + i * (CARD_W + CARD_GAP); bool selected = (i == shopSelection); bool canAfford = shopScore >= SHOP_ITEM_PRICES[i];
                sf::RectangleShape card(sf::Vector2f(CARD_W, CARD_H)); card.setPosition(cx, cardY); card.setFillColor(sf::Color(120, 60, 15)); card.setOutlineThickness(selected ? 3.f : 1.5f); card.setOutlineColor(selected ? sf::Color(255, 220, 50) : sf::Color(180, 100, 30)); window.draw(card);
                if (selected) { sf::RectangleShape glow(sf::Vector2f(CARD_W, CARD_H)); glow.setPosition(cx, cardY); glow.setFillColor(sf::Color(255, 200, 50, 30)); window.draw(glow); }
                sf::RectangleShape nameBanner(sf::Vector2f(CARD_W - 10, 28)); nameBanner.setPosition(cx + 5, cardY + 6); nameBanner.setFillColor(sf::Color(180, 80, 20)); nameBanner.setOutlineColor(sf::Color(220, 130, 40)); nameBanner.setOutlineThickness(1.f); window.draw(nameBanner);
                hud.setCharacterSize(13); hud.setFillColor(sf::Color(255, 240, 180)); hud.setString(SHOP_ITEM_NAMES[i]); sf::FloatRect nameR = hud.getLocalBounds(); hud.setPosition(cx + CARD_W / 2.f - nameR.width / 2.f, cardY + 10); window.draw(hud);
                float imgX = cx + 5, imgY = cardY + 42, imgW = CARD_W - 10, imgH = 150;
            sf::Vector2u texSize = shopItemTextures[i][shopItemFrame[i]].getSize();
if (texSize.x > 0 && texSize.y > 0) {
    sf::Sprite itemSprite(shopItemTextures[i][shopItemFrame[i]]);
    itemSprite.setPosition(imgX, imgY);
    itemSprite.setScale(imgW / texSize.x, imgH / texSize.y);
    window.draw(itemSprite);
}
                else { sf::RectangleShape imgBox(sf::Vector2f(imgW, imgH)); imgBox.setPosition(imgX, imgY); imgBox.setFillColor(sf::Color(80, 40, 10)); imgBox.setOutlineColor(sf::Color(140, 80, 20)); imgBox.setOutlineThickness(1.f); window.draw(imgBox); }
                sf::CircleShape priceCoin(8); priceCoin.setFillColor(sf::Color(200, 160, 0)); priceCoin.setPosition(cx + 12, cardY + 202); window.draw(priceCoin);
                hud.setCharacterSize(16); hud.setFillColor(canAfford ? sf::Color(255, 220, 50) : sf::Color(160, 120, 80)); hud.setString(to_string(SHOP_ITEM_PRICES[i]));
                sf::FloatRect priceR = hud.getLocalBounds(); hud.setPosition(cx + CARD_W / 2.f - priceR.width / 2.f + 10.f, cardY + 200); window.draw(hud);
                float btnY = cardY + CARD_H - 50.f; sf::RectangleShape buyBtn(sf::Vector2f(CARD_W - 20, 34)); buyBtn.setPosition(cx + 10, btnY);
                if (selected) { buyBtn.setFillColor(canAfford ? sf::Color(200, 80, 20) : sf::Color(100, 50, 30)); buyBtn.setOutlineColor(sf::Color(255, 160, 50)); }
                else { buyBtn.setFillColor(sf::Color(140, 60, 15)); buyBtn.setOutlineColor(sf::Color(180, 90, 25)); }
                buyBtn.setOutlineThickness(2.f); window.draw(buyBtn);
                hud.setCharacterSize(16); hud.setFillColor(sf::Color(255, 245, 210)); hud.setString("BUY");
                sf::FloatRect buyR = hud.getLocalBounds(); hud.setPosition(cx + CARD_W / 2.f - buyR.width / 2.f, btnY + 7); window.draw(hud);
            }

            sf::ConvexShape arrowL(3); arrowL.setPoint(0,{0,20}); arrowL.setPoint(1,{25,0}); arrowL.setPoint(2,{25,40}); arrowL.setFillColor(sf::Color(200,140,40)); arrowL.setPosition(10,220); window.draw(arrowL);
            sf::ConvexShape arrowR(3); arrowR.setPoint(0,{25,20}); arrowR.setPoint(1,{0,0}); arrowR.setPoint(2,{0,40}); arrowR.setFillColor(sf::Color(200,140,40)); arrowR.setPosition(765,220); window.draw(arrowR);

            if (shopMessageTimer > 0.0f && !shopMessage.empty()) {
                sf::RectangleShape msgBg(sf::Vector2f(600, 38)); msgBg.setFillColor(sf::Color(20, 10, 5, 200)); msgBg.setOutlineColor(sf::Color(180, 120, 30)); msgBg.setOutlineThickness(1.5f); msgBg.setPosition(100, 420); window.draw(msgBg);
                hud.setCharacterSize(18); bool isSuccess = shopMessage.find("Not enough") == string::npos;
                hud.setFillColor(isSuccess ? sf::Color(100, 255, 120) : sf::Color(255, 160, 50)); hud.setString(shopMessage);
                sf::FloatRect msgR = hud.getLocalBounds(); hud.setPosition(400 - msgR.width / 2.f, 428); window.draw(hud);
            }

            hud.setCharacterSize(13); hud.setFillColor(sf::Color(180, 130, 60)); hud.setString("Left/Right: select item    Enter: BUY    Esc: close shop");
            sf::FloatRect hintR = hud.getLocalBounds(); hud.setPosition(400 - hintR.width / 2.f, 475); window.draw(hud);
            hud.setCharacterSize(20); hud.setFillColor(sf::Color::White);
        }

// ── TRANSFORM CUTSCENE DRAWING ─────────────────────────────
        // This draws ON TOP of everything else when active
if (isTransformCutscene) {
            sf::RectangleShape dimmer(sf::Vector2f(800, 600));
            dimmer.setFillColor(sf::Color(0, 0, 0, 160));
            window.draw(dimmer);

            // Use the supplied idle pose in place of unavailable cutscene frames.
            sf::Sprite pose(isSuperSaiyan ? gsIdleTex : gIdleTex);
            auto bounds = pose.getLocalBounds();
            if (bounds.height > 0) {
                pose.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
                pose.setPosition(400.f, 300.f);
                float scale = 280.f / bounds.height;
                pose.setScale(scale, scale);
                window.draw(pose);
            }

            sf::RectangleShape border(sf::Vector2f(800, 600));
            border.setFillColor(sf::Color::Transparent);
            int flashAlpha = (transformCutsceneFrame % 2 == 0) ? 200 : 80;
            border.setOutlineColor(sf::Color(255, 220, 0, flashAlpha));
            border.setOutlineThickness(8.0f);
            window.draw(border);
        }
        // ────────────────────────────────────────────────────────────

        window.display();
    }
    return 0;
}
