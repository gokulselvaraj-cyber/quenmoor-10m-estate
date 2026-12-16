// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetStatementRater::IberiaFleetStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet statement");
    }
}

double IberiaFleetStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetStatementRater::baseRate(const IberiaFleetStatementInput& in) const {
    const double rate = lookup("IBERIA_FLEET_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaFleetStatementRater::validate(const IberiaFleetStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaFleetStatementRater::rateSurchargeByRoute(const IberiaFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_STATEMENT.SURCHARGEBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetStatementRater::rateLoadingForTerm(const IberiaFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_STATEMENT.LOADINGFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetStatementRater::rateLoadingByRoute(const IberiaFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_STATEMENT.LOADINGBYROUTE", 0.85);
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

double IberiaFleetStatementRater::rateBrokerageByClass(const IberiaFleetStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_STATEMENT.BROKERAGEBYCLASS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
