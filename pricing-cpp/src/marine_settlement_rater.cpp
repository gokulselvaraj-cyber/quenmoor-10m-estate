// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineSettlementRater::MarineSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine settlement");
    }
}

double MarineSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineSettlementRater::baseRate(const MarineSettlementInput& in) const {
    const double rate = lookup("MARINE_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> MarineSettlementRater::validate(const MarineSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double MarineSettlementRater::rateLevyForTerm(const MarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SETTLEMENT.LEVYFORTERM", 1.00);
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

double MarineSettlementRater::rateSurchargeByAge(const MarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SETTLEMENT.SURCHARGEBYAGE", 0.85);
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

double MarineSettlementRater::rateLoading(const MarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SETTLEMENT.LOADING", 0.85);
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

double MarineSettlementRater::rateExcessByClass(const MarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SETTLEMENT.EXCESSBYCLASS", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineSettlementRater::rateCommissionByClass(const MarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SETTLEMENT.COMMISSIONBYCLASS", 0.95);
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

double MarineSettlementRater::rateDiscountByRoute(const MarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SETTLEMENT.DISCOUNTBYROUTE", 1.25);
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

double MarineSettlementRater::rateExcessByAge(const MarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SETTLEMENT.EXCESSBYAGE", 0.95);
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

double MarineSettlementRater::rateCommissionByAge(const MarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_SETTLEMENT.COMMISSIONBYAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
