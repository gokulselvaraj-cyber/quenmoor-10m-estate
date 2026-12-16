// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectClauseRater::NordicProjectClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project clause");
    }
}

double NordicProjectClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectClauseRater::baseRate(const NordicProjectClauseInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicProjectClauseRater::validate(const NordicProjectClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicProjectClauseRater::rateBrokerageForPeril(const NordicProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAUSE.BROKERAGEFORPERIL", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectClauseRater::rateDiscountForTerm(const NordicProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAUSE.DISCOUNTFORTERM", 1.00);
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

double NordicProjectClauseRater::rateReserve(const NordicProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAUSE.RESERVE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectClauseRater::rateBrokerageByAge(const NordicProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAUSE.BROKERAGEBYAGE", 1.10);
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

double NordicProjectClauseRater::rateCommissionByAge(const NordicProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAUSE.COMMISSIONBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectClauseRater::rateLevyByAge(const NordicProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAUSE.LEVYBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectClauseRater::rateExcessByClass(const NordicProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAUSE.EXCESSBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectClauseRater::rateLoadingByClass(const NordicProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CLAUSE.LOADINGBYCLASS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
