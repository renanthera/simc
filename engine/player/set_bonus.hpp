// ==========================================================================
// Dedmonwakeen's Raid DPS/TPS Simulator.
// Send questions to natehieter@gmail.com
// ==========================================================================

#pragma once

#include "config.hpp"

#include "dbc/data_definitions.hh"
#include "sc_enums.hpp"
#include "util/format.hpp"
#include "util/string_view.hpp"

#include <memory>
#include <string>
#include <vector>

struct expr_t;
struct item_set_bonus_t;
struct player_t;

/*
 * ?_t data;
 * player_t* actor;
 *
 * ctor/post-ctor init
 * set_bonus_t( player_t* actor );
 * void initialize_items();
 * void initialize();
 *
 * providing features to rest of simulator (parse option, create expressions)
 * void parse_set_bonus_string();
 * bool parse_set_bonus_option( std::string_view opt_str, ...gross references for implementation consistency );
 * bool parse_set_bonus_option_verbose( std::string_view opt_str, ...gross references for implementation consistency );
 * std::unique_ptr<expr_t> create_expressions( const player_t* player, std::string_view str );
 *
 * option helpers
 * void enable_all_sets();
 * void enable_set_bonus( ...identifiers, set_bonus_type_e set_name, set_bonus_e pc_ct, bool quiet (?) );
 *
 * output helpers
 * std::vector<const item_set_bonus_t*> enabled_set_bonus_data() const;
 * std::string to_string() const;
 * std::string to_profile_string( const std::string& ) const;
 *   move to player.cpp entirely. maybe give item_set_bonus_t a sc_format_to impl
 * std::string generate_set_bonus_options() const;
 * friend void sc_format_to( const set_bonus_t&, fmt::format_context::iterator );
 *
 * set accessors
 * const spell_data_t* set( ...identifiers, set_bonus_type_e set_name, set_bonus_e pc_ct ) const;
 * bool has_set_bonus( ...identifiers, set_bonus_type_e set_name, set_bonus_e pc_ct ) const;
 */

/*
 * Requirements:
 * - O(n), but keep n small.
     Only include sets that can reasonably be activated.
     Only iterate over sets during runtime that are active.
   - Help text when inputting a tier set that doesn't exist.
   - Report active sets to html/json/save opt.
   - Identical option syntax to previous implementation.
   - enable_all_sets() without having to maintain a list of current sets.
   - Map &item_set_bonus_t::set -> enum_name (e.g. MID3)
   - Map &item_set_bonus_t::set -> option_name (e.g. midnight_season_3)
 *
 * Implementation:
 * - Take data from item_set_bonus_t::data( ptr, p->specialization() ) + item_set_bonus_t::data( ptr, SPEC_NONE );
 * - As sets get enabled, copy a reference over into active_set container.
 */

#define MAX_SETS ( 13 )
using array_element_t = std::tuple<set_bonus_type_e, std::string, std::array<unsigned, MAX_SETS>>;
consteval std::array<array_element_t> tier_sets = {
    { SL3, "shadowlands_season_3", { 1496, 1497, 1498, 1499, 1500, 1501, 1502, 1503, 1504, 1505, 1506, 1507 } },
    { DF1, "dragonflight_season_1", { 1526, 1527, 1528, 1529, 1530, 1531, 1532, 1533, 1534, 1535, 1536, 1537, 1538 } },
    { DF_PSF, "playful_spirits_fur", { 1509 } },
    { DF_HSG, "horizon_striders_garments", { 1510 } },
    { DF_WC, "woven_chronocloth", { 1515 } },
    { DF_AV, "azureweave_vestments", { 1516 } },
    { DF_RT, "raging_tempests", { 1521, 1523, 1524, 1525 } },
    { DF2, "dragonflight_season_2", { 1540, 1541, 1542, 1543, 1544, 1545, 1546, 1547, 1548, 1549, 1550, 1551, 1552 } },
    { DF3, "dragonflight_season_3", { 1557, 1558, 1559, 1560, 1561, 1562, 1563, 1564, 1565, 1566, 1567, 1568, 1569 } },
    { DF4, "dragonflight_season_4", { 1594, 1595, 1596, 1597, 1598, 1599, 1600, 1601, 1602, 1603, 1604, 1605, 1606 } },
    { TWW_ECB, "embrace_of_the_cinderbee", { 1611 } },
    { TWW_FSR, "fury_of_the_storm_rook", { 1612 } },
    { TWW_KCI, "kyevezzas_cruel_implements", { 1613 } },
    { TWW1, "thewarwithin_season_1", { 1684, 1685, 1686, 1687, 1688, 1689, 1690, 1691, 1692, 1693, 1694, 1695, 1696 } },
    { TWW_WDUSK, "woven_dusk", { 1697 } },
    { TWW_WDAWN, "woven_dawn", { 1683 } },
    { TWW2, "thewarwithin_season_2", { 1867, 1868, 1869, 1870, 1871, 1872, 1873, 1874, 1875, 1876, 1877, 1878, 1879 } },
    { TWW3, "thewarwithin_season_3", { 1919, 1920, 1921, 1922, 1923, 1924, 1925, 1926, 1927, 1928, 1929, 1930, 1931 } },
    { MID_SST, "sunfire_silk_trappings", { 1957 } },
    { MID_AT, "arcanoweave_trappings", { 1958 } },
    { TWW_SOV, "shards_of_the_void", { 1960 } },
    { MID_MRM, "murder_row_materials", { 1966 } },
    { MID_RWR, "root_wardens_regalia", { 1967 } },
    { MID_TD, "torments_duality", { 1970 } },
    { MID_VB, "voidlight_bindings", { 1971 } },
    { MID_UWP, "umbra_weavers_portent", { 1332 } },
    { MID1, "midnight_season_1", { 1978, 1979, 1980, 1981, 1982, 1983, 1984, 1985, 1986, 1987, 1988, 1989, 1990 } },
    { MID2, "midnight_season_2", { 2055, 2056, 2057, 2058, 2059, 2060, 2061, 2062, 2063, 2064, 2065, 2066, 2067 } },
    { MID_BOZ, "bite_of_zuljan", { 2070 } },
    { MID3, "midnight_season_3", { 2116, 2117, 2118, 2119, 2120, 2121, 2122, 2123, 2124, 2125, 2126, 2127, 2128 } },
    { MID_VOV, "vestiges_of_the_void", { 2137 } },
} );

struct set_bonus_t
{
  // Some magic constants
  static constexpr unsigned N_BONUSES      = 8;  // Number of set bonuses in tier gear
  static constexpr unsigned current_sets[] = { MID1, MID2, MID3 };

  struct set_bonus_data_t
  {
    const spell_data_t* spell;
    const item_set_bonus_t* bonus;
    int overridden;
    bool enabled;
    bool quiet;

    set_bonus_data_t( const spell_data_t* spell )
      : spell( spell ), bonus( nullptr ), overridden( -1 ), enabled( false ), quiet( false )
    {
    }
  };

  // Data structure definitions
  using bonus_t          = std::vector<set_bonus_data_t>;
  using bonus_type_t     = std::vector<bonus_t>;
  using set_bonus_type_t = std::vector<bonus_type_t>;

  using bonus_count_t     = std::vector<unsigned int>;
  using set_bonus_count_t = std::vector<bonus_count_t>;

  player_t* actor;

  // Set bonus data structure
  set_bonus_type_t set_bonus_spec_data;
  // Set item counts
  set_bonus_count_t set_bonus_spec_count;

  set_bonus_t( player_t* p );

  // Collect item information about set bonuses, fully DBC driven
  void initialize_items();

  // Initialize set bonuses in earnest
  void initialize();

  // Override equipped gear and enable/disable bonuses via set_bonus= option
  void parse_set_bonus_string();

  // Override all set bonuses to be enabled
  void enable_all_sets();

  // Enable a specific set bonus, set quiet by default
  void enable_set_bonus( specialization_e spec, set_bonus_type_e set_bonus, set_bonus_e bonus, bool quiet = true );
  void enable_set_bonus( hero_tree_e hero_talent, set_bonus_type_e set_bonus, set_bonus_e bonus, bool quiet = true );

  std::unique_ptr<expr_t> create_expression( const player_t*, util::string_view type );

  std::vector<const item_set_bonus_t*> enabled_set_bonus_data() const;

  // Fast accessor to a set bonus spell, returns the spell, or spell_data_t::not_found()
  const spell_data_t* set( specialization_e spec, set_bonus_type_e set_bonus, set_bonus_e bonus ) const;
  const spell_data_t* set( hero_tree_e hero_talent, set_bonus_type_e set_bonus, set_bonus_e bonus ) const;

  // Fast accessor for checking whether a set bonus is enabled
  bool has_set_bonus( specialization_e spec, set_bonus_type_e set_bonus, set_bonus_e bonus ) const;
  bool has_set_bonus( hero_tree_e hero_talent, set_bonus_type_e set_bonus, set_bonus_e bonus ) const;

  bool parse_set_bonus_option( util::string_view opt_str, set_bonus_type_e& set_bonus, set_bonus_e& bonus,
                               hero_tree_e& hero );
  bool parse_set_bonus_option_verbose( util::string_view opt_str, set_bonus_type_e& set_bonus, set_bonus_e& bonus,
                                       bool& enabled, specialization_e& spec, hero_tree_e& hero );
  std::string generate_set_bonus_options() const;

  friend void sc_format_to( const set_bonus_t&, fmt::format_context::iterator );

private:
  int spec_idx( specialization_e ) const;
  int hero_idx( hero_tree_e ) const;
  int composite_idx( specialization_e, hero_tree_e ) const;
  int composite_idx( const item_set_bonus_t& ) const;
};
