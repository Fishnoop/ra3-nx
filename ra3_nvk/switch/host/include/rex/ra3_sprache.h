// Sprachfassungen von Red Alert 3: sucht die Ordner mit Spieldaten und sagt, welche Sprachen darin vollständig sind.
// Der Start (ra3_app.h) wählt damit den Datenordner, das Menü (ra3_menue.cpp) zeigt die Liste.
//
// Gesucht wird neben dem Programm (game_root/, game/, games/<Name>/) und in games/<Name>/ eine Ebene höher, auf der Switch
// also auch in /switch/games/<Name>/. Liegen die Daten dort eine Ebene tiefer oder in einem anderen Ordner neben dem
// Programm, finden sie sich auch. Der Ordnername ist frei. Welche Sprachen ein Ordner enthält, sagen seine Dateien
// german.cfg, english.cfg und so weiter; jede nennt die .big-Dateien, die das Spiel für diese Sprache öffnet.
#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

#include "ra3_texte.h"

namespace ra3 {

struct Language {
  const char* id;      // Name der .cfg-Datei, zugleich der Wert von ra3_sprache
  const char* name;
  const char* folder;  // vorgeschlagener Ordnername
  uint32_t xbox;       // Sprache des Xbox-Profils (XLanguage)
  bool always;         // auch ohne Daten in der Liste zeigen
};
inline constexpr Language kLanguages[] = {
    {"english", "Englisch", "en-es", 1, true},     {"german", "Deutsch", "de", 3, true},
    {"spanish", "Spanisch", "en-es", 5, true},     {"french", "Französisch", "fra-can", 4, true},
    {"italian", "Italienisch", "ita", 6, true},    {"russian", "Russisch", "rus", 12, true},
    {"polish", "Polnisch", "pol", 11, false},      {"czech", "Tschechisch", "cze", 1, false},
    {"hungarian", "Ungarisch", "hun", 1, false},   {"korean", "Koreanisch", "kor", 7, false},
    {"chinese_t", "Chinesisch", "chi", 8, false},  {"japanese", "Japanisch", "jap", 2, false},
};
inline const Language* FindLanguage(std::string_view id) {
  for (const Language& l : kLanguages)
    if (id == l.id) return &l;
  return nullptr;
}

enum class DataState { kMissing, kOtherVersion, kIncomplete, kReady };
struct LanguageData {
  const Language* language = nullptr;
  DataState state = DataState::kMissing;
  std::filesystem::path folder;
  std::string missing;        // erste fehlende Datei; leer, wenn eine Kopie abgebrochen ist
  const Language* speech = nullptr;  // Sprachausgabe, wenn sie eine andere Sprache hat
};

// Der übersetzte Spielcode passt nur zu genau diesem Programm. Die Fassungen unterscheiden sich im Kopf der default.xex
// (Region, Unterschrift), die Prüfsumme des Programms selbst (image_hash) ist bei passenden gleich.
inline bool SameProgram(const std::filesystem::path& xex) {
  static constexpr uint8_t kImageHash[20] = {0xb6, 0xe4, 0x5f, 0x16, 0x54, 0x11, 0x7e, 0x43, 0x7c, 0x70,
                                             0x8d, 0x29, 0x81, 0x01, 0xc5, 0xec, 0x2d, 0x01, 0x36, 0x1a};
  std::ifstream file(xex, std::ios::binary);
  uint8_t head[24];
  if (!file.read(reinterpret_cast<char*>(head), sizeof(head)) || std::memcmp(head, "XEX2", 4) != 0) return false;
  const uint32_t security = uint32_t(head[16]) << 24 | uint32_t(head[17]) << 16 | uint32_t(head[18]) << 8 | head[19];
  uint8_t hash[sizeof(kImageHash)];
  return file.seekg(std::streamoff(security) + 0x114) && file.read(reinterpret_cast<char*>(hash), sizeof(hash)) &&
         std::memcmp(hash, kImageHash, sizeof(hash)) == 0;
}

inline LanguageData CheckLanguage(const std::filesystem::path& folder, const Language& language, bool same_program) {
  LanguageData data{&language, DataState::kReady, folder, {}, nullptr};
  std::error_code ec;
  if (!same_program) {
    data.state = DataState::kOtherVersion;
    return data;
  }
  const auto need = [&](std::string name) {
    std::replace(name.begin(), name.end(), '\\', '/');
    if (!data.missing.empty() || std::filesystem::exists(folder / name, ec)) return;
    data.missing = name;
    data.state = DataState::kIncomplete;
  };
  std::ifstream cfg(folder / (std::string(language.id) + ".cfg"));
  for (std::string line; std::getline(cfg, line);) {
    while (!line.empty() && std::isspace(uint8_t(line.back()))) line.pop_back();
    if (!line.starts_with("add-big ")) continue;
    const std::string name = line.substr(8);
    need(name);
    if (const size_t end = name.find("Audio.big"); end != std::string::npos) {
      std::string speech = name.substr(0, end);
      speech.erase(0, speech.find_last_of("\\/") + 1);
      std::transform(speech.begin(), speech.end(), speech.begin(), [](unsigned char c) { return char(std::tolower(c)); });
      if (speech != language.id) data.speech = FindLanguage(speech);
    }
  }
  need("Data/movies");
  // Ein abgebrochenes Auspacken einer .iso (rex/filesystem/first_launch.h) zählt nicht als vollständig.
  if (std::filesystem::exists(folder / ".extracting", ec)) {
    data.missing.clear();
    data.state = DataState::kIncomplete;
  }
  return data;
}

inline std::vector<std::filesystem::path> Subfolders(const std::filesystem::path& folder) {
  std::vector<std::filesystem::path> found;
  std::error_code ec;
  for (std::filesystem::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec)) {
    std::error_code entry_ec;
    if (it->is_directory(entry_ec)) found.push_back(it->path());
  }
  std::sort(found.begin(), found.end());
  return found;
}
inline bool HasProgram(const std::filesystem::path& folder) {
  std::error_code ec;
  return std::filesystem::is_regular_file(folder / "default.xex", ec);
}

// Je Sprache der beste Fund, in der Reihenfolge von kLanguages. Sprachen ohne Daten stehen mit kMissing darin.
inline std::vector<LanguageData> FindLanguages(const std::filesystem::path& program_folder) {
  std::vector<LanguageData> all;
  for (const Language& l : kLanguages) all.push_back({&l, DataState::kMissing, {}, {}, nullptr});
  if (program_folder.empty()) return all;
  const auto parent = program_folder.parent_path();
  std::vector<std::filesystem::path> folders;
  const auto add = [&](const std::filesystem::path& folder) {
    if (HasProgram(folder)) {
      folders.push_back(folder);
      return;
    }
    for (const auto& inner : Subfolders(folder))
      if (HasProgram(inner)) folders.push_back(inner);
  };
  add(program_folder / "game_root");
  add(program_folder / "game");
  for (const auto& games : {program_folder / "games", parent / "games"})
    for (const auto& folder : Subfolders(games)) add(folder);
  // Sonst irgendwo neben dem Programm. Dort liegen auch andere Spiele, daher zählt nur das passende Programm.
  for (const auto& place : {program_folder, parent}) {
    if (place == place.root_path()) continue;
    for (const auto& folder : Subfolders(place))
      if (HasProgram(folder) && SameProgram(folder / "default.xex")) folders.push_back(folder);
  }
  for (const auto& folder : folders) {
    std::error_code ec;
    const bool same = SameProgram(folder / "default.xex");
    for (LanguageData& best : all) {
      if (best.state == DataState::kReady) continue;
      if (!std::filesystem::is_regular_file(folder / (std::string(best.language->id) + ".cfg"), ec)) continue;
      LanguageData data = CheckLanguage(folder, *best.language, same);
      if (data.state > best.state) best = std::move(data);
    }
  }
  return all;
}

// Für den Start ohne brauchbare Daten: was gefunden wurde, was fehlt und wohin die Daten gehören.
inline std::string MissingDataMessage(const std::vector<LanguageData>& all, const std::filesystem::path& program_folder) {
  std::string text = std::string(Tr("Red Alert 3 findet keine vollständigen Spieldaten.")) + "\n\n";
  for (const LanguageData& data : all) {
    const std::string name = Tr(data.language->name), folder = data.folder.string();
    if (data.state == DataState::kIncomplete)
      text += (data.missing.empty() ? Tr("{}: In {} ist das Kopieren nicht fertig.", {name, folder})
                                    : Tr("{}: In {} fehlt {}", {name, folder, data.missing})) + "\n";
    else if (data.state == DataState::kOtherVersion)
      text += Tr("{}: Die default.xex in {} gehört zu einer anderen Spielversion.", {name, folder}) + "\n";
  }
  const auto games = program_folder.parent_path() / "games";
  return text + Tr("Die Daten gehören zum Beispiel nach {} oder {}. Direkt darin liegen default.xex, die .cfg-Dateien und der Ordner Data.",
                   {(games / "en-es").string(), (games / "de").string()});
}

}  // namespace ra3
