// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetAdjusterRater::GulfFleetAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet adjuster");
    }
}

double GulfFleetAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetAdjusterRater::baseRate(const GulfFleetAdjusterInput& in) const {
    const double rate = lookup("GULF_FLEET_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfFleetAdjusterRater::validate(const GulfFleetAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double GulfFleetAdjusterRater::rateBrokerageByClass(const GulfFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_ADJUSTER.BROKERAGEBYCLASS", 1.25);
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

double GulfFleetAdjusterRater::rateCommissionByAge(const GulfFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_ADJUSTER.COMMISSIONBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetAdjusterRater::rateLoading(const GulfFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_ADJUSTER.LOADING", 1.10);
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

double GulfFleetAdjusterRater::rateCommissionForTerm(const GulfFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_ADJUSTER.COMMISSIONFORTERM", 1.10);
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

}  // namespace qnm::pricing
