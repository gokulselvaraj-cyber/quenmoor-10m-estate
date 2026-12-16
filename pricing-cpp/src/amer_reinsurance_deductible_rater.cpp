// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceDeductibleRater::AmerReinsuranceDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance deductible");
    }
}

double AmerReinsuranceDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceDeductibleRater::baseRate(const AmerReinsuranceDeductibleInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceDeductibleRater::validate(const AmerReinsuranceDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerReinsuranceDeductibleRater::rateExcessByAge(const AmerReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEDUCTIBLE.EXCESSBYAGE", 1.00);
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

double AmerReinsuranceDeductibleRater::rateLevy(const AmerReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEDUCTIBLE.LEVY", 1.00);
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

double AmerReinsuranceDeductibleRater::rateCommissionForTerm(const AmerReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEDUCTIBLE.COMMISSIONFORTERM", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceDeductibleRater::rateLevyForPeril(const AmerReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEDUCTIBLE.LEVYFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
