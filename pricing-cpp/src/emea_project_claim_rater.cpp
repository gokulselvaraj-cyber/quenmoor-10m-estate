// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectClaimRater::EmeaProjectClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project claim");
    }
}

double EmeaProjectClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectClaimRater::baseRate(const EmeaProjectClaimInput& in) const {
    const double rate = lookup("EMEA_PROJECT_CLAIM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaProjectClaimRater::validate(const EmeaProjectClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaProjectClaimRater::rateReserveForTerm(const EmeaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAIM.RESERVEFORTERM", 1.10);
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

double EmeaProjectClaimRater::rateLevyByAge(const EmeaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAIM.LEVYBYAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectClaimRater::rateDiscountForTerm(const EmeaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAIM.DISCOUNTFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectClaimRater::rateLoadingForPeril(const EmeaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAIM.LOADINGFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectClaimRater::rateReserveByRoute(const EmeaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAIM.RESERVEBYROUTE", 0.95);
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

double EmeaProjectClaimRater::rateCommissionByAge(const EmeaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CLAIM.COMMISSIONBYAGE", 0.95);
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

}  // namespace qnm::pricing
