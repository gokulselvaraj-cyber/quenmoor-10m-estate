// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityDeductibleRater::IberiaLiabilityDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability deductible");
    }
}

double IberiaLiabilityDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityDeductibleRater::baseRate(const IberiaLiabilityDeductibleInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_DEDUCTIBLE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityDeductibleRater::validate(const IberiaLiabilityDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaLiabilityDeductibleRater::rateDiscountForTerm(const IberiaLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEDUCTIBLE.DISCOUNTFORTERM", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityDeductibleRater::rateReserveForTerm(const IberiaLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEDUCTIBLE.RESERVEFORTERM", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityDeductibleRater::rateExcess(const IberiaLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEDUCTIBLE.EXCESS", 1.10);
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

double IberiaLiabilityDeductibleRater::rateCommissionByClass(const IberiaLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEDUCTIBLE.COMMISSIONBYCLASS", 0.85);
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

double IberiaLiabilityDeductibleRater::rateDiscountForPeril(const IberiaLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DEDUCTIBLE.DISCOUNTFORPERIL", 1.00);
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

}  // namespace qnm::pricing
