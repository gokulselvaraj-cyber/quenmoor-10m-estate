// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullContainerRater::IberiaHullContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull container");
    }
}

double IberiaHullContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullContainerRater::baseRate(const IberiaHullContainerInput& in) const {
    const double rate = lookup("IBERIA_HULL_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaHullContainerRater::validate(const IberiaHullContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaHullContainerRater::rateCommissionForPeril(const IberiaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONTAINER.COMMISSIONFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullContainerRater::rateLoading(const IberiaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONTAINER.LOADING", 0.85);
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

double IberiaHullContainerRater::rateBrokerageByRoute(const IberiaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONTAINER.BROKERAGEBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullContainerRater::rateBrokerageForPeril(const IberiaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONTAINER.BROKERAGEFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullContainerRater::rateLevyForPeril(const IberiaHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CONTAINER.LEVYFORPERIL", 1.10);
    if (in.deductible_amount > 1000000) {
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
