/* Copyright (c) 2017-2027, Hans Erik Thrane */

#pragma once

#include <string>
#include <string_view>

#include "roq/cancel_all_orders.hpp"
#include "roq/cancel_order.hpp"
#include "roq/create_order.hpp"
#include "roq/modify_order.hpp"

#include "roq/server/oms/order.hpp"
#include "roq/server/oms/ref_data.hpp"

#include "roq/bybit/protocol/json/category.hpp"

namespace roq {
namespace bybit {
namespace protocol {
namespace json {

struct Encoder final {
  // REST
  static std::string_view get_wallet_balance(std::string &buffer);

  static std::string_view get_positions(std::string &buffer, Category, std::string_view const &settle_coin);

  static std::string_view get_orders(std::string &buffer, Category, std::string_view const &settle_coin);

  static std::string_view get_order(
      std::string &buffer, Category, std::string_view const &symbol, std::string_view const &client_order_id, std::string_view const &external_order_id);

  static std::string_view test_order(
      std::string &buffer,
      std::string_view const &symbol,
      std::string_view const &quantity,
      std::string_view const &price,
      std::string_view const &request_id,
      Category);

  static std::string_view place_order(
      std::string &buffer, roq::CreateOrder const &, server::oms::Order const &, server::oms::RefData const &, std::string_view const &request_id, Category);

  static std::string_view amend_order(
      std::string &buffer,
      roq::ModifyOrder const &,
      server::oms::Order const &,
      server::oms::RefData const &,
      std::string_view const &request_id,
      std::string_view const &previous_request_id,
      Category);

  static std::string_view cancel_order(
      std::string &buffer,
      roq::CancelOrder const &,
      server::oms::Order const &,
      server::oms::RefData const &,
      std::string_view const &request_id,
      std::string_view const &previous_request_id,
      Category);

  static std::string_view cancel_all_orders(
      std::string &buffer, roq::CancelAllOrders const &, std::string_view const &request_id, std::string_view const &symbol, Category);

  // WS

  static std::string_view login_ws(std::string &buffer, std::string_view const &key, std::chrono::milliseconds expires_utc, std::string_view const &signature);

  static std::string_view test_order_ws(
      std::string &buffer,
      std::string_view const &symbol,
      std::string_view const &quantity,
      std::string_view const &price,
      std::string_view const &request_id,
      Category,
      std::chrono::milliseconds now_utc,
      std::chrono::milliseconds recv_window);

  static std::string_view place_order_ws(
      std::string &buffer,
      roq::CreateOrder const &,
      server::oms::Order const &,
      server::oms::RefData const &,
      std::string_view const &request_id,
      Category,
      std::chrono::milliseconds now_utc,
      std::chrono::milliseconds recv_window);

  static std::string_view amend_order_ws(
      std::string &buffer,
      roq::ModifyOrder const &,
      server::oms::Order const &,
      server::oms::RefData const &,
      std::string_view const &request_id,
      std::string_view const &previous_request_id,
      Category,
      std::chrono::milliseconds now_utc,
      std::chrono::milliseconds recv_window);

  static std::string_view cancel_order_ws(
      std::string &buffer,
      roq::CancelOrder const &,
      server::oms::Order const &,
      server::oms::RefData const &,
      std::string_view const &request_id,
      std::string_view const &previous_request_id,
      Category,
      std::chrono::milliseconds now_utc,
      std::chrono::milliseconds recv_window);

  static void batch_place_order_begin_ws(
      std::string &buffer, std::string_view const &request_id, std::chrono::milliseconds now_utc, std::chrono::milliseconds recv_window);
  static void batch_place_order_append_ws(std::string &buffer, roq::CreateOrder const &, server::oms::Order const &, server::oms::RefData const &, Category);
  static std::string_view batch_place_order_end_ws(std::string &buffer);
};

}  // namespace json
}  // namespace protocol
}  // namespace bybit
}  // namespace roq
