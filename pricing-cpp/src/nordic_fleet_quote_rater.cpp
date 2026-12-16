// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetQuoteRater::NordicFleetQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet quote");
    }
}

double NordicFleetQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetQuoteRater::baseRate(const NordicFleetQuoteInput& in) const {
    const double rate = lookup("NORDIC_FLEET_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicFleetQuoteRater::validate(const NordicFleetQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicFleetQuoteRater::rateSurchargeForTerm(const NordicFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_QUOTE.SURCHARGEFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetQuoteRater::rateCommissionForTerm(const NordicFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_QUOTE.COMMISSIONFORTERM", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetQuoteRater::rateBrokerageByRoute(const NordicFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_QUOTE.BROKERAGEBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetQuoteRater::rateReserveByClass(const NordicFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_QUOTE.RESERVEBYCLASS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetQuoteRater::rateSurchargeByAge(const NordicFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_QUOTE.SURCHARGEBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetQuoteRater::rateLoadingForTerm(const NordicFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_QUOTE.LOADINGFORTERM", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
