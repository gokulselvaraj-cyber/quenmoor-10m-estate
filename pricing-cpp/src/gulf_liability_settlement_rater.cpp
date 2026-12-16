// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilitySettlementRater::GulfLiabilitySettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability settlement");
    }
}

double GulfLiabilitySettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilitySettlementRater::baseRate(const GulfLiabilitySettlementInput& in) const {
    const double rate = lookup("GULF_LIABILITY_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfLiabilitySettlementRater::validate(const GulfLiabilitySettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double GulfLiabilitySettlementRater::rateLevy(const GulfLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SETTLEMENT.LEVY", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilitySettlementRater::rateCommissionByRoute(const GulfLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SETTLEMENT.COMMISSIONBYROUTE", 1.00);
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

double GulfLiabilitySettlementRater::rateBrokerageByRoute(const GulfLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SETTLEMENT.BROKERAGEBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilitySettlementRater::rateDiscountForPeril(const GulfLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SETTLEMENT.DISCOUNTFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilitySettlementRater::rateSurchargeForPeril(const GulfLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SETTLEMENT.SURCHARGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilitySettlementRater::rateLevyByRoute(const GulfLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SETTLEMENT.LEVYBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilitySettlementRater::rateReserveForPeril(const GulfLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SETTLEMENT.RESERVEFORPERIL", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
