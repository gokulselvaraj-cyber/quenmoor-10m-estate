// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetClauseRater::FleetClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet clause");
    }
}

double FleetClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetClauseRater::baseRate(const FleetClauseInput& in) const {
    const double rate = lookup("FLEET_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> FleetClauseRater::validate(const FleetClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double FleetClauseRater::rateReserve(const FleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAUSE.RESERVE", 1.00);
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

double FleetClauseRater::rateLoadingForTerm(const FleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAUSE.LOADINGFORTERM", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetClauseRater::rateLevyByClass(const FleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAUSE.LEVYBYCLASS", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetClauseRater::rateReserveByAge(const FleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAUSE.RESERVEBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetClauseRater::rateDiscountForPeril(const FleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAUSE.DISCOUNTFORPERIL", 1.25);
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

double FleetClauseRater::rateReserveForPeril(const FleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAUSE.RESERVEFORPERIL", 0.85);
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

double FleetClauseRater::rateSurchargeByRoute(const FleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAUSE.SURCHARGEBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetClauseRater::rateExcessForTerm(const FleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CLAUSE.EXCESSFORTERM", 0.85);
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
