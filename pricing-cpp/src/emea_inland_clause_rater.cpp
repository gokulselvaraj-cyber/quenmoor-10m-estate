// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandClauseRater::EmeaInlandClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland clause");
    }
}

double EmeaInlandClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandClauseRater::baseRate(const EmeaInlandClauseInput& in) const {
    const double rate = lookup("EMEA_INLAND_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaInlandClauseRater::validate(const EmeaInlandClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaInlandClauseRater::rateBrokerage(const EmeaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CLAUSE.BROKERAGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandClauseRater::rateReserveByAge(const EmeaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CLAUSE.RESERVEBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandClauseRater::rateBrokerageForPeril(const EmeaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CLAUSE.BROKERAGEFORPERIL", 1.00);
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

double EmeaInlandClauseRater::rateLoading(const EmeaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CLAUSE.LOADING", 1.00);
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

double EmeaInlandClauseRater::rateReserveByRoute(const EmeaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CLAUSE.RESERVEBYROUTE", 1.10);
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

double EmeaInlandClauseRater::rateLevyByRoute(const EmeaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CLAUSE.LEVYBYROUTE", 1.25);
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

double EmeaInlandClauseRater::rateExcessForPeril(const EmeaInlandClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CLAUSE.EXCESSFORPERIL", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
