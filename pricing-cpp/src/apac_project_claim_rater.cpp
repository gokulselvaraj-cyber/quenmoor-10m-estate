// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectClaimRater::ApacProjectClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project claim");
    }
}

double ApacProjectClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectClaimRater::baseRate(const ApacProjectClaimInput& in) const {
    const double rate = lookup("APAC_PROJECT_CLAIM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacProjectClaimRater::validate(const ApacProjectClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacProjectClaimRater::rateLoadingForPeril(const ApacProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAIM.LOADINGFORPERIL", 1.10);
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

double ApacProjectClaimRater::rateCommissionByRoute(const ApacProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAIM.COMMISSIONBYROUTE", 1.10);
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

double ApacProjectClaimRater::rateCommissionByAge(const ApacProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAIM.COMMISSIONBYAGE", 0.85);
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

double ApacProjectClaimRater::rateLevyForTerm(const ApacProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAIM.LEVYFORTERM", 1.25);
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

double ApacProjectClaimRater::rateLevyByRoute(const ApacProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAIM.LEVYBYROUTE", 1.10);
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

double ApacProjectClaimRater::rateCommissionForPeril(const ApacProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAIM.COMMISSIONFORPERIL", 0.95);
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

double ApacProjectClaimRater::rateDiscountByRoute(const ApacProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAIM.DISCOUNTBYROUTE", 1.00);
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

double ApacProjectClaimRater::rateDiscountByClass(const ApacProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAIM.DISCOUNTBYCLASS", 0.85);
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

double ApacProjectClaimRater::rateBrokerageByRoute(const ApacProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAIM.BROKERAGEBYROUTE", 0.95);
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

double ApacProjectClaimRater::rateLoading(const ApacProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAIM.LOADING", 0.85);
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

double ApacProjectClaimRater::rateDiscountForTerm(const ApacProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAIM.DISCOUNTFORTERM", 1.10);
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
