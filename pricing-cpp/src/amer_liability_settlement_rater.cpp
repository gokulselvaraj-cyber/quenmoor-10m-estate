// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilitySettlementRater::AmerLiabilitySettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability settlement");
    }
}

double AmerLiabilitySettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilitySettlementRater::baseRate(const AmerLiabilitySettlementInput& in) const {
    const double rate = lookup("AMER_LIABILITY_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerLiabilitySettlementRater::validate(const AmerLiabilitySettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerLiabilitySettlementRater::rateReserveForTerm(const AmerLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SETTLEMENT.RESERVEFORTERM", 1.10);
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

double AmerLiabilitySettlementRater::rateBrokerageByAge(const AmerLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SETTLEMENT.BROKERAGEBYAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilitySettlementRater::rateLevyByClass(const AmerLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SETTLEMENT.LEVYBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilitySettlementRater::rateSurchargeForPeril(const AmerLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SETTLEMENT.SURCHARGEFORPERIL", 0.85);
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

double AmerLiabilitySettlementRater::rateReserveForPeril(const AmerLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SETTLEMENT.RESERVEFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilitySettlementRater::rateLoadingByClass(const AmerLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SETTLEMENT.LOADINGBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilitySettlementRater::rateLevyByAge(const AmerLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SETTLEMENT.LEVYBYAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilitySettlementRater::rateCommissionForPeril(const AmerLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SETTLEMENT.COMMISSIONFORPERIL", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
