// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectSettlementRater::AmerProjectSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project settlement");
    }
}

double AmerProjectSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectSettlementRater::baseRate(const AmerProjectSettlementInput& in) const {
    const double rate = lookup("AMER_PROJECT_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerProjectSettlementRater::validate(const AmerProjectSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerProjectSettlementRater::rateDiscount(const AmerProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SETTLEMENT.DISCOUNT", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSettlementRater::rateDiscountByAge(const AmerProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SETTLEMENT.DISCOUNTBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSettlementRater::rateCommissionByClass(const AmerProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SETTLEMENT.COMMISSIONBYCLASS", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSettlementRater::rateExcessByAge(const AmerProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SETTLEMENT.EXCESSBYAGE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSettlementRater::rateSurchargeForTerm(const AmerProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SETTLEMENT.SURCHARGEFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
