
#if !defined(MAPPER_H)
#define MAPPER_H

#include <cstdint>
#include <optional>
#include <string>
#include "property.h"
#include "type.h"

class Mapper {
   public:
    Mapper() = delete;

    static std::optional<std::string> getError(const std::uint16_t id);

    static std::optional<std::uint16_t> getErrorId(const std::string& error);

    static std::optional<std::string> getBetriebsart(const std::uint16_t id);

    static std::optional<std::uint16_t> getBetriebsartId(const std::string& betriebsart);

    static std::optional<std::string> getKuehlmodus(const std::uint16_t id);

    static std::optional<std::uint16_t> getKuehlmodusId(const std::string& kuehlmodus);

    static std::optional<std::string> getPassivkuehlung(const std::uint16_t id);

    static std::optional<std::uint16_t> getPassivkuehlungId(const std::string& passivkuehlung);
};

#endif
