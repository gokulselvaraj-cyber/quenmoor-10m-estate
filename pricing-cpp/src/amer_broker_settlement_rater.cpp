// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerSettlementRater::AmerBrokerSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker settlement");
    }
}

double AmerBrokerSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerSettlementRater::baseRate(const AmerBrokerSettlementInput& in) const {
    const double rate = lookup("AMER_BROKER_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerBrokerSettlementRater::validate(const AmerBrokerSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerBrokerSettlementRater::rateExcessForTerm(const AmerBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SETTLEMENT.EXCESSFORTERM", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerSettlementRater::rateReserveForPeril(const AmerBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SETTLEMENT.RESERVEFORPERIL", 0.85);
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

double AmerBrokerSettlementRater::rateLevyForTerm(const AmerBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SETTLEMENT.LEVYFORTERM", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerSettlementRater::rateReserveByRoute(const AmerBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SETTLEMENT.RESERVEBYROUTE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerSettlementRater::rateBrokerageForPeril(const AmerBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SETTLEMENT.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerSettlementRater::rateBrokerage(const AmerBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SETTLEMENT.BROKERAGE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerSettlementRater::rateBrokerageByClass(const AmerBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SETTLEMENT.BROKERAGEBYCLASS", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
