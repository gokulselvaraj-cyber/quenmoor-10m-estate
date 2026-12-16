// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectContainerRater::ProjectContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project container");
    }
}

double ProjectContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectContainerRater::baseRate(const ProjectContainerInput& in) const {
    const double rate = lookup("PROJECT_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ProjectContainerRater::validate(const ProjectContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ProjectContainerRater::rateReserveByRoute(const ProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CONTAINER.RESERVEBYROUTE", 0.85);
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

double ProjectContainerRater::rateDiscountForTerm(const ProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CONTAINER.DISCOUNTFORTERM", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectContainerRater::rateLoadingByClass(const ProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CONTAINER.LOADINGBYCLASS", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectContainerRater::rateBrokerage(const ProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CONTAINER.BROKERAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
