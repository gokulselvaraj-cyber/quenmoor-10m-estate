// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_offshore_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaOffshoreStatementRater::IberiaOffshoreStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia offshore statement");
    }
}

double IberiaOffshoreStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaOffshoreStatementRater::baseRate(const IberiaOffshoreStatementInput& in) const {
    const double rate = lookup("IBERIA_OFFSHORE_STATEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaOffshoreStatementRater::validate(const IberiaOffshoreStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double IberiaOffshoreStatementRater::rateSurchargeByRoute(const IberiaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_STATEMENT.SURCHARGEBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreStatementRater::rateCommissionForPeril(const IberiaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_STATEMENT.COMMISSIONFORPERIL", 1.00);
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

double IberiaOffshoreStatementRater::rateReserve(const IberiaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_STATEMENT.RESERVE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreStatementRater::rateCommissionByClass(const IberiaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_STATEMENT.COMMISSIONBYCLASS", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreStatementRater::rateLevyByClass(const IberiaOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_STATEMENT.LEVYBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
