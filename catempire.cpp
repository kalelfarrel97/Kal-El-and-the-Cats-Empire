#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

enum class Sex
{
    Male,
    Female
};
enum class Origin
{
    Domestic,
    Stray,
    Feral
};
enum class CoatColor
{
    Orange,
    Calico,
    Black,
    White,
    Tortoiseshell,
    Tabby,
    Gray,
    Bicolor,
    Cream,
    Smoke,
    Tuxedo,
    Lilac,
    Cinnamon,
    Russet,
    SilverTabby,
    Amber,
    Chocolate,
    Blue,
    Fawn,
    Red,
    Lynx,
    Marble,
    Pointed,
    Van
};
enum class Breed
{
    Mixed,
    Persian,
    Siamese,
    MaineCoon,
    Bengal,
    Ragdoll,
    Sphynx,
    British
};
enum class Temperament
{
    Shy,
    Active,
    Affectionate,
    Hunter
};
enum class Behavior
{
    Sleeping,
    Grooming,
    Kneading,
    Scratching,
    PurringComfort,
    PurringDistress,
    PlayingKitten,
    Nursing,
    HeatRestless,
    UsingLitterBox,
    DirtyNeedsBath
};
enum class Season
{
    Spring,
    Summer,
    Autumn,
    Winter
};
enum class Weather
{
    Clear,
    Rain,
    Storm,
    Cloudy
};
enum class Disease
{
    None,
    Flu,
    Parasite,
    FIP,
    Panleukopenia,
    Injury
};

struct CoatGenotype
{
    char x1 = 'o';
    char x2 = 'o';
    bool hasXXY = false;
    bool agouti = true;
    bool diluted = false;
    bool whiteSpotting = false;
    bool dominantWhite = false;
    bool smoke = false;
    CoatColor presetColor = CoatColor::Tabby;
    bool usePreset = false;
};

struct TemperamentProfile
{
    Temperament primary = Temperament::Affectionate;
    Temperament secondary = Temperament::Active;
};

struct Equipment
{
    int litterBoxes = 4;
    int litterCleanliness = 90;
    int scratchingPosts = 2;
    int nestingBoxes = 2;
    int toys = 2;
    int groomingKits = 2;
    bool hasKittenFormula = false;
    int medicineStock = 5;
};

struct BirthEvent
{
    int damId = -1;
    int sireId = -1;
    std::string motherName;
    std::string fatherName;
    CoatGenotype damGeno;
    CoatGenotype sireGeno;
    TemperamentProfile damTemp;
    TemperamentProfile sireTemp;
    bool damWasStressed = false;
    Breed damBreed = Breed::Mixed;
    Breed sireBreed = Breed::Mixed;
};

class Cat;

struct FallenCatRecord
{
    int originalId = 0;
    std::string name;
    Sex sex = Sex::Male;
    Origin origin = Origin::Stray;
    CoatGenotype genotype;
    CoatColor color = CoatColor::Tabby;
    TemperamentProfile temperament;
    int ageWeeks = 52;
    bool neutered = false;
    bool vaccinated = false;
    std::string motherName = "Unknown";
    std::string fatherName = "Unknown";
    std::string causeOfDeath = "";
    std::string diedOnDate = "";
    Breed breed = Breed::Mixed;
};

// ================== GLOBAL ==================
static bool useEnglish = false;
static bool lightTheme = false;

std::string tr(const std::string &id, const std::string &en)
{
    return useEnglish ? en : id;
}

// ================== HELPERS ==================
std::string sexToStr(Sex s) { return s == Sex::Male ? tr("Jantan", "Male") : tr("Betina", "Female"); }
std::string originToStr(Origin o)
{
    switch (o)
    {
    case Origin::Domestic:
        return tr("Milikmu", "Owned");
    case Origin::Stray:
        return "Stray";
    case Origin::Feral:
        return tr("Liar", "Feral");
    }
    return "-";
}
std::string colorToStr(CoatColor c)
{
    switch (c)
    {
    case CoatColor::Orange:
        return "Oren";
    case CoatColor::Calico:
        return "Calico";
    case CoatColor::Black:
        return "Hitam";
    case CoatColor::White:
        return "Putih";
    case CoatColor::Tortoiseshell:
        return "Tortoiseshell";
    case CoatColor::Tabby:
        return "Tabby";
    case CoatColor::Gray:
        return "Abu-abu";
    case CoatColor::Bicolor:
        return "Bicolor";
    case CoatColor::Cream:
        return "Krem";
    case CoatColor::Smoke:
        return "Smoke";
    case CoatColor::Tuxedo:
        return "Tuxedo";
    case CoatColor::Lilac:
        return "Lilac";
    case CoatColor::Cinnamon:
        return "Cinnamon";
    case CoatColor::Russet:
        return "Russet";
    case CoatColor::SilverTabby:
        return "Silver Tabby";
    case CoatColor::Amber:
        return "Amber";
    case CoatColor::Chocolate:
        return "Chocolate";
    case CoatColor::Blue:
        return "Blue";
    case CoatColor::Fawn:
        return "Fawn";
    case CoatColor::Red:
        return "Red";
    case CoatColor::Lynx:
        return "Lynx";
    case CoatColor::Marble:
        return "Marble";
    case CoatColor::Pointed:
        return "Pointed";
    case CoatColor::Van:
        return "Van";
    }
    return "-";
}
std::string breedToStr(Breed b)
{
    switch (b)
    {
    case Breed::Mixed:
        return tr("Campuran", "Mixed");
    case Breed::Persian:
        return "Persian";
    case Breed::Siamese:
        return "Siamese";
    case Breed::MaineCoon:
        return "Maine Coon";
    case Breed::Bengal:
        return "Bengal";
    case Breed::Ragdoll:
        return "Ragdoll";
    case Breed::Sphynx:
        return "Sphynx";
    case Breed::British:
        return "British Shorthair";
    }
    return "-";
}
std::string tempToStr(Temperament t)
{
    switch (t)
    {
    case Temperament::Shy:
        return tr("Pemalu", "Shy");
    case Temperament::Active:
        return tr("Aktif", "Active");
    case Temperament::Affectionate:
        return tr("Manja", "Affectionate");
    case Temperament::Hunter:
        return tr("Pemburu", "Hunter");
    }
    return "-";
}
std::string behaviorToStr(Behavior b)
{
    switch (b)
    {
    case Behavior::Sleeping:
        return tr("Tidur", "Sleeping");
    case Behavior::Grooming:
        return "Grooming";
    case Behavior::Kneading:
        return "Kneading";
    case Behavior::Scratching:
        return tr("Menggaruk", "Scratching");
    case Behavior::PurringComfort:
        return tr("Mendengkur nyaman", "Purring comfort");
    case Behavior::PurringDistress:
        return tr("Mendengkur stres", "Purring distress");
    case Behavior::PlayingKitten:
        return tr("Bermain", "Playing");
    case Behavior::Nursing:
        return tr("Menyusui", "Nursing");
    case Behavior::HeatRestless:
        return tr("Gelisah birahi", "Heat restless");
    case Behavior::UsingLitterBox:
        return tr("Buang air", "Litter box");
    case Behavior::DirtyNeedsBath:
        return tr("Bulu kotor", "Dirty");
    }
    return "-";
}
std::string diseaseToStr(Disease d)
{
    switch (d)
    {
    case Disease::None:
        return "-";
    case Disease::Flu:
        return tr("Flu Kucing", "Cat Flu");
    case Disease::Parasite:
        return tr("Parasit", "Parasite");
    case Disease::FIP:
        return "FIP";
    case Disease::Panleukopenia:
        return "Panleukopenia";
    case Disease::Injury:
        return tr("Luka", "Injury");
    }
    return "-";
}
bool isDiseaseContagious(Disease d)
{
    return d == Disease::Flu || d == Disease::Parasite || d == Disease::Panleukopenia;
}
int diseaseHealWeeks(Disease d)
{
    switch (d)
    {
    case Disease::Flu:
        return 3;
    case Disease::Parasite:
        return 4;
    case Disease::FIP:
        return 8;
    case Disease::Panleukopenia:
        return 6;
    case Disease::Injury:
        return 2;
    default:
        return 0;
    }
}
int diseaseHealthDrain(Disease d)
{
    switch (d)
    {
    case Disease::Flu:
        return 4;
    case Disease::Parasite:
        return 5;
    case Disease::FIP:
        return 8;
    case Disease::Panleukopenia:
        return 9;
    case Disease::Injury:
        return 2;
    default:
        return 0;
    }
}
int diseaseCureCost(Disease d)
{
    switch (d)
    {
    case Disease::Flu:
        return 40;
    case Disease::Parasite:
        return 60;
    case Disease::FIP:
        return 120;
    case Disease::Panleukopenia:
        return 100;
    case Disease::Injury:
        return 30;
    default:
        return 50;
    }
}
std::string seasonToStr(Season s)
{
    switch (s)
    {
    case Season::Spring:
        return tr("Musim Semi", "Spring");
    case Season::Summer:
        return tr("Musim Panas", "Summer");
    case Season::Autumn:
        return tr("Musim Gugur", "Autumn");
    case Season::Winter:
        return tr("Musim Dingin", "Winter");
    }
    return "-";
}
std::string seasonIcon(Season s)
{
    switch (s)
    {
    case Season::Spring:
        return "[SPR]";
    case Season::Summer:
        return "[SUM]";
    case Season::Autumn:
        return "[AUT]";
    case Season::Winter:
        return "[WIN]";
    }
    return "";
}
std::string weatherToStr(Weather w)
{
    switch (w)
    {
    case Weather::Clear:
        return tr("Cerah", "Clear");
    case Weather::Rain:
        return tr("Hujan", "Rain");
    case Weather::Storm:
        return tr("Badai", "Storm");
    case Weather::Cloudy:
        return tr("Berawan", "Cloudy");
    }
    return "-";
}
std::string formatCalendarDate(int totalWeeksElapsed)
{
    static const char *monthNames[12] = {"Jan", "Feb", "Mar", "Apr", "Mei", "Jun", "Jul", "Agu", "Sep", "Okt", "Nov", "Des"};
    int zeroWeek = std::max(0, totalWeeksElapsed);
    int year = 2023 + (zeroWeek / 48);
    int remYearWeeks = zeroWeek % 48;
    int monthIdx = remYearWeeks / 4;
    int weekOfMonth = (remYearWeeks % 4) + 1;
    int dayApprox = (weekOfMonth - 1) * 7 + 1;
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << dayApprox << " "
        << monthNames[monthIdx] << " " << year << " (Mgg " << weekOfMonth << ")";
    return oss.str();
}
Season seasonFromWeek(int week)
{
    int idx = (week % 48) / 12;
    return static_cast<Season>(idx);
}
void printDialogue(const std::string &speaker, const std::string &line)
{
    std::cout << "   [" << speaker << "]: \"" << line << "\"\n";
}
void setupWindowsConsole()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}
void clearScreen()
{
#ifdef _WIN32
    std::system("cls");
#else
    std::cout << "\033[2J\033[H" << std::flush;
#endif
}
void clearInputLine()
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
int promptInt(const std::string &promptText)
{
    int x = 0;
    while (true)
    {
        if (!promptText.empty())
            std::cout << promptText;
        if (std::cin >> x)
        {
            clearInputLine();
            return x;
        }
        if (std::cin.eof())
            return -1;
        std::cout << "  [!] " << tr("Input tidak valid.", "Invalid input.") << "\n";
        std::cin.clear();
        clearInputLine();
    }
}
void pauseAndClear()
{
    std::cout << "\n"
              << tr("Tekan Enter...", "Press Enter...");
    std::string dummy;
    std::getline(std::cin, dummy);
    clearScreen();
}
std::string promptName(const std::string &promptText, const std::string &fallbackName)
{
    std::cout << promptText;
    std::string input;
    std::getline(std::cin, input);
    size_t first = input.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        return fallbackName;
    size_t last = input.find_last_not_of(" \t\r\n");
    return input.substr(first, last - first + 1);
}
void writeLengthPrefixedString(std::ostream &out, const std::string &s)
{
    out << s.size() << ' ';
    out.write(s.data(), static_cast<std::streamsize>(s.size()));
    out << '\n';
}
bool readLengthPrefixedString(std::istream &in, std::string &outStr)
{
    size_t len = 0;
    if (!(in >> len))
        return false;
    char sp = '\0';
    if (!in.get(sp))
        return false;
    outStr.resize(len);
    if (len > 0 && !in.read(&outStr[0], static_cast<std::streamsize>(len)))
        return false;
    std::string trailing;
    std::getline(in, trailing);
    return true;
}

// ================== BASE64 ==================
const std::string BASE64_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
std::string base64Encode(const std::string &input)
{
    std::string out;
    int val = 0, valb = -6;
    for (unsigned char c : input)
    {
        val = (val << 8) + c;
        valb += 8;
        while (valb >= 0)
        {
            out.push_back(BASE64_CHARS[(val >> valb) & 0x3F]);
            valb -= 6;
        }
    }
    if (valb > -6)
        out.push_back(BASE64_CHARS[((val << 8) >> (valb + 8)) & 0x3F]);
    while (out.size() % 4)
        out.push_back('=');
    return out;
}
std::string base64Decode(const std::string &input)
{
    std::vector<int> T(256, -1);
    for (int i = 0; i < 64; i++)
        T[BASE64_CHARS[i]] = i;
    std::string out;
    int val = 0, valb = -8;
    for (unsigned char c : input)
    {
        if (T[c] == -1)
            break;
        val = (val << 6) + T[c];
        valb += 6;
        if (valb >= 0)
        {
            out.push_back(static_cast<char>((val >> valb) & 0xFF));
            valb -= 8;
        }
    }
    return out;
}

// ================== BREED DATA ==================
struct BreedInfo
{
    Breed breed;
    int bonusHunt, bonusTrust, bonusStress, bonusClean, bonusHealth, bonusEnergy;
    std::vector<CoatColor> favoredColors;
};
const std::vector<BreedInfo> &breedData()
{
    static const std::vector<BreedInfo> data = {
        {Breed::Mixed, 0, 0, 0, 0, 0, 0, {}},
        {Breed::Persian, 0, 0, -5, 10, 0, 0, {CoatColor::White, CoatColor::Cream, CoatColor::SilverTabby, CoatColor::Bicolor}},
        {Breed::Siamese, 10, 5, 0, 0, 0, 0, {CoatColor::Pointed, CoatColor::Cream, CoatColor::Lilac}},
        {Breed::MaineCoon, 15, 0, 0, 0, 5, 0, {CoatColor::Tabby, CoatColor::Black, CoatColor::Smoke}},
        {Breed::Bengal, 20, 0, 0, 0, 0, -10, {CoatColor::Marble, CoatColor::SilverTabby, CoatColor::Orange}},
        {Breed::Ragdoll, 0, 15, -10, 0, 0, 0, {CoatColor::Pointed, CoatColor::Bicolor, CoatColor::Lilac}},
        {Breed::Sphynx, 0, 10, 0, -20, 0, 0, {CoatColor::White, CoatColor::Gray}},
        {Breed::British, 0, 0, 0, 0, 10, -5, {CoatColor::Gray, CoatColor::Blue, CoatColor::Black}},
    };
    return data;
}
const BreedInfo &getBreedInfo(Breed b)
{
    for (const auto &bi : breedData())
        if (bi.breed == b)
            return bi;
    return breedData()[0];
}

// ================== GENETIKA ==================
CoatColor phenotypeFromGenotype(Sex sex, const CoatGenotype &g)
{
    if (g.usePreset)
        return g.presetColor;
    if (g.dominantWhite)
        return CoatColor::White;
    if (sex == Sex::Male && !g.hasXXY)
    {
        if (g.x1 == 'O')
            return g.diluted ? CoatColor::Cream : CoatColor::Orange;
        if (g.diluted)
            return g.whiteSpotting ? CoatColor::Bicolor : (g.agouti ? CoatColor::Tabby : CoatColor::Gray);
        if (g.smoke)
            return CoatColor::Smoke;
        if (g.whiteSpotting)
            return CoatColor::Tuxedo;
        return g.agouti ? CoatColor::Tabby : CoatColor::Black;
    }
    bool hasO = (g.x1 == 'O') || (g.x2 == 'O');
    bool hasNonO = (g.x1 == 'o') || (g.x2 == 'o');
    if (hasO && hasNonO)
        return g.whiteSpotting ? CoatColor::Calico : CoatColor::Tortoiseshell;
    if (hasO && !hasNonO)
        return g.diluted ? CoatColor::Cream : CoatColor::Orange;
    if (g.diluted)
        return g.whiteSpotting ? CoatColor::Bicolor : (g.agouti ? CoatColor::Tabby : CoatColor::Gray);
    if (g.smoke)
        return CoatColor::Smoke;
    if (g.whiteSpotting)
        return CoatColor::Tuxedo;
    return g.agouti ? CoatColor::Tabby : CoatColor::Black;
}
CoatGenotype genotypeForColor(Sex sex, CoatColor color, std::mt19937 &rng)
{
    std::uniform_int_distribution<int> coin(0, 1);
    CoatGenotype g;
    g.usePreset = true;
    g.presetColor = color;
    switch (color)
    {
    case CoatColor::Orange:
    case CoatColor::Red:
        g.x1 = 'O';
        g.x2 = (sex == Sex::Female) ? 'O' : ' ';
        g.agouti = true;
        break;
    case CoatColor::Calico:
        g.x1 = 'O';
        g.x2 = 'o';
        g.whiteSpotting = true;
        g.agouti = false;
        if (sex == Sex::Male)
            g.hasXXY = true;
        break;
    case CoatColor::Tortoiseshell:
        g.x1 = 'O';
        g.x2 = 'o';
        g.agouti = false;
        if (sex == Sex::Male)
            g.hasXXY = true;
        break;
    case CoatColor::Cream:
    case CoatColor::Amber:
    case CoatColor::Fawn:
        g.x1 = 'O';
        g.x2 = (sex == Sex::Female) ? 'O' : ' ';
        g.agouti = false;
        g.diluted = true;
        break;
    case CoatColor::Gray:
    case CoatColor::Lilac:
    case CoatColor::Blue:
    case CoatColor::Chocolate:
        g.x1 = 'o';
        g.x2 = (sex == Sex::Female) ? 'o' : ' ';
        g.agouti = false;
        g.diluted = true;
        break;
    case CoatColor::Tabby:
    case CoatColor::SilverTabby:
    case CoatColor::Cinnamon:
    case CoatColor::Russet:
    case CoatColor::Marble:
    case CoatColor::Lynx:
        g.x1 = 'o';
        g.x2 = (sex == Sex::Female) ? 'o' : ' ';
        g.agouti = true;
        break;
    case CoatColor::Bicolor:
    case CoatColor::Tuxedo:
    case CoatColor::Van:
        g.x1 = 'o';
        g.x2 = (sex == Sex::Female) ? 'o' : ' ';
        g.agouti = (coin(rng) == 0);
        g.whiteSpotting = true;
        break;
    case CoatColor::Smoke:
    case CoatColor::Pointed:
        g.x1 = 'o';
        g.x2 = (sex == Sex::Female) ? 'o' : ' ';
        g.agouti = false;
        g.smoke = true;
        break;
    case CoatColor::Black:
        g.x1 = 'o';
        g.x2 = (sex == Sex::Female) ? 'o' : ' ';
        g.agouti = false;
        break;
    case CoatColor::White:
        g.dominantWhite = true;
        g.x1 = 'o';
        g.x2 = (sex == Sex::Female) ? 'o' : ' ';
        g.agouti = false;
        break;
    }
    return g;
}
CoatGenotype inheritCoatGenotype(Sex childSex, const CoatGenotype &sire,
                                 const CoatGenotype &dam, std::mt19937 &rng)
{
    std::uniform_int_distribution<int> half(0, 1);
    std::uniform_int_distribution<int> rareRoll(1, 1000);
    CoatGenotype child;
    child.usePreset = false;
    char damX = (half(rng) == 0) ? dam.x1 : dam.x2;
    if (childSex == Sex::Female)
    {
        child.x1 = damX;
        child.x2 = sire.x1;
    }
    else
    {
        child.x1 = damX;
        child.x2 = ' ';
        if (rareRoll(rng) <= 3 && dam.x1 != dam.x2)
        {
            child.hasXXY = true;
            child.x2 = (dam.x1 == damX) ? dam.x2 : dam.x1;
        }
    }
    child.agouti = (sire.agouti && half(rng) == 0) || (dam.agouti && half(rng) == 0);
    child.diluted = sire.diluted && dam.diluted;
    child.whiteSpotting = (sire.whiteSpotting && half(rng) == 0) || (dam.whiteSpotting && half(rng) == 0);
    child.smoke = (sire.smoke && half(rng) == 0) || (dam.smoke && half(rng) == 0);
    child.dominantWhite = (sire.dominantWhite && half(rng) == 0) || (dam.dominantWhite && half(rng) == 0);
    return child;
}
TemperamentProfile initialTemperament(Origin origin, int seedIndex, std::mt19937 &rng)
{
    std::uniform_int_distribution<int> pick(0, 3);
    TemperamentProfile prof;
    if (origin == Origin::Feral)
    {
        prof.primary = (seedIndex % 2 == 0) ? Temperament::Shy : Temperament::Hunter;
        prof.secondary = Temperament::Active;
    }
    else if (origin == Origin::Domestic)
    {
        prof.primary = (seedIndex % 2 == 0) ? Temperament::Affectionate : Temperament::Active;
        prof.secondary = Temperament::Hunter;
    }
    else
    {
        prof.primary = static_cast<Temperament>(seedIndex % 4);
        prof.secondary = static_cast<Temperament>(pick(rng) % 4);
    }
    if (prof.secondary == prof.primary)
        prof.secondary = Temperament::Active;
    return prof;
}
TemperamentProfile inheritTemperament(const TemperamentProfile &sire,
                                      const TemperamentProfile &dam,
                                      bool damWasStressed,
                                      std::mt19937 &rng)
{
    std::uniform_int_distribution<int> roll(1, 100);
    std::vector<Temperament> pool = {sire.primary, sire.secondary, dam.primary, dam.secondary};
    TemperamentProfile child;
    if (roll(rng) <= 80)
        child.primary = pool[roll(rng) % pool.size()];
    else
        child.primary = static_cast<Temperament>(roll(rng) % 4);
    if (damWasStressed && roll(rng) <= 35)
        child.primary = Temperament::Shy;
    child.secondary = pool[(roll(rng) + 1) % pool.size()];
    if (child.secondary == child.primary)
    {
        child.secondary = dam.primary;
        if (child.secondary == child.primary)
            child.secondary = Temperament::Affectionate;
    }
    return child;
}
Breed inheritBreed(Breed sire, Breed dam, std::mt19937 &rng)
{
    if (sire == dam)
        return sire;
    int r = rng() % 100;
    if (r < 40)
        return sire;
    if (r < 80)
        return dam;
    return Breed::Mixed;
}

// ================== CAT ==================
class Cat
{
public:
    int id;
    std::string name;
    Sex sex;
    Origin origin;
    CoatGenotype genotype;
    CoatColor color;
    Breed breed = Breed::Mixed;
    TemperamentProfile temperament;
    int ageWeeks;
    bool neutered = false;
    bool eternal = false;

    std::string motherName = "Unknown";
    std::string fatherName = "Unknown";
    int motherId = -1;
    int fatherId = -1;

    int hunger = 80, thirst = 85, energy = 80, health = 95, stress = 20, trust = 50;
    int cleanliness = 85, bladderNeed = 20, huntingSkill = 30, litterSkill = 0;

    bool vaccinated = false;
    int weeksSinceLastCheckup = 0;

    bool inHeat = false, pregnant = false;
    int gestationWeeks = 0;
    int mateId = -1;
    std::string mateName = "";
    bool nursing = false;
    int nursingWeeksLeft = 0;

    Behavior currentBehavior = Behavior::Sleeping;
    Disease disease = Disease::None;
    int diseaseWeeks = 0;

    int statLifetimeWeeks = 0;
    int statHuntWins = 0, statHuntTotal = 0;
    int statDuelWins = 0, statDuelTotal = 0;
    int statKittens = 0;
    int statCared = 0;
    int statSickCount = 0;

    std::vector<int> friends;
    std::vector<int> rivals;
    std::vector<std::string> diary;
    int legacyHealth = 0;

    // v4.0 ROLEPLAY STATES
    int bondWithOwner = 0;
    int trauma = 0;
    int trustInOwner = 50;
    bool hasKittens = false;

    Cat() : id(0), name("Cat"), sex(Sex::Male), origin(Origin::Stray),
            color(CoatColor::Tabby), ageWeeks(52) {}

    Cat(int id, std::string name, Sex sex, Origin origin, CoatColor col,
        int ageWeeks, int seedIndex, std::mt19937 &rng, Breed b = Breed::Mixed)
        : id(id), name(std::move(name)), sex(sex), origin(origin), breed(b),
          genotype(genotypeForColor(sex, col, rng)),
          color(phenotypeFromGenotype(sex, genotype)),
          temperament(initialTemperament(origin, seedIndex, rng)),
          ageWeeks(ageWeeks), statLifetimeWeeks(ageWeeks)
    {
        initStatsByOriginAndTemp();
        applyBreedBonus();
    }

    Cat(int id, std::string name, Sex sex, Origin origin,
        const CoatGenotype &geno, const TemperamentProfile &temp, int ageWeeks,
        std::string mother = "Unknown", std::string father = "Unknown",
        Breed b = Breed::Mixed)
        : id(id), name(std::move(name)), sex(sex), origin(origin), breed(b),
          genotype(geno), color(phenotypeFromGenotype(sex, geno)),
          temperament(temp), ageWeeks(ageWeeks),
          motherName(std::move(mother)), fatherName(std::move(father)),
          statLifetimeWeeks(ageWeeks)
    {
        initStatsByOriginAndTemp();
        applyBreedBonus();
    }

    void initStatsByOriginAndTemp()
    {
        if (origin == Origin::Domestic)
        {
            trust = 78;
            stress = 15;
            huntingSkill = 30;
            cleanliness = 90;
            bondWithOwner = 60;
        }
        else if (origin == Origin::Stray)
        {
            trust = 45;
            stress = 35;
            huntingSkill = 55;
            cleanliness = 55;
            bondWithOwner = 20;
        }
        else
        {
            trust = 15;
            stress = 60;
            huntingSkill = 75;
            cleanliness = 45;
            bondWithOwner = 5;
            trauma = 30;
        }
        if (temperament.primary == Temperament::Hunter || temperament.secondary == Temperament::Hunter)
            huntingSkill = std::min(100, huntingSkill + 15);
        if (temperament.primary == Temperament::Affectionate)
        {
            trust = std::min(maxTrustCap(), trust + 10);
            bondWithOwner = std::min(100, bondWithOwner + 15);
        }
        if (temperament.primary == Temperament::Shy)
        {
            stress = std::min(100, stress + 10);
            trauma = std::min(100, trauma + 10);
        }
        if (ageWeeks >= 12)
            litterSkill = (origin == Origin::Feral) ? 45 : 80;
    }

    void applyBreedBonus()
    {
        const auto &bi = getBreedInfo(breed);
        huntingSkill = std::max(0, std::min(100, huntingSkill + bi.bonusHunt));
        trust = std::max(0, std::min(maxTrustCap(), trust + bi.bonusTrust));
        stress = std::max(0, std::min(100, stress + bi.bonusStress));
        cleanliness = std::max(0, std::min(100, cleanliness + bi.bonusClean));
        health = std::max(0, std::min(100, health + bi.bonusHealth));
        energy = std::max(0, std::min(100, energy + bi.bonusEnergy));
    }

    bool isKitten() const { return ageWeeks < 26; }
    bool isNeonatal() const { return ageWeeks < 3; }
    bool isSenior() const { return ageWeeks >= 520; }
    bool isOwned() const { return origin == Origin::Domestic; }
    bool isEternal() const { return eternal; }
    bool hasDisease() const { return disease != Disease::None; }

    bool canBreed() const
    {
        return !neutered && ageWeeks >= 26 && ageWeeks <= 468 && health >= 65 && !pregnant && !nursing && !hasDisease();
    }
    bool canBeBoostedToHeat() const
    {
        return sex == Sex::Female && !neutered && ageWeeks >= 24 && ageWeeks <= 468 && health >= 60 && !pregnant && !nursing && !inHeat && !hasDisease();
    }
    int maxTrustCap() const
    {
        return (origin == Origin::Feral && ageWeeks > 16) ? 55 : 100;
    }
    void rename(const std::string &newName) { name = newName; }
    void addDiary(const std::string &entry, int week)
    {
        diary.push_back("[Mgg " + std::to_string(week) + "] " + entry);
        if (diary.size() > 50)
            diary.erase(diary.begin());
    }

    // ========== v4.0 ROLEPLAY DIALOGS ==========
    std::string getPetDialog()
    {
        static std::vector<std::string> shy = {"Mrr... pelan-pelan ya...", "A-aku suka... tapi takut...", "Kamu... baik sekali..."};
        static std::vector<std::string> act = {"Mrrp! Lagi! Lagi!", "Yeay! Aku suka!", "Kamu jago mengelus!"};
        static std::vector<std::string> aff = {"Purrr... aku mencintaimu...", "Mmm... jangan berhenti...", "Kamu yang terbaik..."};
        static std::vector<std::string> hun = {"Hmm... tanganmu hangat...", "Mrrp... aku izinkan...", "Kamu... layak dipercaya..."};
        std::vector<std::string> *pool = &aff;
        if (temperament.primary == Temperament::Shy)
            pool = &shy;
        else if (temperament.primary == Temperament::Active)
            pool = &act;
        else if (temperament.primary == Temperament::Hunter)
            pool = &hun;
        return (*pool)[std::rand() % pool->size()];
    }
    std::string getFeedDialog()
    {
        static std::vector<std::string> d = {"Mrrp-nyaww! Enak!", "Terima kasih...", "Mmm... lezat!"};
        return d[std::rand() % d.size()];
    }
    std::string getHugDialog()
    {
        static std::vector<std::string> d = {"Mrr... hangat...", "Purrr... nyaman...", "Mmm... jangan lepas..."};
        return d[std::rand() % d.size()];
    }

    // ========== v4.0 ROLEPLAY ACTIONS ==========
    void roleplayPet()
    {
        bondWithOwner = std::min(100, bondWithOwner + 5);
        trust = std::min(maxTrustCap(), trust + 3);
        stress = std::max(0, stress - 5);
        std::cout << "  [Kamu] \"Sini, " << name << "... biar aku elus kepalamu.\"\n";
        std::cout << "  [" << name << "] \"" << getPetDialog() << "\"\n";
        std::cout << "  -> Bond +5, Trust +3, Stress -5.\n";
    }
    void roleplayTalk()
    {
        bondWithOwner = std::min(100, bondWithOwner + 3);
        std::cout << "  [Kamu] \"Kamu kucing paling hebat, " << name << ".\"\n";
        std::cout << "  [" << name << "] \"Mrr... terima kasih...\"\n";
        std::cout << "  -> Bond +3.\n";
    }
    void roleplayHug()
    {
        if (trauma > 60)
        {
            std::cout << "  [" << name << "] \"Hiss! Jangan sentuh aku!\"\n";
            stress = std::min(100, stress + 10);
            return;
        }
        bondWithOwner = std::min(100, bondWithOwner + 12);
        trust = std::min(maxTrustCap(), trust + 5);
        stress = std::max(0, stress - 15);
        std::cout << "  [Kamu] \"Sini, " << name << "... peluk erat.\"\n";
        std::cout << "  [" << name << "] \"" << getHugDialog() << "\"\n";
        std::cout << "  -> Bond +12, Trust +5, Stress -15.\n";
    }
    void roleplayScold()
    {
        bondWithOwner = std::max(0, bondWithOwner - 15);
        trust = std::max(0, trust - 10);
        stress = std::min(100, stress + 20);
        trauma = std::min(100, trauma + 15);
        std::cout << "  [Kamu] \"" << name << "! Jangan begitu!\"\n";
        std::cout << "  [" << name << "] \"Hiss... maafkan aku...\"\n";
        std::cout << "  -> Bond -15, Trust -10, Stress +20, Trauma +15.\n";
    }
    void roleplayHit()
    {
        if (eternal)
        {
            std::cout << "  [ETERNAL] " << name << " tidak bisa dilukai.\n";
            return;
        }
        bondWithOwner = std::max(0, bondWithOwner - 40);
        trust = std::max(0, trust - 30);
        stress = std::min(100, stress + 40);
        trauma = std::min(100, trauma + 50);
        health = std::max(5, health - 25);
        std::cout << "  [Kamu] (memukul " << name << "...)\n";
        std::cout << "  [" << name << "] \"HISS-MEOW! SAKIT! JANGAN!\"\n";
        std::cout << "  -> Bond -40, Trust -30, Health -25, Trauma +50.\n";
    }

    int adoptionValue() const
    {
        if (health < 45)
            return 0;
        int val = isKitten() ? 130 : 95;
        val += trust * 2;
        val += litterSkill;
        if (breed != Breed::Mixed)
            val += 40;
        if (temperament.primary == Temperament::Affectionate)
            val += 25;
        if (vaccinated)
            val += 45;
        if (neutered)
            val += 40;
        if (cleanliness >= 70)
            val += 15;
        val -= stress / 2;
        return std::max(20, val);
    }

    bool feedAndDrink(int &foodStock, int &waterStock, bool hasKittenFormula, bool quiet = false)
    {
        if (isNeonatal() && !hasKittenFormula && !nursing)
        {
            if (!quiet)
                std::cout << "  [!] " << name << " " << tr("neonatal butuh formula", "neonatal needs formula") << "\n";
            stress = std::min(100, stress + 10);
            return false;
        }
        bool didAction = false;
        if (hunger < 95 && foodStock > 0)
        {
            foodStock--;
            hunger = std::min(100, hunger + (isKitten() ? 35 : 30));
            bladderNeed = std::min(100, bladderNeed + 15);
            didAction = true;
        }
        if (thirst < 95 && waterStock > 0)
        {
            waterStock--;
            thirst = std::min(100, thirst + 40);
            bladderNeed = std::min(100, bladderNeed + 15);
            didAction = true;
        }
        if (didAction)
        {
            statCared++;
            bondWithOwner = std::min(100, bondWithOwner + 3);
            if (hunger >= 70 && thirst >= 70)
                health = std::min(100, health + 4);
            if (!quiet)
            {
                std::cout << "  [Kamu] \"Ini makanan untukmu, " << name << ".\"\n";
                std::cout << "  [" << name << "] \"" << getFeedDialog() << "\"\n";
                std::cout << "  -> " << name << " " << tr("makan & minum", "ate & drank") << "\n";
            }
        }
        return didAction;
    }

    bool batheAndGroom(const Equipment &eq, bool quiet = false)
    {
        if (isNeonatal())
        {
            cleanliness = std::min(100, cleanliness + 20);
            return true;
        }
        if (cleanliness >= 85)
            return false;
        int stressAdd = (origin == Origin::Feral) ? 18 : 8;
        if (eq.groomingKits > 0)
            stressAdd = std::max(2, stressAdd - 5);
        cleanliness = std::min(100, cleanliness + 45);
        stress = std::min(100, stress + stressAdd);
        health = std::min(100, health + 5);
        statCared++;
        if (!quiet)
        {
            if (origin == Origin::Feral)
            {
                std::cout << "  [" << name << "] \"HISS! AIR! AKU BENCI AIR!\"\n";
            }
            else
            {
                std::cout << "  [" << name << "] \"Mrr... sejuk... bersih...\"\n";
            }
            std::cout << "  -> " << name << " " << tr("mandi & grooming", "bathed") << "\n";
        }
        return true;
    }

    bool useOrStimulateToilet(Equipment &eq, bool quiet = false)
    {
        if (isNeonatal())
        {
            bladderNeed = 0;
            cleanliness = std::min(100, cleanliness + 10);
            return true;
        }
        if (eq.litterBoxes <= 0)
        {
            stress = std::min(100, stress + 15);
            return false;
        }
        if (eq.litterCleanliness < 25)
        {
            stress = std::min(100, stress + 10);
            return false;
        }
        bladderNeed = 0;
        eq.litterCleanliness = std::max(0, eq.litterCleanliness - 3);
        litterSkill = std::min(100, litterSkill + (isKitten() ? 15 : 5));
        stress = std::max(0, stress - 8);
        statCared++;
        return true;
    }

    bool interactPlay(const Equipment &eq, bool quiet = false)
    {
        if (isNeonatal())
            return false;
        if (stress > 80 && origin == Origin::Feral)
        {
            stress = std::min(100, stress + 8);
            return false;
        }
        int stressDrop = (temperament.primary == Temperament::Shy) ? 10 : 16;
        stress = std::max(0, stress - stressDrop);
        int trustGain = (temperament.primary == Temperament::Affectionate) ? 10 : 6;
        if (neutered)
            trustGain += 2;
        trust = std::min(maxTrustCap(), trust + trustGain);
        if (eq.toys > 0 && energy >= 20)
        {
            energy -= 12;
            int skillGain = (temperament.primary == Temperament::Active || temperament.primary == Temperament::Hunter) ? 7 : 4;
            huntingSkill = std::min(100, huntingSkill + skillGain);
        }
        statCared++;
        return true;
    }

    bool vetQuickCheckup(int &money, Equipment &eq, bool quiet = false)
    {
        if (health >= 90 && stress <= 25 && !hasDisease())
            return false;
        if (eq.medicineStock > 0)
            eq.medicineStock--;
        else if (money >= 50)
            money -= 50;
        else
            return false;
        health = std::min(100, health + 35);
        stress = std::max(0, stress - 8);
        statCared++;
        return true;
    }

    void vaccinate(int &money)
    {
        if (vaccinated)
        {
            std::cout << "  [i] " << tr("Sudah divaksin", "Already vaccinated") << "\n";
            return;
        }
        if (ageWeeks < 8)
        {
            std::cout << "  [!] " << tr("Usia < 8 mgg", "Age < 8 wks") << "\n";
            return;
        }
        if (money < 90)
        {
            std::cout << "  [!] " << tr("Butuh 90", "Need 90") << "\n";
            return;
        }
        money -= 90;
        vaccinated = true;
        health = std::min(100, health + 10);
        std::cout << "  -> " << name << " " << tr("divaksin!", "vaccinated!") << "\n";
    }

    void sterilize(int &money)
    {
        if (neutered)
            return;
        if (ageWeeks < 20)
            return;
        if (pregnant || nursing)
            return;
        int cost = (sex == Sex::Female) ? 140 : 100;
        if (money < cost)
        {
            std::cout << "  [!] " << tr("Butuh", "Need") << " " << cost << "\n";
            return;
        }
        money -= cost;
        neutered = true;
        inHeat = false;
        health = std::max(10, health - 10);
        stress = std::min(100, stress + 15);
        trust = std::min(maxTrustCap(), trust + 8);
        std::cout << "  -> " << name << " " << tr("disterilisasi", "sterilized") << "\n";
    }

    bool huntPrey(std::mt19937 &rng, int &foodStock, int &waterStock, int &coins, int &preyPool, Season season)
    {
        if (isKitten())
            return false;
        if (pregnant || nursing)
            return false;
        if (hasDisease())
            return false;
        if (energy < 30 || hunger < 25 || thirst < 25 || health < 35)
            return false;
        if (preyPool <= 0)
            return false;
        energy -= 25;
        hunger = std::max(0, hunger - 15);
        thirst = std::max(0, thirst - 18);
        cleanliness = std::max(0, cleanliness - 15);
        preyPool = std::max(0, preyPool - 1);
        statHuntTotal++;
        int originBonus = (origin == Origin::Feral) ? 25 : (origin == Origin::Stray ? 12 : -5);
        int tempBonus = (temperament.primary == Temperament::Hunter || temperament.secondary == Temperament::Hunter) ? 12 : 0;
        int seasonBonus = (season == Season::Summer) ? 10 : (season == Season::Winter) ? -5
                                                                                       : 0;
        int chance = std::clamp(huntingSkill + originBonus + tempBonus + seasonBonus - (stress / 4), 10, 92);
        std::uniform_int_distribution<int> dist(1, 100);
        if (dist(rng) <= chance)
        {
            int caughtFood = (origin == Origin::Feral) ? 2 : 1;
            int saleBonus = (origin == Origin::Domestic) ? 10 : 20;
            foodStock += caughtFood;
            waterStock = std::min(999, waterStock + 1);
            coins += saleBonus;
            huntingSkill = std::min(100, huntingSkill + 4);
            statHuntWins++;
            std::cout << "  -> " << name << " " << tr("sukses berburu!", "hunt success!") << "\n";
            return true;
        }
        int injury = (origin == Origin::Feral) ? 8 : 14;
        if (eternal)
            injury = 0;
        health = std::max(5, health - injury);
        stress = std::min(100, stress + 12);
        std::cout << "  -> " << name << " " << tr("gagal berburu", "hunt fail") << "\n";
        return false;
    }

    bool advanceWeek(std::mt19937 &rng, Equipment &eq, bool hasAdultMentor,
                     std::vector<BirthEvent> &birthQueue, const Cat *mateForLitter,
                     std::string &deathReason, Season season, bool quietLog = false)
    {
        ageWeeks++;
        weeksSinceLastCheckup++;
        statLifetimeWeeks++;
        bool damWasStressed = (stress >= 60);

        if (hasDisease())
        {
            diseaseWeeks++;
            int drain = diseaseHealthDrain(disease);
            int seasonMod = (season == Season::Winter && isDiseaseContagious(disease)) ? 3 : 2;
            health = std::max(0, health - (drain * seasonMod) / 2);
            if (diseaseWeeks >= diseaseHealWeeks(disease) && (rng() % 100) < 50)
            {
                disease = Disease::None;
                diseaseWeeks = 0;
            }
        }
        else
        {
            int riskPct = (season == Season::Winter) ? 5 : 2;
            if (cleanliness < 30)
                riskPct += 3;
            if (stress > 70)
                riskPct += 2;
            if (!vaccinated && !eternal && (int)(rng() % 100) < riskPct)
            {
                std::vector<Disease> possible = {Disease::Flu, Disease::Parasite, Disease::Injury};
                disease = possible[rng() % possible.size()];
                diseaseWeeks = 0;
                statSickCount++;
                if (!quietLog)
                    std::cout << "  [!] " << name << " " << tr("sakit:", "sick:") << " " << diseaseToStr(disease) << "\n";
            }
        }

        int hungerDrop = isKitten() ? 28 : (neutered ? 18 : 22);
        int thirstDrop = isKitten() ? 30 : 24;
        hunger = std::max(0, hunger - hungerDrop);
        thirst = std::max(0, thirst - thirstDrop);
        bladderNeed = std::min(100, bladderNeed + 35);
        cleanliness = std::max(0, cleanliness - (origin == Origin::Feral ? 14 : 8));

        if (nursing)
        {
            nursingWeeksLeft--;
            hunger = std::max(0, hunger - 12);
            thirst = std::max(0, thirst - 12);
            if (nursingWeeksLeft <= 0)
            {
                nursing = false;
            }
        }
        if (!neutered && pregnant)
        {
            gestationWeeks++;
            hunger = std::max(0, hunger - 10);
            thirst = std::max(0, thirst - 10);
            if (gestationWeeks >= 9)
            {
                pregnant = false;
                gestationWeeks = 0;
                nursing = true;
                nursingWeeksLeft = 6;
                hasKittens = true;
                statKittens += 2 + (rng() % 3);
                CoatGenotype fallbackSire;
                TemperamentProfile fallbackSireTemp;
                fallbackSireTemp.primary = Temperament::Active;
                fallbackSireTemp.secondary = Temperament::Affectionate;
                CoatGenotype sireGeno = mateForLitter ? mateForLitter->genotype : fallbackSire;
                TemperamentProfile sireTemp = mateForLitter ? mateForLitter->temperament : fallbackSireTemp;
                std::string dadName = !mateName.empty() ? mateName : (mateForLitter ? mateForLitter->name : "Unknown");
                int recordedSireId = mateId;
                Breed sireBreed = mateForLitter ? mateForLitter->breed : Breed::Mixed;
                mateId = -1;
                mateName.clear();
                birthQueue.push_back({id, recordedSireId, name, dadName,
                                      genotype, sireGeno, temperament, sireTemp, damWasStressed,
                                      breed, sireBreed});
            }
        }
        else if (!neutered && sex == Sex::Female && ageWeeks >= 24 && ageWeeks <= 468 && !nursing && !pregnant && !hasDisease())
        {
            int heatMod = (season == Season::Spring) ? 150 : (season == Season::Winter) ? 70
                                                                                        : 100;
            int heatChance = (45 * heatMod) / 100;
            if (!inHeat && (int)(rng() % 100) < heatChance)
            {
                inHeat = true;
                stress = std::min(100, stress + 8);
            }
            else if (inHeat && (int)(rng() % 100) < 50)
                inHeat = false;
        }

        if (!isNeonatal() && bladderNeed >= 70)
        {
            if (eq.litterBoxes > 0 && eq.litterCleanliness >= 25)
            {
                bladderNeed = 15;
                eq.litterCleanliness = std::max(0, eq.litterCleanliness - 3);
                litterSkill = std::min(100, litterSkill + 5);
            }
            else
            {
                stress = std::min(100, stress + 14);
                cleanliness = std::max(0, cleanliness - 15);
            }
        }
        if (temperament.primary == Temperament::Shy && eq.nestingBoxes <= 0)
            stress = std::min(100, stress + 8);
        if (temperament.primary == Temperament::Active || temperament.primary == Temperament::Hunter)
        {
            energy = std::max(0, energy - 10);
            if (eq.toys > 0)
                huntingSkill = std::min(100, huntingSkill + 4);
            else
                stress = std::min(100, stress + 5);
        }
        if (temperament.primary == Temperament::Affectionate)
        {
            trust = std::min(maxTrustCap(), trust + 4);
            bondWithOwner = std::min(100, bondWithOwner + 2);
        }
        if (!isNeonatal() && litterSkill < 95)
        {
            int gain = 8 + (hasAdultMentor ? 12 : 0) + (eq.litterBoxes > 0 ? 6 : -5);
            litterSkill = std::clamp(litterSkill + gain, 0, 100);
        }

        int healthDelta = 0;
        if (isNeonatal() && eq.nestingBoxes <= 0)
        {
            healthDelta -= 22;
            stress = std::min(100, stress + 20);
        }
        if (hunger < 25)
        {
            healthDelta -= 16;
            stress = std::min(100, stress + 10);
        }
        if (thirst < 25)
        {
            healthDelta -= 18;
            stress = std::min(100, stress + 12);
        }
        if (hunger >= 65 && thirst >= 65 && stress < 45)
            healthDelta += 5;
        if (cleanliness < 30 && !vaccinated)
            healthDelta -= 8;
        if (isSenior())
            healthDelta -= 3;
        if (season == Season::Winter && health < 50)
            healthDelta -= 3;
        if (legacyHealth > 0)
            healthDelta += legacyHealth / 10;

        if (eternal)
        {
            if (healthDelta < 0)
                healthDelta = 0;
            health = std::clamp(health + healthDelta, 25, 100);
        }
        else
        {
            health = std::clamp(health + healthDelta, 0, 100);
        }

        if (health <= 0 && !eternal)
        {
            if (hasDisease())
                deathReason = std::string(tr("sakit ", "disease ")) + diseaseToStr(disease);
            else if (thirst < 15)
                deathReason = tr("dehidrasi berat", "dehydration");
            else if (hunger < 15)
                deathReason = tr("malnutrisi", "malnutrition");
            else if (isNeonatal())
                deathReason = tr("komplikasi neonatal", "neonatal");
            else if (isSenior())
                deathReason = tr("usia lanjut", "old age");
            else
                deathReason = tr("penyakit/luka", "illness");
            return false;
        }
        if (ageWeeks >= 768 && !eternal && (int)(rng() % 100) < 18)
        {
            deathReason = tr("usia tua", "old age");
            return false;
        }

        int sleepGain = (eq.nestingBoxes > 0) ? 45 : 30;
        energy = std::min(100, energy + sleepGain);

        if (health < 40 || hunger < 20 || thirst < 20 || stress > 80)
            currentBehavior = Behavior::PurringDistress;
        else if (cleanliness < 40)
            currentBehavior = Behavior::DirtyNeedsBath;
        else if (nursing)
            currentBehavior = Behavior::Nursing;
        else if (inHeat)
            currentBehavior = Behavior::HeatRestless;
        else if (isKitten())
            currentBehavior = isNeonatal() ? Behavior::Sleeping : Behavior::PlayingKitten;
        else if (energy < 40)
            currentBehavior = Behavior::Sleeping;
        else if (trust >= 65 && stress < 30)
            currentBehavior = Behavior::Kneading;
        else if (eq.scratchingPosts > 0 && stress >= 30)
            currentBehavior = Behavior::Scratching;
        else
            currentBehavior = (stress < 35 && trust >= 45) ? Behavior::PurringComfort : Behavior::Grooming;
        return true;
    }

    void saveToStream(std::ostream &out) const
    {
        out << "CAT_BEGIN\n";
        out << id << ' ' << static_cast<int>(sex) << ' ' << static_cast<int>(origin)
            << ' ' << static_cast<int>(color) << ' ' << static_cast<int>(breed)
            << ' ' << ageWeeks << ' ' << (neutered ? 1 : 0) << ' ' << (eternal ? 1 : 0)
            << ' ' << static_cast<int>(disease) << ' ' << diseaseWeeks << '\n';
        writeLengthPrefixedString(out, name);
        writeLengthPrefixedString(out, motherName);
        writeLengthPrefixedString(out, fatherName);
        writeLengthPrefixedString(out, mateName);
        out << static_cast<int>(genotype.x1) << ' ' << static_cast<int>(genotype.x2) << ' '
            << (genotype.hasXXY ? 1 : 0) << ' ' << (genotype.agouti ? 1 : 0) << ' '
            << (genotype.diluted ? 1 : 0) << ' ' << (genotype.whiteSpotting ? 1 : 0) << ' '
            << (genotype.smoke ? 1 : 0) << ' ' << static_cast<int>(genotype.presetColor) << ' '
            << (genotype.usePreset ? 1 : 0) << ' ' << (genotype.dominantWhite ? 1 : 0) << '\n';
        out << static_cast<int>(temperament.primary) << ' ' << static_cast<int>(temperament.secondary) << '\n';
        out << hunger << ' ' << thirst << ' ' << energy << ' ' << health << ' ' << stress << ' '
            << trust << ' ' << cleanliness << ' ' << bladderNeed << ' '
            << huntingSkill << ' ' << litterSkill << '\n';
        out << (vaccinated ? 1 : 0) << ' ' << weeksSinceLastCheckup << ' '
            << (inHeat ? 1 : 0) << ' ' << (pregnant ? 1 : 0) << ' ' << gestationWeeks << ' '
            << mateId << ' ' << (nursing ? 1 : 0) << ' ' << nursingWeeksLeft << ' '
            << static_cast<int>(currentBehavior) << '\n';
        out << statLifetimeWeeks << ' ' << statHuntWins << ' ' << statHuntTotal << ' '
            << statDuelWins << ' ' << statDuelTotal << ' ' << statKittens << ' '
            << statCared << ' ' << statSickCount << ' ' << legacyHealth << '\n';
        // v4.1 fields
        out << bondWithOwner << ' ' << trauma << ' ' << trustInOwner
            << ' ' << (hasKittens ? 1 : 0) << ' ' << motherId << ' ' << fatherId << '\n';
        out << friends.size();
        for (int f : friends)
            out << ' ' << f;
        out << '\n';
        out << rivals.size();
        for (int r : rivals)
            out << ' ' << r;
        out << '\n';
        out << diary.size() << '\n';
        for (const auto &d : diary)
            writeLengthPrefixedString(out, d);
        out << "CAT_END\n";
    }

    static bool loadFromStream(std::istream &in, Cat &outCat, int saveVersion = 6)
    {
        std::string tag;
        if (!(in >> tag) || tag != "CAT_BEGIN")
            return false;
        int sx = 0, orig = 0, col = 0, brd = 0, neut = 0, eter = 0, dis = 0, disW = 0;
        if (!(in >> outCat.id >> sx >> orig >> col >> brd >> outCat.ageWeeks >> neut >> eter >> dis >> disW))
            return false;
        outCat.sex = static_cast<Sex>(sx);
        outCat.origin = static_cast<Origin>(orig);
        outCat.color = static_cast<CoatColor>(col);
        outCat.breed = static_cast<Breed>(brd);
        outCat.neutered = (neut != 0);
        outCat.eternal = (eter != 0);
        outCat.disease = static_cast<Disease>(dis);
        outCat.diseaseWeeks = disW;
        if (!readLengthPrefixedString(in, outCat.name))
            return false;
        if (!readLengthPrefixedString(in, outCat.motherName))
            return false;
        if (!readLengthPrefixedString(in, outCat.fatherName))
            return false;
        if (!readLengthPrefixedString(in, outCat.mateName))
            return false;
        int x1Code = 111, x2Code = 111, xxy = 0, ag = 1, dil = 0, ws = 0, sm = 0, pCol = 5, useP = 0, dw = 0;
        if (!(in >> x1Code >> x2Code >> xxy >> ag >> dil >> ws >> sm >> pCol >> useP >> dw))
            return false;
        outCat.genotype.x1 = static_cast<char>(x1Code);
        outCat.genotype.x2 = static_cast<char>(x2Code);
        outCat.genotype.hasXXY = (xxy != 0);
        outCat.genotype.agouti = (ag != 0);
        outCat.genotype.diluted = (dil != 0);
        outCat.genotype.whiteSpotting = (ws != 0);
        outCat.genotype.smoke = (sm != 0);
        outCat.genotype.presetColor = static_cast<CoatColor>(pCol);
        outCat.genotype.usePreset = (useP != 0);
        outCat.genotype.dominantWhite = (dw != 0);
        int t1 = 0, t2 = 1;
        if (!(in >> t1 >> t2))
            return false;
        outCat.temperament.primary = static_cast<Temperament>(t1);
        outCat.temperament.secondary = static_cast<Temperament>(t2);
        if (!(in >> outCat.hunger >> outCat.thirst >> outCat.energy >> outCat.health >> outCat.stress >> outCat.trust >> outCat.cleanliness >> outCat.bladderNeed >> outCat.huntingSkill >> outCat.litterSkill))
            return false;
        int vac = 0, heat = 0, preg = 0, nurs = 0, beh = 0;
        if (!(in >> vac >> outCat.weeksSinceLastCheckup >> heat >> preg >> outCat.gestationWeeks >> outCat.mateId >> nurs >> outCat.nursingWeeksLeft >> beh))
            return false;
        outCat.vaccinated = (vac != 0);
        outCat.inHeat = (heat != 0);
        outCat.pregnant = (preg != 0);
        outCat.nursing = (nurs != 0);
        outCat.currentBehavior = static_cast<Behavior>(beh);
        if (!(in >> outCat.statLifetimeWeeks >> outCat.statHuntWins >> outCat.statHuntTotal >> outCat.statDuelWins >> outCat.statDuelTotal >> outCat.statKittens >> outCat.statCared >> outCat.statSickCount >> outCat.legacyHealth))
            return false;
        // v4.1 fields (dengan fallback)
        int hk = 0;
        if (!(in >> outCat.bondWithOwner >> outCat.trauma >> outCat.trustInOwner >> hk >> outCat.motherId >> outCat.fatherId))
        {
            outCat.bondWithOwner = 30;
            outCat.trauma = 0;
            outCat.trustInOwner = 50;
            outCat.hasKittens = false;
            outCat.motherId = -1;
            outCat.fatherId = -1;
            in.clear();
            std::string dummy;
            std::getline(in, dummy);
        }
        else
        {
            outCat.hasKittens = (hk != 0);
        }
        size_t fs = 0;
        if (in >> fs)
        {
            outCat.friends.clear();
            for (size_t i = 0; i < fs; ++i)
            {
                int f;
                if (in >> f)
                    outCat.friends.push_back(f);
            }
        }
        size_t rs = 0;
        if (in >> rs)
        {
            outCat.rivals.clear();
            for (size_t i = 0; i < rs; ++i)
            {
                int r;
                if (in >> r)
                    outCat.rivals.push_back(r);
            }
        }
        size_t ds = 0;
        if (in >> ds)
        {
            outCat.diary.clear();
            for (size_t i = 0; i < ds; ++i)
            {
                std::string entry;
                if (!readLengthPrefixedString(in, entry))
                    break;
                outCat.diary.push_back(entry);
            }
        }
        std::string endTag;
        if (!(in >> endTag) || endTag != "CAT_END")
            return false;
        return true;
    }

    void printCompactLine() const
    {
        std::cout << "[" << id << "] " << name
                  << " (" << sexToStr(sex) << ", " << originToStr(origin) << ", " << breedToStr(breed) << ")\n"
                  << "    " << tr("Warna", "Color") << ": " << colorToStr(color)
                  << " | " << tr("Sifat", "Temp") << ": " << tempToStr(temperament.primary)
                  << " | " << tr("Usia", "Age") << ": " << ageWeeks << tr("mgg", "wks");
        if (vaccinated)
            std::cout << " [V]";
        if (neutered)
            std::cout << " [S]";
        if (eternal)
            std::cout << " [ETERNAL]";
        if (inHeat)
            std::cout << " [" << tr("Birahi", "Heat") << "]";
        if (pregnant)
            std::cout << " [" << tr("Hamil", "Pregnant") << " " << gestationWeeks << "/9]";
        if (nursing)
            std::cout << " [" << tr("Menyusui", "Nursing") << "]";
        if (hasDisease())
            std::cout << " [" << diseaseToStr(disease) << "]";
        std::cout << "\n    " << tr("Makan", "Hunger") << ":" << hunger << "% "
                  << tr("Minum", "Thirst") << ":" << thirst << "% "
                  << tr("Bersih", "Clean") << ":" << cleanliness << "% "
                  << tr("Sehat", "Health") << ":" << health << "% "
                  << tr("Stres", "Stress") << ":" << stress << "% "
                  << "Bond:" << bondWithOwner << "% "
                  << "Trauma:" << trauma << "%\n";
    }
};

// ================== GAME ==================
class CatEmpireGame
{
private:
    const std::string defaultSaveFile = "catempire_v4_save.txt";
    const std::string defaultExportFile = "catempire_v4_export.txt";

    int totalWeeksElapsed = 0;
    int money = 1500;
    int foodStock = 40;
    int waterStock = 45;
    int preyPool = 18;
    int nextCatId = 1;
    int autoNameCounter = 1;
    bool showAllCats = true;
    bool cheatUnlimitedCoins = false;

    std::map<std::string, bool> achievements;
    struct GlobalStats
    {
        int births = 0, adopted = 0, rescued = 0, duelWins = 0, huntWins = 0;
        int vaccinated = 0, cured = 0, revived = 0, legacies = 0;
        int friendships = 0, rivalries = 0, deaths = 0;
        int euthanized = 0, neglect = 0, accidents = 0;
        int killedByUser = 0, killedByCat = 0;
    } stats;
    Weather weather = Weather::Clear;
    std::string currentEventName;
    std::string currentEventDesc;
    bool eventDiscount = false;
    bool eventAdoptBonus = false;

    Equipment eq;
    std::vector<Cat> cats;
    std::vector<FallenCatRecord> fallenCats;
    std::mt19937 rng;

    Cat *findCatById(int id)
    {
        for (auto &c : cats)
            if (c.id == id)
                return &c;
        return nullptr;
    }
    const Cat *findCatByIdConst(int id) const
    {
        for (const auto &c : cats)
            if (c.id == id)
                return &c;
        return nullptr;
    }
    // v4.2: Semua fitur dapat digunakan pada kucing domestik, stray, maupun feral.
    // Asal kucing hanya memengaruhi perilaku/statistik, bukan hak akses fitur.
    bool requireOwned(Cat *c, const std::string &actionName)
    {
        (void)actionName;
        if (!c)
        {
            std::cout << "  [!] " << tr("ID tidak ditemukan", "ID not found") << "\n";
            return false;
        }
        return true;
    }
    bool offerAdoption(Cat &c, const std::string &defaultAsal)
    {
        std::cout << "\n  " << c.name << " (" << sexToStr(c.sex) << ", " << colorToStr(c.color) << ", " << breedToStr(c.breed) << ")\n"
                  << "  " << tr("Adopsi jadi Milikmu?", "Adopt as yours?") << " (1=Ya, 2=Biarkan liar): ";
        int opt = promptInt("");
        if (opt == 1)
        {
            c.origin = Origin::Domestic;
            if (c.temperament.primary == Temperament::Affectionate)
                c.trust = std::min(c.maxTrustCap(), c.trust + 10);
            c.stress = std::max(0, c.stress - 10);
            c.bondWithOwner = 20;
            stats.adopted++;
            std::cout << "  -> [ADOPTI] " << c.name << "\n";
            c.addDiary(tr("Aku diadopsi!", "I got adopted!"), totalWeeksElapsed);
            return true;
        }
        return false;
    }
    bool offerAdoptionGroup(const std::vector<int> &catIds, const std::string &groupLabel)
    {
        if (catIds.empty())
            return false;
        std::cout << "\n  " << groupLabel << " (" << catIds.size() << " "
                  << tr("kucing", "cats") << ")\n"
                  << "  " << tr("Adopsi semuanya atau biarkan tetap di alam/jalanan?", "Adopt everyone or leave them in the wild/on the streets?")
                  << " (1=Adopsi semua, 2=Biarkan): ";
        int opt = promptInt("");
        if (opt != 1)
        {
            std::cout << "  -> " << tr("Mereka tetap tidak diadopsi.", "They remain unadopted.") << "\n";
            return false;
        }
        int adoptedCount = 0;
        for (int catId : catIds)
        {
            Cat *c = findCatById(catId);
            if (!c || c->isOwned())
                continue;
            c->origin = Origin::Domestic;
            if (c->temperament.primary == Temperament::Affectionate)
                c->trust = std::min(c->maxTrustCap(), c->trust + 10);
            c->stress = std::max(0, c->stress - 10);
            c->bondWithOwner = 20;
            c->addDiary(tr("Aku diadopsi!", "I got adopted!"), totalWeeksElapsed);
            ++stats.adopted;
            ++adoptedCount;
        }
        std::cout << "  -> [ADOPSI] " << adoptedCount << " " << tr("kucing", "cats") << "\n";
        return adoptedCount > 0;
    }

    bool hasAdultMentor() const
    {
        for (const auto &c : cats)
            if (!c.isKitten() && c.health >= 50 && c.litterSkill >= 70)
                return true;
        return false;
    }

    CoatColor promptChooseCoatColor()
    {
        std::cout << "  " << tr("Pilih Warna", "Choose Color") << " (1-24):\n";
        for (int i = 0; i < 24; ++i)
        {
            std::cout << "  " << std::setw(2) << (i + 1) << ". " << colorToStr(static_cast<CoatColor>(i));
            if ((i + 1) % 4 == 0)
                std::cout << "\n";
        }
        int cOpt = promptInt("  #: ");
        cOpt = std::clamp(cOpt, 1, 24);
        return static_cast<CoatColor>(cOpt - 1);
    }
    Breed promptChooseBreed()
    {
        std::cout << "  " << tr("Pilih Ras", "Choose Breed") << ":\n";
        for (int i = 0; i < 8; ++i)
            std::cout << "  " << (i + 1) << ". " << breedToStr(static_cast<Breed>(i)) << "\n";
        int bOpt = promptInt("  #: ");
        bOpt = std::clamp(bOpt, 1, 8);
        return static_cast<Breed>(bOpt - 1);
    }
    int promptQuantity(const std::string &label, int unitPrice, int maxAllowed = 999)
    {
        int qty = promptInt("  " + tr("Jumlah ", "Amount ") + label + " (" + std::to_string(unitPrice) + tr(" koin/unit, 0=batal): ", " coins/unit, 0=cancel): "));
        if (qty <= 0)
            return 0;
        if (qty > maxAllowed)
            qty = maxAllowed;
        long long totalCost = static_cast<long long>(qty) * unitPrice;
        if (!cheatUnlimitedCoins && totalCost > money)
        {
            std::cout << "  [!] " << tr("Koin tidak cukup", "Not enough coins") << "\n";
            return 0;
        }
        if (!cheatUnlimitedCoins)
            money -= static_cast<int>(totalCost);
        return qty;
    }

    void checkAchievements()
    {
        struct Ach
        {
            std::string id, name, desc;
            int reward;
            std::function<bool()> check;
        };
        std::vector<Ach> list = {
            {"first_cat", "Kucing Pertama", "Punya 1 kucing", 100, [this]
             { return cats.size() >= 1; }},
            {"ten_cats", "Kolektor Kucing", "Punya 10 kucing", 200, [this]
             { return cats.size() >= 10; }},
            {"fifty_cats", "Legenda Koloni", "Punya 50 kucing", 1000, [this]
             { return cats.size() >= 50; }},
            {"first_birth", "Peternak Pemula", "1 anak lahir", 100, [this]
             { return stats.births >= 1; }},
            {"first_duel", "Duelist Pemula", "1 duel menang", 50, [this]
             { return stats.duelWins >= 1; }},
            {"first_hunt", "Pemburu Pemula", "1 berburu sukses", 50, [this]
             { return stats.huntWins >= 1; }},
            {"first_vaccine", "Dokter Pemula", "Vaksin 1 kucing", 100, [this]
             { return stats.vaccinated >= 1; }},
            {"all_colors", "Kolektor Warna", "Punya 16 warna", 1000, [this]
             {
                 std::set<int> cs;
                 for (auto &c : cats)
                     cs.insert((int)c.color);
                 return cs.size() >= 16;
             }},
            {"all_breeds", "Kolektor Ras", "Punya 8 ras", 1000, [this]
             {
                 std::set<int> bs;
                 for (auto &c : cats)
                     bs.insert((int)c.breed);
                 return bs.size() >= 8;
             }},
            {"first_eternal", "Abadi", "Set 1 kucing eternal", 200, [this]
             {
                 for (auto &c : cats)
                     if (c.eternal)
                         return true;
                 return false;
             }},
            {"first_revive", "Penakluk Maut", "Hidupkan 1 kucing", 200, [this]
             { return stats.revived >= 1; }},
            {"first_rescue", "Penyelamat", "Rescue 1 kucing", 100, [this]
             { return stats.rescued >= 1; }},
            {"first_cured", "Tabib", "Sembuhkan 1 kucing", 100, [this]
             { return stats.cured >= 1; }},
            {"first_legacy", "Warisan", "Terima warisan", 150, [this]
             { return stats.legacies >= 1; }},
            {"first_friend", "Sahabat Kucing", "1 persahabatan", 100, [this]
             { return stats.friendships >= 1; }},
            {"survive_year", "Satu Tahun", "48 minggu", 500, [this]
             { return totalWeeksElapsed >= 48; }},
            {"rich", "Kaya Raya", "10000 koin", 500, [this]
             { return money >= 10000; }},
            // v4.0
            {"first_kill", "Pembunuh", "1 kucing dibunuh", 100, [this]
             { return stats.killedByUser >= 1; }},
            {"ten_kill", "Maut", "10 kucing dibunuh", 500, [this]
             { return stats.killedByUser >= 10; }},
            {"first_euth", "Euthanasia", "1 euthanasia", 50, [this]
             { return stats.euthanized >= 1; }},
            {"first_neglect", "Neglect", "1 kucing neglect", 50, [this]
             { return stats.neglect >= 1; }},
            {"first_accident", "Kecelakaan", "1 kucing mati kecelakaan", 50, [this]
             { return stats.accidents >= 1; }},
            {"first_catkill", "Dibunuh Kucing", "1 kucing dibunuh kucing lain", 100, [this]
             { return stats.killedByCat >= 1; }},
            {"first_hug", "Pelukan Pertama", "Peluk 1 kucing", 50, [this]
             {
                 for (auto &c : cats)
                     if (c.bondWithOwner >= 70)
                         return true;
                 return false;
             }},
            {"first_trauma", "Trauma", "1 kucing trauma", 100, [this]
             {
                 for (auto &c : cats)
                     if (c.trauma >= 50)
                         return true;
                 return false;
             }},
        };
        for (auto &a : list)
        {
            if (!achievements[a.id] && a.check())
            {
                achievements[a.id] = true;
                if (!cheatUnlimitedCoins)
                    money += a.reward;
                std::cout << "  🏆 " << a.name << " — " << a.desc << " (+" << a.reward << " " << tr("koin", "coins") << ")\n";
            }
        }
    }

    // ========== v4.0 KILL CAT SYSTEM ==========
    bool killCat(int catId, const std::string &cause, const std::string &statKey)
    {
        for (size_t i = 0; i < cats.size(); ++i)
        {
            if (cats[i].id == catId)
            {
                if (cats[i].eternal)
                {
                    std::cout << "  [ETERNAL] " << cats[i].name << " " << tr("tidak bisa mati", "cannot die") << "\n";
                    return false;
                }
                FallenCatRecord rec;
                rec.originalId = cats[i].id;
                rec.name = cats[i].name;
                rec.sex = cats[i].sex;
                rec.origin = cats[i].origin;
                rec.genotype = cats[i].genotype;
                rec.color = cats[i].color;
                rec.temperament = cats[i].temperament;
                rec.ageWeeks = cats[i].ageWeeks;
                rec.neutered = cats[i].neutered;
                rec.vaccinated = cats[i].vaccinated;
                rec.motherName = cats[i].motherName;
                rec.fatherName = cats[i].fatherName;
                rec.causeOfDeath = cause;
                rec.diedOnDate = formatCalendarDate(totalWeeksElapsed);
                rec.breed = cats[i].breed;
                fallenCats.push_back(rec);
                cats.erase(cats.begin() + (long)i);
                stats.deaths++;
                if (statKey == "euthanized")
                    stats.euthanized++;
                else if (statKey == "neglect")
                    stats.neglect++;
                else if (statKey == "accidents")
                    stats.accidents++;
                else if (statKey == "killedByUser")
                    stats.killedByUser++;
                else if (statKey == "killedByCat")
                    stats.killedByCat++;
                return true;
            }
        }
        return false;
    }

    // ========== v4.0 ROLEPLAY INTERACTION ==========
    void roleplayMenu()
    {
        int id = promptInt("ID: ");
        Cat *c = findCatById(id);
        if (!c)
            return;
        if (!requireOwned(c, "roleplay"))
            return;
        std::cout << "\n=== ROLEPLAY: " << c->name << " (ALL ORIGINS) ===\n"
                  << "Bond: " << c->bondWithOwner << "/100 · Trauma: " << c->trauma
                  << "/100 · Trust: " << c->trust << "%\n"
                  << "1. " << tr("Elus kepala", "Pet head") << " (Bond +5)\n"
                  << "2. " << tr("Ajak bicara", "Talk") << " (Bond +3)\n"
                  << "3. " << tr("Peluk", "Hug") << " (Bond +12, butuh trauma <60)\n"
                  << "4. " << tr("Marahi", "Scold") << " (Bond -15)\n"
                  << "5. " << tr("Pukul", "Hit") << " (Bond -40, Health -25)\n"
                  << "0. " << tr("Batal", "Cancel") << "\n";
        int opt = promptInt(tr("Pilih: ", "Choose: "));
        if (opt == 1)
            c->roleplayPet();
        else if (opt == 2)
            c->roleplayTalk();
        else if (opt == 3)
            c->roleplayHug();
        else if (opt == 4)
            c->roleplayScold();
        else if (opt == 5)
            c->roleplayHit();
    }

    void roleplayDuel(Cat *a, Cat *b)
    {
        if (a->isKitten() || b->isKitten() || a->isNeonatal() || b->isNeonatal())
        {
            std::cout << "  [!] " << tr("Kitten tidak boleh duel", "Kittens cannot duel") << "\n";
            return;
        }
        if (a->pregnant || b->pregnant || a->nursing || b->nursing)
        {
            std::cout << "  [!] " << tr("Induk hamil/menyusui dilarang duel", "Pregnant/nursing cannot duel") << "\n";
            return;
        }
        std::cout << "\n=== ROLEPLAY DUEL: " << a->name << " vs " << b->name << " ===\n";
        std::cout << "[NARASI] " << a->name << " " << tr("mendesis. ", "hisses. ")
                  << b->name << " " << tr("memutar telinga.", "flattens ears.") << "\n";
        std::cout << "\n"
                  << tr("Babak 1 - Pembukaan", "Round 1 - Opening") << ":\n"
                  << "1. " << tr("Mendekat pelan", "Approach slowly") << "\n"
                  << "2. " << tr("Langsung serang", "Attack!") << "\n"
                  << "3. " << tr("Bertahan", "Defend") << "\n"
                  << "4. " << tr("Tawarkan damai", "Offer peace") << "\n";
        int t1 = promptInt(tr("Pilih: ", "Choose: "));
        if (t1 == 4)
        {
            if ((int)(rng() % 100) < 40)
            {
                std::cout << "  " << tr("Damai! Mereka jadi teman.", "Peace! They become friends.") << "\n";
                if (std::find(a->friends.begin(), a->friends.end(), b->id) == a->friends.end())
                    a->friends.push_back(b->id);
                if (std::find(b->friends.begin(), b->friends.end(), a->id) == b->friends.end())
                    b->friends.push_back(a->id);
                stats.friendships++;
                return;
            }
            std::cout << "  " << tr("Masih marah, lanjut!", "Still angry, continue!") << "\n";
        }
        std::cout << "\n"
                  << tr("Babak 2 - Pertukaran", "Round 2 - Exchange") << ":\n"
                  << "1. " << tr("Serangan balik", "Counterattack") << "\n"
                  << "2. " << tr("Hindari & serang samping", "Dodge & flank") << "\n"
                  << "3. " << tr("Kunci posisi", "Lock position") << "\n"
                  << "4. " << tr("Menyerah", "Surrender") << "\n";
        int t2 = promptInt(tr("Pilih: ", "Choose: "));
        if (t2 == 4)
        {
            a->health = std::max(5, a->health - 10);
            std::cout << "  -> " << tr("Duel selesai.", "Duel ends.") << "\n";
            return;
        }
        std::cout << "\n"
                  << tr("Babak 3 - Penentuan", "Round 3 - Final") << ":\n"
                  << "1. " << tr("Serangan terakhir (FATAL!)", "Final attack (FATAL!)") << "\n"
                  << "2. " << tr("Tawarkan damai", "Offer peace") << "\n"
                  << "3. " << tr("Tunggu sampai menyerah", "Wait until surrender") << "\n";
        int t3 = promptInt(tr("Pilih: ", "Choose: "));
        auto power = [](const Cat &c)
        {
            int p = 30 + c.huntingSkill / 2;
            if (c.temperament.primary == Temperament::Hunter)
                p += 25;
            if (c.temperament.secondary == Temperament::Hunter)
                p += 12;
            if (c.origin == Origin::Feral)
                p += 15;
            p += c.health / 4 - c.stress / 5;
            return std::clamp(p, 5, 150);
        };
        int pa = power(*a), pb = power(*b);
        bool aWins = (int)(rng() % (pa + pb)) < pa;
        Cat *win = aWins ? a : b;
        Cat *lose = aWins ? b : a;
        if (t3 == 1)
        {
            std::cout << "[NARASI] " << win->name << " " << tr("menerjang! Cakar ke leher ", "lunges! Claw to neck of ")
                      << lose->name << "!\n";
            if (!lose->eternal)
            {
                killCat(lose->id, std::string(tr("duel fatal melawan ", "fatal duel vs ")) + win->name, "killedByCat");
                std::cout << "  💀 " << lose->name << " " << tr("MATI!", "DEAD!") << "\n";
            }
            win->statDuelWins++;
            win->stress = std::min(100, win->stress + 30);
            win->trauma = std::min(100, win->trauma + 25);
        }
        else if (t3 == 2)
        {
            std::cout << "  -> " << tr("Damai! Mereka jadi teman.", "Peace! They become friends.") << "\n";
            if (std::find(win->friends.begin(), win->friends.end(), lose->id) == win->friends.end())
                win->friends.push_back(lose->id);
            stats.friendships++;
        }
        else
        {
            lose->health = std::max(5, lose->health - 15);
            win->statDuelWins++;
            std::cout << "  -> " << win->name << " " << tr("menang!", "wins!") << "\n";
        }
    }

    // ========== v4.0 ROLEPLAY ORANG TUA ==========
    void motherRoleplayMenu()
    {
        int id = promptInt(tr("ID induk: ", "Mother ID: "));
        Cat *mom = findCatById(id);
        if (!mom)
            return;
        std::vector<Cat *> kids;
        for (auto &c : cats)
            if (c.motherId == mom->id)
                kids.push_back(&c);
        if (kids.empty())
        {
            std::cout << "  [!] " << tr("Tidak ada anak terdaftar", "No registered children") << "\n";
            return;
        }
        std::cout << "\n=== ROLEPLAY INDUK: " << mom->name << " ===\n"
                  << tr("Anak", "Children") << ": ";
        for (auto *k : kids)
            std::cout << k->name << " ";
        std::cout << "\n"
                  << "1. " << tr("Susui anak-anak", "Nurse children") << " (hunger +40)\n"
                  << "2. " << tr("Jilat & bersihkan", "Groom them") << " (clean +30)\n"
                  << "3. " << tr("Jaga dari bahaya", "Guard") << " (trauma -20)\n"
                  << "4. " << tr("Ajari berburu", "Teach to hunt") << " (hunt +10)\n"
                  << "0. " << tr("Batal", "Cancel") << "\n";
        int opt = promptInt(tr("Pilih: ", "Choose: "));
        if (opt == 1)
        {
            for (auto *k : kids)
            {
                k->hunger = std::min(100, k->hunger + 40);
                k->health = std::min(100, k->health + 5);
            }
            mom->hunger = std::max(0, mom->hunger - 15);
            mom->stress = std::min(100, mom->stress + 5);
            std::cout << "  [" << mom->name << "] \"Mrrrr... minum yang banyak, sayangku.\"\n";
            for (auto *k : kids)
                std::cout << "  [" << k->name << "] \"Mew-mew~ susu Ibu hangat!\"\n";
            std::cout << "  -> " << tr("Semua anak kenyang.", "All kittens fed.") << "\n";
        }
        else if (opt == 2)
        {
            for (auto *k : kids)
            {
                k->cleanliness = std::min(100, k->cleanliness + 30);
                k->bondWithOwner = std::min(100, k->bondWithOwner + 5);
            }
            std::cout << "  [" << mom->name << "] \"Mrrr... jangan bergerak, biar Ibu jilat.\"\n";
            std::cout << "  -> " << tr("Bulu anak bersih.", "Kittens cleaned.") << "\n";
        }
        else if (opt == 3)
        {
            for (auto *k : kids)
            {
                k->trauma = std::max(0, k->trauma - 20);
                k->stress = std::max(0, k->stress - 10);
            }
            mom->stress = std::min(100, mom->stress + 15);
            std::cout << "  [" << mom->name << "] \"Grrr... siapa yang berani mendekat!\"\n";
            std::cout << "  -> " << tr("Melindungi anak.", "Protecting kittens.") << "\n";
        }
        else if (opt == 4)
        {
            for (auto *k : kids)
                if (!k->isNeonatal())
                    k->huntingSkill = std::min(100, k->huntingSkill + 10);
            std::cout << "  [" << mom->name << "] \"Lihat, begini cara mengendap... lalu menyergap!\"\n";
            std::cout << "  -> " << tr("Mengajari anak berburu.", "Teaching hunt.") << "\n";
        }
    }

    void fatherRoleplayMenu()
    {
        int id = promptInt(tr("ID ayah: ", "Father ID: "));
        Cat *dad = findCatById(id);
        if (!dad)
            return;
        std::vector<Cat *> kids;
        for (auto &c : cats)
            if (c.fatherId == dad->id)
                kids.push_back(&c);
        if (kids.empty())
        {
            std::cout << "  [!] " << tr("Tidak ada anak terdaftar", "No registered children") << "\n";
            return;
        }
        std::cout << "\n=== ROLEPLAY AYAH: " << dad->name << " ===\n"
                  << tr("Anak", "Children") << ": ";
        for (auto *k : kids)
            std::cout << k->name << " ";
        std::cout << "\n"
                  << "1. " << tr("Jaga sarang", "Guard nest") << "\n"
                  << "2. " << tr("Ajak anak bermain", "Play with kids") << "\n"
                  << "3. " << tr("Berburu untuk keluarga", "Hunt for family") << "\n"
                  << "4. " << tr("Bangun ikatan", "Bond") << "\n"
                  << "0. " << tr("Batal", "Cancel") << "\n";
        int opt = promptInt(tr("Pilih: ", "Choose: "));
        if (opt == 1)
        {
            for (auto *k : kids)
                k->stress = std::max(0, k->stress - 5);
            std::cout << "  [" << dad->name << "] \"Aku di sini. Tidak ada yang menyakiti kalian.\"\n";
        }
        else if (opt == 2)
        {
            for (auto *k : kids)
                if (!k->isNeonatal())
                    k->bondWithOwner = std::min(100, k->bondWithOwner + 8);
            std::cout << "  [" << dad->name << "] \"Ayo, kejar aku!\"\n";
            for (auto *k : kids)
                std::cout << "  [" << k->name << "] \"Mew-mew! Aku ikut!\"\n";
        }
        else if (opt == 3)
        {
            if (dad->energy < 30)
            {
                std::cout << "  [!] " << tr("Kelelahan", "Too tired") << "\n";
                return;
            }
            dad->energy -= 25;
            if ((int)(rng() % 100) < 70)
            {
                foodStock += 2;
                std::cout << "  [" << dad->name << "] \"Mrr-nyam! Aku bawa mangsa!\"\n";
                std::cout << "  -> +2 " << tr("makanan", "food") << "\n";
            }
            else
            {
                std::cout << "  [" << dad->name << "] \"Hiss... mangsanya lolos...\"\n";
            }
        }
        else if (opt == 4)
        {
            for (auto *k : kids)
            {
                k->trauma = std::max(0, k->trauma - 15);
                k->bondWithOwner = std::min(100, k->bondWithOwner + 10);
            }
            std::cout << "  [" << dad->name << "] \"Aku ayahmu. Aku akan selalu ada.\"\n";
            for (auto *k : kids)
                std::cout << "  [" << k->name << "] \"Mew... ayah...\"\n";
        }
    }

    // ========== v4.0 ROLEPLAY KITTEN ==========
    void kittenRoleplayMenu()
    {
        int id = promptInt("ID: ");
        Cat *k = findCatById(id);
        if (!k)
            return;
        if (!k->isKitten())
        {
            std::cout << "  [!] " << tr("Bukan kitten", "Not a kitten") << "\n";
            return;
        }
        std::cout << "\n=== ROLEPLAY KITTEN: " << k->name << " (" << k->ageWeeks << " " << tr("mgg", "wks") << ") ===\n";
        if (k->isNeonatal())
        {
            std::cout << "1. " << tr("Gendong & hangatkan", "Cuddle") << "\n"
                      << "2. " << tr("Susui botol", "Bottle feed") << "\n"
                      << "3. " << tr("Stimulasi buang air", "Stimulate toilet") << "\n"
                      << "4. " << tr("Cek mata", "Check eyes") << "\n"
                      << "0. " << tr("Batal", "Cancel") << "\n";
            int opt = promptInt(tr("Pilih: ", "Choose: "));
            if (opt == 1)
            {
                k->bondWithOwner = std::min(100, k->bondWithOwner + 15);
                k->stress = std::max(0, k->stress - 20);
                k->health = std::min(100, k->health + 5);
                std::cout << "  [Kamu] \"Sini, " << k->name << "... hangat ya?\"\n";
                std::cout << "  [" << k->name << "] \"Mew... mew...\"\n";
            }
            else if (opt == 2)
            {
                if (!eq.hasKittenFormula)
                {
                    std::cout << "  [!] " << tr("Tidak ada formula", "No formula") << "\n";
                    k->hunger = std::max(0, k->hunger - 10);
                    return;
                }
                k->hunger = std::min(100, k->hunger + 40);
                k->thirst = std::min(100, k->thirst + 30);
                k->health = std::min(100, k->health + 5);
                std::cout << "  [" << k->name << "] \"Mew-mew~ enak...\"\n";
            }
            else if (opt == 3)
            {
                k->bladderNeed = 0;
                k->bondWithOwner = std::min(100, k->bondWithOwner + 5);
                std::cout << "  -> " << tr("Stimulasi berhasil", "Stimulate success") << "\n";
            }
            else if (opt == 4)
            {
                if (k->ageWeeks >= 2)
                    std::cout << "  -> " << tr("Mata terbuka", "Eyes open") << "\n";
                else
                    std::cout << "  -> " << tr("Mata tertutup normal", "Eyes closed normal") << "\n";
            }
        }
        else
        {
            std::cout << "1. " << tr("Ajak bermain", "Play") << "\n"
                      << "2. " << tr("Ajari litter box", "Teach litter") << "\n"
                      << "3. " << tr("Biarkan menjelajah", "Explore") << "\n"
                      << "4. " << tr("Tegur jika menggaruk", "Scold scratching") << "\n"
                      << "0. " << tr("Batal", "Cancel") << "\n";
            int opt = promptInt(tr("Pilih: ", "Choose: "));
            if (opt == 1)
            {
                k->huntingSkill = std::min(100, k->huntingSkill + 5);
                k->litterSkill = std::min(100, k->litterSkill + 5);
                k->energy = std::max(0, k->energy - 10);
                k->bondWithOwner = std::min(100, k->bondWithOwner + 10);
                std::cout << "  [" << k->name << "] \"Mew! Aku bisa! Aku bisa!\"\n";
            }
            else if (opt == 2)
            {
                k->litterSkill = std::min(100, k->litterSkill + 15);
                k->cleanliness = std::min(100, k->cleanliness + 10);
                std::cout << "  [" << k->name << "] \"Mew... aku mengerti!\"\n";
            }
            else if (opt == 3)
            {
                k->energy = std::max(0, k->energy - 15);
                k->huntingSkill = std::min(100, k->huntingSkill + 8);
                k->litterSkill = std::min(100, k->litterSkill + 5);
                std::cout << "  [" << k->name << "] \"Mew-mew~ banyak tempat baru!\"\n";
            }
            else if (opt == 4)
            {
                k->bondWithOwner = std::max(0, k->bondWithOwner - 10);
                k->trauma = std::min(100, k->trauma + 10);
                std::cout << "  [Kamu] \"Jangan garuk sofa, " << k->name << "!\"\n";
                std::cout << "  [" << k->name << "] \"Mew... maaf...\"\n";
            }
        }
    }

    // ========== v4.0 KILL MENU ==========
    void killCatMenu()
    {
        std::cout << "\n=== 💀 KILL CAT ===\n"
                  << "⚠️ " << tr("Simulasi fiksi.", "Fiction simulation.") << "\n";
        int id = promptInt(tr("ID kucing: ", "Cat ID: "));
        Cat *c = findCatById(id);
        if (!c)
            return;
        if (!requireOwned(c, "kill"))
            return;
        if (c->eternal)
        {
            std::cout << "  [ETERNAL] " << c->name << " " << tr("tidak bisa mati", "cannot die") << "\n";
            return;
        }
        std::cout << tr("Target", "Target") << ": " << c->name << " (" << c->ageWeeks << " " << tr("mgg", "wks") << ")\n"
                  << "1. " << tr("Euthanasia (suntik mati)", "Euthanasia") << "\n"
                  << "2. " << tr("Neglect (biarkan kelaparan)", "Neglect") << "\n"
                  << "3. " << tr("Beri susu sapi (keracunan)", "Cow milk (poisoning)") << "\n";
        if (c->isKitten())
        {
            std::cout << "4. " << tr("Susu terlentang (tersedak)", "Supine milk (choking)") << "\n"
                      << "5. " << tr("Makan litter clump (sumbatan)", "Eat litter clump") << "\n";
        }
        std::cout << "6. " << tr("Biarkan sakit", "Let sick") << "\n"
                  << "7. " << tr("Duel fatal (dengan kucing lain)", "Fatal duel") << "\n"
                  << "8. " << tr("Jatuh dari ketinggian", "Fall from height") << "\n"
                  << "0. " << tr("Batal", "Cancel") << "\n";
        int opt = promptInt(tr("Pilih: ", "Choose: "));
        std::string cause, statKey;
        switch (opt)
        {
        case 1:
            cause = "euthanasia";
            statKey = "euthanized";
            break;
        case 2:
            cause = "neglect (kelaparan)";
            statKey = "neglect";
            break;
        case 3:
            cause = "keracunan susu sapi";
            statKey = "accidents";
            break;
        case 4:
            cause = "tersedak susu (terlentang)";
            statKey = "accidents";
            break;
        case 5:
            cause = "sumbatan litter box";
            statKey = "accidents";
            break;
        case 6:
        {
            if (c->hasDisease())
            {
                c->health = 0;
                cause = std::string("penyakit ") + diseaseToStr(c->disease);
                statKey = "accidents";
            }
            else
            {
                std::vector<Disease> possible = {Disease::Flu, Disease::Parasite, Disease::FIP, Disease::Panleukopenia};
                c->disease = possible[rng() % possible.size()];
                c->diseaseWeeks = 0;
                c->health = std::max(5, c->health - 20);
                std::cout << "  -> " << c->name << " " << tr("sakit", "sick") << ": " << diseaseToStr(c->disease) << "\n";
                return;
            }
            break;
        }
        case 7:
        {
            std::vector<Cat *> opps;
            for (auto &x : cats)
                if (x.id != c->id && !x.isKitten() && !x.pregnant && !x.nursing)
                    opps.push_back(&x);
            if (opps.empty())
            {
                std::cout << "  [!] " << tr("Tidak ada lawan", "No opponent") << "\n";
                return;
            }
            Cat *opp = opps[rng() % opps.size()];
            std::cout << "  [" << opp->name << "] \"Grrr...\"\n";
            if ((int)(rng() % 100) < 70 || c->isKitten())
            {
                cause = std::string("duel melawan ") + opp->name;
                statKey = "killedByCat";
            }
            else
            {
                c->health = std::max(5, c->health - 30);
                opp->health = std::max(5, opp->health - 20);
                std::cout << "  -> " << c->name << " " << tr("bertahan", "survived") << "\n";
                return;
            }
            break;
        }
        case 8:
            cause = "jatuh dari ketinggian";
            statKey = "accidents";
            break;
        default:
            return;
        }
        std::cout << "  [Kamu] (" << tr("Membunuh ", "Killing ") << c->name << "...)\n";
        std::cout << "  [" << c->name << "] \"Mew... mew...\"\n";
        killCat(c->id, cause, statKey);
        std::cout << "  💀 " << c->name << " " << tr("mati:", "died:") << " " << cause << "\n";
    }

    // ========== EXISTING MENUS ==========
    void feedAndDrinkMenu()
    {
        std::cout << "\n1. " << tr("Satu", "One") << "\n2. " << tr("SEMUA", "ALL") << "\n0. " << tr("Batal", "Cancel") << "\n";
        int opt = promptInt(tr("Pilih: ", "Choose: "));
        if (opt == 1)
        {
            int id = promptInt("ID: ");
            Cat *c = findCatById(id);
            if (requireOwned(c, "feed"))
                c->feedAndDrink(foodStock, waterStock, eq.hasKittenFormula);
        }
        else if (opt == 2)
        {
            int cnt = 0;
            for (auto &c : cats)
                if (c.feedAndDrink(foodStock, waterStock, eq.hasKittenFormula, true))
                    cnt++;
            std::cout << "  -> " << cnt << " " << tr("diproses", "processed") << "\n";
        }
    }
    void batheMenu()
    {
        std::cout << "\n1. " << tr("Satu", "One") << "\n2. " << tr("SEMUA", "ALL") << "\n0. Batal\n";
        int opt = promptInt(tr("Pilih: ", "Choose: "));
        if (opt == 1)
        {
            int id = promptInt("ID: ");
            Cat *c = findCatById(id);
            if (requireOwned(c, "bath"))
                c->batheAndGroom(eq);
        }
        else if (opt == 2)
        {
            int cnt = 0;
            for (auto &c : cats)
                if (c.batheAndGroom(eq, true))
                    cnt++;
            std::cout << "  -> " << cnt << "\n";
        }
    }
    void toiletMenu()
    {
        std::cout << "\n1. Satu 2. SEMUA 0. Batal\n";
        int opt = promptInt("");
        if (opt == 1)
        {
            int id = promptInt("ID: ");
            Cat *c = findCatById(id);
            if (requireOwned(c, "toilet"))
                c->useOrStimulateToilet(eq);
        }
        else if (opt == 2)
        {
            if (eq.litterCleanliness < 40 && (cheatUnlimitedCoins || money >= 20))
            {
                if (!cheatUnlimitedCoins)
                    money -= 20;
                eq.litterCleanliness = 100;
            }
            int cnt = 0;
            for (auto &c : cats)
                if (c.useOrStimulateToilet(eq, true))
                    cnt++;
            std::cout << "  -> " << cnt << "\n";
        }
    }
    void playMenu()
    {
        std::cout << "\n1. Satu 2. SEMUA 0. Batal\n";
        int opt = promptInt("");
        if (opt == 1)
        {
            int id = promptInt("ID: ");
            Cat *c = findCatById(id);
            if (requireOwned(c, "play"))
                c->interactPlay(eq);
        }
        else if (opt == 2)
        {
            int cnt = 0;
            for (auto &c : cats)
                if (c.interactPlay(eq, true))
                    cnt++;
            std::cout << "  -> " << cnt << "\n";
        }
    }
    void vetMenu()
    {
        std::cout << "\n1. Check-up/Vaksin/Steril 2. Sembuhkan 3. Check-up ALL 0. Batal\n";
        int opt = promptInt("");
        if (opt == 1)
        {
            int id = promptInt("ID: ");
            Cat *c = findCatById(id);
            if (!requireOwned(c, "vet"))
                return;
            std::cout << "1. Check-up (50) 2. Vaksin (90) 3. Steril (" << (c->sex == Sex::Female ? 140 : 100) << ")\n";
            int sub = promptInt("");
            if (sub == 1)
                c->vetQuickCheckup(money, eq);
            else if (sub == 2)
            {
                c->vaccinate(money);
                stats.vaccinated++;
            }
            else if (sub == 3)
                c->sterilize(money);
        }
        else if (opt == 2)
        {
            int id = promptInt("ID: ");
            Cat *c = findCatById(id);
            if (!requireOwned(c, "cure"))
                return;
            if (!c->hasDisease())
            {
                std::cout << "  [i] " << tr("Tidak sakit", "Not sick") << "\n";
                return;
            }
            int cost = diseaseCureCost(c->disease);
            std::cout << "  " << diseaseToStr(c->disease) << ", cost: " << cost << "\n";
            if (!cheatUnlimitedCoins && money < cost)
                return;
            if (!cheatUnlimitedCoins)
                money -= cost;
            c->disease = Disease::None;
            c->diseaseWeeks = 0;
            c->health = std::min(100, c->health + 20);
            stats.cured++;
            std::cout << "  -> " << c->name << " " << tr("disembuhkan!", "cured!") << "\n";
        }
        else if (opt == 3)
        {
            int cnt = 0;
            for (auto &c : cats)
                if (c.vetQuickCheckup(money, eq, true))
                    cnt++;
            std::cout << "  -> " << cnt << "\n";
        }
    }

    void interactiveBreedCats()
    {
        int idA = promptInt("ID 1: ");
        int idB = promptInt("ID 2: ");
        Cat *a = findCatById(idA);
        Cat *b = findCatById(idB);
        if (!a || !b || a->id == b->id)
            return;
        Cat *female = (a->sex == Sex::Female) ? a : ((b->sex == Sex::Female) ? b : nullptr);
        Cat *male = (a->sex == Sex::Male) ? a : ((b->sex == Sex::Male) ? b : nullptr);
        if (!female || !male)
        {
            std::cout << "  [!] " << tr("Butuh 1J + 1B", "Need 1M + 1F") << "\n";
            return;
        }
        if (!female->canBreed() || !male->canBreed())
        {
            std::cout << "  [!] " << tr("Syarat tidak terpenuhi", "Reqs not met") << "\n";
            return;
        }
        if (!female->inHeat)
        {
            std::cout << "  [!] " << female->name << " " << tr("belum birahi", "not in heat") << "\n";
            return;
        }
        int chemistry = 55;
        std::cout << "1. " << tr("Mainkan jantan", "Play male") << "\n2. " << tr("Mainkan betina", "Play female") << "\n";
        int role = promptInt(tr("Pilih: ", "Choose: "));
        if (role == 1)
        {
            std::cout << "1. Lembut 2. Agresif 3. Gosok pipi\n";
            int s1 = promptInt("");
            if (s1 == 1 || s1 == 3)
                chemistry += 18;
            else
                chemistry -= 10;
            std::cout << "1. Lembut 2. Terburu-buru\n";
            int s2 = promptInt("");
            if (s2 == 1)
                chemistry += 20;
            else
                chemistry -= 8;
        }
        else
        {
            std::cout << "1. Calling 2. Amati 3. Lordosis\n";
            int s1 = promptInt("");
            if (s1 == 1 || s1 == 3)
                chemistry += 20;
            else
                chemistry += 5;
            std::cout << "1. Tenang 2. Gelisah\n";
            int s2 = promptInt("");
            if (s2 == 1)
                chemistry += 18;
            else
                chemistry -= 12;
        }
        int fc = std::clamp(chemistry, 35, 96);
        std::uniform_int_distribution<int> roll(1, 100);
        if (roll(rng) <= fc)
        {
            female->pregnant = true;
            female->gestationWeeks = 0;
            female->inHeat = false;
            female->mateId = male->id;
            female->mateName = male->name;
            std::cout << "  [♥] " << female->name << " " << tr("HAMIL", "PREGNANT") << " (" << fc << "%)\n";
        }
        else
        {
            std::cout << "  [!] " << tr("Gagal", "Failed") << " (" << fc << "%)\n";
        }
    }

    void processBirthEvents(const std::vector<BirthEvent> &birthQueue, bool autoName = false)
    {
        std::uniform_int_distribution<int> litterDist(2, 4);
        std::uniform_int_distribution<int> sexDist(0, 1);
        for (const auto &ev : birthQueue)
        {
            int count = litterDist(rng);
            stats.births += count;
            std::cout << "  [+] " << ev.motherName << " " << tr("melahirkan", "gave birth to") << " " << count << " " << tr("anak", "kittens") << "\n";
            for (int i = 0; i < count; ++i)
            {
                Sex cSex = (sexDist(rng) == 0) ? Sex::Male : Sex::Female;
                CoatGenotype cGeno = inheritCoatGenotype(cSex, ev.sireGeno, ev.damGeno, rng);
                TemperamentProfile cTemp = inheritTemperament(ev.sireTemp, ev.damTemp, ev.damWasStressed, rng);
                Breed cBreed = inheritBreed(ev.sireBreed, ev.damBreed, rng);
                std::string defName = "Kitten-" + std::to_string(autoNameCounter++);
                std::string chosenName = defName;
                if (!autoName)
                {
                    chosenName = promptName(tr("Nama anak #", "Kitten name #") + std::to_string(i + 1) + " (" + defName + "): ", defName);
                }
                Cat newCat(nextCatId++, chosenName, cSex, Origin::Domestic, cGeno, cTemp, 0, ev.motherName, ev.fatherName, cBreed);
                newCat.motherId = ev.damId;
                newCat.fatherId = ev.sireId;
                Cat *dam = findCatById(ev.damId);
                if (dam && dam->statLifetimeWeeks >= 48)
                {
                    newCat.legacyHealth = 10;
                    stats.legacies++;
                }
                cats.push_back(newCat);
            }
        }
    }

    void autoMaintainDuringTimeSkip()
    {
        if (eq.litterCleanliness < 40 && (cheatUnlimitedCoins || money >= 20))
        {
            if (!cheatUnlimitedCoins)
                money -= 20;
            eq.litterCleanliness = 100;
        }
        for (auto &c : cats)
        {
            bool neonateUnsupported = c.isNeonatal() && !eq.hasKittenFormula && !c.nursing;
            if (c.hunger < 55 && foodStock > 0 && !neonateUnsupported)
            {
                foodStock--;
                c.hunger = std::min(100, c.hunger + 40);
            }
            if (c.thirst < 55 && waterStock > 0 && !neonateUnsupported)
            {
                waterStock--;
                c.thirst = std::min(100, c.thirst + 45);
            }
            if (c.health < 60 && eq.medicineStock > 0)
            {
                eq.medicineStock--;
                c.health = std::min(100, c.health + 40);
            }
            if (c.cleanliness < 50 && !c.isNeonatal())
                c.cleanliness = std::min(100, c.cleanliness + 40);
            if (c.stress > 60)
                c.stress = std::max(0, c.stress - 12);
            if (c.bladderNeed >= 60 && eq.litterBoxes > 0 && eq.litterCleanliness >= 25)
            {
                c.bladderNeed = 10;
                eq.litterCleanliness = std::max(0, eq.litterCleanliness - 3);
            }
        }
    }

    void advanceTimeWeeks(int weeksToAdvance)
    {
        bool isMultiWeek = (weeksToAdvance > 1);
        int deathCount = 0;
        eventDiscount = false;
        eventAdoptBonus = false;
        for (int step = 0; step < weeksToAdvance; ++step)
        {
            if (isMultiWeek)
                autoMaintainDuringTimeSkip();
            totalWeeksElapsed++;
            Season season = seasonFromWeek(totalWeeksElapsed);
            if ((int)(rng() % 100) < 30)
                weather = static_cast<Weather>(rng() % 4);
            if (!isMultiWeek && (int)(rng() % 100) < 15)
                triggerRandomEvent();
            int preyAdd = (season == Season::Summer) ? 5 : 3;
            preyPool = std::min(30, preyPool + preyAdd);
            bool mentor = hasAdultMentor();
            std::vector<BirthEvent> birthQueue;
            if (!isMultiWeek)
            {
                std::cout << "\n=== " << formatCalendarDate(totalWeeksElapsed) << " · " << seasonIcon(season) << " " << seasonToStr(season) << " · " << weatherToStr(weather) << " ===\n";
            }
            const Cat *fallbackMale = nullptr;
            for (const auto &c : cats)
            {
                if (c.sex == Sex::Male && !c.neutered)
                {
                    fallbackMale = &c;
                    break;
                }
            }
            std::vector<Cat> survivors;
            for (auto &c : cats)
            {
                const Cat *sirePtr = (c.mateId != -1) ? findCatByIdConst(c.mateId) : fallbackMale;
                if (!sirePtr)
                    sirePtr = fallbackMale;
                std::string deathReason;
                if (c.advanceWeek(rng, eq, mentor, birthQueue, sirePtr, deathReason, season, isMultiWeek))
                {
                    survivors.push_back(c);
                }
                else
                {
                    deathCount++;
                    stats.deaths++;
                    std::string dateStr = formatCalendarDate(totalWeeksElapsed);
                    std::cout << "  [X] " << c.name << " " << tr("meninggal:", "died:") << " " << deathReason << "\n";
                    FallenCatRecord rec;
                    rec.originalId = c.id;
                    rec.name = c.name;
                    rec.sex = c.sex;
                    rec.origin = c.origin;
                    rec.genotype = c.genotype;
                    rec.color = c.color;
                    rec.temperament = c.temperament;
                    rec.ageWeeks = c.ageWeeks;
                    rec.neutered = c.neutered;
                    rec.vaccinated = c.vaccinated;
                    rec.motherName = c.motherName;
                    rec.fatherName = c.fatherName;
                    rec.causeOfDeath = deathReason;
                    rec.diedOnDate = dateStr;
                    rec.breed = c.breed;
                    fallenCats.push_back(rec);
                }
            }
            cats = std::move(survivors);
            // Contagion
            for (auto &c : cats)
            {
                if (!c.hasDisease() || !isDiseaseContagious(c.disease))
                    continue;
                for (auto &other : cats)
                {
                    if (other.id == c.id || other.hasDisease() || other.vaccinated || other.eternal)
                        continue;
                    if ((int)(rng() % 100) < 8)
                    {
                        other.disease = c.disease;
                        other.diseaseWeeks = 0;
                        other.statSickCount++;
                    }
                }
            }
            if (!birthQueue.empty())
                processBirthEvents(birthQueue, isMultiWeek);
        }
        if (isMultiWeek)
        {
            std::cout << "\n-> +" << weeksToAdvance << " " << tr("minggu", "weeks") << "! " << tr("Pop", "Pop") << ": " << cats.size()
                      << (deathCount > 0 ? " (" + std::to_string(deathCount) + " " + tr("mati", "dead") + ")" : "") << "\n";
        }
        checkAchievements();
    }
    void triggerRandomEvent()
    {
        int idx = rng() % 12;
        currentEventName.clear();
        currentEventDesc.clear();
        switch (idx)
        {
        case 0:
            currentEventName = tr("Tamu Datang", "Visitor");
            currentEventDesc = tr("+50 koin", "+50 coins");
            if (!cheatUnlimitedCoins)
                money += 50;
            break;
        case 1:
            currentEventName = tr("Hujan Deras", "Heavy Rain");
            currentEventDesc = tr("Prey -2", "Prey -2");
            preyPool = std::max(0, preyPool - 2);
            break;
        case 2:
            currentEventName = tr("Pasar Murah", "Discount");
            currentEventDesc = tr("50% off", "50% off");
            eventDiscount = true;
            break;
        case 3:
            currentEventName = tr("Anak Ditemukan", "Kitten Found");
            currentEventDesc = "+1 kitten";
            {
                Sex sex = (rng() % 2 == 0) ? Sex::Male : Sex::Female;
                int foundId = nextCatId++;
                Cat k(foundId, "Found-" + std::to_string(foundId), sex, Origin::Domestic,
                      static_cast<CoatColor>(rng() % 24), 4, 0, rng, static_cast<Breed>(rng() % 8));
                cats.push_back(k);
            }
            break;
        case 4:
            currentEventName = tr("Wabah Flu", "Flu Outbreak");
            currentEventDesc = tr("Kucing tidak vaksin sakit", "Unvaccinated sick");
            for (auto &c : cats)
                if (!c.vaccinated && !c.eternal && !c.hasDisease() && (int)(rng() % 100) < 30)
                {
                    c.disease = Disease::Flu;
                    c.diseaseWeeks = 0;
                    c.statSickCount++;
                }
            break;
        case 5:
            currentEventName = tr("Panen Baik", "Good Harvest");
            currentEventDesc = tr("Prey +10", "Prey +10");
            preyPool = std::min(30, preyPool + 10);
            break;
        case 6:
            currentEventName = tr("Pajak", "Tax");
            currentEventDesc = tr("-100", "-100");
            if (!cheatUnlimitedCoins)
                money = std::max(0, money - 100);
            break;
        case 7:
            currentEventName = tr("Hari Adopsi", "Adoption Day");
            currentEventDesc = tr("Diskon rescue", "Rescue discount");
            eventAdoptBonus = true;
            break;
        case 8:
            currentEventName = tr("Bulan Purnama", "Full Moon");
            currentEventDesc = tr("Hunter aktif", "Hunters active");
            break;
        case 9:
            currentEventName = tr("Kunjungan Vet", "Vet Visit");
            currentEventDesc = tr("+10 HP semua", "+10 HP all");
            for (auto &c : cats)
                c.health = std::min(100, c.health + 10);
            break;
        case 10:
            currentEventName = tr("Kucing Hilang", "Lost Cat");
            currentEventDesc = tr("Satu terluka", "One injured");
            {
                std::vector<Cat *> population;
                for (auto &c : cats)
                    population.push_back(&c);
                if (!population.empty())
                {
                    Cat *v = population[rng() % population.size()];
                    if (!v->eternal)
                    {
                        v->health = std::max(5, v->health - 20);
                        v->disease = Disease::Injury;
                        v->diseaseWeeks = 0;
                    }
                }
            }
            break;
        case 11:
            currentEventName = tr("Kucing Tetangga", "Neighbor Cat");
            currentEventDesc = tr("Duel liar vs liar", "Wild duel");
            {
                std::vector<Cat *> wilds;
                for (auto &c : cats)
                    if (!c.isOwned())
                        wilds.push_back(&c);
                if (wilds.size() >= 2)
                {
                    // Wild vs wild
                    Cat *a = wilds[0];
                    Cat *b = wilds[1];
                    bool aW = rng() % 2 == 0;
                    Cat *lose = aW ? b : a;
                    if ((int)(rng() % 100) < 20 && !lose->eternal)
                    {
                        killCat(lose->id, "duel liar vs liar", "killedByCat");
                    }
                    else
                    {
                        lose->health = std::max(5, lose->health - 15);
                    }
                }
            }
            break;
        }
        std::cout << "\n  📢 EVENT: " << currentEventName << " — " << currentEventDesc << "\n";
    }

    void timeAdvanceMenu()
    {
        std::cout << "\n"
                  << formatCalendarDate(totalWeeksElapsed) << " · " << seasonToStr(seasonFromWeek(totalWeeksElapsed)) << " · " << weatherToStr(weather) << "\n"
                  << "1. +1 " << tr("minggu", "week") << "\n2. +4\n3. +48\n0. Batal\n";
        int opt = promptInt(tr("Pilih: ", "Choose: "));
        if (opt == 1)
            advanceTimeWeeks(1);
        else if (opt == 2)
            advanceTimeWeeks(4);
        else if (opt == 3)
            advanceTimeWeeks(48);
    }

    void huntMenu()
    {
        int id = promptInt("ID: ");
        Cat *c = findCatById(id);
        if (!requireOwned(c, "hunt"))
            return;
        Season season = seasonFromWeek(totalWeeksElapsed);
        if (c->huntPrey(rng, foodStock, waterStock, money, preyPool, season))
            stats.huntWins++;
    }
    void rescueMenu()
    {
        std::cout << "\n=== " << tr("RESCUE KUCING", "CAT RESCUE") << " ===\n"
                  << "1. " << tr("Kucing dewasa (Stray/Feral)", "Adult cat (Stray/Feral)") << "\n"
                  << "2. " << tr("Kitten yatim tanpa induk (1-6 ekor)", "Orphan kittens without a mother (1-6)") << "\n"
                  << "3. " << tr("Induk + kittens (1-6 ekor)", "Mother + kittens (1-6)") << "\n"
                  << "4. " << tr("Induk + ayah + kittens (1-6 ekor)", "Mother + father + kittens (1-6)") << "\n"
                  << "5. " << tr("Kucing yang sudah ada tetapi belum diadopsi", "Existing cats that have not been adopted") << "\n"
                  << "0. " << tr("Kembali", "Back") << "\n";
        int mode = promptInt(tr("Pilih: ", "Choose: "));
        if (mode == 0)
            return;

        if (mode == 5)
        {
            std::vector<int> availableIds;
            std::cout << "\n"
                      << tr("Kucing yang belum diadopsi:", "Cats available for adoption:") << "\n";
            for (const auto &c : cats)
            {
                if (c.isOwned())
                    continue;
                availableIds.push_back(c.id);
                std::cout << "  [" << c.id << "] " << c.name << " - "
                          << (c.origin == Origin::Feral ? "Feral" : "Stray") << ", "
                          << (c.sex == Sex::Male ? tr("Jantan", "Male") : tr("Betina", "Female"))
                          << ", " << colorToStr(c.color) << "\n";
            }
            if (availableIds.empty())
            {
                std::cout << "  " << tr("Tidak ada kucing yang belum diadopsi.", "There are no unadopted cats.") << "\n";
                return;
            }
            int id = promptInt(tr("Masukkan ID untuk melihat pilihan adopsi (0=batal): ", "Enter a cat ID to choose adoption (0=cancel): "));
            if (id == 0)
                return;
            Cat *target = findCatById(id);
            if (!target || target->isOwned())
            {
                std::cout << "  [!] " << tr("ID tidak valid atau kucing sudah diadopsi.", "Invalid ID or cat is already adopted.") << "\n";
                return;
            }
            offerAdoption(*target, target->origin == Origin::Feral ? "liar" : "jalanan");
            return;
        }

        if (mode < 1 || mode > 4)
            return;
        int cost = eventAdoptBonus ? 30 : 45;
        if (!cheatUnlimitedCoins && money < cost)
        {
            std::cout << "  [!] " << tr("Koin tidak cukup. Biaya rescue: ", "Not enough coins. Rescue cost: ") << cost << "\n";
            return;
        }
        if (!cheatUnlimitedCoins)
            money -= cost;

        auto pickCol = [this]()
        { return static_cast<CoatColor>(rng() % 24); };
        auto pickSex = [this]()
        { return (rng() % 2 == 0) ? Sex::Male : Sex::Female; };
        auto pickBreed = [this]()
        { return static_cast<Breed>(rng() % 8); };
        auto litterSize = [this]()
        { return 1 + static_cast<int>(rng() % 6); };
        std::vector<int> rescuedIds;
        auto registerRescue = [&](Cat cat)
        {
            rescuedIds.push_back(cat.id);
            cats.push_back(std::move(cat));
            ++stats.rescued;
        };

        if (mode == 1)
        {
            Sex sx = pickSex();
            CoatColor cc = pickCol();
            Origin source = (rng() % 2 == 0) ? Origin::Stray : Origin::Feral;
            int id = nextCatId++;
            std::string nm = promptName(tr("Nama kucing: ", "Cat name: "), "Rescue-" + std::to_string(id));
            Cat cat(id, nm, sx, source, cc, 40 + static_cast<int>(rng() % 180), id, rng, pickBreed());
            registerRescue(std::move(cat));
            offerAdoption(cats.back(), source == Origin::Feral ? "liar" : "jalanan");
        }
        else if (mode == 2)
        {
            int count = litterSize();
            for (int i = 0; i < count; ++i)
            {
                int id = nextCatId++;
                Cat kitten(id, "Orphan-" + std::to_string(id), pickSex(),
                           (rng() % 2 == 0) ? Origin::Stray : Origin::Feral,
                           pickCol(), 1 + static_cast<int>(rng() % 2), i + 1, rng, pickBreed());
                registerRescue(std::move(kitten));
            }
            offerAdoptionGroup(rescuedIds, tr("Kelompok kitten yatim", "Orphan kitten group"));
        }
        else
        {
            int count = litterSize();
            int momId = nextCatId++;
            std::string motherName = "Mother-" + std::to_string(momId);
            Cat mom(momId, motherName, Sex::Female, Origin::Stray, pickCol(),
                    40 + static_cast<int>(rng() % 100), 1, rng, pickBreed());
            mom.nursing = true;
            mom.nursingWeeksLeft = 6;
            CoatGenotype mg = mom.genotype;
            TemperamentProfile mt = mom.temperament;
            Breed mb = mom.breed;
            registerRescue(std::move(mom));

            CoatGenotype dg;
            TemperamentProfile dt;
            Breed db = Breed::Mixed;
            std::string fatherName = "Unknown";
            if (mode == 4)
            {
                int dadId = nextCatId++;
                fatherName = "Father-" + std::to_string(dadId);
                Cat dad(dadId, fatherName, Sex::Male, Origin::Feral, pickCol(),
                        45 + static_cast<int>(rng() % 150), 2, rng, pickBreed());
                dg = dad.genotype;
                dt = dad.temperament;
                db = dad.breed;
                registerRescue(std::move(dad));
            }
            else
            {
                dt.primary = Temperament::Active;
                dt.secondary = Temperament::Affectionate;
            }

            for (int i = 0; i < count; ++i)
            {
                Sex kittenSex = pickSex();
                CoatGenotype cg = inheritCoatGenotype(kittenSex, dg, mg, rng);
                TemperamentProfile ct = inheritTemperament(dt, mt, false, rng);
                Breed cb = (mode == 4) ? inheritBreed(db, mb, rng) : mb;
                int id = nextCatId++;
                Cat kitten(id, "Kitten-" + std::to_string(id), kittenSex, Origin::Stray,
                           cg, ct, 1 + static_cast<int>(rng() % 2), motherName, fatherName, cb);
                kitten.motherId = momId;
                if (mode == 4)
                {
                    // The father is the second rescued member in this family group.
                    kitten.fatherId = rescuedIds[1];
                }
                registerRescue(std::move(kitten));
            }
            offerAdoptionGroup(rescuedIds, mode == 3
                                               ? tr("Induk dan anak-anaknya", "Mother and her kittens")
                                               : tr("Satu keluarga kucing", "Complete cat family"));
        }
        std::cout << "  " << tr("Jumlah kucing yang berhasil di-rescue: ", "Cats successfully rescued: ")
                  << rescuedIds.size() << "\n";
    }

    void fightMenu()
    {
        std::cout << "1. " << tr("Pilih dua kucing (Roleplay)", "Choose any two cats (Roleplay)") << "\n"
                  << "2. " << tr("Kucing pilihan vs kucing lain", "Selected cat vs another cat") << "\n"
                  << "3. " << tr("Dua kucing acak (Tonton)", "Two random cats (Watch)") << "\n";
        int opt = promptInt("");
        if (opt == 1)
        {
            int idA = promptInt("ID A: ");
            int idB = promptInt("ID B: ");
            Cat *a = findCatById(idA);
            Cat *b = findCatById(idB);
            if (a && b && a != b)
                roleplayDuel(a, b);
        }
        else if (opt == 2)
        {
            int idA = promptInt("ID: ");
            Cat *a = findCatById(idA);
            if (!requireOwned(a, ""))
                return;
            Cat *opponent = nullptr;
            for (auto &c : cats)
                if (c.id != a->id)
                {
                    opponent = &c;
                    break;
                }
            if (opponent)
                roleplayDuel(a, opponent);
        }
        else if (opt == 3)
        {
            if (cats.size() < 2)
                return;
            const Cat *a = &cats[0];
            Cat *b = &cats[1];
            std::cout << "  " << a->name << " vs " << b->name << "\n";
            if ((int)(rng() % 100) < 20 && !b->eternal)
            {
                killCat(b->id, "duel liar vs liar", "killedByCat");
                std::cout << "  💀 " << b->name << " MATI!\n";
            }
            else
            {
                b->health = std::max(5, b->health - 15);
            }
        }
    }

    void boostHeatMenu()
    {
        std::vector<Cat *> cands;
        for (auto &c : cats)
            if (c.canBeBoostedToHeat())
                cands.push_back(&c);
        if (cands.empty())
        {
            std::cout << "  [i] None\n";
            return;
        }
        for (size_t i = 0; i < cands.size(); ++i)
            std::cout << "  " << (i + 1) << ". [" << cands[i]->id << "] " << cands[i]->name << "\n";
        int idx = promptInt("0=batal: ");
        if (idx <= 0 || idx > (int)cands.size())
            return;
        if (!cheatUnlimitedCoins && money < 40)
            return;
        if (!cheatUnlimitedCoins)
            money -= 40;
        cands[idx - 1]->inHeat = true;
        cands[idx - 1]->stress = std::min(100, cands[idx - 1]->stress + 10);
        std::cout << "  -> " << cands[idx - 1]->name << " [Birahi]\n";
    }

    void adoptExistingWildMenu()
    {
        std::vector<Cat *> wilds;
        for (auto &c : cats)
            if (!c.isOwned())
                wilds.push_back(&c);
        if (wilds.empty())
            return;
        for (size_t i = 0; i < wilds.size(); ++i)
            std::cout << "  " << (i + 1) << ". [" << wilds[i]->id << "] " << wilds[i]->name << "\n";
        int idx = promptInt("0=batal: ");
        if (idx <= 0 || idx > (int)wilds.size())
            return;
        Cat *target = wilds[idx - 1];
        if (target->isNeonatal() && !target->nursing)
            return;
        if (target->nursing)
            return;
        if (!cheatUnlimitedCoins && money < 60)
            return;
        if (!cheatUnlimitedCoins)
            money -= 60;
        int chance = std::clamp(30 + target->trust, 15, 95);
        if ((int)(rng() % 100) <= chance)
        {
            target->origin = Origin::Domestic;
            target->stress = std::max(0, target->stress - 25);
            target->trust = std::min(target->maxTrustCap(), target->trust + 15);
            target->bondWithOwner = 20;
            stats.adopted++;
            std::cout << "  -> [BERHASIL] " << target->name << " -> Milikmu!\n";
        }
        else
        {
            target->stress = std::min(100, target->stress + 12);
            target->trust = std::max(0, target->trust - 3);
            std::cout << "  -> [GAGAL]\n";
        }
    }

    void eternalCatMenu()
    {
        std::cout << "1. Per ID 2. SEMUA KUCING 3. SEMUA KUCING 4. Nonaktifkan 5. Daftar\n";
        int opt = promptInt("");
        if (opt == 1)
        {
            int id = promptInt("ID: ");
            Cat *c = findCatById(id);
            if (c)
                c->eternal = !c->eternal;
        }
        else if (opt == 2)
        {
            for (auto &c : cats)
                c.eternal = true;
        }
        else if (opt == 3)
        {
            for (auto &c : cats)
                c.eternal = true;
        }
        else if (opt == 4)
        {
            for (auto &c : cats)
                c.eternal = false;
        }
        else if (opt == 5)
        {
            for (const auto &c : cats)
                if (c.eternal)
                    std::cout << "  [" << c.id << "] " << c.name << "\n";
        }
    }

    void cheatMenu()
    {
        std::cout << "1. Toggle unlimited coins: " << (cheatUnlimitedCoins ? "ON" : "OFF") << "\n"
                  << "2. +1000\n3. +10000\n4. Set 999999\n5. Eternal Cat\n0. Back\n";
        int opt = promptInt("");
        if (opt == 1)
            cheatUnlimitedCoins = !cheatUnlimitedCoins;
        else if (opt == 2)
            money += 1000;
        else if (opt == 3)
            money += 10000;
        else if (opt == 4)
            money = 999999;
        else if (opt == 5)
            eternalCatMenu();
    }

    // ========== v3.5 MENUS ==========
    void showAncestryMenu()
    {
        int id = promptInt("ID: ");
        Cat *c = findCatById(id);
        if (!c)
            return;
        std::cout << "\n=== SILSILAH: " << c->name << " ===\n";
        printAncestryTree(*c, 0, 3);
    }
    void printAncestryTree(const Cat &c, int depth, int maxDepth)
    {
        std::string indent(depth * 4, ' ');
        std::cout << indent << "[" << c.id << "] " << c.name << " (" << sexToStr(c.sex) << ", " << colorToStr(c.color) << ", " << breedToStr(c.breed) << ")\n";
        if (depth >= maxDepth)
            return;
        auto findAnc = [this](const std::string &name) -> const Cat *
        {
            if (name.empty() || name == "Unknown")
                return nullptr;
            for (const auto &x : cats)
                if (x.name == name)
                    return &x;
            return nullptr;
        };
        const Cat *mom = findAnc(c.motherName);
        const Cat *dad = findAnc(c.fatherName);
        if (mom)
        {
            std::cout << indent << "  Ibu:\n";
            printAncestryTree(*mom, depth + 1, maxDepth);
        }
        if (dad)
        {
            std::cout << indent << "  Ayah:\n";
            printAncestryTree(*dad, depth + 1, maxDepth);
        }
    }
    void showCatStatsMenu()
    {
        int id = promptInt("ID: ");
        Cat *c = findCatById(id);
        if (!c)
            return;
        std::cout << "\n=== STATISTIK: " << c->name << " ===\n"
                  << "  Lived: " << c->statLifetimeWeeks << " wks\n"
                  << "  Hunt: " << c->statHuntWins << "/" << c->statHuntTotal << "\n"
                  << "  Duel: " << c->statDuelWins << "/" << c->statDuelTotal << "\n"
                  << "  Kittens: " << c->statKittens << "\n"
                  << "  Cared: " << c->statCared << "\n"
                  << "  Sick: " << c->statSickCount << "\n"
                  << "  Friends: " << c->friends.size() << " · Rivals: " << c->rivals.size() << "\n"
                  << "  Bond: " << c->bondWithOwner << "/100 · Trauma: " << c->trauma << "/100\n";
    }
    void showDiaryMenu()
    {
        int id = promptInt("ID: ");
        Cat *c = findCatById(id);
        if (!c)
            return;
        std::cout << "\n=== DIARY: " << c->name << " ===\n";
        if (c->diary.empty())
        {
            std::cout << "  (empty)\n";
            return;
        }
        for (const auto &e : c->diary)
            std::cout << "  " << e << "\n";
    }
    void showAchievementsMenu()
    {
        std::cout << "\n=== ACHIEVEMENT (" << achievements.size() << "/28) ===\n";
        for (const auto &[id, done] : achievements)
            if (done)
                std::cout << "  [✓] " << id << "\n";
    }
    void showGlobalStatsMenu()
    {
        std::cout << "\n=== GLOBAL STATS ===\n"
                  << "  Weeks: " << totalWeeksElapsed << "\n"
                  << "  Births: " << stats.births << " · Adopted: " << stats.adopted << " · Rescued: " << stats.rescued << "\n"
                  << "  Duel wins: " << stats.duelWins << " · Hunt wins: " << stats.huntWins << "\n"
                  << "  Vaccinated: " << stats.vaccinated << " · Cured: " << stats.cured << "\n"
                  << "  Revived: " << stats.revived << " · Legacies: " << stats.legacies << "\n"
                  << "  Friendships: " << stats.friendships << " · Rivalries: " << stats.rivalries << "\n"
                  << "  💀 Deaths: " << stats.deaths << "\n"
                  << "    - Euthanasia: " << stats.euthanized << " · Neglect: " << stats.neglect << "\n"
                  << "    - Accidents: " << stats.accidents << " · By cat: " << stats.killedByCat << " · By user: " << stats.killedByUser << "\n";
    }
    void showBreedsMenu()
    {
        std::cout << "\n=== BREEDS ===\n";
        for (const auto &bi : breedData())
        {
            std::cout << "  " << breedToStr(bi.breed) << ":";
            if (bi.bonusHunt)
                std::cout << " hunt" << (bi.bonusHunt > 0 ? "+" : "") << bi.bonusHunt;
            if (bi.bonusTrust)
                std::cout << " trust" << (bi.bonusTrust > 0 ? "+" : "") << bi.bonusTrust;
            if (bi.bonusHealth)
                std::cout << " health" << (bi.bonusHealth > 0 ? "+" : "") << bi.bonusHealth;
            std::cout << "\n";
        }
    }
    void showHintsAndGuide() const
    {
        std::cout << "\n=== HINTS ===\n";
        if (eq.litterCleanliness < 40)
            std::cout << "  [!] Litter Box kotor\n";
        for (const auto &c : cats)
        {
            std::string issues;
            if (c.health < 45)
                issues += " health";
            if (c.hunger < 45)
                issues += " hunger";
            if (c.thirst < 45)
                issues += " thirst";
            if (c.hasDisease())
                issues += " " + diseaseToStr(c.disease);
            if (c.trauma > 50)
                issues += " trauma";
            if (!issues.empty())
                std::cout << "  - [" << c.id << "] " << c.name << ":" << issues << "\n";
        }
    }
    void socialInteractMenu()
    {
        int idA = promptInt("ID A: ");
        int idB = promptInt("ID B: ");
        Cat *a = findCatById(idA);
        Cat *b = findCatById(idB);
        if (!a || !b || a == b)
            return;
        int roll = rng() % 100;
        if (roll < 50)
        {
            if (std::find(a->friends.begin(), a->friends.end(), b->id) == a->friends.end())
                a->friends.push_back(b->id);
            if (std::find(b->friends.begin(), b->friends.end(), a->id) == b->friends.end())
                b->friends.push_back(a->id);
            a->trust = std::min(a->maxTrustCap(), a->trust + 5);
            b->trust = std::min(b->maxTrustCap(), b->trust + 5);
            a->stress = std::max(0, a->stress - 5);
            b->stress = std::max(0, b->stress - 5);
            stats.friendships++;
            std::cout << "  -> " << a->name << " & " << b->name << " teman!\n";
        }
        else if (roll < 80)
        {
            std::cout << "  -> Netral\n";
        }
        else
        {
            if (std::find(a->rivals.begin(), a->rivals.end(), b->id) == a->rivals.end())
                a->rivals.push_back(b->id);
            if (std::find(b->rivals.begin(), b->rivals.end(), a->id) == b->rivals.end())
                b->rivals.push_back(a->id);
            a->stress = std::min(100, a->stress + 5);
            b->stress = std::min(100, b->stress + 5);
            stats.rivalries++;
            std::cout << "  -> Rival!\n";
        }
    }

    void renameExistingCat()
    {
        int id = promptInt("ID: ");
        Cat *c = findCatById(id);
        if (!requireOwned(c, ""))
            return;
        std::string nn = promptName("Nama baru: ", c->name);
        c->rename(nn);
        std::cout << "  -> " << c->name << "\n";
    }
    void adoptOrSellCat()
    {
        int id = promptInt("ID: ");
        for (size_t i = 0; i < cats.size(); ++i)
        {
            if (cats[i].id == id)
            {
                if (cats[i].isNeonatal() || cats[i].nursing)
                    return;
                int val = cats[i].adoptionValue();
                if (val == 0)
                    return;
                std::string nm = cats[i].name;
                if (!cheatUnlimitedCoins)
                    money += val;
                cats.erase(cats.begin() + (long)i);
                std::cout << "  -> " << nm << " +" << val << "\n";
                return;
            }
        }
    }
    void buyEquipmentAndClean()
    {
        int disc = eventDiscount ? 50 : 100;
        auto price = [disc](int base)
        { return base * disc / 100; };
        std::cout << "\n1. Food (+5) " << price(30) << "\n2. Water (+5) " << price(15)
                  << "\n3. Med +1 " << price(20) << "\n4. Clean Litter " << price(20)
                  << "\n5. LitterBox 70 6. Scratch 90 7. Nest 85 8. Toys 65 9. Formula 75 0. Back\n";
        int opt = promptInt("");
        switch (opt)
        {
        case 1:
        {
            int q = promptQuantity("food", price(30), 100);
            if (q > 0)
                foodStock += q * 5;
            break;
        }
        case 2:
        {
            int q = promptQuantity("water", price(15), 100);
            if (q > 0)
                waterStock += q * 5;
            break;
        }
        case 3:
        {
            int q = promptQuantity("medicine", price(20), 100);
            if (q > 0)
                eq.medicineStock += q;
            break;
        }
        case 4:
        {
            int q = promptQuantity("clean", price(20), 1);
            if (q > 0)
                eq.litterCleanliness = 100;
            break;
        }
        case 5:
        {
            int q = promptQuantity("litterbox", 70, 50);
            if (q > 0)
                eq.litterBoxes += q;
            break;
        }
        case 6:
        {
            int q = promptQuantity("scratch", 90, 50);
            if (q > 0)
                eq.scratchingPosts += q;
            break;
        }
        case 7:
        {
            int q = promptQuantity("nest", 85, 50);
            if (q > 0)
                eq.nestingBoxes += q;
            break;
        }
        case 8:
        {
            int q = promptQuantity("toys", 65, 50);
            if (q > 0)
                eq.toys += q;
            break;
        }
        case 9:
        {
            int q = promptQuantity("formula", 75, 20);
            if (q > 0)
            {
                eq.hasKittenFormula = true;
                foodStock += q * 4;
            }
            break;
        }
        }
    }

    // ========== SAVE/LOAD ==========
    void exportSave()
    {
        std::ostringstream buffer;
        buffer << "CATEMPIRE_SAVE_V6\n";
        {
            std::ostringstream r;
            r << rng;
            writeLengthPrefixedString(buffer, r.str());
        }
        buffer << totalWeeksElapsed << ' ' << money << ' ' << foodStock << ' ' << waterStock << ' '
               << preyPool << ' ' << nextCatId << ' ' << autoNameCounter << ' '
               << (showAllCats ? 1 : 0) << ' ' << (cheatUnlimitedCoins ? 1 : 0) << ' '
               << static_cast<int>(weather) << '\n';
        buffer << eq.litterBoxes << ' ' << eq.litterCleanliness << ' ' << eq.scratchingPosts << ' '
               << eq.nestingBoxes << ' ' << eq.toys << ' ' << eq.groomingKits << ' '
               << (eq.hasKittenFormula ? 1 : 0) << ' ' << eq.medicineStock << '\n';
        buffer << stats.births << ' ' << stats.adopted << ' ' << stats.rescued << ' '
               << stats.duelWins << ' ' << stats.huntWins << ' ' << stats.vaccinated << ' '
               << stats.cured << ' ' << stats.revived << ' ' << stats.legacies << ' '
               << stats.friendships << ' ' << stats.rivalries << ' ' << stats.deaths << ' '
               << stats.euthanized << ' ' << stats.neglect << ' ' << stats.accidents << ' '
               << stats.killedByUser << ' ' << stats.killedByCat << '\n';
        buffer << achievements.size() << '\n';
        for (const auto &[id, done] : achievements)
        {
            writeLengthPrefixedString(buffer, id);
            buffer << (done ? 1 : 0) << '\n';
        }
        buffer << cats.size() << '\n';
        for (const auto &c : cats)
            c.saveToStream(buffer);
        buffer << fallenCats.size() << '\n';
        for (const auto &f : fallenCats)
        {
            buffer << "FALLEN_BEGIN\n";
            buffer << f.originalId << ' ' << static_cast<int>(f.sex) << ' ' << static_cast<int>(f.origin)
                   << ' ' << static_cast<int>(f.color) << ' ' << f.ageWeeks << ' '
                   << (f.neutered ? 1 : 0) << ' ' << (f.vaccinated ? 1 : 0) << ' ' << static_cast<int>(f.breed) << '\n';
            writeLengthPrefixedString(buffer, f.name);
            writeLengthPrefixedString(buffer, f.motherName);
            writeLengthPrefixedString(buffer, f.fatherName);
            writeLengthPrefixedString(buffer, f.causeOfDeath);
            writeLengthPrefixedString(buffer, f.diedOnDate);
            buffer << static_cast<int>(f.genotype.x1) << ' ' << static_cast<int>(f.genotype.x2) << ' '
                   << (f.genotype.hasXXY ? 1 : 0) << ' ' << (f.genotype.agouti ? 1 : 0) << ' '
                   << (f.genotype.diluted ? 1 : 0) << ' ' << (f.genotype.whiteSpotting ? 1 : 0) << ' '
                   << (f.genotype.smoke ? 1 : 0) << ' ' << static_cast<int>(f.genotype.presetColor) << ' '
                   << (f.genotype.usePreset ? 1 : 0) << ' ' << (f.genotype.dominantWhite ? 1 : 0) << '\n';
            buffer << static_cast<int>(f.temperament.primary) << ' ' << static_cast<int>(f.temperament.secondary) << '\n';
            buffer << "FALLEN_END\n";
        }
        std::string b64 = base64Encode(buffer.str());
        std::cout << "1. Show 2. Save file\n";
        int opt = promptInt("");
        if (opt == 1)
            std::cout << "\n---BEGIN---\n"
                      << b64 << "\n---END---\n";
        else if (opt == 2)
        {
            std::ofstream out(defaultExportFile);
            if (out)
            {
                out << b64;
                out.close();
                std::cout << "  -> " << defaultExportFile << "\n";
            }
        }
    }
    void importSave()
    {
        std::cout << "1. File 2. Paste\n";
        int opt = promptInt("");
        std::string b64;
        if (opt == 1)
        {
            std::ifstream in(defaultExportFile);
            if (!in)
                return;
            std::ostringstream ss;
            ss << in.rdbuf();
            b64 = ss.str();
        }
        else if (opt == 2)
            std::getline(std::cin, b64);
        else
            return;
        while (!b64.empty() && (b64.back() == '\n' || b64.back() == '\r' || b64.back() == ' '))
            b64.pop_back();
        std::string decoded = base64Decode(b64);
        std::istringstream in(decoded);
        std::string header;
        if (!(in >> header) || header != "CATEMPIRE_SAVE_V6")
        {
            std::cout << "  [!] Format tidak valid\n";
            return;
        }
        std::string rngStr;
        if (!readLengthPrefixedString(in, rngStr))
            return;
        std::istringstream rngIn(rngStr);
        rngIn >> rng;
        int lw, lm, lf, lwa, lp, lnid, lanc, lshow, lch, lwt;
        if (!(in >> lw >> lm >> lf >> lwa >> lp >> lnid >> lanc >> lshow >> lch >> lwt))
            return;
        totalWeeksElapsed = lw;
        money = lm;
        foodStock = lf;
        waterStock = lwa;
        preyPool = lp;
        nextCatId = lnid;
        autoNameCounter = lanc;
        showAllCats = (lshow != 0);
        cheatUnlimitedCoins = (lch != 0);
        weather = static_cast<Weather>(lwt);
        int hasF;
        if (!(in >> eq.litterBoxes >> eq.litterCleanliness >> eq.scratchingPosts >> eq.nestingBoxes >> eq.toys >> eq.groomingKits >> hasF >> eq.medicineStock))
            return;
        eq.hasKittenFormula = (hasF != 0);
        if (!(in >> stats.births >> stats.adopted >> stats.rescued >> stats.duelWins >> stats.huntWins >> stats.vaccinated >> stats.cured >> stats.revived >> stats.legacies >> stats.friendships >> stats.rivalries >> stats.deaths >> stats.euthanized >> stats.neglect >> stats.accidents >> stats.killedByUser >> stats.killedByCat))
            return;
        size_t acnt = 0;
        if (!(in >> acnt))
            return;
        achievements.clear();
        for (size_t i = 0; i < acnt; ++i)
        {
            std::string id;
            int done;
            if (!readLengthPrefixedString(in, id))
                return;
            if (!(in >> done))
                return;
            achievements[id] = (done != 0);
        }
        size_t catCount = 0;
        if (!(in >> catCount))
            return;
        std::vector<Cat> newCats;
        for (size_t i = 0; i < catCount; ++i)
        {
            Cat c;
            if (!Cat::loadFromStream(in, c, 6))
            {
                std::cout << "  [!] Gagal baca kucing\n";
                return;
            }
            newCats.push_back(std::move(c));
        }
        size_t fcount = 0;
        std::vector<FallenCatRecord> newFallen;
        if (in >> fcount)
        {
            for (size_t i = 0; i < fcount; ++i)
            {
                std::string t;
                if (!(in >> t) || t != "FALLEN_BEGIN")
                    break;
                FallenCatRecord f;
                int sx, og, cl, nt, vc, br;
                if (!(in >> f.originalId >> sx >> og >> cl >> f.ageWeeks >> nt >> vc >> br))
                    break;
                f.sex = static_cast<Sex>(sx);
                f.origin = static_cast<Origin>(og);
                f.color = static_cast<CoatColor>(cl);
                f.neutered = nt;
                f.vaccinated = vc;
                f.breed = static_cast<Breed>(br);
                readLengthPrefixedString(in, f.name);
                readLengthPrefixedString(in, f.motherName);
                readLengthPrefixedString(in, f.fatherName);
                readLengthPrefixedString(in, f.causeOfDeath);
                readLengthPrefixedString(in, f.diedOnDate);
                int x1c, x2c, xxy, ag, dil, ws, sm, pCol, useP, dw;
                in >> x1c >> x2c >> xxy >> ag >> dil >> ws >> sm >> pCol >> useP >> dw;
                f.genotype.x1 = (char)x1c;
                f.genotype.x2 = (char)x2c;
                f.genotype.hasXXY = xxy;
                f.genotype.agouti = ag;
                f.genotype.diluted = dil;
                f.genotype.whiteSpotting = ws;
                f.genotype.smoke = sm;
                f.genotype.presetColor = static_cast<CoatColor>(pCol);
                f.genotype.usePreset = useP;
                f.genotype.dominantWhite = dw;
                int t1, t2;
                in >> t1 >> t2;
                f.temperament.primary = static_cast<Temperament>(t1);
                f.temperament.secondary = static_cast<Temperament>(t2);
                std::string end;
                in >> end;
                newFallen.push_back(f);
            }
        }
        cats = std::move(newCats);
        fallenCats = std::move(newFallen);
        std::cout << "  -> Import OK (" << cats.size() << " cats)\n";
    }

    void saveGameToFile() const
    {
        std::string filename = promptName(tr("Nama file: ", "Filename: "), defaultSaveFile);
        std::ofstream out(filename);
        if (!out)
        {
            std::cout << "  [!] Gagal buka file\n";
            return;
        }
        out << "CATEMPIRE_SAVE_V6\n";
        {
            std::ostringstream r;
            r << rng;
            writeLengthPrefixedString(out, r.str());
        }
        out << totalWeeksElapsed << ' ' << money << ' ' << foodStock << ' ' << waterStock << ' '
            << preyPool << ' ' << nextCatId << ' ' << autoNameCounter << ' '
            << (showAllCats ? 1 : 0) << ' ' << (cheatUnlimitedCoins ? 1 : 0) << ' '
            << static_cast<int>(weather) << '\n';
        out << eq.litterBoxes << ' ' << eq.litterCleanliness << ' ' << eq.scratchingPosts << ' '
            << eq.nestingBoxes << ' ' << eq.toys << ' ' << eq.groomingKits << ' '
            << (eq.hasKittenFormula ? 1 : 0) << ' ' << eq.medicineStock << '\n';
        out << stats.births << ' ' << stats.adopted << ' ' << stats.rescued << ' '
            << stats.duelWins << ' ' << stats.huntWins << ' ' << stats.vaccinated << ' '
            << stats.cured << ' ' << stats.revived << ' ' << stats.legacies << ' '
            << stats.friendships << ' ' << stats.rivalries << ' ' << stats.deaths << ' '
            << stats.euthanized << ' ' << stats.neglect << ' ' << stats.accidents << ' '
            << stats.killedByUser << ' ' << stats.killedByCat << '\n';
        out << achievements.size() << '\n';
        for (const auto &[id, done] : achievements)
        {
            writeLengthPrefixedString(out, id);
            out << (done ? 1 : 0) << '\n';
        }
        out << cats.size() << '\n';
        for (const auto &c : cats)
            c.saveToStream(out);
        out << fallenCats.size() << '\n';
        for (const auto &f : fallenCats)
        {
            out << "FALLEN_BEGIN\n";
            out << f.originalId << ' ' << static_cast<int>(f.sex) << ' ' << static_cast<int>(f.origin)
                << ' ' << static_cast<int>(f.color) << ' ' << f.ageWeeks << ' '
                << (f.neutered ? 1 : 0) << ' ' << (f.vaccinated ? 1 : 0) << ' ' << static_cast<int>(f.breed) << '\n';
            writeLengthPrefixedString(out, f.name);
            writeLengthPrefixedString(out, f.motherName);
            writeLengthPrefixedString(out, f.fatherName);
            writeLengthPrefixedString(out, f.causeOfDeath);
            writeLengthPrefixedString(out, f.diedOnDate);
            out << static_cast<int>(f.genotype.x1) << ' ' << static_cast<int>(f.genotype.x2) << ' '
                << (f.genotype.hasXXY ? 1 : 0) << ' ' << (f.genotype.agouti ? 1 : 0) << ' '
                << (f.genotype.diluted ? 1 : 0) << ' ' << (f.genotype.whiteSpotting ? 1 : 0) << ' '
                << (f.genotype.smoke ? 1 : 0) << ' ' << static_cast<int>(f.genotype.presetColor) << ' '
                << (f.genotype.usePreset ? 1 : 0) << ' ' << (f.genotype.dominantWhite ? 1 : 0) << '\n';
            out << static_cast<int>(f.temperament.primary) << ' ' << static_cast<int>(f.temperament.secondary) << '\n';
            out << "FALLEN_END\n";
        }
        std::cout << "  -> Saved: " << filename << "\n";
    }

    void loadGameFromFile()
    {
        std::string filename = promptName(tr("Nama file: ", "Filename: "), defaultSaveFile);
        std::ifstream in(filename);
        if (!in)
        {
            std::cout << "  [!] File tidak ada\n";
            return;
        }
        std::string header;
        if (!(in >> header) || (header != "CATEMPIRE_SAVE_V6" && header != "CATEMPIRE_SAVE_V5" && header != "CATEMPIRE_SAVE_V4"))
        {
            std::cout << "  [!] Format tidak dikenali\n";
            return;
        }
        int saveVersion = (header == "CATEMPIRE_SAVE_V6") ? 6 : (header == "CATEMPIRE_SAVE_V5") ? 5
                                                                                                : 4;
        std::string rngStr;
        if (!readLengthPrefixedString(in, rngStr))
            return;
        std::istringstream rngIn(rngStr);
        rngIn >> rng;
        int lw, lm, lf, lwa, lp, lnid, lanc, lshow, lch = 0;
        if (!(in >> lw >> lm >> lf >> lwa >> lp >> lnid >> lanc >> lshow))
            return;
        totalWeeksElapsed = lw;
        money = lm;
        foodStock = lf;
        waterStock = lwa;
        preyPool = lp;
        nextCatId = lnid;
        autoNameCounter = lanc;
        showAllCats = (lshow != 0);
        if (saveVersion >= 5)
        {
            int w;
            if (!(in >> lch >> w))
                return;
            cheatUnlimitedCoins = (lch != 0);
            weather = static_cast<Weather>(w);
        }
        int hasF;
        if (!(in >> eq.litterBoxes >> eq.litterCleanliness >> eq.scratchingPosts >> eq.nestingBoxes >> eq.toys >> eq.groomingKits >> hasF >> eq.medicineStock))
            return;
        eq.hasKittenFormula = (hasF != 0);
        if (saveVersion >= 5)
        {
            if (!(in >> stats.births >> stats.adopted >> stats.rescued >> stats.duelWins >> stats.huntWins >> stats.vaccinated >> stats.cured >> stats.revived >> stats.legacies >> stats.friendships >> stats.rivalries >> stats.deaths))
                return;
            if (saveVersion >= 6)
            {
                if (!(in >> stats.euthanized >> stats.neglect >> stats.accidents >> stats.killedByUser >> stats.killedByCat))
                {
                    in.clear();
                }
            }
            size_t acnt = 0;
            if (!(in >> acnt))
                return;
            achievements.clear();
            for (size_t i = 0; i < acnt; ++i)
            {
                std::string id;
                int done;
                if (!readLengthPrefixedString(in, id))
                    return;
                if (!(in >> done))
                    return;
                achievements[id] = (done != 0);
            }
        }
        size_t catCount = 0;
        if (!(in >> catCount))
            return;
        std::vector<Cat> newCats;
        for (size_t i = 0; i < catCount; ++i)
        {
            Cat c;
            if (!Cat::loadFromStream(in, c, saveVersion))
            {
                std::cout << "  [!] Gagal baca kucing\n";
                return;
            }
            newCats.push_back(std::move(c));
        }
        size_t fcount = 0;
        std::vector<FallenCatRecord> newFallen;
        if (in >> fcount)
        {
            for (size_t i = 0; i < fcount; ++i)
            {
                std::string t;
                if (!(in >> t) || t != "FALLEN_BEGIN")
                    break;
                FallenCatRecord f;
                int sx, og, cl, nt, vc, br = 0;
                if (!(in >> f.originalId >> sx >> og >> cl >> f.ageWeeks >> nt >> vc))
                    break;
                if (saveVersion >= 5)
                {
                    if (!(in >> br))
                        break;
                }
                f.sex = static_cast<Sex>(sx);
                f.origin = static_cast<Origin>(og);
                f.color = static_cast<CoatColor>(cl);
                f.neutered = nt;
                f.vaccinated = vc;
                f.breed = static_cast<Breed>(br);
                readLengthPrefixedString(in, f.name);
                readLengthPrefixedString(in, f.motherName);
                readLengthPrefixedString(in, f.fatherName);
                readLengthPrefixedString(in, f.causeOfDeath);
                readLengthPrefixedString(in, f.diedOnDate);
                int x1c, x2c, xxy, ag, dil, ws, sm, pCol, useP, dw;
                in >> x1c >> x2c >> xxy >> ag >> dil >> ws >> sm >> pCol >> useP >> dw;
                f.genotype.x1 = (char)x1c;
                f.genotype.x2 = (char)x2c;
                f.genotype.hasXXY = xxy;
                f.genotype.agouti = ag;
                f.genotype.diluted = dil;
                f.genotype.whiteSpotting = ws;
                f.genotype.smoke = sm;
                f.genotype.presetColor = static_cast<CoatColor>(pCol);
                f.genotype.usePreset = useP;
                f.genotype.dominantWhite = dw;
                int t1, t2;
                in >> t1 >> t2;
                f.temperament.primary = static_cast<Temperament>(t1);
                f.temperament.secondary = static_cast<Temperament>(t2);
                std::string end;
                in >> end;
                newFallen.push_back(f);
            }
        }
        cats = std::move(newCats);
        fallenCats = std::move(newFallen);
        std::cout << "  -> Loaded: " << cats.size() << " cats\n";
    }

    void printStatsBar() const
    {
        int mCnt = 0, fCnt = 0, ownCnt = 0, wildCnt = 0, eterCnt = 0, sickCnt = 0;
        for (const auto &c : cats)
        {
            if (c.sex == Sex::Male)
                mCnt++;
            else
                fCnt++;
            if (c.origin == Origin::Domestic)
                ownCnt++;
            else
                wildCnt++;
            if (c.eternal)
                eterCnt++;
            if (c.hasDisease())
                sickCnt++;
        }
        Season season = seasonFromWeek(totalWeeksElapsed);
        std::cout << "==========================================\n"
                  << "CAT EMPIRE v4.2" << (cheatUnlimitedCoins ? " [CHEAT]" : "") << " | " << formatCalendarDate(totalWeeksElapsed) << "\n"
                  << seasonIcon(season) << " " << seasonToStr(season) << " · " << weatherToStr(weather) << "\n"
                  << "Coins: " << (cheatUnlimitedCoins ? "∞" : std::to_string(money))
                  << " | Food: " << foodStock << " | Water: " << waterStock << "\n"
                  << "Med: " << eq.medicineStock << " | Prey: " << preyPool
                  << " | Fallen: " << fallenCats.size() << " | Eternal: " << eterCnt << "\n"
                  << "Pop: " << cats.size() << " (" << mCnt << "M, " << fCnt << "F | " << ownCnt << "Owned, " << wildCnt << "Wild | " << sickCnt << "Sick)\n"
                  << "Achv: " << achievements.size() << "/28" << " | Lang: " << (useEnglish ? "EN" : "ID")
                  << " | Theme: " << (lightTheme ? "Light" : "Dark") << "\n"
                  << "==========================================\n";
    }

    void printCats() const
    {
        if (cats.empty())
        {
            std::cout << "  (no cats)\n";
            return;
        }
        int limit = showAllCats ? (int)cats.size() : std::min<int>(6, (int)cats.size());
        for (int i = 0; i < limit; ++i)
            cats[i].printCompactLine();
        if (!showAllCats && (int)cats.size() > limit)
        {
            std::cout << "  ... +" << ((int)cats.size() - limit) << " more (Menu 13 toggle)\n";
        }
    }

public:
    CatEmpireGame()
    {
        std::random_device rd;
        unsigned seed = rd() ^ static_cast<unsigned>(
                                   std::chrono::high_resolution_clock::now().time_since_epoch().count());
        rng.seed(seed);
        struct InitCat
        {
            std::string name;
            Sex sex;
            Origin origin;
            CoatColor color;
            Breed breed;
        };
        const std::vector<InitCat> initial16 = {
            {"Leo", Sex::Male, Origin::Domestic, CoatColor::Orange, Breed::British},
            {"Chloe", Sex::Female, Origin::Domestic, CoatColor::Calico, Breed::Persian},
            {"Shadow", Sex::Male, Origin::Stray, CoatColor::Black, Breed::Mixed},
            {"Snow", Sex::Female, Origin::Stray, CoatColor::White, Breed::Persian},
            {"Amber", Sex::Female, Origin::Feral, CoatColor::Tortoiseshell, Breed::Mixed},
            {"Milo", Sex::Male, Origin::Stray, CoatColor::Tabby, Breed::MaineCoon},
            {"Mist", Sex::Female, Origin::Stray, CoatColor::Gray, Breed::British},
            {"Charlie", Sex::Male, Origin::Feral, CoatColor::Bicolor, Breed::Mixed},
            {"Cream", Sex::Female, Origin::Stray, CoatColor::Cream, Breed::Ragdoll},
            {"Ash", Sex::Male, Origin::Stray, CoatColor::Smoke, Breed::Mixed},
            {"Oliver", Sex::Male, Origin::Feral, CoatColor::Tuxedo, Breed::Mixed},
            {"Lily", Sex::Female, Origin::Stray, CoatColor::Lilac, Breed::Siamese},
            {"Ginger", Sex::Male, Origin::Stray, CoatColor::Cinnamon, Breed::Mixed},
            {"Ruby", Sex::Female, Origin::Feral, CoatColor::Russet, Breed::Bengal},
            {"Silver", Sex::Male, Origin::Stray, CoatColor::SilverTabby, Breed::Bengal},
            {"Hazel", Sex::Female, Origin::Stray, CoatColor::Amber, Breed::Mixed}};
        for (size_t i = 0; i < initial16.size(); ++i)
        {
            const auto &it = initial16[i];
            cats.emplace_back(nextCatId++, it.name, it.sex, it.origin, it.color, 52, (int)i, rng, it.breed);
        }
    }

    void run()
    {
        clearScreen();
        while (true)
        {
            printStatsBar();
            printCats();
            std::cout << "\n--- MENU UTAMA v4.2 (ALL CATS ACCESS) ---\n"
                      << "1. Feed 2. Bath 3. Toilet 4. Play 5. Vet\n"
                      << "6. Breed 7. Hunt/Rescue 8. Sell/Adopt 9. Shop 10. Rename\n"
                      << "11. Hints 12. Time 13. Display Mode 14. Save 15. Load\n"
                      << "16. Revive 17. Duel 18. Cheat 19. Adopt Wild 20. Boost Heat\n"
                      << "21. Eternal 22. Export 23. Import\n"
                      << "24. Ancestry 25. Cat Stats 26. Diary 27. Achievements 28. Global Stats\n"
                      << "29. Breeds 30. Social\n"
                      << "31. Lang Toggle 32. Theme Toggle\n"
                      << "=== v4.2 ROLEPLAY (ALL CATS) ===\n"
                      << "33. Roleplay Interact 34. Roleplay Duel 35. Roleplay Induk\n"
                      << "36. Roleplay Ayah 37. Roleplay Kitten 38. Kill Menu\n"
                      << "0. Quit\n";

            int choice = promptInt(tr("Pilih: ", "Choose: "));
            if (choice == -1 || choice == 0)
            {
                clearScreen();
                std::cout << tr("Sampai jumpa!", "Goodbye!") << "\n";
                break;
            }
            bool shouldPause = true;
            switch (choice)
            {
            case 1:
                feedAndDrinkMenu();
                break;
            case 2:
                batheMenu();
                break;
            case 3:
                toiletMenu();
                break;
            case 4:
                playMenu();
                break;
            case 5:
                vetMenu();
                break;
            case 6:
                interactiveBreedCats();
                break;
            case 7:
            {
                std::cout << "1. Hunt 2. Rescue\n";
                int sub = promptInt("");
                if (sub == 1)
                    huntMenu();
                else if (sub == 2)
                    rescueMenu();
                break;
            }
            case 8:
                adoptOrSellCat();
                break;
            case 9:
                buyEquipmentAndClean();
                break;
            case 10:
                renameExistingCat();
                break;
            case 11:
                showHintsAndGuide();
                break;
            case 12:
                timeAdvanceMenu();
                break;
            case 13:
                showAllCats = !showAllCats;
                shouldPause = false;
                clearScreen();
                break;
            case 14:
                saveGameToFile();
                break;
            case 15:
                loadGameFromFile();
                break;
            case 16:
            {
                if (fallenCats.empty())
                {
                    std::cout << "  [i] None\n";
                    break;
                }
                for (size_t i = 0; i < fallenCats.size(); ++i)
                {
                    const auto &f = fallenCats[i];
                    std::cout << "  " << (i + 1) << ". [" << f.originalId << "] " << f.name << " (" << f.causeOfDeath << ")\n";
                }
                int idx = promptInt("0=batal: ");
                if (idx <= 0 || idx > (int)fallenCats.size())
                    break;
                if (!cheatUnlimitedCoins && money < 150)
                {
                    std::cout << "  [!] Need 150\n";
                    break;
                }
                if (!cheatUnlimitedCoins)
                    money -= 150;
                FallenCatRecord rec = fallenCats[idx - 1];
                fallenCats.erase(fallenCats.begin() + (idx - 1));
                int revivedId = rec.originalId;
                bool conflict = false;
                for (auto &c : cats)
                    if (c.id == revivedId)
                    {
                        conflict = true;
                        break;
                    }
                if (conflict)
                    revivedId = nextCatId++;
                else if (revivedId >= nextCatId)
                    nextCatId = revivedId + 1;
                Cat revived(revivedId, rec.name, rec.sex, rec.origin,
                            rec.genotype, rec.temperament, rec.ageWeeks,
                            rec.motherName, rec.fatherName, rec.breed);
                revived.neutered = rec.neutered;
                revived.vaccinated = rec.vaccinated;
                revived.health = 85;
                revived.hunger = 80;
                revived.thirst = 85;
                revived.stress = 20;
                revived.trauma = 0;
                revived.bondWithOwner = 30;
                cats.push_back(std::move(revived));
                stats.revived++;
                std::cout << "  -> [★] " << rec.name << " (" << revivedId << ")\n";
                break;
            }
            case 17:
                fightMenu();
                break;
            case 18:
                cheatMenu();
                break;
            case 19:
                adoptExistingWildMenu();
                break;
            case 20:
                boostHeatMenu();
                break;
            case 21:
                eternalCatMenu();
                break;
            case 22:
                exportSave();
                break;
            case 23:
                importSave();
                break;
            case 24:
                showAncestryMenu();
                break;
            case 25:
                showCatStatsMenu();
                break;
            case 26:
                showDiaryMenu();
                break;
            case 27:
                showAchievementsMenu();
                break;
            case 28:
                showGlobalStatsMenu();
                break;
            case 29:
                showBreedsMenu();
                break;
            case 30:
                socialInteractMenu();
                break;
            case 31:
                useEnglish = !useEnglish;
                shouldPause = false;
                clearScreen();
                break;
            case 32:
                lightTheme = !lightTheme;
                shouldPause = false;
                clearScreen();
                break;
            // v4.0
            case 33:
                roleplayMenu();
                break;
            case 34:
            {
                int idA = promptInt("ID A: ");
                int idB = promptInt("ID B: ");
                Cat *a = findCatById(idA);
                Cat *b = findCatById(idB);
                if (a && b && a != b)
                    roleplayDuel(a, b);
                break;
            }
            case 35:
                motherRoleplayMenu();
                break;
            case 36:
                fatherRoleplayMenu();
                break;
            case 37:
                kittenRoleplayMenu();
                break;
            case 38:
                killCatMenu();
                break;
            default:
                std::cout << "  [!] " << tr("Pilihan tidak dikenal", "Unknown") << "\n";
                break;
            }
            checkAchievements();
            if (shouldPause)
                pauseAndClear();
        }
    }
};

int main()
{
    setupWindowsConsole();
    CatEmpireGame game;
    game.run();
    return 0;
}