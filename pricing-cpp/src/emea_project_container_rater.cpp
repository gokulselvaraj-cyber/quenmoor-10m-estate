// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectContainerRater::EmeaProjectContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project container");
    }
}

double EmeaProjectContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectContainerRater::baseRate(const EmeaProjectContainerInput& in) const {
    const double rate = lookup("EMEA_PROJECT_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaProjectContainerRater::validate(const EmeaProjectContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaProjectContainerRater::rateLoadingByClass(const EmeaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CONTAINER.LOADINGBYCLASS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectContainerRater::rateLoadingForTerm(const EmeaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CONTAINER.LOADINGFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectContainerRater::rateExcessByClass(const EmeaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CONTAINER.EXCESSBYCLASS", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectContainerRater::rateLevyByAge(const EmeaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CONTAINER.LEVYBYAGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectContainerRater::rateBrokerageForPeril(const EmeaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CONTAINER.BROKERAGEFORPERIL", 0.85);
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

double EmeaProjectContainerRater::rateExcessForTerm(const EmeaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CONTAINER.EXCESSFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectContainerRater::rateSurchargeByRoute(const EmeaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CONTAINER.SURCHARGEBYROUTE", 0.85);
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

}  // namespace qnm::pricing
