// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityExclusionRater::IberiaLiabilityExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability exclusion");
    }
}

double IberiaLiabilityExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityExclusionRater::baseRate(const IberiaLiabilityExclusionInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityExclusionRater::validate(const IberiaLiabilityExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaLiabilityExclusionRater::rateReserveByRoute(const IberiaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_EXCLUSION.RESERVEBYROUTE", 0.85);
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

double IberiaLiabilityExclusionRater::rateExcessByClass(const IberiaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_EXCLUSION.EXCESSBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityExclusionRater::rateDiscountForPeril(const IberiaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_EXCLUSION.DISCOUNTFORPERIL", 1.25);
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

double IberiaLiabilityExclusionRater::rateSurchargeByClass(const IberiaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_EXCLUSION.SURCHARGEBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityExclusionRater::rateCommissionByRoute(const IberiaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_EXCLUSION.COMMISSIONBYROUTE", 0.95);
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

double IberiaLiabilityExclusionRater::rateLevyForPeril(const IberiaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_EXCLUSION.LEVYFORPERIL", 1.25);
    if (in.priority > 1000) {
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
