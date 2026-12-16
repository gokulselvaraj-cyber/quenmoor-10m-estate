// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullClauseRater::NordicHullClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull clause");
    }
}

double NordicHullClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullClauseRater::baseRate(const NordicHullClauseInput& in) const {
    const double rate = lookup("NORDIC_HULL_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicHullClauseRater::validate(const NordicHullClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicHullClauseRater::rateDiscount(const NordicHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAUSE.DISCOUNT", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullClauseRater::rateLoadingByRoute(const NordicHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAUSE.LOADINGBYROUTE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullClauseRater::rateBrokerageForPeril(const NordicHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAUSE.BROKERAGEFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullClauseRater::rateCommissionByRoute(const NordicHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAUSE.COMMISSIONBYROUTE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullClauseRater::rateDiscountForTerm(const NordicHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAUSE.DISCOUNTFORTERM", 0.85);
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

double NordicHullClauseRater::rateSurcharge(const NordicHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAUSE.SURCHARGE", 0.85);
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

double NordicHullClauseRater::rateDiscountByAge(const NordicHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAUSE.DISCOUNTBYAGE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullClauseRater::rateExcess(const NordicHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAUSE.EXCESS", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
