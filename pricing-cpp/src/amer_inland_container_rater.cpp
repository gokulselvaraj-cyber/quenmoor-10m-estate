// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandContainerRater::AmerInlandContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland container");
    }
}

double AmerInlandContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandContainerRater::baseRate(const AmerInlandContainerInput& in) const {
    const double rate = lookup("AMER_INLAND_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerInlandContainerRater::validate(const AmerInlandContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerInlandContainerRater::rateLoading(const AmerInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONTAINER.LOADING", 1.25);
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

double AmerInlandContainerRater::rateExcessByRoute(const AmerInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONTAINER.EXCESSBYROUTE", 0.85);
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

double AmerInlandContainerRater::rateExcessForTerm(const AmerInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONTAINER.EXCESSFORTERM", 1.10);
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

double AmerInlandContainerRater::rateExcessForPeril(const AmerInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONTAINER.EXCESSFORPERIL", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandContainerRater::rateExcess(const AmerInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONTAINER.EXCESS", 1.10);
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

double AmerInlandContainerRater::rateReserveByClass(const AmerInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONTAINER.RESERVEBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandContainerRater::rateLevyByClass(const AmerInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONTAINER.LEVYBYCLASS", 0.95);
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

double AmerInlandContainerRater::rateBrokerageByAge(const AmerInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CONTAINER.BROKERAGEBYAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
