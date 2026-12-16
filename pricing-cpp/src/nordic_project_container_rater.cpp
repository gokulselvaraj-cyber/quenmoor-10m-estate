// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectContainerRater::NordicProjectContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project container");
    }
}

double NordicProjectContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectContainerRater::baseRate(const NordicProjectContainerInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicProjectContainerRater::validate(const NordicProjectContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicProjectContainerRater::rateSurchargeByAge(const NordicProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CONTAINER.SURCHARGEBYAGE", 1.10);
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

double NordicProjectContainerRater::rateSurchargeForPeril(const NordicProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CONTAINER.SURCHARGEFORPERIL", 1.25);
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

double NordicProjectContainerRater::rateLoadingByAge(const NordicProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CONTAINER.LOADINGBYAGE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectContainerRater::rateReserve(const NordicProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CONTAINER.RESERVE", 0.85);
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

double NordicProjectContainerRater::rateExcess(const NordicProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CONTAINER.EXCESS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectContainerRater::rateExcessByAge(const NordicProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CONTAINER.EXCESSBYAGE", 0.85);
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

}  // namespace qnm::pricing
