// ========================================
// 1. INCLUDES
// ========================================
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <sys/ioctl.h>
#include <unistd.h>
// ========================================
// 2. STRUCTS
// ========================================
// Declarations
struct Character;
struct Entity;
struct Ability;
struct SkillSet;
// 2.3 HABILITS STRUCT

struct Ability {
    int id;
    std::string name;
    std::string description;
    int damage;
    int cooldown;
};

struct AbilityGallery {
    std::vector<Ability> abilities;
};
struct EquippedAbility {
    int id;
    int cooldown_remaining;
};
struct SkillSet {
    std::vector<int> unlocked;
    std::vector<EquippedAbility> equipped;
};
// 2.2 ENTITYS STRUCT
struct Character {
    std::string name;
    int hp;
    int max_hp;
    int attack;
    int defense;
    int level;
    float xp;
    SkillSet skillset;
};

struct Entity {
    std::string name;
    int hp;
    int max_hp;
    int attack;
    int defense;
    float xp;
};
// ========================================
// 3. ENUMS
// ========================================
// 3.1 BATTLE
enum class BattleResult {
    Victory,
    Defeat,
    Escaped
};
enum class PlayerAction {
    Attack,
    Escape,
    Heal
};

// ========================================
// 4. FUNCTION DECLARATIONS
// ========================================
// 4.1 DISPLAY AND UI
void display_character(Character character);
void display_enemy(Entity enemy);

// 4.2 PLAYER UPS
void add_atributes(Character& player, std::string field, int value);
void level_up(Character& player, Entity& enemy);
int gain_xp();
// 4.3 BATTLE
PlayerAction get_player_action();
int calculate_player_damage(const Character& player,const Entity& enemy);
int calculate_enemy_damage(const Entity& enemy,const  Character& player);
void attack_player(Character& player, Entity& enemy);
void attack_enemy(Entity& enemy, Character& player);
BattleResult battle(Character& player, Entity& enemy);

// 4.4 GENERATORS
void generate_enemy(Entity& enemy, int strike);
void generate_player(Character& player);

// 4.4 CORE
void core(Character& player, Entity& enemy);
void initialize_ability_gallery(AbilityGallery& gallery);

// 4.5 RENDER
int terminal_width();
void display_panel(const std::string& title, const std::vector<std::string>& lines);
// ========================================
// 5. CHARACTER SYSTEM
// ========================================
void add_atributes(Character& player, std::string field, int value) {
    if (field == "hp") {
        player.max_hp += value;
        player.hp = player.max_hp;
    } else if (field == "atk") {
        player.attack += value;
    } else if (field == "def") {
        player.defense += value;
    }
}
int gain_xp() {
    int xp = 0;
    return xp;
}
void level_up(Character& player, Entity& enemy) {
    player.xp += enemy.xp;
    while (player.xp >= 100) {
        player.xp -= 100;
        player.level += 1;

        add_atributes(player, "hp", 5);
        add_atributes(player, "atk", 2);
        add_atributes(player, "def", 3);
    }
}

// ========================================
// 6. ABILITY SYSTEM
// ========================================
void initialize_ability_gallery(AbilityGallery& gallery) {
    gallery.abilities.push_back({
        1, "Void Slash",
        " A slash that pierces enemy defense.",
        30, 5
    });
    gallery.abilities.push_back({
        2, "Soul Drain",
        " Drain energy and destroy enemy life.",
        20, 8
    });
    gallery.abilities.push_back({
        3, "Aether Guard",
        " raised a spectral defense for the player.",
        0, 12
    });
    gallery.abilities.push_back({
        4, "Astral Burst",
        " A explosion with star force.",
        40, 15
    });
    gallery.abilities.push_back({
        5, "Phantom Step",
        " With the lightness of a killer, the deadly walk.",
        0, 10
    });
}
bool ability_unlock(const AbilityGallery& gallery, Character& player, int ability) {

    auto ability_search = std::find_if(
        gallery.abilities.begin(),
        gallery.abilities.end(),
        [ability](const Ability& ability_found) {
            return ability_found.id == ability;
        }
    );
    if (ability_search == gallery.abilities.end()) {
        std::cout<< " Ability does not exists\n";
        return false;
    }

    auto ability_verify = std::find(
        player.skillset.unlocked.begin(),
        player.skillset.unlocked.end(),
        ability
    );

    if (ability_verify != player.skillset.unlocked.end()) {
        std::cout<< " Ability alredy unlocked\n";
        return false;
    }

    player.skillset.unlocked.push_back(ability);
    std::cout<< " Ability unlocked!\n";
    return true;

}
bool ability_equipe(Character& player, int ability) {
    if (player.skillset.equipped.size() >= 3) {
        std::cout << " Skill slots are full...\n";
        return false;
    }
    auto ability_search = std::find(
        player.skillset.unlocked.begin(),
        player.skillset.unlocked.end(),
        ability
    );

    if (ability_search == player.skillset.unlocked.end()) {
        std::cout << " Ability does not unlocked...\n";
        return false;
    }
    auto ability_verify = std::find_if(
        player.skillset.equipped.begin(),
        player.skillset.equipped.end(),
        [ability](const EquippedAbility& found) {
            return found.id == ability;
        }
    );
    if (ability_verify != player.skillset.equipped.end()) {
        std::cout << " Ability alredy equiped...\n";
        return false;
    }

    player.skillset.equipped.push_back({ability, 0});
    std::cout<< " Ability successfully equiped!\n";
    return true;
}
bool ability_unequipe(Character& player, int ability) {
    auto ability_search = std::find(
        player.skillset.unlocked.begin(),
        player.skillset.unlocked.end(),
        ability
    );
    if (ability_search == player.skillset.unlocked.end()) {
        std::cout << " Ability does not unlocked...\n";
        return false;
    }
    auto ability_verify = std::find_if(
        player.skillset.equipped.begin(),
        player.skillset.equipped.end(),
        [ability](const EquippedAbility& found) {
            return found.id == ability;
        }
    );
    if (ability_verify == player.skillset.equipped.end()) {
        std::cout << " Ability alredy uniquiped...\n";
        return false;
    }
    player.skillset.equipped.erase(ability_verify);
    return true;
}
// ========================================
// 7. INVENTORY SYSTEM
// ========================================


// ========================================
// 8. COMBAT SYSTEM
// ========================================
BattleResult battle(Character& player, Entity& enemy) {

    while (true) {
        PlayerAction action = get_player_action();
        if (action == PlayerAction::Attack) {
            attack_player(player, enemy);
            if (enemy.hp <=0 ) {
                std::cout<< " A extreme hit of player an enemy, instakill\n";
                std::cout<< " Player win battle\n";
                level_up(player, enemy);
                return BattleResult::Victory;
            } else {
                attack_enemy(enemy, player);
                if (player.hp <= 0) {
                    std::cout<< " A extreme hit of enemy an player, instakill\n";
                    std::cout<< " Player lose";
                    return BattleResult::Defeat;
                }
            }

        } else if (action == PlayerAction::Escape){
            std::cout<< " The Player try scape of battle...\n";
            return BattleResult::Escaped;
        } else if (action == PlayerAction::Heal) {
            player.hp = player.max_hp;
            attack_enemy(enemy, player);
            if (player.hp <= 0) {
                return BattleResult::Defeat;
            }
        }
    }
    return BattleResult::Escaped;
}
PlayerAction get_player_action(){
    int action;

    while (true) {
        std::cout << " Actions:\n";
        std::cout << " 1. Attack\n";
        std::cout << " 2. Heal\n";
        std::cout << " 3. Escape\n\n";
        std::cin >> action;

        if (action == 1) {
            return PlayerAction::Attack;
        }
        if (action == 2) {
            return PlayerAction::Heal;
        }
        if (action == 3) {
            return PlayerAction::Escape;
        }
        std::cout << "Invalid action. Try again.\n\n";
    }
}

void attack_player(Character& player, Entity& enemy){
    int player_atk = calculate_player_damage(player, enemy);

    if (player_atk >= enemy.hp) {
        enemy.hp = 0;
    } else {
        enemy.hp -= player_atk;
        std::cout<< " Player hit an enemy\n";
        std::cout<< player_atk << " damage in enemy\n";
        std::cout<< " Enemy HP: " << enemy.hp << "/" << enemy.max_hp << "\n";
    }
}
void attack_enemy(Entity& enemy, Character& player) {
    int enemy_atk = calculate_enemy_damage(enemy, player);
    if (enemy_atk >= player.hp){
        player.hp = 0;
    } else {
        player.hp -= enemy_atk;
        std::cout<< " Enemy hit an player\n";
        std::cout<< enemy_atk << " damage in player\n";
        std::cout<< " Player HP: " << player.hp << "/" << player.max_hp << "\n";
    }
}

int calculate_player_damage(const Character& player,const Entity& enemy) {
    if (player.attack-enemy.defense <=0) {
        return 1;
    }
    return player.attack - enemy.defense;
}
int calculate_enemy_damage(const Entity& enemy,const  Character& player) {
    if (enemy.attack-player.defense <=0) {
        return 1;
    }
    return enemy.attack - player.defense;
}

// ========================================
// 9. PROGRESSION SYSTEM
// ========================================


// ========================================
// 10. DISPLAY SYSTEM
// ========================================
int terminal_width() {
    struct winsize size{};

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == -1) {
        return 80;
    }

    return size.ws_col;
}

void display_panel(const std::string& title, const std::vector<std::string>& lines) {
    int width = std::min(60, terminal_width() - 4);
    width = std::max(10, width);

    int content_width = width - 4;

    std::string border = "+" + std::string(width - 2, '-') + "+";

    std::cout << border << "\n";

    auto print_line = [&](const std::string& text) {
        std::string content = text.substr(0, content_width);

        std::cout << "| " << content
                  << std::string(content_width - content.size(), ' ')
                  << " |\n";
    };

    print_line(title);
    std::cout << border << "\n";

    for (const auto& line : lines) {
        print_line(line);
    }

    std::cout << border << "\n";
}

void display_character(const Character& character){

    display_panel("CHARACTER STATUS", {
        "Name: " + character.name,
        "HP: " + std::to_string(character.hp) + "/" + std::to_string(character.max_hp),
        "Attack: " + std::to_string(character.attack),
        "Defense: " + std::to_string(character.defense),
        "Level: "+ std::to_string(character.level),
        "XP: " + std::to_string(character.xp)
    });
}

void display_enemy(const Entity& enemy){
    display_panel("ENEMY STATUS", {
        "Name: " + enemy.name,
        "HP: " + std::to_string(enemy.hp) + "/" + std::to_string(enemy.max_hp),
        "Attack: " + std::to_string(enemy.attack),
        "Defense: " + std::to_string(enemy.defense),
        "XP: " + std::to_string(enemy.xp)
    });
}

// ========================================
// 11. GAME CORE
// ========================================
void core(Character& player, Entity& enemy, AbilityGallery& gallery) {
    generate_enemy(enemy, 0);
    generate_player(player);
    initialize_ability_gallery(gallery);
}
void generate_enemy(Entity& enemy, int strike) {
    enemy.name = "Void Wraith";
    enemy.hp = 60 + strike*2;
    enemy.max_hp = 60 + strike*2;
    enemy.attack = 12 +strike;
    enemy.defense = 3 +strike;
    enemy.xp = 25 + strike*1.5;
}
void generate_player(Character& player) {
    player.name = "Aether";
    player.hp = 100;
    player.max_hp = 100;
    player.attack = 15;
    player.defense = 5;
    player.level = 1;
    player.xp = 0;
    player.skillset.unlocked.push_back(1);
    player.skillset.unlocked.push_back(2);
    player.skillset.unlocked.push_back(3);
    player.skillset.equipped.push_back({1, 0});
    player.skillset.equipped.push_back({2, 0});
    player.skillset.equipped.push_back({3, 0});
}

// ========================================
// 12. MAIN
// ========================================

int main(){
    Character player;
    Entity enemy;
    int strike = 0;
    AbilityGallery gallery;
    core(player, enemy, gallery);

    std::cout << " ECLIPSE: THE SILENT CHRONICLE\n";
    std::cout << " A world awaits...\n\n";
    std::cout << " The world receives a new entity... \n";
    std::cout << player.name << "\n\n";
    while (true) {

        BattleResult result = battle(player, enemy);
        switch (result) {
            case BattleResult::Victory:
                std::cout << " PLAYER STATS \n";
                display_character(player);
                std::cout << " And... gives a new enemy, " << enemy.name << "\n\n";
                display_enemy(enemy);
                std::cout<< " New enemy can see in arena\n";
                strike +=1;
                generate_enemy(enemy, strike);
                break;
            case BattleResult::Escaped:
               break;

            case BattleResult::Defeat:
                return 0;
        }
    }
    return 0;
}
