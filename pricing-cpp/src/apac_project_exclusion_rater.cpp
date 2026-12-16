// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectExclusionRater::ApacProjectExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project exclusion");
    }
}

double ApacProjectExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectExclusionRater::baseRate(const ApacProjectExclusionInput& in) const {
    const double rate = lookup("APAC_PROJECT_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacProjectExclusionRater::validate(const ApacProjectExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacProjectExclusionRater::rateSurchargeByAge(const ApacProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCLUSION.SURCHARGEBYAGE", 1.10);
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

double ApacProjectExclusionRater::rateDiscountForTerm(const ApacProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCLUSION.DISCOUNTFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectExclusionRater::rateExcess(const ApacProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCLUSION.EXCESS", 1.25);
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

double ApacProjectExclusionRater::rateReserveByAge(const ApacProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCLUSION.RESERVEBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectExclusionRater::rateReserveForTerm(const ApacProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCLUSION.RESERVEFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectExclusionRater::rateLoadingForTerm(const ApacProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCLUSION.LOADINGFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectExclusionRater::rateCommissionByAge(const ApacProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCLUSION.COMMISSIONBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectExclusionRater::rateReserveByRoute(const ApacProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCLUSION.RESERVEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
