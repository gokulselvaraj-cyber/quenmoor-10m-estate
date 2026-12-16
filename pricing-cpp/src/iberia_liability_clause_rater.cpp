// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityClauseRater::IberiaLiabilityClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability clause");
    }
}

double IberiaLiabilityClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityClauseRater::baseRate(const IberiaLiabilityClauseInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaLiabilityClauseRater::validate(const IberiaLiabilityClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaLiabilityClauseRater::rateExcessByRoute(const IberiaLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CLAUSE.EXCESSBYROUTE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityClauseRater::rateCommissionForPeril(const IberiaLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CLAUSE.COMMISSIONFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityClauseRater::rateDiscountByRoute(const IberiaLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CLAUSE.DISCOUNTBYROUTE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityClauseRater::rateLevyByRoute(const IberiaLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CLAUSE.LEVYBYROUTE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityClauseRater::rateSurchargeForPeril(const IberiaLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CLAUSE.SURCHARGEFORPERIL", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
