#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <unordered_map>
#include <iomanip>
#include <omp.h>
#include <cmath>

using namespace std;

vector<int> games_to_simulate(const vector<string*> &results) {
    vector<int> games;
    for (int i = 0; i < 63; i++) {
        if (*results[i] == "Undefined") {
            games.push_back(i);
        }
    } 
    return games;
}

vector<string*> allocate_memory_for_teams(const string& filename) {
    vector<string*> data;
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Could not open file: " + filename);
    }
    string line;
    while (getline(file, line)) {
        data.push_back(new string(line));
    }
    file.close();
    return data;
}

vector<string*> create_results(const string& filename, vector<string*> &teams, const string& undefined) {
    vector<string*> results;
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Could not open file: " + filename);
    }
    string line;
    while (getline(file, line)) {
        if (line == undefined) {
            results.push_back(new string(undefined));
        } else {
            for (const auto& team : teams) {
                if (line == *team) {
                    results.push_back(team);
                    break;
                }
            }
        }
    }
    file.close();
    return results;
}

vector<vector<string*>> create_picks(const string& filename, vector<string*> &teams) {
    vector<vector<string*>> all_picks;
    vector<string*> picks;
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Could not open file: " + filename);
    }
    string line;
    int i = 0;
    int count = 0;
    while (getline(file, line)) {
        count++;
        int count_2 = 0;
        for (const auto& team : teams) {
            if (line == *team) {
                count_2++;
                picks.push_back(team);
                if (picks.size() == 63) {
                    all_picks.push_back(picks);
                    picks.clear();
                }
                break;
            } 
        }
        if (count_2 == 0) {
            cout << "Typo on Picks.csv on row " << count << endl;
        }
    }
    file.close();
    return all_picks;
}

string what_round_string_statement(int round_number) {
    if (round_number == 0) {
        return "makes the Round of 32";
    } else if (round_number == 1) {
        return "makes the Sweet Sixteen";
    } else if (round_number ==2) {
        return "makes the Elite Eight";
    } else if (round_number == 3) {
        return "makes the Final Four";
    } else if (round_number == 4) {
        return "makes the Championship";
    } else {
        return "is the Champ";
    }
}

string what_round_string(int round_number) {
    if (round_number == 0) {
        return "Round of 64";
    } else if (round_number == 1) {
        return "Round of 32";
    } else if (round_number ==2) {
        return "Sweet Sixteen";
    } else if (round_number == 3) {
        return "Elite Eight";
    } else if (round_number == 4) {
        return "Final Four";
    } else {
        return "Championship";
    }
}

int what_round_int(int game_number) {
    if (0 <= game_number && game_number <= 31) {
        return 0;
    } else if (game_number <= 47) {
        return 1;
    } else if (game_number <= 55) {
        return 2;
    } else if (game_number <= 59) {
        return 3;
    } else if (game_number <= 61) {
        return 4;
    } else {
        return 5;
    }
}

vector<string*> nit_teams(vector<string*> &teams, vector<string*> &results) {
    vector<string*> nit;
    for (int i = 0; i < 63; i++) {
        if (*results[i] != "Undefined") {
            if (i < 32) {
                if (teams[i*2] == results[i]) {
                    nit.push_back(teams[i*2+1]);
                } else {
                    nit.push_back(teams[i*2]);
                }
            } else {
                if (results[i*2-64] == results[i]) {
                    nit.push_back(results[i*2-63]);
                } else {
                    nit.push_back(results[i*2-64]);
                }
            } 
        }
    }
    return nit;
}

vector<string*> it_teams(vector<string*> &teams, vector<string*> &results) {
    vector<string*> it = teams;
    vector<string*> nit = nit_teams(teams, results);
    for (string* team : nit) {
        it.erase(remove(it.begin(), it.end(), team), it.end());
    }
    return it;
}

vector<vector<string*>> possible_teams_per_game(vector<int> sim_games, vector<string*> &teams, vector<string*> &results) {
    vector<string*> one_game;
    vector<vector<string*>> all_games;
    vector<string*> nit = nit_teams(teams, results);
    for (int i : sim_games) {
        one_game.clear();
        if (i < 32) {
            if (find(nit.begin(), nit.end(), teams[i*2]) == nit.end()) {
                one_game.push_back(teams[i*2]);
            }
            if (find(nit.begin(), nit.end(), teams[i*2+1]) == nit.end()) {
                one_game.push_back(teams[i*2+1]);
            }
        } else if (i < 48) {
            for (int j = 0; j < 4; j++) {
                if (find(nit.begin(), nit.end(), teams[(i-32)*4+j]) == nit.end()) {
                    one_game.push_back(teams[(i-32)*4+j]);
                }
            }
        } else if (i < 56) {
            for (int j = 0; j < 8; j++) {
                if (find(nit.begin(), nit.end(), teams[(i-48)*8+j]) == nit.end()) {
                    one_game.push_back(teams[(i-48)*8+j]);
                }
            }
        } else if (i < 60) {
            for (int j = 0; j < 16; j++) {
                if (find(nit.begin(), nit.end(), teams[(i-56)*16+j]) == nit.end()) {
                    one_game.push_back(teams[(i-56)*16+j]);
                }
            }
        } else if (i < 62) {
            for (int j = 0; j < 32; j++) {
                if (find(nit.begin(), nit.end(), teams[(i-60)*32+j]) == nit.end()) {
                    one_game.push_back(teams[(i-60)*32+j]);
                }
            }
        } else {
            for (int j = 0; j < 64; j++) {
                if (find(nit.begin(), nit.end(), teams[j]) == nit.end()) {
                    one_game.push_back(teams[j]);
                }
            }
        }
        all_games.push_back(one_game);
    }
    return all_games;
}

vector<int> base_points(const vector<vector<string*>> &picks, const vector<string*> &results) {
    int num_brackets = picks.size();
    vector<int> base(num_brackets, 0);

    for (int i = 0; i < 63; i++) {
        if (*results[i] == "Undefined") continue;

        int points;
        if (i < 32) points = 10;
        else if (i < 48) points = 20;
        else if (i < 56) points = 40;
        else if (i < 60) points = 80;
        else if (i < 62) points = 160;
        else points = 320;

        for (int b = 0; b < num_brackets; b++) {
            if (picks[b][i] == results[i]) {
                base[b] += points;
            }
        }
    }

    return base;
}

int total_points(vector<string*> &sim, vector<string*> &bracket) {
    int total = 0;
    for (int i = 0; i < 63; i++) {
        if (i < 32) {
            if (bracket[i] == sim[i]) {
                total = total + 10;
            }
        } else if (i < 48) {
            if (bracket[i] == sim[i]) {
                total = total + 20;
            }
        } else if (i < 56) {
            if (bracket[i] == sim[i]) {
                total = total + 40;
            }
        } else if (i < 60) {
            if (bracket[i] == sim[i]) {
                total = total + 80;
            }
        } else if (i < 62) {
            if (bracket[i] == sim[i]) {
                total = total + 160;
            }
        } else {
            if (bracket[i] == sim[i]) {
                total = total + 320;
            }
        }
    } 
    return total;
}

int max_points(vector<string*> &sim, vector<string*> &bracket, vector<string*> &it) {
    int total = 0;
    for (int i = 0; i < 63; i++) {
        if (*sim[i] != "Undefined") {
            if (i < 32) {
                if (bracket[i] == sim[i]) {
                    total = total + 10;
                }
            } else if (i < 48) {
                if (bracket[i] == sim[i]) {
                    total = total + 20;
                }
            } else if (i < 56) {
                if (bracket[i] == sim[i]) {
                    total = total + 40;
                }
            } else if (i < 60) {
                if (bracket[i] == sim[i]) {
                    total = total + 80;
                }
            } else if (i < 62) {
                if (bracket[i] == sim[i]) {
                    total = total + 160;
                }
            } else {
                if (bracket[i] == sim[i]) {
                    total = total + 320;
                }
            }
        } else {
            if (find(it.begin(), it.end(), bracket[i]) != it.end()) {
                if (i < 32) {
                    total = total + 10;
                } else if (i < 48) {
                    total = total + 20;
                } else if (i < 56) {
                    total = total + 40;
                } else if (i < 60) {
                    total = total + 80;
                } else if (i < 62) {
                    total = total + 160;
                } else {
                    total = total + 320;
                }
            }
        }
    }
    return total;
}

bool i_can_still_win(vector<string*> &sim, vector<vector<string*>> &picks, vector<string*> &it, vector<string*> &results, vector<int> &sim_games, int current_game) {
    int total_picks = picks.size();
    vector<string*> sim_copy = sim;
    for (int i = sim_games.size() - 1; i >= current_game; i--) {
        sim_copy[sim_games[i]] = results[sim_games[i]];   
    }
    int my_score = max_points(sim_copy, picks[0], it);
    for (int i = 1; i < total_picks; i++) {
        if (my_score < total_points(sim_copy, picks[i])) {
            return false;
        }
    }
    return true;
}

bool i_have_highest_score(vector<string*> &sim, vector<vector<string*>> &picks) {
    int total_picks = picks.size();
    int my_score = total_points(sim, picks[0]);
    for (int i = 1; i < total_picks; i++) {
        if (my_score < total_points(sim, picks[i])) {
            return false;
        }
    }
    return true;
}

unordered_map<string*, vector<double>> team_importance_map(vector<string*> &it) {
    unordered_map<string*, vector<double>> map;
    vector<double> vec = {200.0, 200.0, 200.0, 200.0, 200.0, 200.0};
    for (string* key : it) {
        map[key] = vec;
    }
    return map;
}

void team_based_what_is_needed_helper(unordered_map<string*, vector<double>> map) {
    for (const auto& [key, value] : map) {
        cout << *key << "..." << endl;
        int upper = 5;
        int lower = 0;
        for (int i = 0; i < 5; i++) {
            if (value[i] == 0.0) {
                upper = i;
                break;
            }
        }
        for (int i = 5; i > 0; i--) {
            if (value[i] == 100.0) {
                lower = i;
                break;
            }
        }
        if (upper >= lower) {
            for (int i = lower; i <= upper; i++) {
                double percentage = value[i];
                if (percentage == 200.0) {
                    continue;
                } else {
                    string round = what_round_string_statement(i);
                    cout << round << " in " << percentage << "% of your winning scenarios" << endl;
                }
            }
        }
        cout << endl;
    }
}

void team_based_what_is_needed(vector<unordered_map<string*, long long>> &game_team_counts, vector<vector<string*>> &possible_teams, vector<string*> my_bracket, vector<int> sim_games, vector<string*> &teams, vector<string*> &results, long long win_total) {
    vector<string*> it = it_teams(teams, results);
    unordered_map<string*, vector<double>> importance_map = team_importance_map(it);

    for (int i = 0; i < sim_games.size(); i++) {
        int round_int = what_round_int(sim_games[i]);
        for (string* team : possible_teams[i]) {
            double percentage = 100.0 * game_team_counts[i][team] / win_total;
            importance_map[team][round_int] = percentage;
        }
    }

    team_based_what_is_needed_helper(importance_map);
}

vector<unordered_map<string*, double>> round_importance_vector(vector<string*> &it, vector<vector<string*>> possible_teams) {
    vector<unordered_map<string*, double>> vec;
    unordered_map<string*, double> map;
    for (int i = 0; i < possible_teams.size(); i++) {
        map.clear();
        for (string* team : possible_teams[i]) {
            map[team] = 200.0;
        }
        vec.push_back(map);
    }
    return vec;
}

void round_based_what_is_needed_helper(vector<unordered_map<string*, double>> vec, vector<int> sim_games) {
    unordered_map<string*, int> max_32;
    unordered_map<string*, int> min_32;
    unordered_map<string*, int> max_16;
    unordered_map<string*, int> min_16;
    unordered_map<string*, int> max_8;
    unordered_map<string*, int> min_8;
    unordered_map<string*, int> max_4;
    unordered_map<string*, int> min_4;
    unordered_map<string*, int> max_2;
    unordered_map<string*, int> min_2;
    unordered_map<string*, int> max_1;
    unordered_map<string*, int> min_1;
    vector<int> max_game_numbers;
    for (int i = 0; i < vec.size(); i++) {
        unordered_map<string*, double> map = vec[i];
        int game_number = sim_games[i];
        for (const auto& [key, value] : map) {
            if (value == 100.0) {
                max_game_numbers.push_back(game_number);
                if (0 <= game_number && game_number <= 31) {
                    max_32[key] = game_number + 1;
                } else if (game_number <= 47) {
                    max_16[key] = game_number + 1;
                } else if (game_number <= 55) {
                    max_8[key] = game_number + 1;
                } else if (game_number <= 59) {
                    max_4[key] = game_number + 1;
                } else if (game_number <= 61) {
                    max_2[key] = game_number + 1;
                } else {
                    max_1[key] = game_number + 1;
                }                
            }
            if (value == 0.0) {
                if (find(max_game_numbers.begin(), max_game_numbers.end(), game_number) == max_game_numbers.end()) {
                    if (0 <= game_number && game_number <= 31) {
                        min_32[key] = game_number + 1;
                    } else if (game_number <= 47) {
                        min_16[key] = game_number + 1;
                    } else if (game_number <= 55) {
                        min_8[key] = game_number + 1;
                    } else if (game_number <= 59) {
                        min_4[key] = game_number + 1;
                    } else if (game_number <= 61) {
                        min_2[key] = game_number + 1;
                    } else {
                        min_1[key] = game_number + 1;
                    }
                }
            }
        }
    }
    cout << "Vital Results" << endl;
    if (!max_32.empty()) {
        cout << "\tTeams to make the Round of 32" << endl;
        for (const auto& [key, value] : max_32) {
            cout << "\t\t" << *key << " - Game " << value << endl;
        }
    }
    if (!min_32.empty()) {
        cout << "\tTeams to NOT make the Round of 32" << endl;
        for (const auto& [key, value] : min_32) {
            cout << "\t\t" << *key << " - Game " << value << endl;
        }
    }
    if (!max_16.empty()) {
        cout << "\tTeams to make the Sweet Sixteen" << endl;
        for (const auto& [key, value] : max_16) {
            cout << "\t\t" << *key << " - Game " << value << endl;
        }
    }
    if (!min_16.empty()) {
        cout << "\tTeams to NOT make the Sweet Sixteen" << endl;
        for (const auto& [key, value] : min_16) {
            cout << "\t\t" << *key << " - Game " << value << endl;
        }
    }
    if (!max_8.empty()) {
        cout << "\tTeams to make the Elite Eight" << endl;
        for (const auto& [key, value] : max_8) {
            cout << "\t\t" << *key << " - Game " << value << endl;
        }
    }
    if (!min_8.empty()) {
        cout << "\tTeams to NOT make the Elite Eight" << endl;
        for (const auto& [key, value] : min_8) {
            cout << "\t\t" << *key << " - Game " << value << endl;
        }
    }
    if (!max_4.empty()) {
        cout << "\tTeams to make the Final Four" << endl;
        for (const auto& [key, value] : max_4) {
            cout << "\t\t" << *key << " - Game " << value << endl;
        }
    }
    if (!min_4.empty()) {
        cout << "\tTeams to NOT make the Final Four" << endl;
        for (const auto& [key, value] : min_4) {
            cout << "\t\t" << *key << " - Game " << value << endl;
        }
    }
    if (!max_2.empty()) {
        cout << "\tTeams to make the Championship" << endl;
        for (const auto& [key, value] : max_2) {
            cout << "\t\t" << *key << " - Game " << value << endl;
        }
    }
    if (!min_2.empty()) {
        cout << "\tTeams to NOT make the Championship" << endl;
        for (const auto& [key, value] : min_2) {
            cout << "\t\t" << *key << " - Game " << value << endl;
        }
    }
    if (!max_1.empty()) {
        cout << "\tTeam to be the Champ" << endl;
        for (const auto& [key, value] : max_1) {
            cout << "\t\t" << *key << endl;
        }
    }
    if (!min_1.empty()) {
        cout << "\tTeams to NOT be the Champ" << endl;
        for (const auto& [key, value] : min_1) {
            cout << "\t\t" << *key << endl;
        }
    }
}

void round_based_what_is_needed(vector<unordered_map<string*, long long>> &game_team_counts, vector<vector<string*>> &possible_teams, vector<string*> my_bracket, vector<int> sim_games, vector<string*> &teams, vector<string*> &results, long long win_total) {
    vector<string*> it = it_teams(teams, results);
    vector<unordered_map<string*, double>> importance_vector = round_importance_vector(it, possible_teams);

    for (int i = 0; i < sim_games.size(); i++) {
        for (string* team : possible_teams[i]) {
            double percentage = 100.0 * game_team_counts[i][team] / win_total;
            importance_vector[i][team] = percentage;
        }
    }

    round_based_what_is_needed_helper(importance_vector, sim_games);
}

vector<unordered_map<string*, double>> game_importance_vector(vector<string*> &it, vector<vector<string*>> possible_teams) {
    vector<unordered_map<string*, double>> vec;
    unordered_map<string*, double> map;
    for (int i = 0; i < possible_teams.size(); i++) {
        map.clear();
        for (string* team : possible_teams[i]) {
            map[team] = 200.0;
        }
        vec.push_back(map);
    }
    return vec;
}

void game_based_what_is_needed_helper(vector<unordered_map<string*, double>> vec, vector<int> sim_games) {
    vector<int> vital_games;
    vector<unordered_map<string*, double>> vital_games_maps;
    vector<int> pointless_games;
    vector<unordered_map<string*, double>> pointless_games_maps;
    vector<int> meaningful_games;
    vector<unordered_map<string*, double>> meaningful_games_maps;
    vector<string*> min_teams;
    for (int i = 0; i < vec.size(); i++) {
        unordered_map<string*, double> map = vec[i];
        double max = 0.0;
        double min = 100.0;
        for (const auto& [key, value] : map) {
            if (find(min_teams.begin(), min_teams.end(), key) == min_teams.end()) {
                if (value > max) {
                    max = value;
                }
                if (value < min) {
                    min = value;
                }
            } else {
                map.erase(key);
            }
            if (value == 0.0) {
                min_teams.push_back(key);
            }
        }
        if (max == 100.0 || min == 0.0) {
            vital_games.push_back(sim_games[i]);
            vital_games_maps.push_back(map);
        } else if (max == min) {
            pointless_games.push_back(sim_games[i]);
            pointless_games_maps.push_back(map);
        } else {
            meaningful_games.push_back(sim_games[i]);
            meaningful_games_maps.push_back(map);
        }
    }
    if (vital_games.size() != 0) {
        cout << "Vital Games" << endl;
        for (int i = 0; i < vital_games.size(); i++) {
            int game_number = vital_games[i] + 1;
            string round = what_round_string(what_round_int(game_number-1));
            unordered_map<string*, double> map = vital_games_maps[i];
            cout << "\tGame " << game_number << " - " << round << endl;
            for (const auto& [key, value] : map) {
                cout << "\t\t" << setw(10) << *key << ":\t" << value << "%" << endl;
            }
            cout << endl;
        }
    }
    if (meaningful_games.size() != 0) {
        cout << "Meaningful Games" << endl;
        for (int i = 0; i < meaningful_games.size(); i++) {
            int game_number = meaningful_games[i] + 1;
            string round = what_round_string(what_round_int(game_number-1));
            unordered_map<string*, double> map = meaningful_games_maps[i];
            cout << "\tGame " << game_number << " - " << round << endl;
            for (const auto& [key, value] : map) {
                cout << "\t\t" << setw(10) << *key << ":\t" << value << "%" << endl;
            }
            cout << endl;
        }
    }
    if (pointless_games.size() != 0) {
        cout << "Pointless Games" << endl;
        for (int i = 0; i < pointless_games.size(); i++) {
            int game_number = pointless_games[i] + 1;
            string round = what_round_string(what_round_int(game_number-1));
            unordered_map<string*, double> map = pointless_games_maps[i];
            cout << "\tGame " << game_number << " - " << round << endl;
            for (const auto& [key, value] : map) {
                cout << "\t\t" << setw(10) << *key << ":\t" << value << "%" << endl;
            }
            cout << endl;
        }
    }
}

void game_based_what_is_needed(vector<unordered_map<string*, long long>> &game_team_counts, vector<vector<string*>> &possible_teams, vector<string*> my_bracket, vector<int> sim_games, vector<string*> &teams, vector<string*> &results, long long win_total) {
    vector<string*> it = it_teams(teams, results);
    vector<unordered_map<string*, double>> importance_vector = game_importance_vector(it, possible_teams);

    for (int i = 0; i < sim_games.size(); i++) {
        for (string* team : possible_teams[i]) {
            double percentage = 100.0 * game_team_counts[i][team] / win_total;
            importance_vector[i][team] = percentage;
        }
    }

    game_based_what_is_needed_helper(importance_vector, sim_games);
}

// void percentage_i_can_win(vector<vector<string*>> &all_sims, vector<vector<string*>> &picks, vector<int> sim_games, vector<string*> &teams, vector<string*> &results, string demand) {
//     int total_scenarios = 1 << sim_games.size();
//     vector<vector<string*>> winning_scenarios;
//     int win_total = 0;
//     vector<string*> it = it_teams(teams, results);
//     for (int i = 0; i < total_scenarios; i++) {
//         // if (i_have_highest_score(all_sims[i], picks)) {
//         //     win_total++;
//         //     winning_scenarios.push_back(all_sims[i]);
//         // }
//     }
//     double percentage = 100.0 * win_total / total_scenarios;
//     if (win_total == 0) {
//         cout << "You can't win." << endl;
//     } else if (percentage == 100.0) {
//         cout << "YOU HAVE CLINCHED VICTORY!" << endl;
//     } else {
//         cout << "You can win in " << percentage << "% of scenarios (" << win_total << " of " << total_scenarios << ")." << endl;
//         if (demand == "team") {
//             team_based_what_is_needed(game_team_counts, possible_teams, picks[0], sim_games, teams, results, win_total);
//         } else if (demand == "round") {
//             round_based_what_is_needed(game_team_counts, possible_teams, picks[0], sim_games, teams, results, win_total);
//         } else if (demand == "game") {
//             game_based_what_is_needed(game_team_counts, possible_teams, picks[0], sim_games, teams, results, win_total);
//         }
//     }
// }

void percentage_i_can_win_faster(long long win_total, vector<unordered_map<string*, long long>> &game_team_counts, vector<vector<string*>> &possible_teams, vector<vector<string*>> &picks, vector<int> sim_games, vector<string*> &teams, vector<string*> &results, string demand) {
    long long total_scenarios = 1LL << sim_games.size();
    double percentage = 100.0 * static_cast<double>(win_total) / static_cast<double>(total_scenarios);

    if (win_total == 0) {
        cout << "\rYou can't win." << endl;
    } else if (percentage == 100.0) {
        cout << "\rYOU HAVE CLINCHED VICTORY!" << endl;
    } else {
        cout << "\rYou can win in " << fixed << setprecision(5) << percentage
             << "% of scenarios (" << win_total << " of " << total_scenarios << ")." << endl << endl;

        if (demand == "team") {
            team_based_what_is_needed(game_team_counts, possible_teams, picks[0], sim_games, teams, results, win_total);
        } else if (demand == "round") {
            round_based_what_is_needed(game_team_counts, possible_teams, picks[0], sim_games, teams, results, win_total);
        } else if (demand == "game") {
            game_based_what_is_needed(game_team_counts, possible_teams, picks[0], sim_games, teams, results, win_total);
        }
    }
}

// void simulate_scenarios(vector<string*> &teams, vector<string*> &results, vector<vector<string*>> &picks, vector<int> sim_games, string demand) {
//     vector<string*> sim = results;
//     vector<vector<string*>> all_sims;
//     int total_scenarios = 1 << sim_games.size();
//     for (int i = 0; i < total_scenarios; i++) {
//         for (size_t j = 0; j < sim_games.size(); j++) {
//             int game_number = sim_games[j];
//             if (game_number < 32) {
//                 if (i & (1 << j)) {
//                     sim[game_number] = teams[game_number*2];
//                 } else {
//                     sim[game_number] = teams[game_number*2+1];
//                 }
//             } else {
//                 if (i & (1 << j)) {
//                     sim[game_number] = sim[(game_number-32)*2];
//                 } else {
//                     sim[game_number] = sim[(game_number-32)*2+1];
//                 }
//             }
//         }
//         all_sims.push_back(sim);
//     }
//     percentage_i_can_win(all_sims, picks, sim_games, teams, results, demand);
// }

void print_progress(long long current, long long total) {
    const int width = 50;

    double percent = (total == 0) ? 100.0 : 100.0 * (double)current / (double)total;
    percent = min(100.0, max(0.0, percent));

    stringstream ss;
    ss << fixed << setprecision(1) << percent << "%";
    string percent_text = ss.str();

    string bar(width, ' ');

    int text_start = (width - percent_text.size()) / 2;

    for (int i = 0; i < percent_text.size(); i++) {
        bar[text_start + i] = percent_text[i];
    }

    int filled = (percent / 100.0) * width;

    for (int i = 0; i < filled; i++) {
        if (i < text_start || i >= text_start + percent_text.size()) {
            bar[i] = '=';
        }
    }

    cout << "\r[" << bar << "]";
    cout.flush();
}

void simulate_scenarios_faster(vector<string*> &teams, vector<string*> &results, vector<vector<string*>> &picks, vector<int> sim_games, string demand) {
    cout << "Running simulations..." << endl;
    long long win_total = 0;
    vector<vector<string*>> possible_teams = possible_teams_per_game(sim_games, teams, results);
    vector<unordered_map<string*, long long>> game_team_counts(sim_games.size());

    for (int i = 0; i < sim_games.size(); i++) {
        for (string* team : possible_teams[i]) {
            game_team_counts[i][team] = 0;
        }
    }
    long long total_scenarios = 1LL << sim_games.size();
    vector<int> base_scores = base_points(picks, results);

    vector<int> game_points(63);
    for (int i = 0; i < 63; i++) {
        if (i < 32) game_points[i] = 10;
        else if (i < 48) game_points[i] = 20;
        else if (i < 56) game_points[i] = 40;
        else if (i < 60) game_points[i] = 80;
        else if (i < 62) game_points[i] = 160;
        else game_points[i] = 320;
    }

    long long step = max(1LL, total_scenarios / 1000);

    #pragma omp parallel
    {
        long long local_win_total = 0;
        vector<unordered_map<string*, long long>> local_game_team_counts(sim_games.size());

        for (int i = 0; i < sim_games.size(); i++) {
            for (string* team : possible_teams[i]) {
                local_game_team_counts[i][team] = 0;
            }
        }
        vector<string*> sim(results);
        #pragma omp for schedule(dynamic)
        for (long long i = 0; i < total_scenarios; i++) {
            vector<int> updated_scores = base_scores;
            for (size_t j = 0; j < sim_games.size(); j++) {
                int game_number = sim_games[j];
                if (game_number < 32) {
                    sim[game_number] = (i & (1LL << j)) ? teams[game_number * 2] : teams[game_number * 2 + 1];
                } else {
                    sim[game_number] = (i & (1LL << j)) ? sim[(game_number - 32) * 2] : sim[(game_number - 32) * 2 + 1];
                }
                for (size_t k = 0; k < picks.size(); k++) {
                    if (picks[k][game_number] == sim[game_number]) {
                        updated_scores[k] += game_points[game_number];
                    }
                }
            }
            int best_score = *max_element(updated_scores.begin(), updated_scores.end());
            if (updated_scores[0] == best_score) {
                local_win_total++;
                for (int j = 0; j < sim_games.size(); j++) {
                    local_game_team_counts[j][sim[sim_games[j]]]++;
                }
            }
            if (sim_games.size() >= 23) {
                if (i % step == 0) {
                    print_progress(i, total_scenarios);
                }
            }
        }
        #pragma omp critical
        {
            win_total += local_win_total;
            for (int i = 0; i < sim_games.size(); i++) {
                for (const auto& [team, count] : local_game_team_counts[i]) {
                    game_team_counts[i][team] += count;
                }
            }
        }
    }
    percentage_i_can_win_faster(win_total, game_team_counts, possible_teams, picks, sim_games, teams, results, demand);
}

void simulate_scenarios_recursive_helper(vector<string*> &teams, vector<string*> &results, vector<vector<string*>> &picks, vector<int> sim_games, vector<string*> &sim, vector<string*> it, vector<vector<string*>> &winning_scenarios, int current_game = 0) {
    if (sim.empty()) {
        for (int i = 0; i < 63; i++) {
            sim.push_back(results[i]);
        }
    }
    if (current_game == sim_games.size()) {
        // if (i_have_highest_score(sim, picks)) {
        //     winning_scenarios.push_back(sim);
        // }
        return;
    }
    if (!i_can_still_win(sim, picks, it, results, sim_games, current_game)) {
        for (int i = sim_games.size() - 1; i >= current_game; i--) {
            sim[sim_games[i]] = results[sim_games[i]];   
        }
        return;
    }
    int game_number = sim_games[current_game];
    if (game_number < 32) {
        sim[game_number] = teams[game_number * 2];
        simulate_scenarios_recursive_helper(teams, results, picks, sim_games, sim, it, winning_scenarios, current_game + 1);
        int next_game = game_number / 2 + 32;
        int this_game = game_number;
        while (next_game < 63) {
            if (this_game % 2 == 0) {
                sim[next_game] = sim[(game_number - 32) * 2 + 1];
            }
            this_game = next_game;
            next_game = next_game / 2 + 32;
        }
        sim[game_number] = teams[game_number * 2 + 1];
        simulate_scenarios_recursive_helper(teams, results, picks, sim_games, sim, it, winning_scenarios, current_game + 1);
    } else {
        sim[game_number] = sim[(game_number - 32) * 2];
        simulate_scenarios_recursive_helper(teams, results, picks, sim_games, sim, it, winning_scenarios, current_game + 1);
        int next_game = game_number / 2 + 32;
        int this_game = game_number;
        while (next_game < 63) {
            if (this_game % 2 == 0) {
                sim[next_game] = sim[(game_number - 32) * 2 + 1];
            }
            this_game = next_game;
            next_game = next_game / 2 + 32;
        }
        sim[game_number] = sim[(game_number - 32) * 2 + 1];
        simulate_scenarios_recursive_helper(teams, results, picks, sim_games, sim, it, winning_scenarios, current_game + 1);
        sim[game_number] = sim[(game_number - 32) * 2];
    }
    return;
}

// void simulate_scenarios_recursive(vector<string*> &teams, vector<string*> &results, vector<vector<string*>> &picks, vector<int> sim_games, string demand) {
//     vector<string*> it = it_teams(teams, results);
//     vector<string*> sim;
//     vector<vector<string*>> winning_scenarios;
//     simulate_scenarios_recursive_helper(teams, results, picks, sim_games, sim, it, winning_scenarios);
//     percentage_i_can_win_faster(winning_scenarios, picks, sim_games, teams, results, demand);
// }

int main(int argc, char *argv[]) {
    if (argc < 2) {
        cout << "Must enter demand" << endl;
        return 1;
    } else {
        try {
        vector<string*> teams = allocate_memory_for_teams("Teams.csv");
        string undefined = "Undefined";
        vector<string*> results = create_results("Results.csv", teams, undefined);
        vector<vector<string*>> picks = create_picks("Picks_s.csv", teams);
        vector<int> sim_games = games_to_simulate(results);
        simulate_scenarios_faster(teams, results, picks, sim_games, argv[1]);
        for (auto& team : teams) {
            delete team;
        }
        for (auto& result : results) {
            delete result;
        }
        for (auto& pick_set : picks) {
            for (auto& pick : pick_set) {
                delete pick;
            }
        }
    }
    catch (const exception& e) {
        cerr << e.what() << endl;
    }
    return 0;
    }
}