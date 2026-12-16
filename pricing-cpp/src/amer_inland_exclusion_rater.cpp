// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandExclusionRater::AmerInlandExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland exclusion");
    }
}

double AmerInlandExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandExclusionRater::baseRate(const AmerInlandExclusionInput& in) const {
    const double rate = lookup("AMER_INLAND_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerInlandExclusionRater::validate(const AmerInlandExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerInlandExclusionRater::rateLevyByRoute(const AmerInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCLUSION.LEVYBYROUTE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExclusionRater::rateLevy(const AmerInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCLUSION.LEVY", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExclusionRater::rateExcessByAge(const AmerInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCLUSION.EXCESSBYAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExclusionRater::rateExcessByClass(const AmerInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCLUSION.EXCESSBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExclusionRater::rateBrokerageByRoute(const AmerInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCLUSION.BROKERAGEBYROUTE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExclusionRater::rateSurcharge(const AmerInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCLUSION.SURCHARGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExclusionRater::rateDiscountForPeril(const AmerInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCLUSION.DISCOUNTFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExclusionRater::rateBrokerageByAge(const AmerInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCLUSION.BROKERAGEBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExclusionRater::rateBrokerageForTerm(const AmerInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCLUSION.BROKERAGEFORTERM", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExclusionRater::rateLoadingByClass(const AmerInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCLUSION.LOADINGBYCLASS", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExclusionRater::rateLoadingByRoute(const AmerInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCLUSION.LOADINGBYROUTE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExclusionRater::rateBrokerage(const AmerInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCLUSION.BROKERAGE", 1.00);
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

}  // namespace qnm::pricing
