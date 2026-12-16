// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectClauseRater::ApacProjectClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project clause");
    }
}

double ApacProjectClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectClauseRater::baseRate(const ApacProjectClauseInput& in) const {
    const double rate = lookup("APAC_PROJECT_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacProjectClauseRater::validate(const ApacProjectClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacProjectClauseRater::rateReserveByClass(const ApacProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAUSE.RESERVEBYCLASS", 1.10);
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

double ApacProjectClauseRater::rateBrokerageForTerm(const ApacProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAUSE.BROKERAGEFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectClauseRater::rateDiscountByClass(const ApacProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAUSE.DISCOUNTBYCLASS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectClauseRater::rateCommissionForTerm(const ApacProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAUSE.COMMISSIONFORTERM", 1.10);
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

double ApacProjectClauseRater::rateReserveForTerm(const ApacProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CLAUSE.RESERVEFORTERM", 1.25);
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
