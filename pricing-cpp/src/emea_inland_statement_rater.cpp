// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandStatementRater::EmeaInlandStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland statement");
    }
}

double EmeaInlandStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandStatementRater::baseRate(const EmeaInlandStatementInput& in) const {
    const double rate = lookup("EMEA_INLAND_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaInlandStatementRater::validate(const EmeaInlandStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaInlandStatementRater::rateExcessByClass(const EmeaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_STATEMENT.EXCESSBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandStatementRater::rateDiscountByRoute(const EmeaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_STATEMENT.DISCOUNTBYROUTE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandStatementRater::rateSurchargeByClass(const EmeaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_STATEMENT.SURCHARGEBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandStatementRater::rateLoading(const EmeaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_STATEMENT.LOADING", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandStatementRater::rateLoadingForTerm(const EmeaInlandStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_STATEMENT.LOADINGFORTERM", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
