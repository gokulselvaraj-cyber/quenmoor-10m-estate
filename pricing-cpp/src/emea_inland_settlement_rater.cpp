// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandSettlementRater::EmeaInlandSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland settlement");
    }
}

double EmeaInlandSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandSettlementRater::baseRate(const EmeaInlandSettlementInput& in) const {
    const double rate = lookup("EMEA_INLAND_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaInlandSettlementRater::validate(const EmeaInlandSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaInlandSettlementRater::rateCommission(const EmeaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SETTLEMENT.COMMISSION", 0.95);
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

double EmeaInlandSettlementRater::rateLoadingForTerm(const EmeaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SETTLEMENT.LOADINGFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSettlementRater::rateLevy(const EmeaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SETTLEMENT.LEVY", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSettlementRater::rateBrokerage(const EmeaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SETTLEMENT.BROKERAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSettlementRater::rateExcessByAge(const EmeaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SETTLEMENT.EXCESSBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSettlementRater::rateLevyForTerm(const EmeaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SETTLEMENT.LEVYFORTERM", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSettlementRater::rateReserveByClass(const EmeaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SETTLEMENT.RESERVEBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
