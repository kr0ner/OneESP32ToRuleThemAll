
#if !defined(MAPPER_H)
#define MAPPER_H

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include "property.h"
#include "type.h"

/**
 * @brief Error code -> text mapping for et_err_nr properties.
 *
 * The tables are compile-time constant so they end up in flash (rodata)
 * instead of being built in RAM as heap-backed unordered_maps at runtime.
 * Which table is used is decided at compile time via the device defines.
 */
struct ErrorEntry {
    std::uint16_t id;
    const char* text;
};

#if defined(THZ_504) || defined(THZ_404) || defined(THZ_5_5_ECO) || defined(THZ_304)
// THZ specific error codes (high-byte encoded: error number N is transmitted as N * 256)
// Source: Tecalor THZ Serie Inbetriebnahme, Meldungsliste (pages 17-20)
inline constexpr ErrorEntry kErrorMap[] = {{0x0000, "OK"},
                                          {0x0100, "Anode"},
                                          {0x0200, "Sicherheitstemperaturbegrenzer"},
                                          {0x0300, "Hochdruckwaechter"},
                                          {0x0400, "Niederdruckwaechter"},
                                          {0x0500, "Abluftluefter"},
                                          {0x0600, "Zuluftluefter"},
                                          {0x0700, "Fortluftluefter"},
                                          {0x0800, "Heissgas max."},
                                          {0x0900, "Ueberhitzung Min"},
                                          {0x0a00, "VorlaufMax"},
                                          {0x0b00, "Niederdrucksensor"},
                                          {0x0c00, "HD-Sensor"},
                                          {0x0d00, "Kaeltemittelmangel"},
                                          {0x0e00, "exVentil schliesst nicht"},
                                          {0x0f00, "Warmwassertemperatur"},
                                          {0x1000, "EVG keine Leistung"},
                                          {0x1100, "Abtauzeit ueberschritten"},
                                          {0x1200, "Drucksensor Heizkreis"},
                                          {0x1300, "Abtaudauer Kreuzgegenstrom-Waermeuebertrager"},
                                          {0x1400, "Solarfuehler"},
                                          {0x1500, "Aussentemperaturfuehler"},
                                          {0x1600, "Heissgastemperaturfuehler"},
                                          {0x1700, "Verfluessigertemperaturfuehler"},
                                          {0x1800, "Verdampfertemperaturfuehler"},
                                          {0x1900, "Verdichtereintrittstemperatur"},
                                          {0x1a00, "Ruecklauftemperaturfuehler im Heizkreis"},
                                          {0x1b00, "Verdampferausgangstemperatur"},
                                          {0x1c00, "Vorlauftemperaturfuehler im Heizkreis"},
                                          {0x1d00, "Warmwassertemperaturfuehler"},
                                          {0x1e00, "Softwareversion"},
                                          {0x1f00, "RAM"},
                                          {0x2000, "EEProm"},
                                          {0x2100, "Abluftfeuchtesensor"},
                                          {0x2300, "min. Vorlauf Kuehlen"},
                                          {0x2500, "min. Wasserdruck"},
                                          {0x2800, "Schwimmerschalter Bodenblech"},
                                          {0x2a00, "Uebertemperatur Verdichter"},
                                          {0x2b00, "Niederdruck zu niedrig"},
                                          {0x2c00, "Niederdruck zu hoch"},
                                          {0x2d00, "Niederdruck keine Zuordnung"},
                                          {0x2e00, "Hochdruck zu niedrig"},
                                          {0x2f00, "Hochdruck zu hoch"},
                                          {0x3000, "Hochdruck keine Zuordnung"},
                                          {0x3200, "Fuehler am Waermepumpen-Ruecklauf"},
                                          {0x3300, "Fuehler am Waermepumpen-Vorlauf"},
                                          {0x3400, "Fuehler am Verfluessigeraustritt"},
                                          {0x3500, "Ablufttemperaturfuehler"},
                                          {0x3600, "Integraltemperaturfuehler"},
                                          {0x3700, "Domtemperaturfuehler"},
                                          {0x3800, "Fuehler im zweiten Warmwasserspeicher"},
                                          {0x3900, "Fuehler zur Messung der Oelsumpftemperatur"},
                                          {0x3a00, "Differenzdrucksensor"},
                                          {0x3c00, "Inverterfehler"}};
#else
// WPL / TTF error codes
inline constexpr ErrorEntry kErrorMap[] = {{0x0002, "Schuetz klebt"},
                                          {0x0003, "ERR HD-SENSOR"},
                                          {0x0004, "Hochdruck"},
                                          {0x0005, "Verdampferfuehler"},
                                          {0x0006, "Relaistreiber"},
                                          {0x0007, "Relaispegel"},
                                          {0x0008, "Hexschalter"},
                                          {0x0009, "Drehzahl Luefter"},
                                          {0x000a, "Lueftertreiber"},
                                          {0x000b, "Reset Baustein"},
                                          {0x000c, "ND"},
                                          {0x000d, "ROM"},
                                          {0x000e, "QUELLEN MINTEMP"},
                                          {0x0010, "Abtauen"},
                                          {0x0012, "ERR T-HEI IWS"},
                                          {0x0017, "ERR T-FRO IWS"},
                                          {0x001a, "Niederdruck"},
                                          {0x001b, "ERR ND-DRUCK"},
                                          {0x001c, "ERR HD-DRUCK"},
                                          {0x001d, "HD-SENSOR-MAX"},
                                          {0x001e, "HEISSGAS-MAX"},
                                          {0x001f, "ERR HD-SENSOR"},
                                          {0x0020, "Einfrierschutz"},
                                          {0x0021, "KEINE LEISTUNG"}};
#endif

class Mapper {
   public:
    std::optional<std::string> getError(const std::uint16_t id) const;

    std::optional<std::uint16_t> getErrorId(const std::string& error) const;

    std::optional<std::string> getBetriebsart(const std::uint16_t id) const;

    std::optional<std::uint16_t> getBetriebsartId(const std::string& betriebsart) const;

    std::optional<std::string> getKuehlmodus(const std::uint16_t id) const;

    std::optional<std::uint16_t> getKuehlmodusId(const std::string& kuehlmodus) const;

    std::optional<std::string> getPassivkuehlung(const std::uint16_t id) const;

    std::optional<std::uint16_t> getPassivkuehlungId(const std::string& passivkuehlung) const;

    static Mapper& instance() {
        static Mapper mapper;
        return mapper;
    }

   private:
    Mapper();
    std::unordered_map<std::uint16_t, std::string> betriebsartMap;
    std::unordered_map<std::uint16_t, std::string> kuehlmodusMap;
    std::unordered_map<std::uint16_t, std::string> passivkuehlungMap;
};

#endif
