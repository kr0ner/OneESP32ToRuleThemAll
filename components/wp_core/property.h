#if !defined(PROPERTY_H)
#define PROPERTY_H

#include <cstdint>
#include <sstream>
#include <string>
#include <unordered_map>
#include "type.h"

namespace oe32trta {
namespace detail {
struct Property {
    std::string_view name;
    std::uint16_t id{0U};
    Type type{Type::et_default};

    constexpr Property(const std::string_view _name, const std::uint16_t _id, const Type _type)
        : name(_name), id(_id), type(_type) {}
    constexpr Property(const std::string_view _name, const std::uint16_t _id) : name(_name), id(_id) {}
    constexpr Property(const Property&) = default;
    constexpr Property(Property&&) = default;
    Property& operator=(const Property&) = default;
    Property& operator=(Property&&) = default;
    ~Property() = default;

    constexpr operator std::uint16_t() const { return id; }

   protected:
    Property getProperty(const std::uint16_t id);
};

class Mapper {
   public:
    Mapper() = default;
    inline Mapper(const Property& other) { map.insert({other.id, other}); }

    Property getProperty(const std::uint16_t id);

   private:
    static inline std::unordered_map<std::uint16_t, Property> map;
};

}  // namespace detail
}  // namespace oe32trta

#define PROPERTY(NAME, VALUE, ...)                                                    \
    static constexpr oe32trta::detail::Property k##NAME{#NAME, VALUE, ##__VA_ARGS__}; \
    static constexpr bool unique##VALUE{true};                                        \
    static inline oe32trta::detail::Mapper k##NAME##_MAPPING {                        \
        k##NAME                                                                       \
    }

struct Property : public oe32trta::detail::Property {
    constexpr Property(const Property& p) : oe32trta::detail::Property{p.name, p.id, p.type} {}
    constexpr Property(const oe32trta::detail::Property& p) : oe32trta::detail::Property{p.name, p.id, p.type} {}
    Property(const std::uint16_t _id) : oe32trta::detail::Property{getProperty(_id)} {}
    constexpr Property& operator=(const Property&) = default;

    // =======================================================================
    // 1. COMMON PROPERTIES (Shared across all device families)
    // =======================================================================
    PROPERTY(INDEX_NOT_FOUND, 0x0000);
    PROPERTY(FEHLERMELDUNG, 0x0001, Type::et_err_nr);
    PROPERTY(SPEICHERSOLLTEMP, 0x0003, Type::et_dec_val);
    PROPERTY(VORLAUFSOLLTEMP, 0x0004, Type::et_dec_val);
    PROPERTY(AUSSENTEMP, 0x000c, Type::et_dec_val);
    PROPERTY(SPEICHERISTTEMP, 0x000e, Type::et_dec_val);
    PROPERTY(VERSTELLTE_RAUMSOLLTEMP, 0x0012, Type::et_dec_val);
    PROPERTY(STEIGUNG_HK1, 0x010e, Type::et_cent_val);
    PROPERTY(WOCHENTAG, 0x0121, Type::et_little_endian);
    PROPERTY(TAG, 0x0122, Type::et_little_endian);
    PROPERTY(MONAT, 0x0123, Type::et_little_endian);
    PROPERTY(JAHR, 0x0124, Type::et_little_endian);
    PROPERTY(STUNDE, 0x0125, Type::et_little_endian);
    PROPERTY(MINUTE, 0x0126, Type::et_little_endian);
#if !defined(THZ_304)
    PROPERTY(SEKUNDE, 0x0127, Type::et_little_endian);
#endif
    PROPERTY(HEISSGAS_TEMP, 0x0265, Type::et_dec_val);
    PROPERTY(ANTEIL_VORLAUF_HK1, 0x059d);
    PROPERTY(FUSSPUNKT_HK1, 0x059e, Type::et_dec_val);
    PROPERTY(EL_ENERGIEAUFNAHME_WW_TAG_WH, 0x091a);
    PROPERTY(EL_ENERGIEAUFNAHME_WW_TAG_KWH, 0x091b, Type::et_double_val);
    PROPERTY(EL_ENERGIEAUFNAHME_WW_SUM_KWH, 0x091c);
    PROPERTY(EL_ENERGIEAUFNAHME_WW_SUM_MWH, 0x091d, Type::et_double_val);
    PROPERTY(EL_ENERGIEAUFNAHME_HEIZ_TAG_WH, 0x091e);
    PROPERTY(EL_ENERGIEAUFNAHME_HEIZ_TAG_KWH, 0x091f, Type::et_double_val);
    PROPERTY(EL_ENERGIEAUFNAHME_HEIZ_SUM_KWH, 0x0920);
    PROPERTY(EL_ENERGIEAUFNAHME_HEIZ_SUM_MWH, 0x0921, Type::et_double_val);
    PROPERTY(WAERMEERTRAG_WW_TAG_WH, 0x092a);
    PROPERTY(WAERMEERTRAG_WW_TAG_KWH, 0x092b, Type::et_double_val);
    PROPERTY(WAERMEERTRAG_WW_SUM_KWH, 0x092c);
    PROPERTY(WAERMEERTRAG_WW_SUM_MWH, 0x092d, Type::et_double_val);
    PROPERTY(WAERMEERTRAG_HEIZ_TAG_WH, 0x092e);
    PROPERTY(WAERMEERTRAG_HEIZ_TAG_KWH, 0x092f, Type::et_double_val);
    PROPERTY(WAERMEERTRAG_2WE_HEIZ_SUM_KWH, 0x0928);
    PROPERTY(WAERMEERTRAG_2WE_HEIZ_SUM_MWH, 0x0929, Type::et_double_val);
    PROPERTY(WAERMEERTRAG_HEIZ_SUM_KWH, 0x0930);
    PROPERTY(WAERMEERTRAG_HEIZ_SUM_MWH, 0x0931, Type::et_double_val);

// =======================================================================
// 1b. CROSS-FAMILY SHARED PROPERTIES (TTF and WPL families)
// =======================================================================
#if defined(TTF_07_C) || defined(WPL_13) || defined(WPL_17) || defined(WPL_23) || defined(WPE_I) || \
    defined(WPL_A_5) || defined(WPL_A_7) || defined(WPL_25)
    PROPERTY(PUFFERISTTEMP, 0x0078, Type::et_dec_val);
    PROPERTY(PUFFERSOLLTEMP, 0x01d5, Type::et_dec_val);
    PROPERTY(ANLAGENFROST, 0x0a00, Type::et_dec_val);
    PROPERTY(WW_ECO_TEMP, 0x0a06, Type::et_dec_val);
    PROPERTY(MAXVORLAUFTEMP, 0x01e8, Type::et_dec_val);
#endif

#if defined(TTF_07_C) || defined(WPL_23)
    PROPERTY(VERDICHTER_STARTS_K, 0x071c);
    PROPERTY(VERDICHTER_STARTS, 0x071d);
#endif

#if defined(THZ_504) || defined(THZ_5_5_ECO) || defined(WPL_A_5) || defined(WPL_A_7)
    PROPERTY(PUMPENZYKLEN_AUSSENTEMP_MIN, 0x05bb);
#endif

#if defined(THZ_5_5_ECO) || defined(WPL_17) || defined(WPL_A_5) || defined(WPL_A_7)
    PROPERTY(OEFFNUNGSGRAD_EXV, 0x07ca, Type::et_dec_val);
    PROPERTY(SOLL_UEBERHITZUNG, 0x07f3, Type::et_dec_val);
    PROPERTY(IST_UEBERHITZUNG_V, 0x07f4, Type::et_dec_val);
#endif

// =======================================================================
// 2. THZ & TTF SHARED PROPERTIES
// =======================================================================
#if defined(THZ_504) || defined(THZ_404) || defined(THZ_5_5_ECO) || defined(THZ_304) || defined(TTF_07_C)
    PROPERTY(RAUMISTTEMP, 0x0011, Type::et_dec_val);
    PROPERTY(VERDAMPFERTEMP, 0x0014, Type::et_dec_val);
    PROPERTY(RUECKLAUFISTTEMP, 0x0016, Type::et_dec_val);
    PROPERTY(RAUMFEUCHTE, 0x0075, Type::et_dec_val);
    PROPERTY(RAUMEINFLUSS, 0x010f, Type::et_little_endian);
    PROPERTY(PROGRAMMSCHALTER, 0x0112, Type::et_betriebsart);
#endif

// =======================================================================
// 3. THZ PROPERTIES (All THZ variants including THZ_304)
// =======================================================================
#if defined(THZ_504) || defined(THZ_404) || defined(THZ_5_5_ECO) || defined(THZ_304)
    PROPERTY(RAUMSOLLTEMP_TAG, 0x0005, Type::et_dec_val);
    PROPERTY(RAUMSOLLTEMP_NACHT, 0x0008, Type::et_dec_val);
    PROPERTY(SAMMLERISTTEMP, 0x000d, Type::et_dec_val);
    PROPERTY(VORLAUFISTTEMP, 0x000f, Type::et_dec_val);
    PROPERTY(SPEICHERSOLLTEMP_TAG, 0x0013, Type::et_dec_val);
    PROPERTY(SOLLWERT_MAX_HK1, 0x0028, Type::et_dec_val);
    PROPERTY(SOMMERBETRIEB_TEMP, 0x0116, Type::et_dec_val);
    PROPERTY(SOLLWERT_MIN_HK1, 0x012b, Type::et_dec_val);
    PROPERTY(HYSTERESE_WW, 0x0140, Type::et_dec_val);
    PROPERTY(BETRIEBS_STATUS, 0x0176);
    PROPERTY(FIRMWARE_VERSION, 0x019a, et_cent_val);
    PROPERTY(VOLUMENSTROM, 0x01da, Type::et_dec_val);
    PROPERTY(PUMPENDREHZAHL_HEIZEN, 0x02cb, Type::et_dec_val);
    PROPERTY(PUMPENDREHZAHL_WW, 0x02cc, Type::et_dec_val);
    PROPERTY(RESET_FILTER, 0x033b, Type::et_bool);
    PROPERTY(LAUFZEIT_FILTER_TAGE, 0x0341);
    PROPERTY(WAERMEERTRAG_RUECKGE_TAG_WH, 0x03ae);
    PROPERTY(WAERMEERTRAG_RUECKGE_TAG_KWH, 0x03af);
    PROPERTY(WAERMEERTRAG_RUECKGE_SUM_KWH, 0x03b0);
    PROPERTY(WAERMEERTRAG_RUECKGE_SUM_MWH, 0x03b1);
    PROPERTY(LUEFT_STUFE_TAG, 0x056c);
    PROPERTY(LUEFT_STUFE_NACHT, 0x056d);
    PROPERTY(LUEFT_STUFE_BEREITSCHAFT, 0x056f);
    PROPERTY(LUEFT_STUFE_PARTY, 0x0570);
    PROPERTY(LUEFT_STUFE_AUSSERPLAN, 0x05dd);
    PROPERTY(LUEFT_ZEIT_AUSSERPLAN_STUFE1, 0x0572);
    PROPERTY(LUEFT_ZEIT_AUSSERPLAN_STUFE2, 0x0573);
    PROPERTY(LUEFT_ZEIT_AUSSERPLAN_STUFE3, 0x0574);
    PROPERTY(PASSIVKUEHLUNG, 0x0575, Type::et_passivkuehlung);
    PROPERTY(LUEFT_ZULUFT_STUFE1, 0x0576);
    PROPERTY(LUEFT_ZULUFT_STUFE2, 0x0577);
    PROPERTY(LUEFT_ZULUFT_STUFE3, 0x0578);
    PROPERTY(LUEFT_ABLUFT_STUFE1, 0x0579);
    PROPERTY(LUEFT_ABLUFT_STUFE2, 0x057a);
    PROPERTY(LUEFT_ABLUFT_STUFE3, 0x057b);
    PROPERTY(SPEICHERSOLLTEMP_HAND, 0x0580, Type::et_dec_val);
    PROPERTY(ANTILEGIONELLEN, 0x0586);
    PROPERTY(WW_TEMP_LEGIONELLEN, 0x0587, Type::et_dec_val);
    PROPERTY(ZEITSPERRE_NE, 0x0588);
    PROPERTY(TEMP_FREIGABE_NE, 0x0589, Type::et_dec_val);
    PROPERTY(NE_STUFE_WW, 0x058a);
    PROPERTY(WARMWASSER_ECO, 0x058d, Type::et_bool);
    PROPERTY(ZULUFT_SOLL, 0x0596);
    PROPERTY(ZULUFT_IST, 0x0597);
    PROPERTY(ABLUFT_SOLL, 0x0598);
    PROPERTY(ABLUFT_IST, 0x0599);
    PROPERTY(FORTLUFT_SOLL, 0x059a);
    PROPERTY(FORTLUFT_IST, 0x059b);
    PROPERTY(VERFLUESSIGER_TEMP, 0x059c, Type::et_dec_val);
    PROPERTY(SOMMERBETRIEB_HYSTERESE, 0x05a2, Type::et_dec_val);
    PROPERTY(LAUFZEIT_VERDICHTER_HEIZEN, 0x05a4);
    PROPERTY(LAUFZEIT_VERDICHTER_WW, 0x05a6);
    PROPERTY(LAUFZEIT_NHZ_WW, 0x05a7);
    PROPERTY(LAUFZEIT_NHZ_HEIZEN, 0x05a8);
    PROPERTY(SPEICHERSOLLTEMP_NACHT, 0x05bf, Type::et_dec_val);
    PROPERTY(LUEFT_STUFE_HAND, 0x0612);
    PROPERTY(DRUCK_HEIZKREIS, 0x064a, Type::et_dec_val);
    PROPERTY(DRUCK_HOCHDRUCK, 0x07a6, Type::et_cent_val);
    PROPERTY(DRUCK_NIEDERDRUCK, 0x07a7, Type::et_cent_val);
    PROPERTY(WAERMEERTRAG_2WE_WW_SUM_KWH, 0x0924);
    PROPERTY(WAERMEERTRAG_2WE_WW_SUM_MWH, 0x0925, Type::et_double_val);
    PROPERTY(HEIZ_KUEHL_LEISTUNG, 0xc0ee, Type::et_cent_val);
    PROPERTY(ABLUFTFEUCHTE, 0xc0ef);
    PROPERTY(VERDICHTER_STARTS, 0xc0f4);
    PROPERTY(VERDICHTER_STARTS_K, 0xc0f5);
    PROPERTY(BETRIEBS_STATUS_2, 0xc356);
#endif

// =======================================================================
// 4. THZ RESTRICTED PROPERTIES (Not supported on THZ_304)
// =======================================================================
#if defined(THZ_504) || defined(THZ_404) || defined(THZ_5_5_ECO)
    PROPERTY(TAUPUNKT_HK1, 0x0264, Type::et_dec_val);
    PROPERTY(KUEHLMODE, 0x0287, Type::et_bool);
    PROPERTY(KUEHL_RAUMSOLL_TAG, 0x0569, Type::et_dec_val);
    PROPERTY(KUEHL_RAUMSOLL_ABWESEND, 0x056a, Type::et_dec_val);
    PROPERTY(KUEHL_RAUMSOLL_NACHT, 0x056b, Type::et_dec_val);
    PROPERTY(KUEHLSYSTEM, 0x0613);
    PROPERTY(WW_LEISTUNG_SOMMER, 0x0690);
    PROPERTY(WW_LEISTUNG_WINTER, 0x0691);
    PROPERTY(LEISTUNG_AUSLEGUNG_KUEHLEN, 0x0692);
    PROPERTY(OLSUMPFTEMPERATUR, 0x0693, Type::et_dec_val);
    PROPERTY(ABLUFTTEMP, 0x0694, Type::et_dec_val);
    PROPERTY(HEIZLEISTUNG_RELATIV, 0x069a, Type::et_double_val);
    PROPERTY(VERDICHTERDREHZAHL, 0x069e);
    PROPERTY(MOTORSTROM, 0x069f);
    PROPERTY(MOTORLEISTUNG, 0x06a0, Type::et_cent_val);
    PROPERTY(MOTORSPANNUNG, 0x06a1);
    PROPERTY(INVERTERTEMPERATUR, 0x06a2, Type::et_dec_val);
    PROPERTY(WAERMEERTRAG_2WE_WW_TAG_WH, 0x0922);
    PROPERTY(WAERMEERTRAG_2WE_WW_TAG_KWH, 0x0923, Type::et_double_val);
    PROPERTY(WAERMEERTRAG_2WE_HEIZ_TAG_WH, 0x0926);
    PROPERTY(WAERMEERTRAG_2WE_HEIZ_TAG_KWH, 0x0927, Type::et_double_val);
    PROPERTY(LEISTUNG_AUSLEGUNG_HEIZUNG, 0xc0f1);
    PROPERTY(ABLUFT_TAUPUNKT, 0xc0f6, Type::et_dec_val);
    PROPERTY(LAUFZEIT_FILTER, 0xc111);
    PROPERTY(DIFFERENZDRUCK, 0xc11e);
#endif

// =======================================================================
// 5. THZ VARIANT SPECIFICS
// =======================================================================
#if defined(THZ_504)
    PROPERTY(LAUFZEIT_VERDICHTER_KUEHLEN, 0x05a5);
#endif

#if defined(THZ_504) || defined(THZ_5_5_ECO)
    PROPERTY(PUMPENZYKLEN_AUSSENTEMP_MAX, 0x05bc);
#endif

#if defined(THZ_5_5_ECO)
    PROPERTY(MAX_VORLAUFTEMP_HZ, 0x0027, Type::et_dec_val);
    PROPERTY(DAEMPFUNG_AUSSENTEMP, 0x010c, Type::et_little_endian);
    PROPERTY(HEIZKREISSOLL_HAND, 0x0129, Type::et_dec_val);
    PROPERTY(RAUMSOLLTEMP_BEREITSCHAFT, 0x013d, Type::et_dec_val);
    PROPERTY(MAX_DAUER_WW_ERZEUGUNG, 0x0180);
    PROPERTY(BIVALENZTEMPERATUR_HZG, 0x01ac, Type::et_dec_val);
    PROPERTY(WW_PUFFERBETRIEB, 0x058b);
    PROPERTY(MAX_VORLAUFTEMP_WW, 0x058c, Type::et_dec_val);
    PROPERTY(EL_NACHERW_ANZ_STUFEN, 0x059f);
    PROPERTY(EL_NACHERW_VERZ_ZEIT, 0x05a0);
    PROPERTY(KORREKTUR_AUSSENTEMP, 0x05a3, Type::et_dec_val);
    PROPERTY(ANTILEGIONELLEN_ZEIT, 0x0666);
    PROPERTY(TEMP_AUSLEGUNG_HEIZEN, 0xc0d6, Type::et_dec_val);
    PROPERTY(PROPORTIONALANTEIL_INV, 0xc0df, Type::et_dec_val);
    PROPERTY(INTEGRALANTEIL_INV, 0xc0e0);
#endif

#if defined(THZ_404) || defined(THZ_304)
    PROPERTY(PUMPENZYKLEN_MIN_TAG, 0x05b8);
    PROPERTY(PUMPENZYKLEN_MAX_TAG, 0x05b7);
    PROPERTY(PUMPENZYKLEN_AUSSENTEMP_MAX, 0x05b9, Type::et_dec_val);
    PROPERTY(PUMPENZYKLEN_AUSSENTEMP_MIN, 0x05ba, Type::et_dec_val);
    PROPERTY(AKTIVE_HEIZSTUFEN, 0x05bb);
#endif

// =======================================================================
// 6. TTF VARIANTS
// =======================================================================
#if defined(TTF_07_C)
    PROPERTY(WW_KOMF_TEMP, 0x0013, Type::et_dec_val);
    PROPERTY(WW_HYSTERESE, 0x0022, Type::et_dec_val);
    PROPERTY(QUELLE_IST, 0x01d4, Type::et_dec_val);
    PROPERTY(HKSOLLTEMP, 0x01d7, Type::et_dec_val);
    PROPERTY(HDSENSORMAX, 0x01a2, Type::et_dec_val);
    PROPERTY(QUELLENTEMP_MIN, 0x01b0, Type::et_dec_val);
    PROPERTY(DRUCK_HOCHDRUCK, 0x0268, Type::et_cent_val);
    PROPERTY(HKISTTEMP, 0x02ca, Type::et_dec_val);
    PROPERTY(VOLUMENSTROM, 0x0673, Type::et_cent_val);
    PROPERTY(DRUCK_HEIZKREIS, 0x0674, Type::et_cent_val);
    PROPERTY(QUELLENDRUCK, 0x0675, Type::et_cent_val);
    PROPERTY(VORLAUFISTTEMP, 0x06a1, Type::et_dec_val);
    PROPERTY(KUEHLEN_EINGESCHALTET, 0x06Aa, Type::et_little_bool);
    PROPERTY(LEISTUNG_HEIZKREISPUMPE, 0x070a, Type::et_byte);
    PROPERTY(LEISTUNG_WARMWASSERPUMPE, 0x070b, Type::et_byte);
    PROPERTY(LEISTUNG_SOLEPUMPE, 0x070c, Type::et_byte);
    PROPERTY(EINPHASIGER_BETRIEB, 0x070e, Type::et_bool);
    PROPERTY(DRUCK_NIEDERDRUCK, 0x07a5, Type::et_cent_val);
    PROPERTY(BETRIEBS_STATUS, 0x0a20, Type::et_default);
    PROPERTY(QUELLENMEDIUM, 0xfdae, Type::et_byte);
    PROPERTY(REGLERDYNAMIK, 0xfdb0, Type::et_little_endian);
    PROPERTY(VERDICHTER_STILLSTAND, 0xfdb1, Type::et_little_endian);
#endif

// =======================================================================
// 7. WPL VARIANTS
// =======================================================================
#if defined(WPL_13) || defined(WPL_17) || defined(WPL_23) || defined(WPE_I) || defined(WPL_A_5) || defined(WPL_A_7) || \
    defined(WPL_25)
    PROPERTY(RUECKLAUFTEMP, 0x0016, Type::et_dec_val);
    PROPERTY(MAXRUECKLAUFTEMP, 0x0028, Type::et_dec_val);
    PROPERTY(BIVALENZTEMPERATUR_HZG, 0x01ac, Type::et_dec_val);
    PROPERTY(VORLAUFTEMP, 0x01d6, Type::et_dec_val);
    PROPERTY(EL_NACHERW_ANZ_STUFEN, 0x059f);
    PROPERTY(EL_NACHERW_VERZ_ZEIT, 0x05a0);
    PROPERTY(SPANNUNG_INVERTER, 0x06b1, Type::et_dec_val);
    PROPERTY(STROM_INVERTER, 0x06b2, Type::et_dec_val);
    PROPERTY(STROM_MOTOR, 0x06b4, Type::et_dec_val);
    PROPERTY(VERDICHTER_EINTRITTSTEMP, 0x06d9, Type::et_dec_val);
    PROPERTY(ISTDREHZAHL_VERDICHTER, 0x06eb);
    PROPERTY(SOLLDREHZAHL_VERDICHTER, 0x06ec);
    PROPERTY(DRUCK_HOCHDRUCK, 0x07a6, Type::et_dec_val);
    PROPERTY(DRUCK_NIEDERDRUCK, 0x07a7, Type::et_dec_val);
    PROPERTY(VERDAMPFERTEMP, 0x07a9, Type::et_dec_val);
    PROPERTY(VERFLUESSIGER_TEMP, 0x0a37, Type::et_dec_val);
    PROPERTY(OELSUMPFTEMP, 0x0a39, Type::et_dec_val);
    PROPERTY(UNTERK_COND, 0x0aff, Type::et_dec_val);
    PROPERTY(RAUMEINFLUSS, 0x4ea4);
    PROPERTY(MINTEMP, 0x4ea7, Type::et_dec_val);
    PROPERTY(MAXTEMP, 0x4ea8, Type::et_dec_val);
    PROPERTY(MISCHERDYNAMIK, 0x4ea9);
    PROPERTY(SOLLTEMPERATUR, 0x4eb0, Type::et_dec_val);
    PROPERTY(ISTTEMPERATUR, 0x4eb4, Type::et_dec_val);
    PROPERTY(KOMFORTTEMPERATUR, 0x4eb8, Type::et_dec_val);
    PROPERTY(ECOTEMPERATUR, 0x4eb9, Type::et_dec_val);
    PROPERTY(RAUMISTTEMP, 0x4ec7, Type::et_dec_val);
    PROPERTY(RAUMFEUCHTE, 0x4ec8, Type::et_dec_val);
#if !defined(WPL_A_5) && !defined(WPL_A_7)
    PROPERTY(BETRIEBS_STATUS, 0x4ecd);
#endif
    PROPERTY(RAUMSOLLTEMP, 0x4ece, Type::et_dec_val);
    PROPERTY(TAUPUNKTTEMP, 0x4ee0, Type::et_dec_val);
    PROPERTY(HYSTERESE_VORLAUFTEMP_KUEHLEN, 0x4f00, Type::et_dec_val);
    PROPERTY(RAUMSOLLTEMP_KUEHLEN, 0x4f04, Type::et_dec_val);
    PROPERTY(ISTTEMPERATUR_KK_2, 0x4f09, Type::et_dec_val);
    PROPERTY(SOLLTEMPERATUR_KK_2, 0x4f0a, Type::et_dec_val);
    PROPERTY(PROGRAMMSCHALTER, 0x4f1b, Type::et_betriebsart);
    PROPERTY(STEIGUNG_HEIZKURVE, 0x4f2b, Type::et_dec_val);
    PROPERTY(VORLAUFISTTEMP_NHZ, 0x4f40, Type::et_dec_val);
    PROPERTY(VORLAUFISTTEMP_WP, 0x4f41, Type::et_dec_val);
    PROPERTY(RUECKLAUFISTTEMP_WP, 0x4f43, Type::et_dec_val);
    PROPERTY(KUEHLEN_ISTTEMP, 0x4f44, Type::et_dec_val);
    PROPERTY(KUEHLEN_SOLLTEMP, 0x4f45, Type::et_dec_val);
    PROPERTY(HEIZUNGSDRUCK, 0x4f46, Type::et_cent_val);
    PROPERTY(VOLUMENSTROM, 0x4f47, Type::et_cent_val);
    PROPERTY(LAUFZEIT_PASSIVKUEHLUNG, 0x4f9a, Type::et_dec_val);
    PROPERTY(ADAPTION_UEBERHITZUNG, 0x4f9e, Type::et_dec_val);
    PROPERTY(SOLL_UEBERHITZUNG_SAUGGAS_VERDICHTER, 0x4fa1, Type::et_dec_val);
    PROPERTY(IST_UEBERHITZUNG_SAUGGAS_VERDICHTER, 0x4fa2, Type::et_dec_val);
    PROPERTY(RUECKLAUFTEMP_QUELLE, 0x4fa6, Type::et_dec_val);
    PROPERTY(VORLAUFTEMP_QUELLE, 0x4fa7, Type::et_dec_val);
    PROPERTY(QUELLENDRUCK, 0x4fa8, Type::et_dec_val);
    PROPERTY(LEISTUNG_QUELLENPUMPE, 0x4fa9, Type::et_dec_val);
    PROPERTY(VERDICHTERDREHZAHLGRENZE, 0x4fac, Type::et_dec_val);
    PROPERTY(STEIGUNG_KUEHLKURVE, 0x4fb9, Type::et_dec_val);
    PROPERTY(STARTTEMPERATUR, 0x4fbe, Type::et_dec_val);
    PROPERTY(HEIZEN_EFFIZIENZ_TAG, 0x501d, Type::et_cent_val);
    PROPERTY(HEIZEN_EFFIZIENZ_JAHR, 0x501e, Type::et_cent_val);
    PROPERTY(LEISTUNG_KUEHLEN, 0x7a40, Type::et_dec_val);
    PROPERTY(UMGEBUNGSTEMPERATUR_INVERTER, 0xc1e6, Type::et_dec_val);
    PROPERTY(TEMPERATUR_INV_VERDICHTER, 0xc1e7, Type::et_dec_val);
    PROPERTY(VORLAUFISTTEMP, 0xfdf3, Type::et_dec_val);
    PROPERTY(RUECKLAUFISTTEMP, 0xfdf4, Type::et_dec_val);
    PROPERTY(FROSTSCHUTZ, 0xfe07, Type::et_dec_val);
#endif

#if defined(WPL_13) || defined(WPL_17) || defined(WPE_I) || defined(WPL_A_5) || defined(WPL_A_7) || defined(WPL_25)
    PROPERTY(VERDICHTER_STARTS_K, 0x4ef0);
    PROPERTY(VERDICHTER_STARTS, 0x4ef1);
    PROPERTY(ZEITINTERVALL, 0x4f4d, Type::et_dec_val);
#endif

#if defined(WPE_I) || defined(WPL_17) || defined(WPL_A_5) || defined(WPL_A_7) || defined(WPL_25)
    PROPERTY(WP_WASSERVOLUMENSTROM, 0x02e2, Type::et_dec_val);
    PROPERTY(REGELABWEICHUNG, 0x033d, Type::et_dec_val);
    PROPERTY(LAUFZEIT_VD_HEIZEN, 0x4efb);
#endif

#if defined(WPE_I) || defined(WPL_17) || defined(WPL_23) || defined(WPL_A_5) || defined(WPL_A_7) || defined(WPL_25)
    PROPERTY(LAUFZEIT_NHZ1, 0x0259);
    PROPERTY(LAUFZEIT_NHZ2, 0x025a);
    PROPERTY(LAUFZEIT_NHZ1_2, 0x0805);
#endif

#if defined(WPL_17) || defined(WPL_23) || defined(WPL_A_5) || defined(WPL_A_7) || defined(WPL_25)
    PROPERTY(STARTS_ABTAUEN, 0x0806);
    PROPERTY(ZEIT_ABTAUEN, 0x0807);
#endif

#if defined(WPL_13)
    PROPERTY(WAERMEPUMPEN_STATUS, 0x02e2);
#endif

#if defined(WPE_I) || defined(WPL_A_7)
    PROPERTY(WAERMEPUMPEN_STATUS, 0x4eda);
#endif

#if defined(WPL_A_5) || defined(WPL_A_7)
    PROPERTY(KOMFORTTEMPERATUR_WW, 0x0013, Type::et_dec_val);
    PROPERTY(EVU_SPERRE_AKTIV, 0x0074);
    PROPERTY(BETRIEBS_STATUS, 0x4eef);
    PROPERTY(VORLAUFSOLLTEMPERATUR_KUEHLEN, 0x4f03, Type::et_dec_val);
    PROPERTY(RESTSTILLSTANDSZEIT, 0x4f4e);
    PROPERTY(PUMPENLEISTUNG_STANDBY, 0x4f8a);
    PROPERTY(PUMPENLEISTUNG_HEIZEN, 0x4f8c);
    PROPERTY(PUMPENLEISTUNG_WW, 0x4f8f);
    PROPERTY(PUMPENLEISTUNG_KUEHLEN, 0x4f92);
    PROPERTY(EVU_SPERRE, 0xabe1);
    PROPERTY(MOTORSPANNUNG, 0x06a1);
    PROPERTY(EL_ENERGIEAUFNAHME_WW_NHZ_SUM_KWH, 0x0924);
    PROPERTY(EL_ENERGIEAUFNAHME_WW_NHZ_SUM_MWH, 0x0925, Type::et_double_val);
#endif

#if defined(WPL_17) || defined(WPL_A_5) || defined(WPL_A_7)
    PROPERTY(MAXIMALE_VORLAUFTEMP_WW, 0x0181, Type::et_dec_val);
    PROPERTY(BIVALENZTEMPERATUR_WW, 0x01ad, Type::et_dec_val);
    PROPERTY(EINSATZGRENZE_HZG, 0x01ae, Type::et_dec_val);
    PROPERTY(EINSATZGRENZE_WW, 0x01af, Type::et_dec_val);
    PROPERTY(AUSSENTEMPERATUR_EINST, 0x01bf, Type::et_dec_val);
    PROPERTY(FESTWERTBETRIEB, 0x01c0, Type::et_dec_val);
    PROPERTY(WW_LERNFUNKTION, 0x027e);
    PROPERTY(GRENZE_KUEHLEN, 0x03dc, Type::et_dec_val);
    PROPERTY(VORLAUFANTEIL_HEIZKREIS, 0x049d);
    PROPERTY(SENSORABGLEICH_VORLAUF_WP, 0x0658, Type::et_dec_val);
    PROPERTY(SENSORABGLEICH_VORLAUF_NHZ, 0x0659, Type::et_dec_val);
    PROPERTY(SENSORABGLEICH_RUECKLAUF_WP, 0x065a, Type::et_dec_val);
    PROPERTY(AUSLEGUNGSTEMPERATUR, 0x0665, Type::et_dec_val);
    PROPERTY(WAERMEBEDARF, 0x0666, Type::et_dec_val);
    PROPERTY(WW_LEISTUNG_SOMMER, 0x066f);
    PROPERTY(WW_LEISTUNG_WINTER, 0x0670);
    PROPERTY(STANDBY_PUMPENLEISTUNG, 0x067d);
    PROPERTY(SOLLSPREIZUNG, 0x067e, Type::et_dec_val);
    PROPERTY(MAXIMALE_PUMPENLEISTUNG, 0x067f);
    PROPERTY(KONDENSATBEGLEITHEIZUNG_AUSSENTEMPERATUR, 0x0700, Type::et_dec_val);
    PROPERTY(LEISTUNG_WARMWASSERPUMPE, 0x0705);
    PROPERTY(KOMBISPEICHER, 0x070d);
    PROPERTY(EINGANG_X1_13, 0x0713);
    PROPERTY(EINGANG_X1_14, 0x0714);
    PROPERTY(HEIZEN_TEMPERATURVORGABE_1V, 0x0715, Type::et_dec_val);
    PROPERTY(HEIZEN_TEMPERATURVORGABE_10V, 0x0716, Type::et_dec_val);
    PROPERTY(KUEHLEN_TEMPERATURVORGABE_1V, 0x0717, Type::et_dec_val);
    PROPERTY(KUEHLEN_TEMPERATURVORGABE_10V, 0x0718, Type::et_dec_val);
    PROPERTY(FUNKTION_X1_16, 0x0719);
    PROPERTY(PUMPE_X1_16, 0x071a);
    PROPERTY(LEISTUNG_PWM_X1_16, 0x071b);
    PROPERTY(LEISTUNG_VOLT_X1_16, 0x071c, Type::et_dec_val);
    PROPERTY(FUNKTION_X1_17, 0x071d);
    PROPERTY(PUMPE_X1_17, 0x071e);
    PROPERTY(LEISTUNG_PWM_X1_17, 0x071f);
    PROPERTY(LEISTUNG_VOLT_X1_17, 0x0720, Type::et_dec_val);
    PROPERTY(FEHLERAUSGANG, 0x0730);
    PROPERTY(VORSTEUER_OEFFNUNGSGRAD_EXV, 0x07f6, Type::et_dec_val);
    PROPERTY(P_FAKTOR, 0x07f7, Type::et_cent_val);
    PROPERTY(I_FAKTOR, 0x07f8, Type::et_cent_val);
    PROPERTY(D_FAKTOR, 0x07f9, Type::et_cent_val);
    PROPERTY(LUEFTERLEISTUNG_REL, 0x0833);
    PROPERTY(MINIMALE_LAUFZEIT, 0x0914, Type::et_dec_val);
    PROPERTY(FROSTSCHUTZTEMPERATUR, 0x0a36, Type::et_dec_val);
    PROPERTY(REGLERDYNAMIK_HEIZEN, 0x4e8a);
    PROPERTY(SILENT_LEISTUNG, 0x4e9f);
    PROPERTY(SILENT_LUEFTER, 0x4ea0);
    PROPERTY(WAERMEPUMPE_AUS, 0x4ea1);
    PROPERTY(PUFFERTRIEB, 0x4eaf);
    PROPERTY(WW_ANFORDERUNG, 0x4eb2);
    PROPERTY(KONSTANTE_LEISTUNG, 0x4eba, Type::et_dec_val);
    PROPERTY(REDUZIERUNG_LEISTUNG, 0x4ebf);
    PROPERTY(FET_ECO, 0x4ec4);
    PROPERTY(VERDICHTER_SOFORTSTART, 0x4ef4);
    PROPERTY(INBETRIEBNAHME_NOTBETRIEB, 0x4ef5);
    PROPERTY(WW_SOLLTEMPERATUR, 0x4ef9, Type::et_dec_val);
    PROPERTY(EINGESCHALTETE_STUFEN, 0x4efa);
    PROPERTY(LAUFZEIT_VD_KUEHLEN, 0x4efc);
    PROPERTY(LAUFZEIT_VD_WW, 0x4efd);
    PROPERTY(KUEHLART, 0x4f05);
    PROPERTY(LAUFZEIT_VD_ABTAUEN, 0x4f06);
    PROPERTY(KUEHLEN, 0x4f07);
    PROPERTY(KUEHLKREIS, 0x4f08);
    PROPERTY(MELDUNGSLISTE, 0x4f0c);
    PROPERTY(SOMMERBETRIEB, 0x4f1e);
    PROPERTY(GEBAEUDEDAEMPFUNG, 0x4f1f);
    PROPERTY(PUMPENZYKLEN, 0x4f21);
    PROPERTY(WARMWASSERBETRIEB, 0x4f24);
    PROPERTY(WARMWASSERHYSTERESE, 0x4f25, Type::et_dec_val);
    PROPERTY(ANTILEGIONELLENBEHANDLUNG, 0x4f28);
    PROPERTY(ABTAUEN_EINLEITEN, 0x4f2d);
    PROPERTY(STILLSTANDSZEIT, 0x4f2e);
    PROPERTY(MINIMALE_ABTAUZEIT, 0x4f2f);
    PROPERTY(MAXIMALER_STROM, 0x4f3f, Type::et_dec_val);
    PROPERTY(AUSSENTEMPERATUR_WP, 0x4f4f, Type::et_dec_val);
    PROPERTY(EVU_SPERRE_CONFIG, 0x4f84);
    PROPERTY(ENTLEERUNG_HYD_2, 0xabe7);
    PROPERTY(ENTLEERUNG_HYD_1, 0xb3bd);
    PROPERTY(RELAIS_NHZ1, 0xb3be);
    PROPERTY(RELAIS_NHZ2, 0xb3bf);
    PROPERTY(RELAIS_NHZ3, 0xb3c0);
    PROPERTY(RELAIS_X_2_3, 0xbb81);
    PROPERTY(RELAIS_X_2_4, 0xbb82);
    PROPERTY(RELAIS_X_2_5, 0xbb83);
    PROPERTY(RELAIS_X_2_6, 0xbb84);
    PROPERTY(RELAIS_X_2_7, 0xbb85);
    PROPERTY(RELAIS_X_2_8, 0xbb86);
    PROPERTY(RELAIS_X_2_9, 0xbb87);
    PROPERTY(RELAIS_X_2_10, 0xbb88);
    PROPERTY(RELAIS_X_2_11, 0xbb89);
    PROPERTY(RELAIS_X_2_12, 0xbb8a);
    PROPERTY(RELAIS_X_2_13, 0xbb8b);
    PROPERTY(RELAIS_X_2_14_1, 0xbb8c);
    PROPERTY(RELAIS_X_2_14_2, 0xbb8d);
    PROPERTY(RELAIS_X_2_15_1, 0xbb8e);
    PROPERTY(RELAIS_X_2_15_2, 0xbb8f);
    PROPERTY(SCHRITTMOTOR_PHASE_1, 0xbb91);
    PROPERTY(SCHRITTMOTOR_PHASE_2, 0xbb93);
    PROPERTY(SCHRITTMOTOR_PHASE_3, 0xbb95);
    PROPERTY(SCHRITTMOTOR_PHASE_4, 0xbb97);
    PROPERTY(KUEHLEN_LEISTUNG, 0xc212, Type::et_dec_val);
    PROPERTY(SOLLDREHZAHL_LUEFTER, 0xc281);
    PROPERTY(ISTDREHZAHL_LUEFTER, 0xc283);
    PROPERTY(TEMPERATUR_INV_LUEFTER, 0xc2c2, Type::et_dec_val);
    PROPERTY(OEFFNUNGSGRAD_BYPASSVENT, 0xc2c3, Type::et_dec_val);
#endif

#if defined(WPL_23) || defined(WPL_25)
    PROPERTY(ZWISCHENEINSPRITZUNGSTEMP, 0x05d7, Type::et_dec_val);
#endif

// NOTE: WP_WASSERVOLUMENSTROM and LAUFZEIT_VD_HEIZEN are already defined in the
// shared block above (WPE_I || WPL_17 || WPL_A_5 || WPL_A_7 || WPL_25).
#if defined(WPL_25)
    PROPERTY(LUEFTERLEISTUNG_REL, 0x0833);
    PROPERTY(LAUFZEIT_VD_KUEHLEN, 0x4efc);
    PROPERTY(LAUFZEIT_VD_WW, 0x4efd);
    PROPERTY(KUEHLART, 0x4f05);
    PROPERTY(LAUFZEIT_VD_ABTAUEN, 0x4f06);
    PROPERTY(DRUCK_MITTELDRUCK, 0x0832, Type::et_cent_val);
    PROPERTY(FROSTSCHUTZTEMPERATUR, 0x0a36, Type::et_dec_val);
    PROPERTY(FORTLUFTTEMP, 0x0a38, Type::et_dec_val);
    PROPERTY(AUSSENTEMPERATUR_WP, 0x4f4f, Type::et_dec_val);
#endif

#if defined(WPL_23)
    PROPERTY(ZEITINTERVALL, 0x0691, Type::et_dec_val);
    PROPERTY(REKUPERATORTEMPERATUR, 0x07a3, Type::et_dec_val);
    PROPERTY(LAUFZEIT_VD_HEIZEN, 0x07fc);
    PROPERTY(LAUFZEIT_VD_WW, 0x0802);
    PROPERTY(LAUFZEIT_VD_ABTAUEN, 0x0808);
#endif

// =======================================================================
// 8. FET PANEL (independent entity, works across many heat pump variants)
// =======================================================================
#if defined(FET)
    PROPERTY(HEARTBEAT, 0x4eb3);
    PROPERTY(FET_SOFTWARE, 0x0199);
    PROPERTY(FET_SOFTWARESTAND, 0x019a);
    PROPERTY(FET_REVISIONSNUMMER, 0x4e68);
    PROPERTY(FET_INIT, 0x4ec0);
    PROPERTY(FET_BOARDCAST, 0x0100);
#endif

// =======================================================================
// 9. SOLAR THERMAL (only available on "Sol" firmware variants)
// =======================================================================
#if defined(SOLAR)
    PROPERTY(WM_SOLAR_HZ_TAG_WH, 0x0640);
    PROPERTY(WM_SOLAR_HZ_TAG_KWH, 0x0641, Type::et_double_val);
    PROPERTY(WM_SOLAR_HZ_SUM_KWH, 0x0642);
    PROPERTY(WM_SOLAR_HZ_SUM_MWH, 0x0643, Type::et_double_val);
    PROPERTY(WM_SOLAR_WW_TAG_WH, 0x0644);
    PROPERTY(WM_SOLAR_WW_TAG_KWH, 0x0645, Type::et_double_val);
    PROPERTY(WM_SOLAR_WW_SUM_KWH, 0x0646);
    PROPERTY(WM_SOLAR_WW_SUM_MWH, 0x0647, Type::et_double_val);
    PROPERTY(WM_KUEHLEN_SUM_KWH, 0x0648);
    PROPERTY(WM_KUEHLEN_SUM_MWH, 0x0649, Type::et_double_val);
#endif

// =======================================================================
// 10. WPL 33 (own register set, only defined with -DWPL_33)
// =======================================================================
#if defined(WPL_33)
    PROPERTY(EINSTELL_SPEICHERSOLLTEMP, 0x0013, Type::et_dec_val);
    PROPERTY(KESSELSOLLTEMP, 0x0002, Type::et_dec_val);
    PROPERTY(RAUMSOLLTEMP_TAG, 0x0005, Type::et_dec_val);
    PROPERTY(RAUMSOLLTEMP_NACHT, 0x0008, Type::et_dec_val);
    PROPERTY(VORLAUFISTTEMP, 0x000f, Type::et_dec_val);
    PROPERTY(VERDAMPFERTEMP, 0x0014, Type::et_dec_val);
    PROPERTY(RUECKLAUFISTTEMP, 0x0016, Type::et_dec_val);
    PROPERTY(PROGRAMMSCHALTER, 0x0112, Type::et_betriebsart);
    PROPERTY(MAX_HYSTERESE, 0x0023, Type::et_little_endian);
    PROPERTY(ANFAHRENT, 0x005d, Type::et_little_endian);
    PROPERTY(SPEICHER_STATUS, 0x005a, Type::et_little_endian);
    PROPERTY(SPEICHERBEDARF, 0x005f, Type::et_little_endian);
    PROPERTY(SCHALTFKT_IWS, 0x0060);
    PROPERTY(ABTAUUNGAKTIV, 0x0061, Type::et_little_endian);
    PROPERTY(WAERMEPUMPEN_STATUS, 0x0062, Type::et_little_endian);

    // TEILVORRANG_WW, EVU_SPERRE_AKTIV, WW_ECO: proper bool types -- wired up as binary_sensors
    // via templates/wp_binary_property.yaml (uses value.get<bool>()), not templates/wp_generic.yaml
    // (which always does value.get<float>() and would throw bad_variant_access/crash on a
    // bool-holding variant).
    PROPERTY(TEILVORRANG_WW, 0x005e, Type::et_little_bool);
    PROPERTY(EVU_SPERRE_AKTIV, 0x0074, Type::et_bool);
    PROPERTY(WW_ECO, 0x027e, Type::et_bool);

    PROPERTY(PUFFERSOLLTEMPERATUR, 0x01d5, Type::et_dec_val);
    PROPERTY(HILFSKESSELSOLL, 0x01d7, Type::et_dec_val);
    PROPERTY(LAUFZEIT_WP1, 0x01c4);
    PROPERTY(LAUFZEIT_WP2, 0x01c5);
    PROPERTY(LAUFZEIT_2WE, 0x01cb);
    PROPERTY(STILLSTANDZEIT_0, 0x01cc);
    PROPERTY(STILLSTANDZEIT_1, 0x01cd);
    PROPERTY(MAXVORLAUFTEMP, 0x01e8, Type::et_dec_val);
    PROPERTY(EINSTELL_SPEICHERSOLLTEMP2, 0x0a06, Type::et_dec_val);
    PROPERTY(VERDICHTER, 0x07a8, Type::et_dec_val);

    // RAUMISTTEMP, RAUMFEUCHTE: not polled by wpl33.yaml itself (confirmed dead as a read via
    // the FET CAN node), but core.yaml's Home Assistant Sensors block unconditionally writes
    // HA's own room temperature/humidity to CanNode::HK1 using these -- needed by every device
    // family.
    PROPERTY(RAUMISTTEMP, 0x4ec7, Type::et_dec_val);
    PROPERTY(RAUMFEUCHTE, 0x4ec8, Type::et_dec_val);

    PROPERTY(SOMMERBETRIEB, 0xfdb4, Type::et_little_bool);
    PROPERTY(STILLSTANDZEIT, 0xfdb1, Type::et_little_endian);
    PROPERTY(WP_STATUS, 0xfdae, Type::et_little_endian);

    // GERAETEKONFIGURATION, ACCESS_EEPROM, INITIALISIERUNG, BUSKONFIGURATION: broadcast
    // unsolicited by the unit on multiple CAN nodes -- never queried, see
    // templates/wp_generic_passive.yaml.
    PROPERTY(GERAETEKONFIGURATION, 0x0010);
    PROPERTY(ACCESS_EEPROM, 0x0030, Type::et_little_endian);
    PROPERTY(INITIALISIERUNG, 0x00fe, Type::et_little_endian);
    PROPERTY(BUSKONFIGURATION, 0x00fd);

    // GERAETE_ID: also broadcast unsolicited (Heizmodul) -- string-valued (major-minor device
    // id), see templates/wp_text_passive.yaml.
    PROPERTY(GERAETE_ID, 0x000b, Type::et_dev_id);

    PROPERTY(MAXRUECKLAUFTEMP, 0x0028, Type::et_dec_val);
    PROPERTY(BIVALENZTEMPERATUR_HZG, 0x01ac, Type::et_dec_val);
    PROPERTY(ANLAGEFROST, 0x0a00, Type::et_dec_val);
#endif
};

#endif
