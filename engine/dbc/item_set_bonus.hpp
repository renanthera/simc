// ==========================================================================
// Dedmonwakeen's Raid DPS/TPS Simulator.
// Send questions to natehieter@gmail.com
// ==========================================================================
#pragma once

#include "client_data.hpp"
#include "specialization.hpp"
#include "util/span.hpp"

#define SET_BONUS_ITEM_ID_MAX ( 12 )

struct item_set_bonus_t
{
  const char* set_name;
  unsigned set;
  int expac;
  unsigned bonus;
  unsigned spec;
  unsigned trait_sub_tree;
  unsigned player_condition;
  unsigned spell_id;
  unsigned item_ids[ SET_BONUS_ITEM_ID_MAX ];

  bool has_spec( specialization_e s_id ) const;
  bool has_trait_sub_tree( unsigned tst_id ) const;
  bool has_player_condition( unsigned pc_id ) const;
  bool has_item( unsigned item_id ) const;

  static util::span<const item_set_bonus_t> data( bool ptr );
  // Data is sorted spec > trait_sub_tree > player_condition > set > bonus
  // The only key that is guaranteed contiguous is naturally spec
  // Note that if spec == 0, it is activatable for any spec, therefore we actually
  // require a pair of spans for both the target spec and SPEC_NONE.
  static util::span<const item_set_bonus_t> data( bool ptr, specialization_e s_id );
};
