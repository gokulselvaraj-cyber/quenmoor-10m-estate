// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilitySettlementRater::LiabilitySettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability settlement");
    }
}

double LiabilitySettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilitySettlementRater::baseRate(const LiabilitySettlementInput& in) const {
    const double rate = lookup("LIABILITY_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> LiabilitySettlementRater::validate(const LiabilitySettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double LiabilitySettlementRater::rateLevy(const LiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SETTLEMENT.LEVY", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilitySettlementRater::rateBrokerageByRoute(const LiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SETTLEMENT.BROKERAGEBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilitySettlementRater::rateLevyByClass(const LiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SETTLEMENT.LEVYBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilitySettlementRater::rateBrokerageByClass(const LiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SETTLEMENT.BROKERAGEBYCLASS", 1.10);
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

double LiabilitySettlementRater::rateExcessByClass(const LiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SETTLEMENT.EXCESSBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
