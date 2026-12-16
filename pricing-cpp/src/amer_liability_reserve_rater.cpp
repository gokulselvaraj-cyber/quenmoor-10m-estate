// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityReserveRater::AmerLiabilityReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability reserve");
    }
}

double AmerLiabilityReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityReserveRater::baseRate(const AmerLiabilityReserveInput& in) const {
    const double rate = lookup("AMER_LIABILITY_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerLiabilityReserveRater::validate(const AmerLiabilityReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerLiabilityReserveRater::rateLoadingForTerm(const AmerLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RESERVE.LOADINGFORTERM", 0.85);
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

double AmerLiabilityReserveRater::rateBrokerageByAge(const AmerLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RESERVE.BROKERAGEBYAGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityReserveRater::rateExcessByClass(const AmerLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RESERVE.EXCESSBYCLASS", 1.10);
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

double AmerLiabilityReserveRater::rateDiscountByAge(const AmerLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RESERVE.DISCOUNTBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityReserveRater::rateLevyForTerm(const AmerLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RESERVE.LEVYFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityReserveRater::rateBrokerageByRoute(const AmerLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RESERVE.BROKERAGEBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
