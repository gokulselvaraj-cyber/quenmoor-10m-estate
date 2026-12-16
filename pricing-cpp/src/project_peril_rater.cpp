// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectPerilRater::ProjectPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project peril");
    }
}

double ProjectPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectPerilRater::baseRate(const ProjectPerilInput& in) const {
    const double rate = lookup("PROJECT_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ProjectPerilRater::validate(const ProjectPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ProjectPerilRater::rateDiscountByRoute(const ProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_PERIL.DISCOUNTBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectPerilRater::rateBrokerageByAge(const ProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_PERIL.BROKERAGEBYAGE", 0.85);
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

double ProjectPerilRater::rateLoading(const ProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_PERIL.LOADING", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectPerilRater::rateReserveForPeril(const ProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_PERIL.RESERVEFORPERIL", 0.95);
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
