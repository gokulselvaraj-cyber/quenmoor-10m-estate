// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitSettlementRater::ApacTransitSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit settlement");
    }
}

double ApacTransitSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitSettlementRater::baseRate(const ApacTransitSettlementInput& in) const {
    const double rate = lookup("APAC_TRANSIT_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacTransitSettlementRater::validate(const ApacTransitSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacTransitSettlementRater::rateReserveByRoute(const ApacTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SETTLEMENT.RESERVEBYROUTE", 1.25);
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

double ApacTransitSettlementRater::rateReserveForPeril(const ApacTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SETTLEMENT.RESERVEFORPERIL", 0.85);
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

double ApacTransitSettlementRater::rateDiscountByClass(const ApacTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SETTLEMENT.DISCOUNTBYCLASS", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitSettlementRater::rateLoading(const ApacTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SETTLEMENT.LOADING", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitSettlementRater::rateReserveByClass(const ApacTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SETTLEMENT.RESERVEBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitSettlementRater::rateDiscountForTerm(const ApacTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SETTLEMENT.DISCOUNTFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitSettlementRater::rateLevyForPeril(const ApacTransitSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SETTLEMENT.LEVYFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
