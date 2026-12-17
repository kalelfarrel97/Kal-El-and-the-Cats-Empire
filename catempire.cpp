#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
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
    Amber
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
};

// ================== HELPERS ==================

std::string sexToStr(Sex s) { return (s == Sex::Male) ? "Jantan" : "Betina"; }

std::string originToStr(Origin o)
{
    switch (o)
    {
    case Origin::Domestic:
        return "Milikmu";
    case Origin::Stray:
        return "Stray";
    case Origin::Feral:
        return "Liar";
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
    }
    return "-";
}

std::string tempToStr(Temperament t)
{
    switch (t)
    {
    case Temperament::Shy:
        return "Pemalu";
    case Temperament::Active:
        return "Aktif";
    case Temperament::Affectionate:
        return "Manja";
    case Temperament::Hunter:
        return "Pemburu";
    }
    return "-";
}

std::string behaviorToStr(Behavior b)
{
    switch (b)
    {
    case Behavior::Sleeping:
        return "Tidur lama (hemat energi)";
    case Behavior::Grooming:
        return "Grooming (menjilat bulu)";
    case Behavior::Kneading:
        return "Kneading (menguleni aman)";
    case Behavior::Scratching:
        return "Menggaruk & menandai wilayah";
    case Behavior::PurringComfort:
        return "Mendengkur (nyaman/rileks)";
    case Behavior::PurringDistress:
        return "Mendengkur (stres/nyeri/lapar)";
    case Behavior::PlayingKitten:
        return "Bermain agresif-latihan";
    case Behavior::Nursing:
        return "Menyusui & merawat anak";
    case Behavior::HeatRestless:
        return "Gelisah masa birahi";
    case Behavior::UsingLitterBox:
        return "Buang air di litter box";
    case Behavior::DirtyNeedsBath:
        return "Bulu kotor (perlu mandi)";
    }
    return "-";
}

std::string formatCalendarDate(int totalWeeksElapsed)
{
    static const char *monthNames[12] = {
        "Jan", "Feb", "Mar", "Apr", "Mei", "Jun", "Jul", "Agu", "Sep", "Okt", "Nov", "Des"};
    int zeroWeek = std::max(0, totalWeeksElapsed);
    int year = 2023 + (zeroWeek / 48);
    int remYearWeeks = zeroWeek % 48;
    int monthIdx = remYearWeeks / 4;
    int weekOfMonth = (remYearWeeks % 4) + 1;
    int dayApprox = (weekOfMonth - 1) * 7 + 1;
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << dayApprox << " "
        << monthNames[monthIdx] << " " << year << " (Mgg ke-" << weekOfMonth << ")";
    return oss.str();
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
        std::cout << "  [!] Input tidak valid. Masukkan angka.\n";
        std::cin.clear();
        clearInputLine();
    }
}

void pauseAndClear()
{
    std::cout << "\nTekan Enter untuk melanjutkan...";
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
    char spaceChar = '\0';
    if (!in.get(spaceChar))
        return false;
    outStr.resize(len);
    if (len > 0 && !in.read(&outStr[0], static_cast<std::streamsize>(len)))
        return false;
    std::string trailing;
    std::getline(in, trailing);
    return true;
}

// ================== BASE64 (v3.3: untuk export/import) ==================

const std::string BASE64_CHARS =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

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
        {
            return g.diluted ? CoatColor::Cream : CoatColor::Orange;
        }
        if (g.diluted)
        {
            if (g.whiteSpotting)
                return CoatColor::Bicolor;
            return g.agouti ? CoatColor::Tabby : CoatColor::Gray;
        }
        if (g.smoke)
            return CoatColor::Smoke;
        if (g.whiteSpotting)
            return CoatColor::Tuxedo;
        return g.agouti ? CoatColor::Tabby : CoatColor::Black;
    }

    bool hasO = (g.x1 == 'O') || (g.x2 == 'O');
    bool hasNonO = (g.x1 == 'o') || (g.x2 == 'o');

    if (hasO && hasNonO)
    {
        return g.whiteSpotting ? CoatColor::Calico : CoatColor::Tortoiseshell;
    }
    if (hasO && !hasNonO)
    {
        return g.diluted ? CoatColor::Cream : CoatColor::Orange;
    }
    if (g.diluted)
    {
        if (g.whiteSpotting)
            return CoatColor::Bicolor;
        return g.agouti ? CoatColor::Tabby : CoatColor::Gray;
    }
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
        g.x1 = 'O';
        g.x2 = (sex == Sex::Female) ? 'O' : ' ';
        g.agouti = true;
        g.diluted = false;
        g.whiteSpotting = false;
        break;
    case CoatColor::Calico:
        g.x1 = 'O';
        g.x2 = 'o';
        g.whiteSpotting = true;
        g.agouti = false;
        g.diluted = false;
        if (sex == Sex::Male)
            g.hasXXY = true;
        break;
    case CoatColor::Tortoiseshell:
        g.x1 = 'O';
        g.x2 = 'o';
        g.whiteSpotting = false;
        g.agouti = false;
        g.diluted = false;
        if (sex == Sex::Male)
            g.hasXXY = true;
        break;
    case CoatColor::Cream:
    case CoatColor::Amber:
        g.x1 = 'O';
        g.x2 = (sex == Sex::Female) ? 'O' : ' ';
        g.agouti = false;
        g.diluted = true;
        g.whiteSpotting = false;
        break;
    case CoatColor::Gray:
    case CoatColor::Lilac:
        g.x1 = 'o';
        g.x2 = (sex == Sex::Female) ? 'o' : ' ';
        g.agouti = false;
        g.diluted = true;
        g.whiteSpotting = false;
        break;
    case CoatColor::Tabby:
    case CoatColor::SilverTabby:
    case CoatColor::Cinnamon:
    case CoatColor::Russet:
        g.x1 = 'o';
        g.x2 = (sex == Sex::Female) ? 'o' : ' ';
        g.agouti = true;
        g.diluted = false;
        g.whiteSpotting = false;
        break;
    case CoatColor::Bicolor:
    case CoatColor::Tuxedo:
        g.x1 = 'o';
        g.x2 = (sex == Sex::Female) ? 'o' : ' ';
        g.agouti = (coin(rng) == 0);
        g.diluted = false;
        g.whiteSpotting = true;
        break;
    case CoatColor::Smoke:
        g.x1 = 'o';
        g.x2 = (sex == Sex::Female) ? 'o' : ' ';
        g.agouti = false;
        g.diluted = false;
        g.smoke = true;
        break;
    case CoatColor::Black:
        g.x1 = 'o';
        g.x2 = (sex == Sex::Female) ? 'o' : ' ';
        g.agouti = false;
        g.diluted = false;
        g.whiteSpotting = false;
        break;
    case CoatColor::White:
        g.dominantWhite = true;
        g.x1 = 'o';
        g.x2 = (sex == Sex::Female) ? 'o' : ' ';
        g.agouti = false;
        g.diluted = false;
        g.whiteSpotting = false;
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
    TemperamentProfile temperament;
    int ageWeeks;
    bool neutered = false;
    bool eternal = false;

    std::string motherName = "Unknown";
    std::string fatherName = "Unknown";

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

    Cat() : id(0), name("Cat"), sex(Sex::Male), origin(Origin::Stray),
            color(CoatColor::Tabby), ageWeeks(52) {}

    Cat(int id, std::string name, Sex sex, Origin origin, CoatColor col,
        int ageWeeks, int seedIndex, std::mt19937 &rng)
        : id(id), name(std::move(name)), sex(sex), origin(origin),
          genotype(genotypeForColor(sex, col, rng)),
          color(phenotypeFromGenotype(sex, genotype)),
          temperament(initialTemperament(origin, seedIndex, rng)),
          ageWeeks(ageWeeks)
    {
        initStatsByOriginAndTemp();
    }

    Cat(int id, std::string name, Sex sex, Origin origin,
        const CoatGenotype &geno, const TemperamentProfile &temp, int ageWeeks,
        std::string mother = "Unknown", std::string father = "Unknown")
        : id(id), name(std::move(name)), sex(sex), origin(origin),
          genotype(geno), color(phenotypeFromGenotype(sex, geno)),
          temperament(temp), ageWeeks(ageWeeks),
          motherName(std::move(mother)), fatherName(std::move(father))
    {
        initStatsByOriginAndTemp();
    }

    void initStatsByOriginAndTemp()
    {
        if (origin == Origin::Domestic)
        {
            trust = 78;
            stress = 15;
            huntingSkill = 30;
            cleanliness = 90;
        }
        else if (origin == Origin::Stray)
        {
            trust = 45;
            stress = 35;
            huntingSkill = 55;
            cleanliness = 55;
        }
        else
        {
            trust = 15;
            stress = 60;
            huntingSkill = 75;
            cleanliness = 45;
        }

        if (temperament.primary == Temperament::Hunter || temperament.secondary == Temperament::Hunter)
            huntingSkill = std::min(100, huntingSkill + 15);
        if (temperament.primary == Temperament::Affectionate)
            trust = std::min(maxTrustCap(), trust + 10);
        if (temperament.primary == Temperament::Shy)
            stress = std::min(100, stress + 10);
        if (ageWeeks >= 12)
            litterSkill = (origin == Origin::Feral) ? 45 : 80;
    }

    bool isKitten() const { return ageWeeks < 26; }
    bool isJuvenile() const { return ageWeeks >= 26 && ageWeeks < 48; }
    bool isNeonatal() const { return ageWeeks < 3; }
    bool isSenior() const { return ageWeeks >= 520; }
    bool isOwned() const { return origin == Origin::Domestic; }
    bool isEternal() const { return eternal; }

    bool canBreed() const
    {
        return !neutered && ageWeeks >= 26 && ageWeeks <= 468 && health >= 65 && !pregnant && !nursing;
    }

    bool canBeBoostedToHeat() const
    {
        return sex == Sex::Female && !neutered && ageWeeks >= 24 && ageWeeks <= 468 && health >= 60 && !pregnant && !nursing && !inHeat;
    }

    int maxTrustCap() const
    {
        if (origin == Origin::Feral && ageWeeks > 16)
            return 55;
        return 100;
    }

    void rename(const std::string &newName) { name = newName; }

    int adoptionValue() const
    {
        if (health < 45)
            return 0;
        int val = isKitten() ? 130 : 95;
        val += trust * 2;
        val += litterSkill;
        if (color == CoatColor::Calico || color == CoatColor::Tortoiseshell ||
            color == CoatColor::White || color == CoatColor::Orange || color == CoatColor::Smoke)
            val += 25;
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
            {
                std::cout << "  [!] " << name << " masih neonatal (<3 mgg) dan butuh induk menyusui atau Kitten Formula!\n";
                printDialogue(name, "Meow... aku masih terlalu kecil, butuh susu hangat!");
                printDialogue("Kamu", "Sabar ya " + name + ", kita siapkan formula atau dampingi induknya.");
            }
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
        else if (hunger < 95 && !quiet)
        {
            std::cout << "  [!] Stok makanan habis!\n";
        }
        if (thirst < 95 && waterStock > 0)
        {
            waterStock--;
            thirst = std::min(100, thirst + 40);
            bladderNeed = std::min(100, bladderNeed + 15);
            didAction = true;
        }
        else if (thirst < 95 && !quiet)
        {
            std::cout << "  [!] Stok air minum habis!\n";
        }
        if (didAction)
        {
            if (hunger >= 70 && thirst >= 70)
                health = std::min(100, health + 4);
            if (!quiet)
            {
                std::cout << "  -> " << name << " makan & minum (Kenyang: " << hunger
                          << "%, Segar: " << thirst << "%, Toilet: " << bladderNeed << "%).\n";
                printDialogue("Kamu", "Ini makanan dan air segar buat kamu, " + name + ".");
                printDialogue(name, "Mrrp-nyaww! Enak sekali, terima kasih!");
            }
        }
        else if (!quiet)
        {
            std::cout << "  [i] " << name << " sudah kenyang (" << hunger << "%) & cukup minum (" << thirst << "%).\n";
            printDialogue(name, "Purr... perutku dan tenggorokanku sudah puas.");
        }
        return didAction;
    }

    bool batheAndGroom(const Equipment &eq, bool quiet = false)
    {
        if (isNeonatal())
        {
            cleanliness = std::min(100, cleanliness + 20);
            if (!quiet)
            {
                std::cout << "  -> " << name << " diseka kain hangat (Bersih: " << cleanliness << "%).\n";
                printDialogue("Kamu", "Pelan-pelan ya, kita seka pakai kain hangat.");
                printDialogue(name, "Mew... hangat dan nyaman.");
            }
            return true;
        }
        if (cleanliness >= 85)
        {
            if (!quiet)
            {
                std::cout << "  [i] Bulu " << name << " sudah bersih (" << cleanliness << "%).\n";
                printDialogue(name, "Bulu " + colorToStr(color) + "-ku sudah rapi dan wangi!");
            }
            return false;
        }
        int stressAdd = (origin == Origin::Feral) ? 18 : 8;
        if (eq.groomingKits > 0)
            stressAdd = std::max(2, stressAdd - 5);

        cleanliness = std::min(100, cleanliness + 45);
        stress = std::min(100, stress + stressAdd);
        health = std::min(100, health + 5);
        currentBehavior = Behavior::Grooming;
        if (!quiet)
        {
            std::cout << "  -> " << name << " selesai mandi & grooming (Bersih: " << cleanliness
                      << "%, Stres: " << stress << "%).\n";
            printDialogue("Kamu", "Sudah bersih sekarang, " + name + ". Ayo kita sisir bulunya.");
            printDialogue(name, origin == Origin::Feral ? "Hiss-mrr... agak kaget, tapi buluku jadi enteng."
                                                        : "Mrr-purr... segar sekali rasanya!");
        }
        return true;
    }

    bool useOrStimulateToilet(Equipment &eq, bool quiet = false)
    {
        if (isNeonatal())
        {
            bladderNeed = 0;
            cleanliness = std::min(100, cleanliness + 10);
            if (!quiet)
            {
                std::cout << "  -> Stimulasi buang air " << name << " berhasil.\n";
                printDialogue("Kamu", "Nah, sudah lega ya sayang.");
                printDialogue(name, "Mew... nyaman.");
            }
            return true;
        }
        if (eq.litterBoxes <= 0)
        {
            if (!quiet)
            {
                std::cout << "  [!] Tidak ada Litter Box! " << name << " stres.\n";
                printDialogue(name, "Meow?! Mana litter box-nya? Aku bingung!");
            }
            stress = std::min(100, stress + 15);
            return false;
        }
        if (eq.litterCleanliness < 25)
        {
            if (!quiet)
            {
                std::cout << "  [!] Litter Box kotor (" << eq.litterCleanliness << "%). Bersihkan pasir dulu!\n";
                printDialogue(name, "Ugh, pasirnya terlalu kotor... aku tunggu dibersihkan dulu.");
            }
            stress = std::min(100, stress + 10);
            return false;
        }
        bladderNeed = 0;
        eq.litterCleanliness = std::max(0, eq.litterCleanliness - 3);
        litterSkill = std::min(100, litterSkill + (isKitten() ? 15 : 5));
        stress = std::max(0, stress - 8);
        currentBehavior = Behavior::UsingLitterBox;
        if (!quiet)
        {
            std::cout << "  -> " << name << " buang air di Litter Box (Bersih Pasir: " << eq.litterCleanliness << "%).\n";
            printDialogue("Kamu", "Pintar, " + name + " pakai litter box dengan tertib.");
            printDialogue(name, "Mrrp! Sudah beres dan rapi.");
        }
        return true;
    }

    bool interactPlay(const Equipment &eq, bool quiet = false)
    {
        if (isNeonatal())
        {
            if (!quiet)
            {
                std::cout << "  [!] " << name << " masih fase awal, jaga kehangatannya saja.\n";
                printDialogue("Kamu", "Tidur dulu ya kecil, aku jaga di dekatmu.");
            }
            return false;
        }
        if (stress > 80 && origin == Origin::Feral)
        {
            stress = std::min(100, stress + 8);
            if (!quiet)
            {
                std::cout << "  [!] " << name << " terlalu stres & defensif.\n";
                printDialogue(name, "Grr-hiss! Beri aku ruang dulu...");
                printDialogue("Kamu", "Baik, aku tidak memaksamu, " + name + ".");
            }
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
            currentBehavior = isKitten() ? Behavior::PlayingKitten : Behavior::PurringComfort;
            if (!quiet)
            {
                std::cout << "  -> Main & sosialisasi " << name << " (Trust: " << trust
                          << "%, Stres: " << stress << "%, Berburu: " << huntingSkill << "%).\n";
                printDialogue("Kamu", "Tangkap mainannya, " + name + "!");
                printDialogue(name, "Mrr-lompat! Seru banget main bareng kamu!");
            }
        }
        else
        {
            currentBehavior = (trust >= 65) ? Behavior::Kneading : Behavior::PurringComfort;
            if (!quiet)
            {
                std::cout << "  -> Mengelus lembut " << name << " (Trust: " << trust
                          << "%, Stres: " << stress << "%).\n";
                printDialogue("Kamu", "Kucing hebat, " + name + " makin tenang.");
                printDialogue(name, "Purrrrr... aku suka dielus seperti ini.");
            }
        }
        return true;
    }

    bool vetQuickCheckup(int &money, Equipment &eq, bool quiet = false)
    {
        if (health >= 90 && stress <= 25)
            return false;
        if (eq.medicineStock > 0)
            eq.medicineStock--;
        else if (money >= 50)
            money -= 50;
        else
        {
            if (!quiet)
                std::cout << "  [!] Dana/obat kurang untuk check-up " << name << ".\n";
            return false;
        }
        health = std::min(100, health + 35);
        stress = std::max(0, stress - 8);
        weeksSinceLastCheckup = 0;
        if (!quiet)
        {
            std::cout << "  -> Check-Up " << name << " selesai! Sehat: " << health << "%.\n";
            printDialogue("Kamu", "Dokter sudah memeriksa " + name + ", sekarang jauh lebih baik.");
            printDialogue(name, "Mrr-meow... badanku terasa lebih kuat!");
        }
        return true;
    }

    void vetCheckupAndVaccine(int &money, Equipment &eq)
    {
        std::cout << "\n--- Dokter Hewan: " << name << " ---\n"
                  << "1. Medical Check-Up & Obat (50 koin / 1 obat)\n"
                  << "2. Vaksinasi (90 koin) [" << (vaccinated ? "Sudah" : "Belum") << "]\n"
                  << "3. Sterilisasi (" << (sex == Sex::Female ? "140" : "100") << " koin)\n"
                  << "0. Batal\n";
        int opt = promptInt("Pilih: ");
        if (opt == 1)
        {
            if (eq.medicineStock > 0)
                eq.medicineStock--;
            else if (money >= 50)
                money -= 50;
            else
            {
                std::cout << "  [!] Uang tidak cukup (butuh 50 koin).\n";
                return;
            }
            health = std::min(100, health + 35);
            stress = std::max(0, stress - 5);
            weeksSinceLastCheckup = 0;
            std::cout << "  -> Check-Up selesai! Sehat: " << health << "%.\n";
            printDialogue("Kamu", "Ini obatnya ya " + name + ", biar cepat pulih.");
            printDialogue(name, "Mrrp... terasa lebih enakan.");
        }
        else if (opt == 2)
        {
            if (vaccinated)
            {
                std::cout << "  [i] " << name << " sudah divaksin.\n";
                return;
            }
            if (ageWeeks < 8)
            {
                std::cout << "  [!] Usia " << name << " < 8 minggu, belum waktunya vaksin.\n";
                return;
            }
            if (money < 90)
            {
                std::cout << "  [!] Uang tidak cukup (butuh 90 koin).\n";
                return;
            }
            money -= 90;
            vaccinated = true;
            health = std::min(100, health + 10);
            weeksSinceLastCheckup = 0;
            std::cout << "  -> " << name << " berhasil divaksin!\n";
            printDialogue("Kamu", "Selesai vaksinnya, " + name + ". Perlindungan ekstra buat kamu.");
            printDialogue(name, "Meow~ siap menjaga kesehatan!");
        }
        else if (opt == 3)
        {
            sterilize(money);
        }
    }

    void sterilize(int &money)
    {
        if (neutered)
        {
            std::cout << "  [!] " << name << " sudah disterilisasi.\n";
            return;
        }
        if (ageWeeks < 20)
        {
            std::cout << "  [!] Usia terlalu muda untuk sterilisasi (< 20 minggu).\n";
            return;
        }
        if (pregnant || nursing)
        {
            std::cout << "  [!] Tidak bisa sterilisasi saat hamil/menyusui.\n";
            return;
        }
        int cost = (sex == Sex::Female) ? 140 : 100;
        if (money < cost)
        {
            std::cout << "  [!] Uang kurang (biaya: " << cost << " koin).\n";
            return;
        }
        money -= cost;
        neutered = true;
        inHeat = false;
        health = std::max(10, health - 10);
        stress = std::min(100, stress + 15);
        trust = std::min(maxTrustCap(), trust + 8);
        weeksSinceLastCheckup = 0;
        std::cout << "  -> " << name << " disterilisasi (-" << cost << " koin).\n";
        printDialogue("Kamu", "Istirahat yang cukup ya " + name + ", kamu aman dan disayang.");
        printDialogue(name, "Purr... terima kasih sudah merawatku.");
    }

    bool huntPrey(std::mt19937 &rng, int &foodStock, int &waterStock, int &coins, int &preyPool)
    {
        if (isKitten())
        {
            std::cout << "  [!] " << name << " masih kitten, belum siap berburu.\n";
            printDialogue(name, "Meow! Aku masih latihan melompat dulu.");
            return false;
        }
        if (pregnant || nursing)
        {
            std::cout << "  [!] " << name << " sedang hamil/menyusui.\n";
            printDialogue(name, "Mrr... aku fokus menjaga kehamilan/anak-anak dulu.");
            return false;
        }
        if (energy < 30 || hunger < 25 || thirst < 25 || health < 35)
        {
            std::cout << "  [!] " << name << " belum fit untuk berburu.\n";
            printDialogue(name, "Mew... tenagaku belum cukup untuk berburu sekarang.");
            return false;
        }
        if (preyPool <= 0)
        {
            std::cout << "  [!] Mangsa di area sedang menipis.\n";
            return false;
        }

        energy -= 25;
        hunger = std::max(0, hunger - 15);
        thirst = std::max(0, thirst - 18);
        cleanliness = std::max(0, cleanliness - 15);
        preyPool = std::max(0, preyPool - 1);

        int originBonus = (origin == Origin::Feral) ? 25 : (origin == Origin::Stray ? 12 : -5);
        int tempBonus = (temperament.primary == Temperament::Hunter || temperament.secondary == Temperament::Hunter) ? 12 : 0;
        int chance = std::clamp(huntingSkill + originBonus + tempBonus - (stress / 4), 10, 92);

        std::uniform_int_distribution<int> dist(1, 100);
        if (dist(rng) <= chance)
        {
            int caughtFood = (origin == Origin::Feral) ? 2 : 1;
            int saleBonus = (origin == Origin::Domestic) ? 10 : 20;
            foodStock += caughtFood;
            waterStock = std::min(999, waterStock + 1);
            coins += saleBonus;
            huntingSkill = std::min(100, huntingSkill + 4);
            currentBehavior = Behavior::PurringComfort;
            std::cout << "  -> " << name << " sukses berburu! +" << caughtFood
                      << " makanan, +" << saleBonus << " koin.\n";
            printDialogue("Kamu", "Hebat sekali hasil buruanmu, " + name + "!");
            printDialogue(name, "Mrr-nyam! Hasil tangkapan buat koloni kita!");
            return true;
        }
        int injury = (origin == Origin::Feral) ? 8 : 14;
        if (eternal)
            injury = 0;
        health = std::max(5, health - injury);
        stress = std::min(100, stress + 12);
        currentBehavior = Behavior::PurringDistress;
        std::cout << "  -> " << name << " gagal berburu (-" << injury << " sehat, +stres, bulu kotor).\n";
        printDialogue(name, "Hiss-meow... mangsanya lolos dan buluku kotor.");
        printDialogue("Kamu", "Tidak apa-apa " + name + ", sini kita bersihkan dan istirahat.");
        return false;
    }

    int duelWith(Cat &opponent, std::mt19937 &rng, bool quiet = false)
    {
        auto power = [](const Cat &c)
        {
            int p = 30;
            p += c.huntingSkill / 2;
            p += (c.temperament.primary == Temperament::Hunter) ? 25 : 0;
            p += (c.temperament.secondary == Temperament::Hunter) ? 12 : 0;
            p += (c.temperament.primary == Temperament::Active) ? 10 : 0;
            p += (c.origin == Origin::Feral) ? 15 : (c.origin == Origin::Stray ? 8 : 0);
            p += c.health / 4;
            p -= c.stress / 5;
            if (c.isSenior())
                p -= 15;
            if (c.isKitten())
                p -= 30;
            if (c.pregnant || c.nursing)
                p -= 25;
            return std::clamp(p, 5, 150);
        };

        int myPower = power(*this);
        int oppPower = power(opponent);
        int total = myPower + oppPower;
        std::uniform_int_distribution<int> roll(1, total);
        int r = roll(rng);

        bool iWin = r <= myPower;
        int margin = std::abs(myPower - oppPower) / 3 + 8;

        auto applyResult = [](Cat &winner, Cat &loser, int margin)
        {
            winner.huntingSkill = std::min(100, winner.huntingSkill + 3);
            winner.trust = std::min(winner.maxTrustCap(), winner.trust + 2);
            winner.energy = std::max(0, winner.energy - 15);
            int wDmg = winner.eternal ? 0 : margin / 3;
            winner.health = std::max(5, winner.health - wDmg);
            winner.stress = std::min(100, winner.stress + 8);
            winner.currentBehavior = Behavior::Scratching;

            loser.huntingSkill = std::max(0, loser.huntingSkill - 3);
            loser.energy = std::max(0, loser.energy - 25);
            int lDmg = loser.eternal ? 0 : margin;
            int floor = loser.eternal ? 25 : 5;
            loser.health = std::max(floor, loser.health - lDmg);
            loser.stress = std::min(100, loser.stress + 20);
            loser.cleanliness = std::max(0, loser.cleanliness - 20);
            loser.currentBehavior = Behavior::PurringDistress;
        };

        if (iWin)
            applyResult(*this, opponent, margin);
        else
            applyResult(opponent, *this, margin);

        if (!quiet)
        {
            std::cout << "  [DUEL] " << name << " (Power " << myPower << ") vs "
                      << opponent.name << " (Power " << oppPower << ")\n";
            std::cout << "  -> " << (iWin ? name : opponent.name) << " MENANG! "
                      << (iWin ? opponent.name : name) << " kalah dengan -" << margin << " HP.\n";
            if (this->eternal)
                std::cout << "  [ETERNAL] " << name << " kebal cedera.\n";
            if (opponent.eternal)
                std::cout << "  [ETERNAL] " << opponent.name << " kebal cedera.\n";
        }
        return iWin ? 1 : -1;
    }

    bool advanceWeek(std::mt19937 &rng, Equipment &eq, bool hasAdultMentor,
                     std::vector<BirthEvent> &birthQueue, const Cat *mateForLitter,
                     std::string &deathReason, bool quietLog = false)
    {
        ageWeeks++;
        weeksSinceLastCheckup++;
        bool damWasStressed = (stress >= 60);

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
                nursing = false;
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

                CoatGenotype fallbackSire;
                TemperamentProfile fallbackSireTemp;
                fallbackSireTemp.primary = Temperament::Active;
                fallbackSireTemp.secondary = Temperament::Affectionate;

                CoatGenotype sireGeno = mateForLitter ? mateForLitter->genotype : fallbackSire;
                TemperamentProfile sireTemp = mateForLitter ? mateForLitter->temperament : fallbackSireTemp;
                std::string dadName = !mateName.empty() ? mateName : (mateForLitter ? mateForLitter->name : "Unknown");
                int recordedSireId = mateId;
                mateId = -1;
                mateName.clear();

                if (!quietLog)
                {
                    std::cout << "  [*] " << name << " siap melahirkan anak kucing!\n";
                    printDialogue(name, "Mrr-meow... waktunya melahirkan anak-anak kita!");
                    if (mateForLitter)
                        printDialogue(mateForLitter->name, "Mrrp~ aku siap menjaga kalian di samping.");
                }
                birthQueue.push_back({id, recordedSireId, name, dadName,
                                      genotype, sireGeno, temperament, sireTemp, damWasStressed});
            }
        }
        else if (!neutered && sex == Sex::Female && ageWeeks >= 24 && ageWeeks <= 468 && !nursing && !pregnant)
        {
            std::uniform_int_distribution<int> heatDist(1, 100);
            if (!inHeat && heatDist(rng) <= 45)
            {
                inHeat = true;
                stress = std::min(100, stress + 8);
                if (!quietLog)
                    printDialogue(name, "Meoww-mrrp... aku sedang masuk masa birahi nih.");
            }
            else if (inHeat && heatDist(rng) <= 50)
            {
                inHeat = false;
            }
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
            trust = std::min(maxTrustCap(), trust + 4);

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
            if (thirst < 15)
                deathReason = "dehidrasi berat";
            else if (hunger < 15)
                deathReason = "malnutrisi dan kelaparan berat";
            else if (isNeonatal())
                deathReason = "komplikasi suhu dingin/neonatal";
            else if (isSenior())
                deathReason = "usia sangat lanjut (" + std::to_string(ageWeeks / 48) + " tahun)";
            else
                deathReason = "penyakit/luka berat yang tidak tertangani";
            return false;
        }
        if (ageWeeks >= 768 && !eternal)
        {
            std::uniform_int_distribution<int> oldDist(1, 100);
            if (oldDist(rng) <= 18)
            {
                deathReason = "usia tua (" + std::to_string(ageWeeks / 48) + " tahun)";
                return false;
            }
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
            << ' ' << static_cast<int>(color) << ' ' << ageWeeks << ' ' << (neutered ? 1 : 0)
            << ' ' << (eternal ? 1 : 0) << '\n';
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
        out << "CAT_END\n";
    }

    static bool loadFromStream(std::istream &in, Cat &outCat, int saveVersion = 4)
    {
        std::string tag;
        if (!(in >> tag) || tag != "CAT_BEGIN")
            return false;

        int sx = 0, orig = 0, col = 0, neut = 0, eter = 0;
        if (!(in >> outCat.id >> sx >> orig >> col >> outCat.ageWeeks >> neut))
            return false;
        outCat.sex = static_cast<Sex>(sx);
        outCat.origin = static_cast<Origin>(orig);
        outCat.color = static_cast<CoatColor>(col);
        outCat.neutered = (neut != 0);
        if (!(in >> eter))
        {
            in.clear();
            std::string dummy;
            std::getline(in, dummy);
            eter = 0;
        }
        outCat.eternal = (eter != 0);

        if (!readLengthPrefixedString(in, outCat.name))
            return false;
        if (!readLengthPrefixedString(in, outCat.motherName))
            return false;
        if (!readLengthPrefixedString(in, outCat.fatherName))
            return false;
        if (!readLengthPrefixedString(in, outCat.mateName))
            return false;

        int x1Code = 111, x2Code = 111, xxy = 0, ag = 1, dil = 0, ws = 0, sm = 0, pCol = 5, useP = 0, dw = 0;
        bool ok = false;
        if (saveVersion >= 4)
        {
            ok = static_cast<bool>(in >> x1Code >> x2Code >> xxy >> ag >> dil >> ws >> sm >> pCol >> useP >> dw);
        }
        else
        {
            ok = static_cast<bool>(in >> x1Code >> x2Code >> xxy >> ag >> dil >> ws >> sm >> pCol >> useP);
        }
        if (!ok)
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
        if (saveVersion < 4 && outCat.genotype.usePreset && outCat.genotype.presetColor == CoatColor::White)
        {
            outCat.genotype.dominantWhite = true;
        }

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

        std::string endTag;
        if (!(in >> endTag) || endTag != "CAT_END")
            return false;
        return true;
    }

    void printCompactLine() const
    {
        std::cout << "[" << id << "] " << name
                  << " (" << sexToStr(sex) << ", " << originToStr(origin) << ")\n"
                  << "    Warna: " << colorToStr(color)
                  << " | Sifat: " << tempToStr(temperament.primary)
                  << " | Usia: " << ageWeeks << "mgg";
        if (vaccinated)
            std::cout << " [Vaksin]";
        if (neutered)
            std::cout << " [Steril]";
        if (eternal)
            std::cout << " [ETERNAL]";
        if (inHeat)
            std::cout << " [Birahi]";
        if (pregnant)
            std::cout << " [Hamil " << gestationWeeks << "/9mgg]";
        if (nursing)
            std::cout << " [Menyusui]";
        std::cout << "\n    Makan:" << hunger << "% Minum:" << thirst
                  << "% Bersih:" << cleanliness << "% Sehat:" << health << "% Stres:" << stress << "%\n"
                  << "    Aksi: " << behaviorToStr(currentBehavior) << "\n";
    }
};

// ================== GAME ==================

class CatEmpireGame
{
private:
    const std::string defaultSaveFile = "catempire_save.txt";
    const std::string defaultExportFile = "catempire_export.txt";
    int totalWeeksElapsed = 0;
    int money = 1500;
    int foodStock = 40;
    int waterStock = 45;
    int preyPool = 18;
    int nextCatId = 1;
    int autoNameCounter = 1;
    bool showAllCats = true;
    bool cheatUnlimitedCoins = false;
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

    bool spendMoney(int amount)
    {
        if (cheatUnlimitedCoins)
            return true;
        if (money < amount)
            return false;
        money -= amount;
        return true;
    }

    bool requireOwned(Cat *c, const std::string &actionName)
    {
        if (!c)
        {
            std::cout << "  [!] ID tidak ditemukan.\n";
            return false;
        }
        if (!c->isOwned())
        {
            std::cout << "  [!] " << c->name << " bukan kucing milikmu ("
                      << originToStr(c->origin) << "). Aksi \"" << actionName
                      << "\" hanya untuk kucing Milikmu.\n";
            printDialogue(c->name, "Hiss... aku bukan kucingmu, jangan sentuh aku!");
            return false;
        }
        return true;
    }

    bool offerAdoption(Cat &c, const std::string &defaultAsal)
    {
        std::cout << "\n  " << c.name << " (" << sexToStr(c.sex) << ", " << colorToStr(c.color)
                  << ") berhasil diselamatkan dari kondisi " << defaultAsal << ".\n"
                  << "  Adopsi " << c.name << " jadi kucing Milikmu sekarang? (1 = Ya, 2 = Biarkan tetap liar)\n";
        int opt = promptInt("  Pilih (1/2): ");
        if (opt == 1)
        {
            c.origin = Origin::Domestic;
            if (c.temperament.primary == Temperament::Affectionate)
                c.trust = std::min(c.maxTrustCap(), c.trust + 10);
            c.stress = std::max(0, c.stress - 10);
            std::cout << "  -> [ADOPTI] " << c.name << " resmi jadi kucing Milikmu! Sekarang bisa diberi makan, dimandikan, dan dirawat.\n";
            printDialogue("Kamu", "Mulai sekarang kamu bagian dari keluarga, " + c.name + "!");
            printDialogue(c.name, "Mrr-purrrr... aku percaya padamu. Terima kasih sudah mengadopsiku!");
            return true;
        }
        std::cout << "  -> " << c.name << " dibiarkan tetap liar (" << originToStr(c.origin)
                  << "). Bisa diadopsi nanti lewat menu 7-2 lagi atau saat kawin.\n";
        printDialogue("Kamu", "Baik " + c.name + ", kamu bebas dulu. Kalau mau pulang, pintuku terbuka.");
        printDialogue(c.name, "Grr-mrr... aku akan mengawasi dari kejauhan dulu.");
        return false;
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
        std::cout << "  Pilih Warna Bulu:\n"
                  << "   1. Oren         2. Calico       3. Hitam        4. Putih\n"
                  << "   5. Tortoiseshell 6. Tabby       7. Abu-abu      8. Bicolor\n"
                  << "   9. Krem        10. Smoke       11. Tuxedo       12. Lilac\n"
                  << "  13. Cinnamon    14. Russet      15. Silver Tabby 16. Amber\n";
        int cOpt = promptInt("  Pilih nomor warna (1-16): ");
        cOpt = std::clamp(cOpt, 1, 16);
        return static_cast<CoatColor>(cOpt - 1);
    }

    int promptQuantity(const std::string &label, int unitPrice, int maxAllowed = 999)
    {
        int qty = promptInt("  Jumlah " + label + " yang ingin dibeli (" + std::to_string(unitPrice) + " koin/unit, 0 = batal): ");
        if (qty <= 0)
            return 0;
        if (qty > maxAllowed)
        {
            std::cout << "  [i] Jumlah dibatasi maksimal " << maxAllowed << " per transaksi.\n";
            qty = maxAllowed;
        }
        long long totalCost = static_cast<long long>(qty) * unitPrice;
        if (!cheatUnlimitedCoins && totalCost > money)
        {
            std::cout << "  [!] Koin tidak cukup (butuh " << totalCost << " koin, punya " << money << " koin).\n";
            return 0;
        }
        if (!cheatUnlimitedCoins)
            money -= static_cast<int>(totalCost);
        return qty;
    }

    void feedAndDrinkMenu()
    {
        std::cout << "\n--- Makan & Minum ---\n1. Satu Kucing (by ID)\n2. SEMUA Kucing Milikmu\n0. Batal\n";
        int opt = promptInt("Pilih: ");
        if (opt == 1)
        {
            int id = promptInt("ID kucing: ");
            Cat *c = findCatById(id);
            if (requireOwned(c, "memberi makan"))
                c->feedAndDrink(foodStock, waterStock, eq.hasKittenFormula, false);
        }
        else if (opt == 2)
        {
            int servedCount = 0;
            for (auto &c : cats)
            {
                if (!c.isOwned())
                    continue;
                if (c.nursing || c.isKitten())
                {
                    if (c.feedAndDrink(foodStock, waterStock, eq.hasKittenFormula, true))
                        servedCount++;
                }
            }
            for (auto &c : cats)
            {
                if (!c.isOwned() || c.nursing || c.isKitten())
                    continue;
                if (c.feedAndDrink(foodStock, waterStock, eq.hasKittenFormula, true))
                    servedCount++;
            }
            std::cout << "  -> Selesai memberi makan & minum " << servedCount
                      << " kucing milikmu! (Sisa Makan: " << foodStock << ", Air: " << waterStock << ").\n";
            printDialogue("Kamu", "Semua kucing milikmu sudah dapat makan dan air minum ya!");
            for (const auto &c : cats)
            {
                if (c.isOwned())
                {
                    printDialogue(c.name, "Mrrp-meow! Terima kasih, aku kebagian!");
                    break;
                }
            }
        }
    }

    void batheMenu()
    {
        std::cout << "\n--- Mandi & Grooming ---\n1. Satu Kucing (by ID)\n2. MANDIKAN SEMUA Kucing Milikmu\n0. Batal\n";
        int opt = promptInt("Pilih: ");
        if (opt == 1)
        {
            int id = promptInt("ID kucing: ");
            Cat *c = findCatById(id);
            if (requireOwned(c, "memandikan"))
                c->batheAndGroom(eq, false);
        }
        else if (opt == 2)
        {
            int bathedCount = 0;
            for (auto &c : cats)
            {
                if (!c.isOwned())
                    continue;
                if (c.batheAndGroom(eq, true))
                    bathedCount++;
            }
            std::cout << "  -> " << bathedCount << " kucing milikmu selesai dimandikan & dirapikan!\n";
            printDialogue("Kamu", "Giliran mandi massal selesai, semua kucing milikmu tampak rapi.");
        }
    }

    void toiletAllCats(bool autoCleanSand, bool showMassDialogue = true)
    {
        if (eq.litterBoxes <= 0)
        {
            std::cout << "  [!] Tidak ada Litter Box!\n";
            return;
        }
        if (autoCleanSand && eq.litterCleanliness < 40 && (cheatUnlimitedCoins || money >= 20))
        {
            if (!cheatUnlimitedCoins)
                money -= 20;
            eq.litterCleanliness = 100;
            std::cout << "  [i] Litter Box otomatis dibersihkan" << (cheatUnlimitedCoins ? " (cheat: gratis)." : " (-20 koin).") << "\n";
        }
        int doneCount = 0;
        for (auto &c : cats)
        {
            if (!c.isOwned())
                continue;
            if (eq.litterCleanliness < 25 && autoCleanSand && (cheatUnlimitedCoins || money >= 20))
            {
                if (!cheatUnlimitedCoins)
                    money -= 20;
                eq.litterCleanliness = 100;
            }
            if (c.useOrStimulateToilet(eq, true))
                doneCount++;
        }
        std::cout << "  -> " << doneCount << " kucing milikmu selesai buang air (Bersih Pasir: "
                  << eq.litterCleanliness << "%).\n";
        if (showMassDialogue && doneCount > 0)
        {
            printDialogue("Kamu", "Litter box sudah siap dan bersih, silakan buang air dengan nyaman.");
            for (const auto &c : cats)
            {
                if (c.isOwned())
                {
                    printDialogue(c.name, "Mrrp! Rapi dan bersih di litter box.");
                    break;
                }
            }
        }
    }

    void toiletMenu()
    {
        std::cout << "\n--- Buang Air / Litter Box ---\n1. Satu Kucing (by ID)\n2. SEMUA Kucing Milikmu\n0. Batal\n";
        int opt = promptInt("Pilih: ");
        if (opt == 1)
        {
            int id = promptInt("ID kucing: ");
            Cat *c = findCatById(id);
            if (requireOwned(c, "membantu buang air"))
                c->useOrStimulateToilet(eq, false);
        }
        else if (opt == 2)
        {
            toiletAllCats(true, true);
        }
    }

    void playAndToiletMenu()
    {
        std::cout << "\n--- Main & Buang Air ---\n1. Main Satu (by ID)\n2. Main SEMUA Kucing Milikmu\n3. MAIN + BUANG AIR SEMUA Kucing Milikmu\n0. Batal\n";
        int opt = promptInt("Pilih: ");
        if (opt == 1)
        {
            int id = promptInt("ID kucing: ");
            Cat *c = findCatById(id);
            if (requireOwned(c, "mengajak main"))
                c->interactPlay(eq, false);
        }
        else if (opt == 2 || opt == 3)
        {
            int playedCount = 0;
            for (auto &c : cats)
            {
                if (!c.isOwned())
                    continue;
                if (c.interactPlay(eq, true))
                    playedCount++;
            }
            std::cout << "  -> " << playedCount << " kucing milikmu selesai bermain & bersosialisasi!\n";
            printDialogue("Kamu", "Ayo main bersama semuanya!");
            std::vector<const Cat *> owned;
            for (const auto &c : cats)
                if (c.isOwned())
                    owned.push_back(&c);
            if (owned.size() >= 2)
            {
                printDialogue(owned[0]->name, "Mrr-lompat! Ayo kejar mainannya, " + owned[1]->name + "!");
                printDialogue(owned[1]->name, "Meow~ aku ikut mengejar!");
            }
            else if (owned.size() == 1)
            {
                printDialogue(owned[0]->name, "Mrr-purr! Seru sekali main hari ini!");
            }
            if (opt == 3)
                toiletAllCats(true, true);
        }
    }

    void vetMenu()
    {
        std::cout << "\n--- Dokter Hewan ---\n1. Periksa / Vaksin / Steril Satu (by ID)\n2. CHECK-UP + BUANG AIR SEMUA Kucing Milikmu\n0. Batal\n";
        int opt = promptInt("Pilih: ");
        if (opt == 1)
        {
            int id = promptInt("ID kucing: ");
            Cat *c = findCatById(id);
            if (requireOwned(c, "memeriksa ke dokter"))
                c->vetCheckupAndVaccine(money, eq);
        }
        else if (opt == 2)
        {
            int checkedCount = 0;
            for (auto &c : cats)
            {
                if (!c.isOwned())
                    continue;
                if (c.vetQuickCheckup(money, eq, true))
                    checkedCount++;
            }
            std::cout << "  -> Check-up massal selesai (" << checkedCount
                      << " kucing milikmu ditangani, sisa obat: " << eq.medicineStock
                      << ", koin: " << money << ").\n";
            printDialogue("Kamu", "Sudah diperiksa dokter dan dibantu buang air semuanya.");
            toiletAllCats(true, false);
        }
    }

    void interactiveBreedCats()
    {
        std::cout << "\n--- Kawinkan Kucing (Mode Interaktif) ---\n";
        int idA = promptInt("ID kucing 1: ");
        int idB = promptInt("ID kucing 2: ");

        Cat *a = findCatById(idA);
        Cat *b = findCatById(idB);
        if (!a || !b || a->id == b->id)
        {
            std::cout << "  [!] Pilihan ID tidak valid.\n";
            return;
        }
        Cat *female = (a->sex == Sex::Female) ? a : ((b->sex == Sex::Female) ? b : nullptr);
        Cat *male = (a->sex == Sex::Male) ? a : ((b->sex == Sex::Male) ? b : nullptr);
        if (!female || !male)
        {
            std::cout << "  [!] Harus memilih 1 Jantan dan 1 Betina.\n";
            return;
        }
        if (!female->canBreed() || !male->canBreed())
        {
            std::cout << "  [!] Syarat usia/kesehatan belum terpenuhi (usia 26-468 mgg, sehat >=65%, tidak steril/hamil/menyusui).\n";
            return;
        }
        if (!female->inHeat)
        {
            std::cout << "  [!] " << female->name << " belum dalam status [Birahi]. Majukan minggu, tunggu siklus, atau pakai Menu 20 (Boost Birahi).\n";
            printDialogue(female->name, "Mrr... aku belum masuk masa birahi saat ini.");
            return;
        }

        std::cout << "\nPasangan: " << male->name << " (Jantan) x " << female->name << " (Betina - Birahi)\n"
                  << "1. Mainkan " << male->name << " (Jantan)\n"
                  << "2. Mainkan " << female->name << " (Betina)\n";
        int role = promptInt("Pilih (1/2): ");

        int chemistry = 55;
        if (role == 1)
        {
            printDialogue("Kamu", "Ayo " + male->name + ", dekati " + female->name + " dengan sabar.");
            printDialogue(male->name, "Mrrp~ aku mendekat pelan sambil mendengkur.");
            printDialogue(female->name, "Meow-mrr... kamu lembut sekali, " + male->name + ".");

            std::cout << "\n[Roleplay: " << male->name << " - Jantan]\n"
                      << "Langkah 1 - Pendekatan awal:\n"
                      << "  1. Mendekat pelan sambil mendengkur lembut\n"
                      << "  2. Langsung mengejar agresif\n"
                      << "  3. Menggosokkan pipi & memberi sinyal lembut\n";
            int s1 = promptInt("Pilih: ");
            if (s1 == 1 || s1 == 3)
            {
                chemistry += 18;
                female->stress = std::max(0, female->stress - 6);
                printDialogue(female->name, "Purr~ aku merasa nyaman di dekatmu.");
            }
            else
            {
                chemistry -= 10;
                female->stress = std::min(100, female->stress + 8);
                printDialogue(female->name, "Hiss-meow! Pelan-pelan dong, " + male->name + "!");
            }

            std::cout << "\nLangkah 2 - Saat " << female->name << " menunjukkan postur siap kawin:\n"
                      << "  1. Menjaga posisi lembut & ritme alami\n"
                      << "  2. Terburu-buru tanpa menunggu respons\n";
            int s2 = promptInt("Pilih: ");
            if (s2 == 1)
            {
                chemistry += 20;
                male->trust = std::min(male->maxTrustCap(), male->trust + 4);
                printDialogue(male->name, "Mrr-purr... kita jaga ritmenya bersama.");
            }
            else
            {
                chemistry -= 8;
                printDialogue(female->name, "Mew... agak terburu-buru nih.");
            }
        }
        else
        {
            printDialogue("Kamu", "Kita ikuti perasaan " + female->name + " ya.");
            printDialogue(female->name, "Meoww-mrrp~ aku sedang hangat masa birahi, " + male->name + ".");
            printDialogue(male->name, "Mrrp~ aku ada di dekatmu, " + female->name + ".");

            std::cout << "\n[Roleplay: " << female->name << " - Betina]\n"
                      << "Langkah 1 - " << male->name << " mendekat saat masa birahi:\n"
                      << "  1. Memanggil lembut (calling) & berguling\n"
                      << "  2. Menjaga jarak & mengamati dulu\n"
                      << "  3. Memberi sinyal lordosis & mengizinkan mendekat\n";
            int s1 = promptInt("Pilih: ");
            if (s1 == 1 || s1 == 3)
            {
                chemistry += 20;
                female->stress = std::max(0, female->stress - 8);
                printDialogue(male->name, "Mrrp-purr! Aku mengerti sinyalnya, " + female->name + ".");
            }
            else
            {
                chemistry += 5;
                printDialogue(male->name, "Mrr... aku tunggu sampai kamu siap.");
            }

            std::cout << "\nLangkah 2 - Momen inti perkawinan:\n"
                      << "  1. Tetap tenang & menerima pasangan\n"
                      << "  2. Gelisah dan bergerak menghindar\n";
            int s2 = promptInt("Pilih: ");
            if (s2 == 1)
            {
                chemistry += 18;
                female->trust = std::min(female->maxTrustCap(), female->trust + 5);
                printDialogue(female->name, "Purrrrr~ momen ini terasa pas.");
            }
            else
            {
                chemistry -= 12;
                printDialogue(male->name, "Mew? Kamu gelisah ya, " + female->name + "?");
            }
        }

        int finalChance = std::clamp(chemistry, 35, 96);
        std::uniform_int_distribution<int> roll(1, 100);
        if (roll(rng) <= finalChance)
        {
            female->pregnant = true;
            female->gestationWeeks = 0;
            female->inHeat = false;
            female->mateId = male->id;
            female->mateName = male->name;
            male->energy = std::max(0, male->energy - 10);
            female->energy = std::max(0, female->energy - 10);
            std::cout << "\n  [♥] Berhasil! " << female->name << " kini HAMIL (~9 minggu) dari "
                      << male->name << " (Kecocokan: " << finalChance << "%).\n";
            printDialogue("Kamu", "Selamat ya " + female->name + " dan " + male->name + ", kita rawat sampai lahir!");
            printDialogue(female->name, "Mrr-purr... aku akan menjaga kehamilan ini baik-baik.");
            printDialogue(male->name, "Mrrp! Aku siap membantu menjaga kalian!");
        }
        else
        {
            std::cout << "\n  [!] Belum terjadi pembuahan minggu ini (Kecocokan: " << finalChance << "%). Coba lagi!\n";
            printDialogue(female->name, "Mew... belum terjadi kali ini, kita coba lagi nanti.");
            printDialogue(male->name, "Mrrp, tidak apa-apa " + female->name + ".");
        }
    }

    void processBirthEvents(const std::vector<BirthEvent> &birthQueue, bool autoName = false)
    {
        std::uniform_int_distribution<int> litterDist(2, 4);
        std::uniform_int_distribution<int> sexDist(0, 1);

        for (const auto &ev : birthQueue)
        {
            if (autoName)
            {
                int count = litterDist(rng);
                std::cout << "  [+] " << ev.motherName << " melahirkan " << count << " anak (auto-name).\n";
                for (int i = 0; i < count; ++i)
                {
                    Sex cSex = (sexDist(rng) == 0) ? Sex::Male : Sex::Female;
                    CoatGenotype cGeno = inheritCoatGenotype(cSex, ev.sireGeno, ev.damGeno, rng);
                    TemperamentProfile cTemp = inheritTemperament(ev.sireTemp, ev.damTemp, ev.damWasStressed, rng);
                    std::string defName = "Kitten-" + std::to_string(autoNameCounter++);
                    cats.emplace_back(nextCatId++, defName, cSex, Origin::Domestic,
                                      cGeno, cTemp, 0, ev.motherName, ev.fatherName);
                }
                continue;
            }

            std::cout << "\n==========================================\n"
                      << "  [★] KELAHIRAN ANAK KUCING!\n"
                      << "  Induk: " << ev.motherName << " x " << ev.fatherName << "\n"
                      << "==========================================\n"
                      << "1. Pilih Sendiri (Jumlah, Jenis Kelamin, Warna)\n"
                      << "2. Acak Alami Berdasarkan Genetika Induk\n";
            int mode = promptInt("Pilih (1/2): ");

            if (mode == 1)
            {
                int count = promptInt("Jumlah anak kucing yang lahir (1 - 6): ");
                count = std::clamp(count, 1, 6);
                for (int i = 0; i < count; ++i)
                {
                    std::cout << "\n--- Anak Kucing #" << (i + 1) << " ---\n";
                    int sxOpt = promptInt("Jenis kelamin (1 = Jantan, 2 = Betina): ");
                    Sex cSex = (sxOpt == 2) ? Sex::Female : Sex::Male;
                    CoatColor cColor = promptChooseCoatColor();
                    CoatGenotype cGeno = genotypeForColor(cSex, cColor, rng);
                    TemperamentProfile cTemp = inheritTemperament(ev.sireTemp, ev.damTemp, ev.damWasStressed, rng);
                    std::string defName = "Kitten-" + std::to_string(autoNameCounter++);
                    std::string chosenName = promptName("Nama anak #" + std::to_string(i + 1) +
                                                            " (Enter = \"" + defName + "\"): ",
                                                        defName);
                    cats.emplace_back(nextCatId++, chosenName, cSex, Origin::Domestic,
                                      cGeno, cTemp, 0, ev.motherName, ev.fatherName);
                    std::cout << "  -> " << chosenName << " (" << sexToStr(cSex) << ", "
                              << colorToStr(cColor) << ") lahir!\n";
                    printDialogue(ev.motherName, "Mrr-purr... selamat datang ke dunia, " + chosenName + ".");
                    printDialogue(chosenName, "Mew-mew~ hangat sekali di pelukan Ibu!");
                }
            }
            else
            {
                int count = litterDist(rng);
                std::cout << "  Lahir " << count << " anak kucing secara alami:\n";
                for (int i = 0; i < count; ++i)
                {
                    Sex cSex = (sexDist(rng) == 0) ? Sex::Male : Sex::Female;
                    CoatGenotype cGeno = inheritCoatGenotype(cSex, ev.sireGeno, ev.damGeno, rng);
                    CoatColor cColor = phenotypeFromGenotype(cSex, cGeno);
                    TemperamentProfile cTemp = inheritTemperament(ev.sireTemp, ev.damTemp, ev.damWasStressed, rng);
                    std::string defName = "Kitten-" + std::to_string(autoNameCounter++);
                    std::cout << "\n  Anak #" << (i + 1) << ": " << sexToStr(cSex)
                              << ", Warna: " << colorToStr(cColor)
                              << ", Sifat: " << tempToStr(cTemp.primary) << "\n";
                    std::string chosenName = promptName("  Beri nama (Enter = \"" + defName + "\"): ", defName);
                    cats.emplace_back(nextCatId++, chosenName, cSex, Origin::Domestic,
                                      cGeno, cTemp, 0, ev.motherName, ev.fatherName);
                    printDialogue(ev.motherName, "Mrr-purr... sayangku, " + chosenName + ".");
                    printDialogue(chosenName, "Mew~!");
                }
            }
            printDialogue("Kamu", "Keluarga " + ev.motherName + " dan " + ev.fatherName + " makin ramai sekarang!");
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

        bool hasUnsupportedNeonate = false;
        for (const auto &c : cats)
        {
            if (c.isOwned() && c.isNeonatal() && !c.nursing && !eq.hasKittenFormula)
            {
                hasUnsupportedNeonate = true;
                break;
            }
        }
        if (hasUnsupportedNeonate && (cheatUnlimitedCoins || money >= 75))
        {
            if (!cheatUnlimitedCoins)
                money -= 75;
            eq.hasKittenFormula = true;
            std::cout << "  [auto] Kitten Formula dibeli otomatis" << (cheatUnlimitedCoins ? " (cheat)." : " (-75 koin).") << "\n";
        }

        bool needMedicine = false;
        for (const auto &c : cats)
            if (c.isOwned() && c.health < 50)
            {
                needMedicine = true;
                break;
            }
        if (needMedicine && eq.medicineStock == 0 && (cheatUnlimitedCoins || money >= 20))
        {
            int packs = 1 + static_cast<int>(cats.size()) / 4;
            if (cheatUnlimitedCoins || money >= packs * 20)
            {
                if (!cheatUnlimitedCoins)
                    money -= packs * 20;
                eq.medicineStock += packs;
                std::cout << "  [auto] +" << packs << " obat" << (cheatUnlimitedCoins ? " (cheat)." : " (-" + std::to_string(packs * 20) + " koin).") << "\n";
            }
        }

        int ownedCount = 0;
        for (const auto &c : cats)
            if (c.isOwned())
                ownedCount++;
        if (foodStock < ownedCount * 2 && (cheatUnlimitedCoins || money >= 30))
        {
            int packs = std::min(5, (ownedCount * 2 - foodStock + 4) / 5 + 1);
            if (cheatUnlimitedCoins || money >= packs * 30)
            {
                if (!cheatUnlimitedCoins)
                    money -= packs * 30;
                foodStock += packs * 5;
                std::cout << "  [auto] +" << packs * 5 << " makanan" << (cheatUnlimitedCoins ? " (cheat)." : " (-" + std::to_string(packs * 30) + " koin).") << "\n";
            }
        }
        if (waterStock < ownedCount * 2 && (cheatUnlimitedCoins || money >= 15))
        {
            int packs = std::min(5, (ownedCount * 2 - waterStock + 4) / 5 + 1);
            if (cheatUnlimitedCoins || money >= packs * 15)
            {
                if (!cheatUnlimitedCoins)
                    money -= packs * 15;
                waterStock += packs * 5;
                std::cout << "  [auto] +" << packs * 5 << " air minum" << (cheatUnlimitedCoins ? " (cheat)." : " (-" + std::to_string(packs * 15) + " koin).") << "\n";
            }
        }

        for (auto &c : cats)
        {
            if (!c.isOwned())
                continue;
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
                c.stress = std::max(0, c.stress - 8);
                c.weeksSinceLastCheckup = 0;
            }
            if (c.cleanliness < 50 && !c.isNeonatal())
            {
                c.cleanliness = std::min(100, c.cleanliness + 40);
                c.stress = std::min(100, c.stress + 4);
            }
            if (c.stress > 60)
            {
                c.stress = std::max(0, c.stress - 12);
                if (eq.toys > 0 && c.energy >= 20)
                    c.energy = std::max(0, c.energy - 8);
            }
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

        for (int step = 0; step < weeksToAdvance; ++step)
        {
            if (isMultiWeek)
                autoMaintainDuringTimeSkip();
            totalWeeksElapsed++;
            preyPool = std::min(30, preyPool + 3);
            bool mentor = hasAdultMentor();
            std::vector<BirthEvent> birthQueue;

            if (!isMultiWeek)
            {
                std::cout << "\n=== " << formatCalendarDate(totalWeeksElapsed) << " ===\n";
                printDialogue("Kamu", "Selamat pagi di " + formatCalendarDate(totalWeeksElapsed) + ", semua!");
                if (!cats.empty())
                    printDialogue(cats.front().name, "Mrr-meow~ hari baru dimulai!");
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
                if (c.advanceWeek(rng, eq, mentor, birthQueue, sirePtr, deathReason, isMultiWeek))
                {
                    survivors.push_back(c);
                }
                else
                {
                    deathCount++;
                    std::string dateStr = formatCalendarDate(totalWeeksElapsed);
                    std::cout << "  [X] (" << dateStr << ") " << c.name << " meninggal karena " << deathReason << ".\n";
                    printDialogue("Kamu", "Selamat jalan, " + c.name + "... kamu selalu jadi bagian koloni ini.");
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
                    fallenCats.push_back(rec);
                }
            }
            cats = std::move(survivors);

            if (!birthQueue.empty())
                processBirthEvents(birthQueue, isMultiWeek);
        }

        if (isMultiWeek)
        {
            std::cout << "\n-> Waktu dipercepat +" << weeksToAdvance << " minggu!\n"
                      << "   Tanggal sekarang: " << formatCalendarDate(totalWeeksElapsed) << "\n"
                      << "   Populasi hidup: " << cats.size() << " kucing"
                      << (deathCount > 0 ? " (" + std::to_string(deathCount) + " meninggal)" : "") << ".\n";
            printDialogue("Kamu", "Waktu berlalu cepat hingga " + formatCalendarDate(totalWeeksElapsed) + ".");
            if (!cats.empty())
                printDialogue(cats.front().name, "Mrr-purr... kami tumbuh dan melewati hari-hari bersama!");
        }
    }

    void timeAdvanceMenu()
    {
        std::cout << "\n--- Kalender & Percepat Waktu ---\n"
                  << "Tanggal Saat Ini: " << formatCalendarDate(totalWeeksElapsed) << "\n"
                  << "1. Maju +1 Minggu\n2. Maju +1 Bulan (4 Minggu)\n3. Maju +1 Tahun (48 Minggu)\n0. Batal\n";
        int opt = promptInt("Pilih: ");
        if (opt == 1)
            advanceTimeWeeks(1);
        else if (opt == 2)
            advanceTimeWeeks(4);
        else if (opt == 3)
            advanceTimeWeeks(48);
    }

    void reviveFallenCatMenu()
    {
        const int reviveCost = 150;
        std::cout << "\n--- Hidupkan Kucing Mati (Biaya: " << reviveCost << " koin" << (cheatUnlimitedCoins ? ", CHEAT AKTIF" : "") << ") ---\n";
        if (fallenCats.empty())
        {
            std::cout << "  [i] Belum ada kucing yang meninggal.\n";
            printDialogue("Kamu", "Semua kucing masih ada di sekitar sini!");
            return;
        }
        for (size_t i = 0; i < fallenCats.size(); ++i)
        {
            const auto &f = fallenCats[i];
            std::cout << "  " << (i + 1) << ". [" << f.originalId << "] " << f.name
                      << " (" << sexToStr(f.sex) << ", " << colorToStr(f.color)
                      << ", Usia: " << f.ageWeeks << "mgg, Wafat: " << f.diedOnDate
                      << " - " << f.causeOfDeath << ")\n";
        }
        int idx = promptInt("Pilih nomor (0 = batal): ");
        if (idx <= 0 || idx > static_cast<int>(fallenCats.size()))
            return;
        if (!cheatUnlimitedCoins && money < reviveCost)
        {
            std::cout << "  [!] Koin tidak cukup (butuh " << reviveCost << " koin, punya " << money << " koin).\n";
            return;
        }

        FallenCatRecord rec = fallenCats[static_cast<size_t>(idx - 1)];
        int revivedId = rec.originalId;
        bool idConflict = false;
        for (const auto &c : cats)
        {
            if (c.id == revivedId)
            {
                idConflict = true;
                break;
            }
        }
        if (idConflict)
        {
            revivedId = nextCatId++;
            std::cout << "  [i] ID asli " << rec.originalId
                      << " sudah terpakai, dialokasikan ID baru: " << revivedId << ".\n";
        }
        else if (revivedId >= nextCatId)
        {
            nextCatId = revivedId + 1;
        }

        if (!cheatUnlimitedCoins)
            money -= reviveCost;
        fallenCats.erase(fallenCats.begin() + (idx - 1));

        Cat revived(revivedId, rec.name, rec.sex, rec.origin,
                    rec.genotype, rec.temperament, rec.ageWeeks,
                    rec.motherName, rec.fatherName);
        revived.neutered = rec.neutered;
        revived.vaccinated = rec.vaccinated;
        revived.health = 85;
        revived.hunger = 80;
        revived.thirst = 85;
        revived.stress = 20;
        revived.currentBehavior = Behavior::PurringComfort;
        std::string revivedName = revived.name;
        cats.push_back(std::move(revived));

        std::cout << "  -> [★] " << revivedName << " (ID " << revivedId
                  << ") berhasil dihidupkan kembali" << (cheatUnlimitedCoins ? " (cheat: gratis)." : " (-" + std::to_string(reviveCost) + " koin).") << "\n";
        printDialogue("Kamu", "Selamat datang kembali ke pelukan koloni, " + revivedName + "!");
        printDialogue(revivedName, "Mrr-purrrrr... rasanya hangat sekali bisa kembali bersamamu!");
        if (cats.size() >= 2)
            printDialogue(cats.front().name, "Meow-mrrp! Senang melihatmu kembali, " + revivedName + "!");
    }

    void fightMenu()
    {
        std::cout << "\n--- Arena Berkelahi Kucing ---\n"
                  << "1. Kucing Milikmu vs Kucing Milikmu\n"
                  << "2. Kucing Milikmu vs Kucing Liar/Stray\n"
                  << "3. Kucing Liar/Stray vs Kucing Liar/Stray (tonton saja)\n"
                  << "0. Batal\n";
        int opt = promptInt("Pilih: ");
        if (opt == 0)
            return;

        auto findWild = [&]() -> Cat *
        {
            for (auto &c : cats)
                if (!c.isOwned())
                    return &c;
            return nullptr;
        };
        auto findWildExcept = [&](int excludeId) -> Cat *
        {
            for (auto &c : cats)
                if (!c.isOwned() && c.id != excludeId)
                    return &c;
            return nullptr;
        };

        if (opt == 1)
        {
            std::cout << "Pilih 2 kucing milikmu:\n";
            int idA = promptInt("ID kucing A: ");
            int idB = promptInt("ID kucing B: ");
            Cat *a = findCatById(idA);
            Cat *b = findCatById(idB);
            if (!a || !b || a == b)
            {
                std::cout << "  [!] Pasangan tidak valid.\n";
                return;
            }
            if (!requireOwned(a, "berkelahi"))
                return;
            if (!requireOwned(b, "berkelahi"))
                return;
            if (a->isNeonatal() || b->isNeonatal() || a->isKitten() || b->isKitten())
            {
                std::cout << "  [!] Kucing kitten/neonatal tidak boleh berkelahi.\n";
                return;
            }
            if (a->pregnant || b->pregnant || a->nursing || b->nursing)
            {
                std::cout << "  [!] Induk hamil/menyusui tidak boleh berkelahi.\n";
                return;
            }
            printDialogue("Kamu", a->name + " vs " + b->name + "! Ayo lihat siapa yang lebih tangguh...");
            a->duelWith(*b, rng);
        }
        else if (opt == 2)
        {
            int idA = promptInt("ID kucing milikmu: ");
            Cat *a = findCatById(idA);
            if (!requireOwned(a, "berkelahi"))
                return;
            if (a->isNeonatal() || a->isKitten() || a->pregnant || a->nursing)
            {
                std::cout << "  [!] Kucing ini belum/tidak bisa berkelahi.\n";
                return;
            }
            Cat *wild = findWild();
            if (!wild)
            {
                std::cout << "  [!] Tidak ada kucing liar/stray di sekitar.\n";
                return;
            }
            std::cout << "  Liar yang menantang: [" << wild->id << "] " << wild->name
                      << " (" << originToStr(wild->origin) << ", Power berburu: " << wild->huntingSkill << ")\n";
            printDialogue("Kamu", a->name + ", hadapi " + wild->name + "! Hati-hati...");
            printDialogue(wild->name, "Grr-hiss! Kau ingin tantangan? Aku siap!");
            a->duelWith(*wild, rng);
        }
        else if (opt == 3)
        {
            Cat *a = findWild();
            if (!a)
            {
                std::cout << "  [!] Tidak ada kucing liar/stray.\n";
                return;
            }
            Cat *b = findWildExcept(a->id);
            if (!b)
            {
                std::cout << "  [!] Butuh minimal 2 kucing liar/stray untuk tontonan.\n";
                return;
            }
            std::cout << "  Menonton: " << a->name << " vs " << b->name << " (keduanya liar)\n";
            printDialogue("Kamu", "Aku hanya menonton dari kejauhan...");
            a->duelWith(*b, rng);
        }
    }

    void adoptExistingWildCatMenu()
    {
        std::vector<Cat *> wilds;
        for (auto &c : cats)
            if (!c.isOwned())
                wilds.push_back(&c);

        std::cout << "\n--- Adopsi Kucing Liar/Stray Existing (Biaya: 60 koin" << (cheatUnlimitedCoins ? ", CHEAT: gratis" : "") << ") ---\n";
        if (wilds.empty())
        {
            std::cout << "  [i] Tidak ada kucing liar/stray yang bisa diadopsi saat ini.\n";
            printDialogue("Kamu", "Semua kucing di sekitar sini sudah jadi milikmu!");
            return;
        }

        std::cout << "Daftar kucing liar/stray yang bisa diadopsi:\n";
        for (size_t i = 0; i < wilds.size(); ++i)
        {
            const Cat *c = wilds[i];
            int chance = std::clamp(30 + c->trust, 15, 95);
            std::cout << "  " << (i + 1) << ". [" << c->id << "] " << c->name
                      << " (" << sexToStr(c->sex) << ", " << originToStr(c->origin) << ")\n"
                      << "      Warna: " << colorToStr(c->color)
                      << " | Sifat: " << tempToStr(c->temperament.primary)
                      << " | Usia: " << c->ageWeeks << "mgg"
                      << " | Sehat: " << c->health << "% | Stres: " << c->stress
                      << "% | Trust: " << c->trust << "%\n"
                      << "      Peluang adopsi berhasil: ~" << chance << "%\n";
        }
        std::cout << "  0. Batal\n";
        int idx = promptInt("Pilih nomor kucing (0 = batal): ");
        if (idx <= 0 || idx > static_cast<int>(wilds.size()))
            return;

        Cat *target = wilds[static_cast<size_t>(idx - 1)];
        if (target->isNeonatal() && !target->nursing)
        {
            std::cout << "  [!] " << target->name << " masih neonatal dan tidak sedang menyusui. ";
            std::cout << "Tidak bisa diadopsi langsung, gunakan rescue dulu.\n";
            return;
        }
        if (target->nursing)
        {
            std::cout << "  [!] " << target->name << " sedang menyusui, tidak bisa dipisahkan dari anak-anaknya.\n";
            printDialogue(target->name, "Mrr... aku tidak bisa meninggalkan anak-anakku!");
            return;
        }

        int cost = 60;
        if (!cheatUnlimitedCoins && money < cost)
        {
            std::cout << "  [!] Koin tidak cukup (butuh " << cost << " koin, punya " << money << " koin).\n";
            return;
        }
        if (!cheatUnlimitedCoins)
            money -= cost;

        int chance = std::clamp(30 + target->trust, 15, 95);
        std::uniform_int_distribution<int> roll(1, 100);
        int r = roll(rng);

        std::cout << "\n  [ADOPTI] Mencoba mendekati " << target->name << "...\n";
        printDialogue("Kamu", "Pelankan gerakanmu, " + target->name + "... sini, jangan takut.");

        if (r <= chance)
        {
            target->origin = Origin::Domestic;
            target->stress = std::max(0, target->stress - 25);
            target->trust = std::min(target->maxTrustCap(), target->trust + 15);
            if (target->temperament.primary == Temperament::Affectionate)
                target->trust = std::min(target->maxTrustCap(), target->trust + 10);
            std::cout << "  -> [BERHASIL] " << target->name << " resmi jadi kucing Milikmu! "
                      << "(Peluang " << chance << "%, roll " << r << ")\n";
            printDialogue("Kamu", "Selamat datang di keluarga, " + target->name + "!");
            printDialogue(target->name, "Mrr-purrrr... aku percaya padamu. Aku ikut pulang!");
        }
        else
        {
            target->stress = std::min(100, target->stress + 12);
            target->trust = std::max(0, target->trust - 3);
            std::cout << "  -> [GAGAL] " << target->name << " masih ragu dan menghindar. "
                      << "(Peluang " << chance << "%, roll " << r << ")\n";
            std::cout << "  [i] Coba lagi nanti (Trust bisa dinaikkan dengan interaksi / tunggu waktu) atau gunakan menu 7-2.\n";
            printDialogue("Kamu", "Tidak apa-apa " + target->name + ", aku tidak memaksamu. Pintuku selalu terbuka.");
            printDialogue(target->name, "Grr-mrr... aku belum siap. Mungkin lain kali.");
        }
    }

    void boostHeatMenu()
    {
        const int cost = 40;
        std::cout << "\n--- Boost Birahi Cepat (Biaya: " << cost << " koin" << (cheatUnlimitedCoins ? ", CHEAT: gratis" : "") << ") ---\n"
                  << "Memaksa kucing betina masuk masa birahi sekarang (skip tunggu siklus alami).\n"
                  << "Syarat: betina, belum steril, usia 24-468 mgg, sehat >=60%, tidak hamil/menyusui, belum birahi.\n\n";

        std::vector<Cat *> candidates;
        for (auto &c : cats)
        {
            if (c.canBeBoostedToHeat())
                candidates.push_back(&c);
        }

        if (candidates.empty())
        {
            std::cout << "  [i] Tidak ada kucing betina yang memenuhi syarat boost birahi saat ini.\n";
            return;
        }

        std::cout << "Kandidat boost birahi:\n";
        for (size_t i = 0; i < candidates.size(); ++i)
        {
            const Cat *c = candidates[i];
            std::cout << "  " << (i + 1) << ". [" << c->id << "] " << c->name
                      << " (" << originToStr(c->origin) << ")"
                      << " | Usia: " << c->ageWeeks << "mgg"
                      << " | Sehat: " << c->health << "% | Stres: " << c->stress << "%\n";
        }
        std::cout << "  0. Batal\n";
        int idx = promptInt("Pilih nomor kucing (0 = batal): ");
        if (idx <= 0 || idx > static_cast<int>(candidates.size()))
            return;

        Cat *target = candidates[static_cast<size_t>(idx - 1)];
        if (!cheatUnlimitedCoins && money < cost)
        {
            std::cout << "  [!] Koin tidak cukup (butuh " << cost << " koin, punya " << money << " koin).\n";
            return;
        }
        if (!cheatUnlimitedCoins)
            money -= cost;

        target->inHeat = true;
        target->stress = std::min(100, target->stress + 10);
        target->energy = std::max(0, target->energy - 5);

        std::cout << "  -> [BOOST] " << target->name << " langsung masuk masa [Birahi]!"
                  << (cheatUnlimitedCoins ? " (cheat: gratis)." : " (-" + std::to_string(cost) + " koin).") << "\n";
        printDialogue("Kamu", "Ayo " + target->name + ", saatnya... aku bantu dengan sedikit ramuan khusus.");
        printDialogue(target->name, "Meoww-mrrp~! Tiba-tiba aku merasa hangat dan gelisah... masa birahi datang lebih cepat!");
        std::cout << "  [i] " << target->name << " sekarang [Birahi]. Bisa langsung dikawinkan lewat Menu 6 (jika syarat terpenuhi).\n";
    }

    void eternalCatMenu()
    {
        std::cout << "\n--- CHEAT: ETERNAL CAT (Anti-Mati) ---\n"
                  << "Kucing eternal tidak bisa mati karena apapun (kelaparan, dehidrasi, usia tua, penyakit, duel).\n"
                  << "Health minimum: 25%. Tetap bisa dirawat seperti biasa.\n"
                  << "1. Toggle per Kucing (by ID)\n"
                  << "2. Aktifkan semua kucing Milikmu\n"
                  << "3. Aktifkan SEMUA kucing (termasuk liar)\n"
                  << "4. Nonaktifkan SEMUA kucing\n"
                  << "5. Tampilkan daftar kucing Eternal\n"
                  << "0. Kembali\n";
        int opt = promptInt("Pilih: ");

        if (opt == 1)
        {
            int id = promptInt("ID kucing: ");
            Cat *c = findCatById(id);
            if (!c)
            {
                std::cout << "  [!] ID tidak ditemukan.\n";
                return;
            }
            c->eternal = !c->eternal;
            std::cout << "  -> " << c->name << " sekarang " << (c->eternal ? "ETERNAL (tidak bisa mati)" : "NORMAL (bisa mati)") << ".\n";
        }
        else if (opt == 2)
        {
            int count = 0;
            for (auto &c : cats)
                if (c.isOwned())
                {
                    c.eternal = true;
                    count++;
                }
            std::cout << "  -> " << count << " kucing Milikmu di-set ETERNAL.\n";
        }
        else if (opt == 3)
        {
            int count = 0;
            for (auto &c : cats)
            {
                c.eternal = true;
                count++;
            }
            std::cout << "  -> " << count << " kucing (semua) di-set ETERNAL.\n";
        }
        else if (opt == 4)
        {
            int count = 0;
            for (auto &c : cats)
                if (c.eternal)
                {
                    c.eternal = false;
                    count++;
                }
            std::cout << "  -> " << count << " kucing dinonaktifkan status Eternal.\n";
        }
        else if (opt == 5)
        {
            int count = 0;
            std::cout << "  Daftar kucing ETERNAL:\n";
            for (const auto &c : cats)
            {
                if (c.eternal)
                {
                    count++;
                    std::cout << "    [" << c.id << "] " << c.name
                              << " (" << originToStr(c.origin) << ", Sehat: " << c.health << "%)\n";
                }
            }
            if (count == 0)
                std::cout << "    (Tidak ada kucing eternal saat ini)\n";
            else
                std::cout << "  Total: " << count << " kucing eternal\n";
        }
    }

    void cheatMenu()
    {
        std::cout << "\n--- CHEAT MENU ---\n"
                  << "Status Unlimited Coins: " << (cheatUnlimitedCoins ? "AKTIF" : "NONAKTIF") << "\n"
                  << "Koin saat ini: " << money << "\n"
                  << "1. " << (cheatUnlimitedCoins ? "Matikan" : "Aktifkan") << " Unlimited Coins\n"
                  << "2. Tambah 1000 koin instan\n"
                  << "3. Tambah 10000 koin instan\n"
                  << "4. Set koin ke 999999\n"
                  << "5. Buka Menu Eternal Cat (Anti-Mati)\n"
                  << "0. Kembali\n";
        int opt = promptInt("Pilih: ");
        switch (opt)
        {
        case 1:
            cheatUnlimitedCoins = !cheatUnlimitedCoins;
            std::cout << "  -> Unlimited Coins sekarang: " << (cheatUnlimitedCoins ? "AKTIF" : "NONAKTIF") << "\n";
            break;
        case 2:
            money += 1000;
            std::cout << "  -> +1000 koin. Total: " << money << "\n";
            break;
        case 3:
            money += 10000;
            std::cout << "  -> +10000 koin. Total: " << money << "\n";
            break;
        case 4:
            money = 999999;
            std::cout << "  -> Koin diset ke " << money << "\n";
            break;
        case 5:
            eternalCatMenu();
            break;
        default:
            break;
        }
    }

    // ==================== v3.3: EXPORT / IMPORT SAVE ====================
    void exportSaveToBase64()
    {
        std::ostringstream buffer;
        buffer << "CATEMPIRE_SAVE_V4\n";
        {
            std::ostringstream rngStr;
            rngStr << rng;
            writeLengthPrefixedString(buffer, rngStr.str());
        }
        buffer << totalWeeksElapsed << ' ' << money << ' ' << foodStock << ' ' << waterStock << ' '
               << preyPool << ' ' << nextCatId << ' ' << autoNameCounter << ' ' << (showAllCats ? 1 : 0)
               << ' ' << (cheatUnlimitedCoins ? 1 : 0) << '\n';
        buffer << eq.litterBoxes << ' ' << eq.litterCleanliness << ' ' << eq.scratchingPosts << ' '
               << eq.nestingBoxes << ' ' << eq.toys << ' ' << eq.groomingKits << ' '
               << (eq.hasKittenFormula ? 1 : 0) << ' ' << eq.medicineStock << '\n';
        buffer << cats.size() << '\n';
        for (const auto &c : cats)
            c.saveToStream(buffer);
        buffer << fallenCats.size() << '\n';
        for (const auto &f : fallenCats)
        {
            buffer << "FALLEN_BEGIN\n";
            buffer << f.originalId << ' ' << static_cast<int>(f.sex) << ' ' << static_cast<int>(f.origin)
                   << ' ' << static_cast<int>(f.color) << ' ' << f.ageWeeks << ' '
                   << (f.neutered ? 1 : 0) << ' ' << (f.vaccinated ? 1 : 0) << '\n';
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
        std::cout << "\n--- EXPORT SAVE (Base64) ---\n"
                  << "Panjang: " << b64.size() << " karakter\n"
                  << "1. Tampilkan di layar (bisa di-copy)\n"
                  << "2. Simpan ke file (\"" << defaultExportFile << "\")\n"
                  << "0. Batal\n";
        int opt = promptInt("Pilih: ");
        if (opt == 1)
        {
            std::cout << "\n----- BEGIN EXPORT -----\n"
                      << b64 << "\n----- END EXPORT -----\n";
            std::cout << "\n[!] Copy teks di antara BEGIN dan END untuk backup.\n";
        }
        else if (opt == 2)
        {
            std::ofstream out(defaultExportFile);
            if (!out.is_open())
            {
                std::cout << "  [!] Gagal membuka file " << defaultExportFile << "\n";
                return;
            }
            out << b64;
            out.close();
            std::cout << "  -> Berhasil export ke \"" << defaultExportFile << "\" (" << b64.size() << " karakter).\n";
        }
    }

    void importSaveFromBase64()
    {
        std::cout << "\n--- IMPORT SAVE (Base64) ---\n"
                  << "Save saat ini akan TERTIMPA!\n"
                  << "1. Baca dari file (\"" << defaultExportFile << "\")\n"
                  << "2. Paste manual (ketik base64 di baris berikut)\n"
                  << "0. Batal\n";
        int opt = promptInt("Pilih: ");
        if (opt == 0)
            return;
        std::string b64;
        if (opt == 1)
        {
            std::ifstream in(defaultExportFile);
            if (!in.is_open())
            {
                std::cout << "  [!] File \"" << defaultExportFile << "\" tidak ditemukan.\n";
                return;
            }
            std::ostringstream ss;
            ss << in.rdbuf();
            b64 = ss.str();
        }
        else if (opt == 2)
        {
            std::cout << "Paste base64 di sini (satu baris, Enter untuk selesai):\n";
            std::getline(std::cin, b64);
        }
        else
        {
            return;
        }

        // Trim whitespace
        while (!b64.empty() && (b64.back() == '\n' || b64.back() == '\r' || b64.back() == ' '))
            b64.pop_back();
        size_t first = b64.find_first_not_of(" \t\r\n");
        if (first != std::string::npos)
            b64 = b64.substr(first);

        std::string decoded = base64Decode(b64);
        std::istringstream in(decoded);

        std::string header;
        if (!(in >> header) || header != "CATEMPIRE_SAVE_V4")
        {
            std::cout << "  [!] Format save tidak valid (bukan CATEMPIRE_SAVE_V4).\n";
            return;
        }

        std::string rngStr;
        if (!readLengthPrefixedString(in, rngStr))
        {
            std::cout << "  [!] Gagal membaca state RNG.\n";
            return;
        }
        std::istringstream rngIn(rngStr);
        std::mt19937 newRng;
        rngIn >> newRng;

        int loadedWeeks = 0, loadedMoney = 0, loadedFood = 0, loadedWater = 0, loadedPrey = 0;
        int loadedNextId = 1, loadedAutoCnt = 1, loadedShowAll = 1, loadedCheat = 0;
        if (!(in >> loadedWeeks >> loadedMoney >> loadedFood >> loadedWater >> loadedPrey >> loadedNextId >> loadedAutoCnt >> loadedShowAll))
        {
            std::cout << "  [!] Data utama rusak.\n";
            return;
        }
        if (!(in >> loadedCheat))
        {
            in.clear();
            std::string dummy;
            std::getline(in, dummy);
            loadedCheat = 0;
        }

        Equipment loadedEq;
        int hasFormulaInt = 0;
        if (!(in >> loadedEq.litterBoxes >> loadedEq.litterCleanliness >> loadedEq.scratchingPosts >> loadedEq.nestingBoxes >> loadedEq.toys >> loadedEq.groomingKits >> hasFormulaInt >> loadedEq.medicineStock))
        {
            std::cout << "  [!] Data peralatan rusak.\n";
            return;
        }
        loadedEq.hasKittenFormula = (hasFormulaInt != 0);

        size_t catCount = 0;
        if (!(in >> catCount))
        {
            std::cout << "  [!] Jumlah kucing rusak.\n";
            return;
        }
        std::vector<Cat> loadedCats;
        loadedCats.reserve(catCount);
        for (size_t i = 0; i < catCount; ++i)
        {
            Cat c;
            if (!Cat::loadFromStream(in, c, 4))
            {
                std::cout << "  [!] Gagal membaca kucing ke-" << (i + 1) << ".\n";
                return;
            }
            loadedCats.push_back(std::move(c));
        }

        size_t fallenCount = 0;
        std::vector<FallenCatRecord> loadedFallen;
        if (in >> fallenCount)
        {
            loadedFallen.reserve(fallenCount);
            for (size_t i = 0; i < fallenCount; ++i)
            {
                std::string fTag;
                if (!(in >> fTag) || fTag != "FALLEN_BEGIN")
                {
                    std::cout << "  [!] Data arsip kucing wafat rusak.\n";
                    return;
                }
                FallenCatRecord f;
                int sx = 0, orig = 0, col = 0, neut = 0, vac = 0;
                if (!(in >> f.originalId >> sx >> orig >> col >> f.ageWeeks >> neut >> vac))
                {
                    std::cout << "  [!] Gagal membaca atribut arsip.\n";
                    return;
                }
                f.sex = static_cast<Sex>(sx);
                f.origin = static_cast<Origin>(orig);
                f.color = static_cast<CoatColor>(col);
                f.neutered = (neut != 0);
                f.vaccinated = (vac != 0);
                if (!readLengthPrefixedString(in, f.name) ||
                    !readLengthPrefixedString(in, f.motherName) ||
                    !readLengthPrefixedString(in, f.fatherName) ||
                    !readLengthPrefixedString(in, f.causeOfDeath) ||
                    !readLengthPrefixedString(in, f.diedOnDate))
                {
                    std::cout << "  [!] Gagal membaca teks arsip.\n";
                    return;
                }
                int x1Code = 111, x2Code = 111, xxy = 0, ag = 1, dil = 0, ws = 0, sm = 0, pCol = 5, useP = 0, dw = 0;
                if (!(in >> x1Code >> x2Code >> xxy >> ag >> dil >> ws >> sm >> pCol >> useP >> dw))
                {
                    std::cout << "  [!] Gagal membaca genotipe arsip.\n";
                    return;
                }
                f.genotype.x1 = static_cast<char>(x1Code);
                f.genotype.x2 = static_cast<char>(x2Code);
                f.genotype.hasXXY = (xxy != 0);
                f.genotype.agouti = (ag != 0);
                f.genotype.diluted = (dil != 0);
                f.genotype.whiteSpotting = (ws != 0);
                f.genotype.smoke = (sm != 0);
                f.genotype.presetColor = static_cast<CoatColor>(pCol);
                f.genotype.usePreset = (useP != 0);
                f.genotype.dominantWhite = (dw != 0);
                int t1 = 0, t2 = 1;
                if (!(in >> t1 >> t2))
                {
                    std::cout << "  [!] Gagal membaca temperamen arsip.\n";
                    return;
                }
                f.temperament.primary = static_cast<Temperament>(t1);
                f.temperament.secondary = static_cast<Temperament>(t2);
                std::string endTag;
                if (!(in >> endTag) || endTag != "FALLEN_END")
                {
                    std::cout << "  [!] Penutup arsip tidak valid.\n";
                    return;
                }
                loadedFallen.push_back(std::move(f));
            }
        }

        rng = newRng;
        totalWeeksElapsed = loadedWeeks;
        money = loadedMoney;
        foodStock = loadedFood;
        waterStock = loadedWater;
        preyPool = loadedPrey;
        nextCatId = loadedNextId;
        autoNameCounter = loadedAutoCnt;
        showAllCats = (loadedShowAll != 0);
        cheatUnlimitedCoins = (loadedCheat != 0);
        eq = loadedEq;
        cats = std::move(loadedCats);
        fallenCats = std::move(loadedFallen);

        std::cout << "  -> Berhasil import save! (" << cats.size() << " kucing, "
                  << formatCalendarDate(totalWeeksElapsed) << ")\n";
        std::cout << "  [i] Jumlah base64: " << b64.size() << " karakter\n";
    }

    void saveGameToFile() const
    {
        std::string filename = promptName(
            "Nama file simpan (Enter = \"" + defaultSaveFile + "\"): ", defaultSaveFile);
        std::ofstream out(filename);
        if (!out.is_open())
        {
            std::cout << "  [!] Gagal membuka file \"" << filename << "\" untuk menulis.\n";
            return;
        }
        out << "CATEMPIRE_SAVE_V4\n";
        {
            std::ostringstream rngStr;
            rngStr << rng;
            writeLengthPrefixedString(out, rngStr.str());
        }
        out << totalWeeksElapsed << ' ' << money << ' ' << foodStock << ' ' << waterStock << ' '
            << preyPool << ' ' << nextCatId << ' ' << autoNameCounter << ' ' << (showAllCats ? 1 : 0)
            << ' ' << (cheatUnlimitedCoins ? 1 : 0) << '\n';
        out << eq.litterBoxes << ' ' << eq.litterCleanliness << ' ' << eq.scratchingPosts << ' '
            << eq.nestingBoxes << ' ' << eq.toys << ' ' << eq.groomingKits << ' '
            << (eq.hasKittenFormula ? 1 : 0) << ' ' << eq.medicineStock << '\n';
        out << cats.size() << '\n';
        for (const auto &c : cats)
            c.saveToStream(out);
        out << fallenCats.size() << '\n';
        for (const auto &f : fallenCats)
        {
            out << "FALLEN_BEGIN\n";
            out << f.originalId << ' ' << static_cast<int>(f.sex) << ' ' << static_cast<int>(f.origin)
                << ' ' << static_cast<int>(f.color) << ' ' << f.ageWeeks << ' '
                << (f.neutered ? 1 : 0) << ' ' << (f.vaccinated ? 1 : 0) << '\n';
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
        if (!out.good())
        {
            std::cout << "  [!] Terjadi kesalahan saat menulis data.\n";
            return;
        }
        std::cout << "  -> Progres berhasil disimpan ke \"" << filename << "\" ("
                  << cats.size() << " kucing, " << formatCalendarDate(totalWeeksElapsed) << ").\n";
    }

    void loadGameFromFile()
    {
        std::string filename = promptName(
            "Nama file muat (Enter = \"" + defaultSaveFile + "\"): ", defaultSaveFile);
        std::ifstream in(filename);
        if (!in.is_open())
        {
            std::cout << "  [!] File \"" << filename << "\" tidak ditemukan.\n";
            return;
        }

        std::string header;
        if (!(in >> header))
        {
            std::cout << "  [!] File kosong/rusak.\n";
            return;
        }
        int saveVersion = 0;
        if (header == "CATEMPIRE_SAVE_V4")
        {
            saveVersion = 4;
            std::string rngStr;
            if (!readLengthPrefixedString(in, rngStr))
            {
                std::cout << "  [!] Gagal membaca state RNG.\n";
                return;
            }
            std::istringstream rngIn(rngStr);
            rngIn >> rng;
        }
        else if (header == "CATEMPIRE_SAVE_V3")
        {
            saveVersion = 3;
            std::random_device rd;
            rng.seed(rd() ^ static_cast<unsigned>(std::chrono::high_resolution_clock::now().time_since_epoch().count()));
            std::cout << "  [i] Save V3 terdeteksi, migrasi otomatis ke V4.\n";
        }
        else
        {
            std::cout << "  [!] Format save tidak dikenali.\n";
            return;
        }

        int loadedWeeks = 0, loadedMoney = 0, loadedFood = 0, loadedWater = 0, loadedPrey = 0;
        int loadedNextId = 1, loadedAutoCnt = 1, loadedShowAll = 1, loadedCheat = 0;
        if (!(in >> loadedWeeks >> loadedMoney >> loadedFood >> loadedWater >> loadedPrey >> loadedNextId >> loadedAutoCnt >> loadedShowAll))
        {
            std::cout << "  [!] Data utama di file rusak.\n";
            return;
        }
        if (!(in >> loadedCheat))
        {
            in.clear();
            std::string dummy;
            std::getline(in, dummy);
            loadedCheat = 0;
        }

        Equipment loadedEq;
        int hasFormulaInt = 0;
        if (!(in >> loadedEq.litterBoxes >> loadedEq.litterCleanliness >> loadedEq.scratchingPosts >> loadedEq.nestingBoxes >> loadedEq.toys >> loadedEq.groomingKits >> hasFormulaInt >> loadedEq.medicineStock))
        {
            std::cout << "  [!] Data peralatan rusak.\n";
            return;
        }
        loadedEq.hasKittenFormula = (hasFormulaInt != 0);

        size_t catCount = 0;
        if (!(in >> catCount))
        {
            std::cout << "  [!] Jumlah kucing rusak.\n";
            return;
        }
        std::vector<Cat> loadedCats;
        loadedCats.reserve(catCount);
        for (size_t i = 0; i < catCount; ++i)
        {
            Cat c;
            if (!Cat::loadFromStream(in, c, saveVersion))
            {
                std::cout << "  [!] Gagal membaca kucing ke-" << (i + 1) << ".\n";
                return;
            }
            loadedCats.push_back(std::move(c));
        }

        size_t fallenCount = 0;
        std::vector<FallenCatRecord> loadedFallen;
        if (in >> fallenCount)
        {
            loadedFallen.reserve(fallenCount);
            for (size_t i = 0; i < fallenCount; ++i)
            {
                std::string fTag;
                if (!(in >> fTag) || fTag != "FALLEN_BEGIN")
                {
                    std::cout << "  [!] Data arsip rusak.\n";
                    return;
                }
                FallenCatRecord f;
                int sx = 0, orig = 0, col = 0, neut = 0, vac = 0;
                if (!(in >> f.originalId >> sx >> orig >> col >> f.ageWeeks >> neut >> vac))
                {
                    std::cout << "  [!] Gagal baca atribut arsip.\n";
                    return;
                }
                f.sex = static_cast<Sex>(sx);
                f.origin = static_cast<Origin>(orig);
                f.color = static_cast<CoatColor>(col);
                f.neutered = (neut != 0);
                f.vaccinated = (vac != 0);
                if (!readLengthPrefixedString(in, f.name) ||
                    !readLengthPrefixedString(in, f.motherName) ||
                    !readLengthPrefixedString(in, f.fatherName) ||
                    !readLengthPrefixedString(in, f.causeOfDeath) ||
                    !readLengthPrefixedString(in, f.diedOnDate))
                {
                    std::cout << "  [!] Gagal baca teks arsip.\n";
                    return;
                }
                int x1Code = 111, x2Code = 111, xxy = 0, ag = 1, dil = 0, ws = 0, sm = 0, pCol = 5, useP = 0, dw = 0;
                bool okG = false;
                if (saveVersion >= 4)
                {
                    okG = static_cast<bool>(in >> x1Code >> x2Code >> xxy >> ag >> dil >> ws >> sm >> pCol >> useP >> dw);
                }
                else
                {
                    okG = static_cast<bool>(in >> x1Code >> x2Code >> xxy >> ag >> dil >> ws >> sm >> pCol >> useP);
                }
                if (!okG)
                {
                    std::cout << "  [!] Gagal baca genotipe arsip.\n";
                    return;
                }
                f.genotype.x1 = static_cast<char>(x1Code);
                f.genotype.x2 = static_cast<char>(x2Code);
                f.genotype.hasXXY = (xxy != 0);
                f.genotype.agouti = (ag != 0);
                f.genotype.diluted = (dil != 0);
                f.genotype.whiteSpotting = (ws != 0);
                f.genotype.smoke = (sm != 0);
                f.genotype.presetColor = static_cast<CoatColor>(pCol);
                f.genotype.usePreset = (useP != 0);
                f.genotype.dominantWhite = (dw != 0);
                if (saveVersion < 4 && f.genotype.usePreset && f.genotype.presetColor == CoatColor::White)
                {
                    f.genotype.dominantWhite = true;
                }
                int t1 = 0, t2 = 1;
                if (!(in >> t1 >> t2))
                {
                    std::cout << "  [!] Gagal baca temperamen arsip.\n";
                    return;
                }
                f.temperament.primary = static_cast<Temperament>(t1);
                f.temperament.secondary = static_cast<Temperament>(t2);
                std::string endTag;
                if (!(in >> endTag) || endTag != "FALLEN_END")
                {
                    std::cout << "  [!] Penutup arsip tidak valid.\n";
                    return;
                }
                loadedFallen.push_back(std::move(f));
            }
        }

        totalWeeksElapsed = loadedWeeks;
        money = loadedMoney;
        foodStock = loadedFood;
        waterStock = loadedWater;
        preyPool = loadedPrey;
        nextCatId = loadedNextId;
        autoNameCounter = loadedAutoCnt;
        showAllCats = (loadedShowAll != 0);
        cheatUnlimitedCoins = (loadedCheat != 0);
        eq = loadedEq;
        cats = std::move(loadedCats);
        fallenCats = std::move(loadedFallen);

        std::cout << "  -> Progres dimuat dari \"" << filename << "\" ("
                  << cats.size() << " kucing, " << formatCalendarDate(totalWeeksElapsed) << ").\n";
    }

    void printStatsBar() const
    {
        int mCnt = 0, fCnt = 0, ownCnt = 0, wildCnt = 0, eterCnt = 0;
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
        }
        std::cout << "==========================================\n"
                  << "CAT EMPIRE v3.3" << (cheatUnlimitedCoins ? " [CHEAT]" : "")
                  << " | " << formatCalendarDate(totalWeeksElapsed) << "\n"
                  << "Koin: " << (cheatUnlimitedCoins ? "∞ (Unlimited)" : std::to_string(money))
                  << " | Makan: " << foodStock << " | Air: " << waterStock << "\n"
                  << "Obat: " << eq.medicineStock << " | Mangsa: " << preyPool
                  << " | Wafat: " << fallenCats.size()
                  << " | Eternal: " << eterCnt << "\n"
                  << "Populasi: " << cats.size() << " (" << mCnt << " Jantan, " << fCnt << " Betina | "
                  << ownCnt << " Milikmu, " << wildCnt << " Liar)\n"
                  << "==========================================\n";
    }

    void printCats() const
    {
        if (cats.empty())
        {
            std::cout << "  (Belum ada kucing di empire)\n";
            return;
        }
        int limit = showAllCats ? static_cast<int>(cats.size()) : std::min<int>(6, static_cast<int>(cats.size()));
        for (int i = 0; i < limit; ++i)
            cats[i].printCompactLine();
        if (!showAllCats && static_cast<int>(cats.size()) > limit)
        {
            std::cout << "  ... +" << (static_cast<int>(cats.size()) - limit)
                      << " kucing lagi (pilih 13 untuk toggle semua/ringkas)\n";
        }
    }

    void showHintsAndGuide() const
    {
        std::cout << "\n--- PETUNJUK & PENGINGAT REALISTIS ---\n";
        bool foundAlert = false;
        if (eq.litterCleanliness < 40)
        {
            std::cout << "  [!] Litter Box kotor (" << eq.litterCleanliness << "%). Bersihkan di menu 9.\n";
            foundAlert = true;
        }
        for (const auto &c : cats)
        {
            if (c.health < 45 || c.hunger < 45 || c.thirst < 45 || c.cleanliness < 45 || c.inHeat || c.pregnant)
            {
                std::cout << "  - [" << c.id << "] " << c.name << ": ";
                if (c.health < 45)
                    std::cout << "Sehat " << c.health << "% (Check-up!). ";
                if (c.hunger < 45)
                    std::cout << "Lapar " << c.hunger << "%. ";
                if (c.thirst < 45)
                    std::cout << "Haus " << c.thirst << "%. ";
                if (c.cleanliness < 45)
                    std::cout << "Bersih " << c.cleanliness << "%. ";
                if (c.inHeat)
                    std::cout << "[Birahi]. ";
                if (c.pregnant)
                    std::cout << "[Hamil " << c.gestationWeeks << "/9mgg]. ";
                std::cout << "\n";
                foundAlert = true;
            }
        }
        if (!foundAlert)
            std::cout << "  [OK] Kondisi semua kucing terpantau stabil.\n";

        std::cout << "\nPanduan Singkat Update 3.3:\n"
                  << "  * Menu 22 (Export Save): ekspor base64 untuk backup\n"
                  << "  * Menu 23 (Import Save): impor base64 (menimpa save saat ini)\n"
                  << "  * Semua fitur v2.9 tetap ada: vaksin, steril, jual, eternal, dll\n";
    }

    void rescueWildCatsScenario()
    {
        std::cout << "\n--- Rescue Kucing Liar & Anak Kucing (45 koin" << (cheatUnlimitedCoins ? ", CHEAT: gratis" : "") << ") ---\n"
                  << "1. Kucing Liar / Stray Dewasa\n2. Anak Kucing Tanpa Induk (Yatim)\n"
                  << "3. Induk Betina + Anak-anak Kucing\n4. Keluarga: Ibu + Ayah + Anak\n0. Batal\n";
        int mode = promptInt("Pilih: ");
        if (mode < 1 || mode > 4)
            return;
        if (!cheatUnlimitedCoins && money < 45)
        {
            std::cout << "  [!] Uang tidak cukup (butuh 45 koin).\n";
            return;
        }
        if (!cheatUnlimitedCoins)
            money -= 45;

        std::uniform_int_distribution<int> sexDist(0, 1);
        std::uniform_int_distribution<int> colDist(0, 15);
        std::uniform_int_distribution<int> litDist(2, 3);

        if (mode == 1)
        {
            Sex sx = (sexDist(rng) == 0) ? Sex::Male : Sex::Female;
            CoatColor cc = static_cast<CoatColor>(colDist(rng));
            std::string defName = "Wild-" + std::to_string(autoNameCounter++);
            std::cout << "  Ditemukan: " << sexToStr(sx) << ", warna " << colorToStr(cc) << ".\n";
            std::string nm = promptName("  Nama (Enter = \"" + defName + "\"): ", defName);
            cats.emplace_back(nextCatId++, nm, sx, Origin::Feral, cc, 48, autoNameCounter, rng);
            std::cout << "  -> \"" << nm << "\" bergabung.\n";
            printDialogue("Kamu", "Tenang ya " + nm + ", di sini kamu aman.");
            printDialogue(nm, "Grr-mrr... perlahan aku mulai percaya.");
            offerAdoption(cats.back(), "liar");
        }
        else if (mode == 2)
        {
            int count = litDist(rng);
            std::cout << "  Ditemukan " << count << " anak kucing yatim (2 mgg).\n";
            std::vector<Cat *> rescued;
            for (int i = 0; i < count; ++i)
            {
                Sex sx = (sexDist(rng) == 0) ? Sex::Male : Sex::Female;
                CoatColor cc = static_cast<CoatColor>(colDist(rng));
                std::string defName = "Kit-" + std::to_string(autoNameCounter++);
                std::string nm = promptName("  Nama anak #" + std::to_string(i + 1) +
                                                " (" + sexToStr(sx) + ", " + colorToStr(cc) + "): ",
                                            defName);
                cats.emplace_back(nextCatId++, nm, sx, Origin::Stray, cc, 2, i + 1, rng);
                rescued.push_back(&cats.back());
                printDialogue(nm, "Mew-mew~ terima kasih sudah menyelamatkanku!");
            }
            printDialogue("Kamu", "Kita rawat anak-anak kucing ini bersama ya.");
            std::cout << "\n  Adopsi SEMUA " << rescued.size()
                      << " anak kucing ini jadi Milikmu? (1 = Ya, 2 = Biarkan liar, 3 = Pilih satu-satu)\n";
            int opt = promptInt("  Pilih (1/2/3): ");
            if (opt == 1)
            {
                for (Cat *k : rescued)
                {
                    k->origin = Origin::Domestic;
                    k->stress = std::max(0, k->stress - 10);
                }
                std::cout << "  -> [ADOPTI] Semua " << rescued.size()
                          << " anak kucing resmi jadi Milikmu!\n";
            }
            else if (opt == 2)
            {
                std::cout << "  -> Semua anak kucing dibiarkan tetap liar (Stray).\n";
            }
            else
            {
                for (Cat *k : rescued)
                    offerAdoption(*k, "yatim");
            }
        }
        else if (mode == 3)
        {
            CoatColor momCol = static_cast<CoatColor>(colDist(rng));
            std::string momName = promptName("  Nama induk betina: ", "Bella-" + std::to_string(autoNameCounter++));
            Cat mom(nextCatId++, momName, Sex::Female, Origin::Stray, momCol, 42, 1, rng);
            mom.nursing = true;
            mom.nursingWeeksLeft = 5;
            CoatGenotype momGeno = mom.genotype;
            TemperamentProfile momTemp = mom.temperament;
            cats.push_back(mom);
            int count = litDist(rng);
            CoatGenotype unknownSire;
            TemperamentProfile unknownSireTemp;
            for (int i = 0; i < count; ++i)
            {
                Sex sx = (sexDist(rng) == 0) ? Sex::Male : Sex::Female;
                CoatGenotype cg = inheritCoatGenotype(sx, unknownSire, momGeno, rng);
                TemperamentProfile ct = inheritTemperament(unknownSireTemp, momTemp, false, rng);
                std::string kName = promptName("  Nama anak #" + std::to_string(i + 1) +
                                                   " (" + sexToStr(sx) + ", " + colorToStr(phenotypeFromGenotype(sx, cg)) + "): ",
                                               "Kit-" + std::to_string(autoNameCounter++));
                cats.emplace_back(nextCatId++, kName, sx, Origin::Stray, cg, ct, 2, momName, "Unknown");
            }
            std::cout << "\n  Adopsi seluruh keluarga (induk + " << count
                      << " anak) jadi Milikmu? (1 = Ya, 2 = Biarkan liar, 3 = Pilih satu-satu)\n";
            int opt = promptInt("  Pilih (1/2/3): ");
            size_t familyStart = cats.size() - count - 1;
            if (opt == 1)
            {
                int adopted = 0;
                for (size_t i = familyStart; i < cats.size(); ++i)
                {
                    if (!cats[i].isOwned())
                    {
                        cats[i].origin = Origin::Domestic;
                        cats[i].stress = std::max(0, cats[i].stress - 10);
                        adopted++;
                    }
                }
                std::cout << "  -> [ADOPTI] " << adopted << " kucing keluarga resmi jadi Milikmu!\n";
            }
            else if (opt == 2)
            {
                std::cout << "  -> Keluarga dibiarkan tetap liar.\n";
            }
            else
            {
                for (size_t i = familyStart; i < cats.size(); ++i)
                    offerAdoption(cats[i], "keluarga liar");
            }
        }
        else if (mode == 4)
        {
            CoatColor momCol = static_cast<CoatColor>(colDist(rng));
            CoatColor dadCol = static_cast<CoatColor>(colDist(rng));
            std::string momName = promptName("  Nama Ibu: ", "Luna-" + std::to_string(autoNameCounter++));
            std::string dadName = promptName("  Nama Ayah: ", "Max-" + std::to_string(autoNameCounter++));
            Cat mom(nextCatId++, momName, Sex::Female, Origin::Stray, momCol, 45, 2, rng);
            mom.nursing = true;
            mom.nursingWeeksLeft = 5;
            Cat dad(nextCatId++, dadName, Sex::Male, Origin::Feral, dadCol, 52, 3, rng);
            CoatGenotype momGeno = mom.genotype, dadGeno = dad.genotype;
            TemperamentProfile momTemp = mom.temperament, dadTemp = dad.temperament;
            cats.push_back(mom);
            cats.push_back(dad);
            int count = litDist(rng);
            for (int i = 0; i < count; ++i)
            {
                Sex sx = (sexDist(rng) == 0) ? Sex::Male : Sex::Female;
                CoatGenotype cg = inheritCoatGenotype(sx, dadGeno, momGeno, rng);
                TemperamentProfile ct = inheritTemperament(dadTemp, momTemp, false, rng);
                std::string kName = promptName("  Nama anak #" + std::to_string(i + 1) +
                                                   " (" + sexToStr(sx) + ", " + colorToStr(phenotypeFromGenotype(sx, cg)) + "): ",
                                               "Kit-" + std::to_string(autoNameCounter++));
                cats.emplace_back(nextCatId++, kName, sx, Origin::Stray, cg, ct, 2, momName, dadName);
            }
            size_t familySize = static_cast<size_t>(count) + 2;
            size_t familyStart = cats.size() - familySize;
            std::cout << "\n  Adopsi seluruh keluarga (" << familySize
                      << " kucing) jadi Milikmu? (1 = Ya, 2 = Biarkan liar, 3 = Pilih satu-satu)\n";
            int opt = promptInt("  Pilih (1/2/3): ");
            if (opt == 1)
            {
                int adopted = 0;
                for (size_t i = familyStart; i < cats.size(); ++i)
                {
                    if (!cats[i].isOwned())
                    {
                        cats[i].origin = Origin::Domestic;
                        cats[i].stress = std::max(0, cats[i].stress - 10);
                        adopted++;
                    }
                }
                std::cout << "  -> [ADOPTI] " << adopted << " kucing keluarga resmi jadi Milikmu!\n";
            }
            else if (opt == 2)
            {
                std::cout << "  -> Keluarga dibiarkan tetap liar.\n";
            }
            else
            {
                for (size_t i = familyStart; i < cats.size(); ++i)
                    offerAdoption(cats[i], "keluarga liar");
            }
        }
    }

    void renameExistingCat()
    {
        int id = promptInt("ID kucing yang ingin diganti namanya: ");
        Cat *c = findCatById(id);
        if (!requireOwned(c, "mengganti nama"))
            return;
        std::string oldName = c->name;
        std::string newName = promptName("Nama baru untuk " + oldName + " (Enter = batal): ", oldName);
        c->rename(newName);
        std::cout << "  -> Nama saat ini: \"" << c->name << "\".\n";
        printDialogue("Kamu", "Mulai sekarang namamu " + c->name + " ya!");
        printDialogue(c->name, "Mrr-meow~ aku suka nama baruku!");
    }

    void adoptOrSellCat()
    {
        int id = promptInt("ID kucing yang ingin dijual/diadopsikan: ");
        for (size_t i = 0; i < cats.size(); ++i)
        {
            if (cats[i].id == id)
            {
                if (!cats[i].isOwned())
                {
                    std::cout << "  [!] Hanya kucing Milikmu yang bisa diadopsi/dijual.\n";
                    return;
                }
                if (cats[i].isNeonatal() || cats[i].nursing)
                {
                    std::cout << "  [!] Tidak bisa melepas kucing neonatal atau induk menyusui.\n";
                    return;
                }
                int val = cats[i].adoptionValue();
                if (val == 0)
                {
                    std::cout << "  [!] Kesehatan belum layak adopsi (min 45%).\n";
                    return;
                }
                std::string catName = cats[i].name;
                std::cout << "  -> " << catName << " diadopsi/terjual: +" << val << " koin.\n";
                printDialogue("Kamu", "Semoga bahagia di rumah barumu ya, " + catName + "!");
                printDialogue(catName, "Mrr-purr... terima kasih sudah merawatku!");
                money += val;
                cats.erase(cats.begin() + static_cast<long>(i));
                return;
            }
        }
        std::cout << "  [!] ID tidak ditemukan.\n";
    }

    void buyEquipmentAndClean()
    {
        std::cout << "\n--- Toko & Peralatan" << (cheatUnlimitedCoins ? " [CHEAT: GRATIS]" : "") << " ---\n"
                  << "1. Makanan (+5 porsi/unit - 30 koin) [Stok: " << foodStock << "]\n"
                  << "2. Air Minum (+5 porsi/unit - 15 koin) [Stok: " << waterStock << "]\n"
                  << "3. Obat Medis (1 obat/unit - 20 koin) [Stok: " << eq.medicineStock << "]\n"
                  << "4. Bersihkan Litter Box (20 koin) [Bersih: " << eq.litterCleanliness << "%]\n"
                  << "5. Litter Box (+1 - 70 koin) [Punya: " << eq.litterBoxes << "]\n"
                  << "6. Scratching Post (+1 - 90 koin) [Punya: " << eq.scratchingPosts << "]\n"
                  << "7. Nesting Box (+1 - 85 koin) [Punya: " << eq.nestingBoxes << "]\n"
                  << "8. Mainan (+1 - 65 koin) [Punya: " << eq.toys << "]\n"
                  << "9. Kitten Formula (+1 paket - 75 koin) [Status: " << (eq.hasKittenFormula ? "Ada" : "Belum") << "]\n"
                  << "0. Kembali\n";
        int opt = promptInt("Pilih: ");
        switch (opt)
        {
        case 1:
        {
            int qty = promptQuantity("paket Makanan (+5)", 30, 100);
            if (qty > 0)
            {
                foodStock += qty * 5;
                std::cout << "  -> +" << (qty * 5) << " makanan ditambahkan (Total: " << foodStock << ").\n";
            }
            break;
        }
        case 2:
        {
            int qty = promptQuantity("paket Air Minum (+5)", 15, 100);
            if (qty > 0)
            {
                waterStock += qty * 5;
                std::cout << "  -> +" << (qty * 5) << " air minum ditambahkan (Total: " << waterStock << ").\n";
            }
            break;
        }
        case 3:
        {
            int qty = promptQuantity("Obat Medis", 20, 100);
            if (qty > 0)
            {
                eq.medicineStock += qty;
                std::cout << "  -> +" << qty << " obat medis ditambahkan (Total: " << eq.medicineStock << ").\n";
            }
            break;
        }
        case 4:
        {
            int qty = promptQuantity("kali Bersihkan Litter Box", 20, 1);
            if (qty > 0)
            {
                eq.litterCleanliness = 100;
                std::cout << "  -> Litter Box dibersihkan hingga 100%.\n";
            }
            break;
        }
        case 5:
        {
            int qty = promptQuantity("Litter Box", 70, 50);
            if (qty > 0)
            {
                eq.litterBoxes += qty;
                std::cout << "  -> +" << qty << " Litter Box ditambahkan (Total: " << eq.litterBoxes << ").\n";
            }
            break;
        }
        case 6:
        {
            int qty = promptQuantity("Scratching Post", 90, 50);
            if (qty > 0)
            {
                eq.scratchingPosts += qty;
                std::cout << "  -> +" << qty << " Scratching Post ditambahkan (Total: " << eq.scratchingPosts << ").\n";
            }
            break;
        }
        case 7:
        {
            int qty = promptQuantity("Nesting Box", 85, 50);
            if (qty > 0)
            {
                eq.nestingBoxes += qty;
                std::cout << "  -> +" << qty << " Nesting Box ditambahkan (Total: " << eq.nestingBoxes << ").\n";
            }
            break;
        }
        case 8:
        {
            int qty = promptQuantity("Mainan", 65, 50);
            if (qty > 0)
            {
                eq.toys += qty;
                std::cout << "  -> +" << qty << " Mainan ditambahkan (Total: " << eq.toys << ").\n";
            }
            break;
        }
        case 9:
        {
            int qty = promptQuantity("paket Kitten Formula", 75, 20);
            if (qty > 0)
            {
                eq.hasKittenFormula = true;
                foodStock += qty * 4;
                std::cout << "  -> Kitten Formula aktif & +" << (qty * 4) << " porsi.\n";
            }
            break;
        }
        default:
            break;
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
        };
        const std::vector<InitCat> initial16 = {
            {"Leo", Sex::Male, Origin::Domestic, CoatColor::Orange},
            {"Chloe", Sex::Female, Origin::Domestic, CoatColor::Calico},
            {"Shadow", Sex::Male, Origin::Stray, CoatColor::Black},
            {"Snow", Sex::Female, Origin::Stray, CoatColor::White},
            {"Amber", Sex::Female, Origin::Feral, CoatColor::Tortoiseshell},
            {"Milo", Sex::Male, Origin::Stray, CoatColor::Tabby},
            {"Mist", Sex::Female, Origin::Stray, CoatColor::Gray},
            {"Charlie", Sex::Male, Origin::Feral, CoatColor::Bicolor},
            {"Cream", Sex::Female, Origin::Stray, CoatColor::Cream},
            {"Ash", Sex::Male, Origin::Stray, CoatColor::Smoke},
            {"Oliver", Sex::Male, Origin::Feral, CoatColor::Tuxedo},
            {"Lily", Sex::Female, Origin::Stray, CoatColor::Lilac},
            {"Ginger", Sex::Male, Origin::Stray, CoatColor::Cinnamon},
            {"Ruby", Sex::Female, Origin::Feral, CoatColor::Russet},
            {"Silver", Sex::Male, Origin::Stray, CoatColor::SilverTabby},
            {"Hazel", Sex::Female, Origin::Stray, CoatColor::Amber}};
        for (size_t i = 0; i < initial16.size(); ++i)
        {
            const auto &item = initial16[i];
            cats.emplace_back(nextCatId++, item.name, item.sex, item.origin,
                              item.color, 52, static_cast<int>(i), rng);
        }
    }

    void run()
    {
        clearScreen();
        while (true)
        {
            printStatsBar();
            printCats();

            std::cout << "\nMenu Utama:\n"
                      << "1. Makan & Minum   2. Mandi          3. Buang Air      4. Main & Buang Air\n"
                      << "5. Dokter & Toilet 6. Kawinkan (RP)  7. Berburu/Rescue 8. Jual/Adopsi\n"
                      << "9. Toko (Jumlah)  10. Ganti Nama    11. Petunjuk       12. Maju Waktu\n"
                      << "13. Mode (" << (showAllCats ? "Semua" : "Ringkas") << ")  14. Simpan        15. Muat Save      16. Hidupkan Kucing\n"
                      << "17. Berkelahi     18. Cheat Menu" << (cheatUnlimitedCoins ? " [ON]" : "")
                      << "  19. Adopsi Liar  20. Boost Birahi\n"
                      << "21. Eternal Cat   22. Export Save   23. Import Save\n"
                      << "0. Keluar\n";

            int choice = promptInt("Pilih: ");
            if (choice == -1 || choice == 0)
            {
                clearScreen();
                std::cout << "Sampai jumpa di Cat Empire v3.3!\n";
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
                playAndToiletMenu();
                break;
            case 5:
                vetMenu();
                break;
            case 6:
                interactiveBreedCats();
                break;
            case 7:
            {
                std::cout << "1. Berburu mangsa\n2. Rescue liar / anak kucing\n";
                int sub = promptInt("Pilih: ");
                if (sub == 1)
                {
                    int id = promptInt("ID kucing: ");
                    Cat *c = findCatById(id);
                    if (requireOwned(c, "diajak berburu"))
                        c->huntPrey(rng, foodStock, waterStock, money, preyPool);
                }
                else if (sub == 2)
                {
                    rescueWildCatsScenario();
                }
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
                reviveFallenCatMenu();
                break;
            case 17:
                fightMenu();
                break;
            case 18:
                cheatMenu();
                break;
            case 19:
                adoptExistingWildCatMenu();
                break;
            case 20:
                boostHeatMenu();
                break;
            case 21:
                eternalCatMenu();
                break;
            case 22:
                exportSaveToBase64();
                break;
            case 23:
                importSaveFromBase64();
                break;
            default:
                std::cout << "  [!] Pilihan tidak dikenal.\n";
                break;
            }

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