// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullClauseRater::IberiaHullClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull clause");
    }
}

double IberiaHullClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullClauseRater::baseRate(const IberiaHullClauseInput& in) const {
    const double rate = lookup("IBERIA_HULL_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaHullClauseRater::validate(const IberiaHullClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaHullClauseRater::rateExcessByAge(const IberiaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAUSE.EXCESSBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullClauseRater::rateLevy(const IberiaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAUSE.LEVY", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullClauseRater::rateLoadingByClass(const IberiaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAUSE.LOADINGBYCLASS", 1.00);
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

double IberiaHullClauseRater::rateCommissionByRoute(const IberiaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAUSE.COMMISSIONBYROUTE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullClauseRater::rateReserveForTerm(const IberiaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAUSE.RESERVEFORTERM", 0.85);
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

double IberiaHullClauseRater::rateCommission(const IberiaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAUSE.COMMISSION", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullClauseRater::rateBrokerageByClass(const IberiaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_CLAUSE.BROKERAGEBYCLASS", 0.85);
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
