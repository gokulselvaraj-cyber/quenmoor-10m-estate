// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandClauseRater::InlandClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland clause");
    }
}

double InlandClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandClauseRater::baseRate(const InlandClauseInput& in) const {
    const double rate = lookup("INLAND_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> InlandClauseRater::validate(const InlandClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double InlandClauseRater::rateExcessForTerm(const InlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CLAUSE.EXCESSFORTERM", 1.10);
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

double InlandClauseRater::rateReserve(const InlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CLAUSE.RESERVE", 1.10);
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

double InlandClauseRater::rateLoadingByAge(const InlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CLAUSE.LOADINGBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandClauseRater::rateBrokerageByRoute(const InlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CLAUSE.BROKERAGEBYROUTE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandClauseRater::rateLoading(const InlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CLAUSE.LOADING", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandClauseRater::rateReserveByClass(const InlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CLAUSE.RESERVEBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandClauseRater::rateReserveForPeril(const InlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CLAUSE.RESERVEFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandClauseRater::rateLoadingByRoute(const InlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CLAUSE.LOADINGBYROUTE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandClauseRater::rateDiscountForPeril(const InlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CLAUSE.DISCOUNTFORPERIL", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandClauseRater::rateCommissionForTerm(const InlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CLAUSE.COMMISSIONFORTERM", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandClauseRater::rateDiscountByClass(const InlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CLAUSE.DISCOUNTBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandClauseRater::rateExcessForPeril(const InlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CLAUSE.EXCESSFORPERIL", 0.95);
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

double InlandClauseRater::rateCommissionByClass(const InlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CLAUSE.COMMISSIONBYCLASS", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
