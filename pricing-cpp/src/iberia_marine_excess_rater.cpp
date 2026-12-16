// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineExcessRater::IberiaMarineExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine excess");
    }
}

double IberiaMarineExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineExcessRater::baseRate(const IberiaMarineExcessInput& in) const {
    const double rate = lookup("IBERIA_MARINE_EXCESS.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaMarineExcessRater::validate(const IberiaMarineExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaMarineExcessRater::rateExcessByClass(const IberiaMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCESS.EXCESSBYCLASS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineExcessRater::rateBrokerageByClass(const IberiaMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCESS.BROKERAGEBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineExcessRater::rateReserveForPeril(const IberiaMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCESS.RESERVEFORPERIL", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineExcessRater::rateDiscountForPeril(const IberiaMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCESS.DISCOUNTFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineExcessRater::rateLoadingByRoute(const IberiaMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_EXCESS.LOADINGBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
