// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityStatementRater::NordicLiabilityStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability statement");
    }
}

double NordicLiabilityStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityStatementRater::baseRate(const NordicLiabilityStatementInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicLiabilityStatementRater::validate(const NordicLiabilityStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicLiabilityStatementRater::rateLevyByRoute(const NordicLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_STATEMENT.LEVYBYROUTE", 1.00);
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

double NordicLiabilityStatementRater::rateLoadingByRoute(const NordicLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_STATEMENT.LOADINGBYROUTE", 1.10);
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

double NordicLiabilityStatementRater::rateLevyForPeril(const NordicLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_STATEMENT.LEVYFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityStatementRater::rateExcessByAge(const NordicLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_STATEMENT.EXCESSBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityStatementRater::rateCommissionForPeril(const NordicLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_STATEMENT.COMMISSIONFORPERIL", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityStatementRater::rateReserve(const NordicLiabilityStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_STATEMENT.RESERVE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
