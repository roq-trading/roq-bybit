/* Copyright (c) 2017-2027, Hans Erik Thrane */

#include "roq/bybit/protocol/json/encoder.hpp"

#include <fmt/format.h>

#include "roq/logging.hpp"

#include "roq/decimal.hpp"

#include "roq/bybit/protocol/json/map.hpp"

using namespace std::literals;

namespace roq {
namespace bybit {
namespace protocol {
namespace json {

// REST

std::string_view Encoder::get_wallet_balance(std::string &buffer) {
  buffer.clear();
  fmt::format_to(std::back_inserter(buffer), "?accountType=UNIFIED"sv);
  return buffer;
}

std::string_view Encoder::get_positions(std::string &buffer, Category category, std::string_view const &settle_coin) {
  buffer.clear();
  fmt::format_to(std::back_inserter(buffer), "?category={}&limit=200"sv, category.as_raw_text());
  if (!std::empty(settle_coin)) {
    fmt::format_to(std::back_inserter(buffer), "&settleCoin={}"sv, settle_coin);
  }
  return buffer;
}

std::string_view Encoder::get_orders(std::string &buffer, Category category, std::string_view const &settle_coin) {
  buffer.clear();
  fmt::format_to(std::back_inserter(buffer), "?category={}&openOnly=0&limit=50"sv, category.as_raw_text());
  if (!std::empty(settle_coin)) {
    fmt::format_to(std::back_inserter(buffer), "&settleCoin={}"sv, settle_coin);
  }
  return buffer;
}

std::string_view Encoder::get_order(
    std::string &buffer,
    Category category,
    std::string_view const &symbol,
    std::string_view const &client_order_id,
    std::string_view const &external_order_id) {
  buffer.clear();
  fmt::format_to(std::back_inserter(buffer), "?category={}&openOnly=1&symbol={}"sv, category.as_raw_text(), symbol);
  if (std::empty(external_order_id)) {
    fmt::format_to(std::back_inserter(buffer), "&orderLinkId={}"sv, client_order_id);
  } else {
    fmt::format_to(std::back_inserter(buffer), "&orderId={}"sv, external_order_id);
  }
  return buffer;
}

std::string_view Encoder::test_order(
    std::string &buffer,
    std::string_view const &symbol,
    std::string_view const &quantity,
    std::string_view const &price,
    [[maybe_unused]] std::string_view const &request_id,
    Category category) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("category":"{}",)"
      R"("symbol":"{}",)"
      R"("side":"Buy",)"
      R"("orderType":"Limit",)"
      R"("qty":"{}",)"
      R"("timeInForce":"IOC",)"
      R"("reduceOnly":true,)"
      R"("price":"{}")"
      R"(}})"sv,
      category.as_raw_text(),
      symbol,
      quantity,
      price);
  return buffer;
}

std::string_view Encoder::place_order(
    std::string &buffer,
    roq::CreateOrder const &create_order,
    server::oms::Order const &,
    server::oms::RefData const &ref_data,
    std::string_view const &request_id,
    Category category) {
  buffer.clear();
  auto side = map(create_order.side).template get<Side>();
  auto order_type = map(create_order.order_type).template get<OrderType>();
  auto time_in_force = map(create_order.time_in_force, create_order.execution_instructions).template get<TimeInForce>();
  auto reduce_only = create_order.execution_instructions.has(ExecutionInstruction::DO_NOT_INCREASE);
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("category":"{}",)"
      R"("symbol":"{}",)"
      R"("side":"{}",)"
      R"("orderType":"{}",)"
      R"("qty":"{}",)"
      R"("timeInForce":"{}",)"
      R"("reduceOnly":{})"sv,
      category.as_raw_text(),
      create_order.symbol,
      side.as_raw_text(),
      order_type.as_raw_text(),
      Decimal{create_order.quantity, ref_data.quantity.precision},
      time_in_force.as_raw_text(),
      reduce_only);
  if (!std::isnan(create_order.price)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"price":"{}")"sv, Decimal{create_order.price, ref_data.price.precision});
  }
  fmt::format_to(
      std::back_inserter(buffer),
      R"(,"orderLinkId":"{}")"
      R"(}})"sv,
      request_id);
  return buffer;
}

std::string_view Encoder::amend_order(
    std::string &buffer,
    roq::ModifyOrder const &modify_order,
    server::oms::Order const &order,
    server::oms::RefData const &ref_data,
    [[maybe_unused]] std::string_view const &request_id,
    std::string_view const &previous_request_id,
    Category category) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("category":"{}",)"
      R"("symbol":"{}")"sv,
      category.as_raw_text(),
      order.symbol);
  if (!std::isnan(modify_order.price)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"price":"{}")"sv, Decimal{modify_order.price, ref_data.price.precision});
  }
  if (!std::isnan(modify_order.quantity)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"qty":"{}")"sv, Decimal{modify_order.quantity, ref_data.quantity.precision});
  }
  if (!std::empty(order.external_order_id)) {
    fmt::format_to(
        std::back_inserter(buffer),
        R"(,"orderId":"{}")"
        R"(}})"sv,
        order.external_order_id);
  } else {
    fmt::format_to(
        std::back_inserter(buffer),
        R"(,"orderLinkId":"{}")"
        R"(}})"sv,
        previous_request_id);  // XXX not correct -- we need original request_id
  }
  return buffer;
}

std::string_view Encoder::cancel_order(
    std::string &buffer,
    roq::CancelOrder const &,
    server::oms::Order const &order,
    server::oms::RefData const &,
    [[maybe_unused]] std::string_view const &request_id,
    std::string_view const &previous_request_id,
    Category category) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("category":"{}",)"
      R"("symbol":"{}")"sv,
      category.as_raw_text(),
      order.symbol);
  if (!std::empty(order.external_order_id)) {
    fmt::format_to(
        std::back_inserter(buffer),
        R"(,"orderId":"{}")"
        R"(}})"sv,
        order.external_order_id);
  } else {
    fmt::format_to(
        std::back_inserter(buffer),
        R"(,"orderLinkId":"{}")"
        R"(}})"sv,
        previous_request_id);  // XXX not correct -- we need original request_id
  }
  return buffer;
}

std::string_view Encoder::cancel_all_orders(
    std::string &buffer, roq::CancelAllOrders const &, [[maybe_unused]] std::string_view const &request_id, std::string_view const &symbol, Category category) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("category":"{}",)"
      R"("symbol":"{}")"
      R"(}})"sv,
      category.as_raw_text(),
      symbol);
  return buffer;
}

// WS

std::string_view Encoder::login_ws(std::string &buffer, std::string_view const &key, std::chrono::milliseconds expires_utc, std::string_view const &signature) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("req_id":"auth",)"
      R"("op": "auth",)"
      R"("args":["{}",{},"{}"])"
      R"(}})"sv,
      key,
      expires_utc.count(),
      signature);
  return buffer;
}

std::string_view Encoder::test_order_ws(
    std::string &buffer,
    std::string_view const &symbol,
    std::string_view const &quantity,
    std::string_view const &price,
    std::string_view const &request_id,
    Category category,
    std::chrono::milliseconds now_utc,
    std::chrono::milliseconds recv_window) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("op":"order.create",)"
      R"("header":{{)"
      R"("X-BAPI-TIMESTAMP":"{}",)"
      R"("X-BAPI-RECV-WINDOW":"{}")"
      R"(}},)"
      R"("args":[{{)"
      R"("category":"{}",)"
      R"("symbol":"{}",)"
      R"("side":"Buy",)"
      R"("orderType":"Limit",)"
      R"("qty":"{}",)"
      R"("timeInForce":"IOC",)"
      R"("reduceOnly":true,)"
      R"("price":"{}")"
      R"(}})"
      R"(],)"
      R"("reqId":"{}")"
      R"(}})"sv,
      now_utc.count(),
      recv_window.count(),
      category.as_raw_text(),
      symbol,
      quantity,
      price,
      request_id);
  return buffer;
}

std::string_view Encoder::place_order_ws(
    std::string &buffer,
    roq::CreateOrder const &create_order,
    server::oms::Order const &,
    server::oms::RefData const &ref_data,
    std::string_view const &request_id,
    Category category,
    std::chrono::milliseconds now_utc,
    std::chrono::milliseconds recv_window) {
  buffer.clear();
  auto side = map(create_order.side).template get<Side>();
  auto order_type = map(create_order.order_type).template get<OrderType>();
  auto time_in_force = map(create_order.time_in_force, create_order.execution_instructions).template get<TimeInForce>();
  auto reduce_only = create_order.execution_instructions.has(ExecutionInstruction::DO_NOT_INCREASE);
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("op":"order.create",)"
      R"("header":{{)"
      R"("X-BAPI-TIMESTAMP":"{}",)"
      R"("X-BAPI-RECV-WINDOW":"{}")"
      R"(}},)"
      R"("args":[{{)"
      R"("category":"{}",)"
      R"("symbol":"{}",)"
      R"("side":"{}",)"
      R"("orderType":"{}",)"
      R"("qty":"{}",)"
      R"("timeInForce":"{}",)"
      R"("reduceOnly":{})"sv,
      now_utc.count(),
      recv_window.count(),
      category.as_raw_text(),
      create_order.symbol,
      side.as_raw_text(),
      order_type.as_raw_text(),
      Decimal{create_order.quantity, ref_data.quantity.precision},
      time_in_force.as_raw_text(),
      reduce_only);
  if (!std::isnan(create_order.price)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"price":"{}")"sv, Decimal{create_order.price, ref_data.price.precision});
  }
  fmt::format_to(
      std::back_inserter(buffer),
      R"(,"orderLinkId":"{}")"
      R"(}})"
      R"(],)"
      R"("reqId":"{}")"
      R"(}})"sv,
      request_id,
      request_id);
  return buffer;
}

std::string_view Encoder::amend_order_ws(
    std::string &buffer,
    roq::ModifyOrder const &modify_order,
    server::oms::Order const &order,
    server::oms::RefData const &ref_data,
    [[maybe_unused]] std::string_view const &request_id,
    std::string_view const &previous_request_id,
    Category category,
    std::chrono::milliseconds now_utc,
    std::chrono::milliseconds recv_window) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("op":"order.amend",)"
      R"("header":{{)"
      R"("X-BAPI-TIMESTAMP":"{}",)"
      R"("X-BAPI-RECV-WINDOW":"{}")"
      R"(}},)"
      R"("args":[{{)"
      R"("category":"{}",)"
      R"("symbol":"{}")"sv,
      now_utc.count(),
      recv_window.count(),
      category.as_raw_text(),
      order.symbol);
  if (!std::isnan(modify_order.price)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"price":"{}")"sv, Decimal{modify_order.price, ref_data.price.precision});
  }
  if (!std::isnan(modify_order.quantity)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"qty":"{}")"sv, Decimal{modify_order.quantity, ref_data.quantity.precision});
  }
  if (!std::empty(order.external_order_id)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"orderId":"{}")"sv, order.external_order_id);
  } else {
    fmt::format_to(std::back_inserter(buffer), R"(,"orderLinkId":"{}")"sv,
                   previous_request_id);  // XXX not correct -- we need original request_id
  }
  fmt::format_to(
      std::back_inserter(buffer),
      R"(}})"
      R"(],)"
      R"("reqId":"{}")"
      R"(}})"sv,
      request_id);
  return buffer;
}

std::string_view Encoder::cancel_order_ws(
    std::string &buffer,
    roq::CancelOrder const &,
    server::oms::Order const &order,
    server::oms::RefData const &,
    [[maybe_unused]] std::string_view const &request_id,
    std::string_view const &previous_request_id,
    Category category,
    std::chrono::milliseconds now_utc,
    std::chrono::milliseconds recv_window) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("op":"order.cancel",)"
      R"("header":{{)"
      R"("X-BAPI-TIMESTAMP":"{}",)"
      R"("X-BAPI-RECV-WINDOW":"{}")"
      R"(}},)"
      R"("args":[{{)"
      R"("category":"{}",)"
      R"("symbol":"{}")"sv,
      now_utc.count(),
      recv_window.count(),
      category.as_raw_text(),
      order.symbol);
  if (!std::empty(order.external_order_id)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"orderId":"{}")"sv, order.external_order_id);
  } else {
    fmt::format_to(std::back_inserter(buffer), R"(,"orderLinkId":"{}")"sv,
                   previous_request_id);  // XXX not correct -- we need original request_id
  }
  fmt::format_to(
      std::back_inserter(buffer),
      R"(}})"
      R"(],)"
      R"("reqId":"{}")"
      R"(}})"sv,
      request_id);
  return buffer;
}

void Encoder::batch_place_order_begin_ws(
    std::string &buffer, std::string_view const &request_id, std::chrono::milliseconds now_utc, std::chrono::milliseconds recv_window) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("op":"order.create",)"
      R"("header":{{)"
      R"("X-BAPI-TIMESTAMP":"{}",)"
      R"("X-BAPI-RECV-WINDOW":"{}")"
      R"(}},)"
      R"("reqId":"{}",)"
      R"("args":[)"sv,
      now_utc.count(),
      recv_window.count(),
      request_id);
}

void Encoder::batch_place_order_append_ws(
    std::string &buffer, roq::CreateOrder const &create_order, server::oms::Order const &order, server::oms::RefData const &ref_data, Category category) {
  auto side = map(create_order.side).template get<Side>();
  auto order_type = map(create_order.order_type).template get<OrderType>();
  auto time_in_force = map(create_order.time_in_force, create_order.execution_instructions).template get<TimeInForce>();
  auto reduce_only = create_order.execution_instructions.has(ExecutionInstruction::DO_NOT_INCREASE);
  if (!std::empty(buffer) && buffer[std::size(buffer) - 1] != '[') {
    fmt::format_to(std::back_inserter(buffer), ","sv);
  }
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("category":"{}",)"
      R"("symbol":"{}",)"
      R"("side":"{}",)"
      R"("orderType":"{}",)"
      R"("qty":"{}",)"
      R"("timeInForce":"{}",)"
      R"("reduceOnly":{})"sv,
      category.as_raw_text(),
      create_order.symbol,
      side.as_raw_text(),
      order_type.as_raw_text(),
      Decimal{create_order.quantity, ref_data.quantity.precision},
      time_in_force.as_raw_text(),
      reduce_only);
  if (!std::isnan(create_order.price)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"price":"{}")"sv, Decimal{create_order.price, ref_data.price.precision});
  }
  fmt::format_to(
      std::back_inserter(buffer),
      R"(,"orderLinkId":"{}")"
      R"(}})"sv,
      order.client_order_id);
}

std::string_view Encoder::batch_place_order_end_ws(std::string &buffer) {
  fmt::format_to(
      std::back_inserter(buffer),
      R"(])"
      R"(}})"sv);
  return buffer;
}

}  // namespace json
}  // namespace protocol
}  // namespace bybit
}  // namespace roq
