// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreExclusionRater::OffshoreExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore exclusion");
    }
}

double OffshoreExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreExclusionRater::baseRate(const OffshoreExclusionInput& in) const {
    const double rate = lookup("OFFSHORE_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> OffshoreExclusionRater::validate(const OffshoreExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double OffshoreExclusionRater::rateDiscountForTerm(const OffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXCLUSION.DISCOUNTFORTERM", 0.95);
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

double OffshoreExclusionRater::rateBrokerageByRoute(const OffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXCLUSION.BROKERAGEBYROUTE", 0.85);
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

double OffshoreExclusionRater::rateExcessByClass(const OffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXCLUSION.EXCESSBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreExclusionRater::rateLevyByRoute(const OffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXCLUSION.LEVYBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreExclusionRater::rateLoadingByRoute(const OffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXCLUSION.LOADINGBYROUTE", 1.00);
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

double OffshoreExclusionRater::rateBrokerageForTerm(const OffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXCLUSION.BROKERAGEFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
