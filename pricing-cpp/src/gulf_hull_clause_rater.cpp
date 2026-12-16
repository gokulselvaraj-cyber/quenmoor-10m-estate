// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullClauseRater::GulfHullClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull clause");
    }
}

double GulfHullClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullClauseRater::baseRate(const GulfHullClauseInput& in) const {
    const double rate = lookup("GULF_HULL_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfHullClauseRater::validate(const GulfHullClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double GulfHullClauseRater::rateDiscountByClass(const GulfHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAUSE.DISCOUNTBYCLASS", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullClauseRater::rateCommissionByClass(const GulfHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAUSE.COMMISSIONBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullClauseRater::rateLevyByAge(const GulfHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAUSE.LEVYBYAGE", 1.10);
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

double GulfHullClauseRater::rateBrokerageForTerm(const GulfHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAUSE.BROKERAGEFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullClauseRater::rateDiscountByRoute(const GulfHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAUSE.DISCOUNTBYROUTE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullClauseRater::rateReserveByClass(const GulfHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAUSE.RESERVEBYCLASS", 1.25);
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

double GulfHullClauseRater::rateCommissionByAge(const GulfHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAUSE.COMMISSIONBYAGE", 0.95);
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

double GulfHullClauseRater::rateBrokerageForPeril(const GulfHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAUSE.BROKERAGEFORPERIL", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullClauseRater::rateBrokerageByClass(const GulfHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAUSE.BROKERAGEBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullClauseRater::rateSurchargeForPeril(const GulfHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAUSE.SURCHARGEFORPERIL", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullClauseRater::rateReserveForPeril(const GulfHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_CLAUSE.RESERVEFORPERIL", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
