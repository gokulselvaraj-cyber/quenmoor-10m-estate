// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectContainerRater::AmerProjectContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project container");
    }
}

double AmerProjectContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectContainerRater::baseRate(const AmerProjectContainerInput& in) const {
    const double rate = lookup("AMER_PROJECT_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerProjectContainerRater::validate(const AmerProjectContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerProjectContainerRater::rateLevy(const AmerProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONTAINER.LEVY", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectContainerRater::rateSurchargeByAge(const AmerProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONTAINER.SURCHARGEBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectContainerRater::rateReserve(const AmerProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONTAINER.RESERVE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectContainerRater::rateLoading(const AmerProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONTAINER.LOADING", 1.25);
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

double AmerProjectContainerRater::rateExcessByAge(const AmerProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONTAINER.EXCESSBYAGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectContainerRater::rateLevyByClass(const AmerProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONTAINER.LEVYBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectContainerRater::rateBrokerageForTerm(const AmerProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONTAINER.BROKERAGEFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectContainerRater::rateDiscountForTerm(const AmerProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONTAINER.DISCOUNTFORTERM", 1.10);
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

double AmerProjectContainerRater::rateSurchargeByClass(const AmerProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONTAINER.SURCHARGEBYCLASS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectContainerRater::rateReserveForPeril(const AmerProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONTAINER.RESERVEFORPERIL", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectContainerRater::rateSurchargeByRoute(const AmerProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONTAINER.SURCHARGEBYROUTE", 1.10);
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

double AmerProjectContainerRater::rateLoadingByClass(const AmerProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CONTAINER.LOADINGBYCLASS", 0.85);
    if (in.container_count > 1000) {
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
