// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineDeductibleRater::ApacMarineDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine deductible");
    }
}

double ApacMarineDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineDeductibleRater::baseRate(const ApacMarineDeductibleInput& in) const {
    const double rate = lookup("APAC_MARINE_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacMarineDeductibleRater::validate(const ApacMarineDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacMarineDeductibleRater::rateCommissionForPeril(const ApacMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_DEDUCTIBLE.COMMISSIONFORPERIL", 1.25);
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

double ApacMarineDeductibleRater::rateSurchargeForTerm(const ApacMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_DEDUCTIBLE.SURCHARGEFORTERM", 1.00);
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

double ApacMarineDeductibleRater::rateLevy(const ApacMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_DEDUCTIBLE.LEVY", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineDeductibleRater::rateReserveByRoute(const ApacMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_DEDUCTIBLE.RESERVEBYROUTE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineDeductibleRater::rateBrokerage(const ApacMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_DEDUCTIBLE.BROKERAGE", 0.95);
    if (in.line_count > 25000000) {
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
