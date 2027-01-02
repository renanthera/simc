#include "item_set_bonus.hpp"

#include "generated/item_set_bonus.inc"

#if SC_USE_PTR == 1
#include "generated/item_set_bonus_ptr.inc"
#endif

bool item_set_bonus_t::has_spec( specialization_e s_id ) const
{
  return spec == SPEC_NONE || spec == s_id;
}

bool item_set_bonus_t::has_trait_sub_tree( unsigned tst_id ) const
{
  return trait_sub_tree == 0 || trait_sub_tree == tst_id;
}

bool item_set_bonus_t::has_player_condition( unsigned pc_id ) const
{
  return player_condition == 0 || player_condition == pc_id;
}

bool item_set_bonus_t::has_item( unsigned item_id ) const
{
  for ( size_t i = 0; i < SET_BONUS_ITEM_ID_MAX; ++i )
  {
    if ( item_ids[ i ] == item_id )
      return true;

    if ( item_ids[ i ] == 0 )
      break;
  }

  return false;
}

util::span<const item_set_bonus_t> item_set_bonus_t::data( bool ptr )
{
  return SC_DBC_GET_DATA( __set_bonus_data, __ptr_set_bonus_data, ptr );
}

util::span<const item_set_bonus_t> item_set_bonus_t::data( bool ptr, specialization_e s_id )
{
  auto _data  = data( ptr );
  auto _range = range::equal_range( _data, s_id, {}, &item_set_bonus_t::spec );

  return { _range.first, _range.second };
}
