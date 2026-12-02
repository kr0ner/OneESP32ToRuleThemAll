#include "mapper.h"

#include <algorithm>

std::optional<std::string> Mapper::getError(const std::uint16_t id) const {
    const auto it = std::find_if(std::begin(kErrorMap), std::end(kErrorMap),
                                 [id](const ErrorEntry& entry) { return entry.id == id; });
    return (it != std::end(kErrorMap)) ? std::make_optional(it->text) : std::nullopt;
}

std::optional<std::uint16_t> Mapper::getErrorId(const std::string& error) const {
    const auto it = std::find_if(std::begin(kErrorMap), std::end(kErrorMap),
                                 [&error](const ErrorEntry& entry) { return error == entry.text; });
    return (it != std::end(kErrorMap)) ? std::make_optional(it->id) : std::nullopt;
}

std::optional<std::string> Mapper::getBetriebsart(const std::uint16_t id) const {
    const auto it = betriebsartMap.find(id);
    return (it != betriebsartMap.cend()) ? std::make_optional(it->second) : std::nullopt;
}

std::optional<std::uint16_t> Mapper::getBetriebsartId(const std::string& betriebsart) const {
    for (const auto& element : betriebsartMap) {
        if (element.second == betriebsart) {
            return element.first;
        }
    }
    return {};
}

std::optional<std::string> Mapper::getKuehlmodus(const std::uint16_t id) const {
    const auto it = kuehlmodusMap.find(id);
    return (it != kuehlmodusMap.cend()) ? std::make_optional(it->second) : std::nullopt;
}

std::optional<std::uint16_t> Mapper::getKuehlmodusId(const std::string& kuehlmodus) const {
    for (const auto& element : kuehlmodusMap) {
        if (element.second == kuehlmodus) {
            return element.first;
        }
    }
    return {};
}

std::optional<std::string> Mapper::getPassivkuehlung(const std::uint16_t id) const {
    const auto it = passivkuehlungMap.find(id);
    return (it != passivkuehlungMap.end()) ? std::make_optional(it->second) : std::nullopt;
}

std::optional<std::uint16_t> Mapper::getPassivkuehlungId(const std::string& passivkuehlung) const {
    for (const auto& element : passivkuehlungMap) {
        if (element.second == passivkuehlung) {
            return element.first;
        }
    }
    return {};
}

Mapper::Mapper() {
#if defined(TTF_07_C)
    betriebsartMap = {{0x0000, "Notbetrieb"}, {0x0100, "Bereitschaft"}, {0x0200, "Programm"},
                      {0x0300, "Komfort"},    {0x0400, "Eco"},          {0x0500, "Warmwasser"}};
#elif defined(WPL_13) || defined(WPL_17) || defined(WPL_23) || defined(WPE_I) || defined(WPL_A_5) || \
    defined(WPL_A_7) || defined(WPL_25)
    betriebsartMap = {{0x00, "Notbetrieb"}, {0x01, "Bereitschaft"}, {0x02, "Programm"},
                      {0x03, "Komfort"},    {0x04, "Eco"},          {0x05, "Warmwasser"}};
#else
    betriebsartMap = {{0x0000, "Notbetrieb"},    {0x0100, "Bereitschaft"}, {0x0300, "Tagbetrieb"},
                      {0x0400, "Absenkbetrieb"}, {0x0500, "Warmwasser"},   {0x0B00, "Automatik"},
                      {0x0E00, "Handbetrieb"}};
#endif

    kuehlmodusMap = {{0x0000, "Flaechenkuehlung"}, {0x0001, "Geblaesekuehlung"}};

    passivkuehlungMap = {
        {0x0000, "Aus"}, {0x0001, "Ablüften"}, {0x0002, "Zulüften"}, {0x0003, "Bypass"}, {0x0004, "Sommerkassette"}};
}
