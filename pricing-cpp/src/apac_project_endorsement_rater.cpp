// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectEndorsementRater::ApacProjectEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project endorsement");
    }
}

double ApacProjectEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectEndorsementRater::baseRate(const ApacProjectEndorsementInput& in) const {
    const double rate = lookup("APAC_PROJECT_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacProjectEndorsementRater::validate(const ApacProjectEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacProjectEndorsementRater::rateExcessByAge(const ApacProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ENDORSEMENT.EXCESSBYAGE", 1.10);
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

double ApacProjectEndorsementRater::rateDiscountByClass(const ApacProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ENDORSEMENT.DISCOUNTBYCLASS", 1.00);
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

double ApacProjectEndorsementRater::rateSurchargeByAge(const ApacProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ENDORSEMENT.SURCHARGEBYAGE", 1.25);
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

double ApacProjectEndorsementRater::rateDiscountForTerm(const ApacProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ENDORSEMENT.DISCOUNTFORTERM", 0.95);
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

double ApacProjectEndorsementRater::rateLoadingByAge(const ApacProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ENDORSEMENT.LOADINGBYAGE", 1.25);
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

double ApacProjectEndorsementRater::rateCommissionByAge(const ApacProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ENDORSEMENT.COMMISSIONBYAGE", 0.95);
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

}  // namespace qnm::pricing
