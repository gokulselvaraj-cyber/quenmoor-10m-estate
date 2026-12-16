// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectClauseRater::AmerProjectClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project clause");
    }
}

double AmerProjectClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectClauseRater::baseRate(const AmerProjectClauseInput& in) const {
    const double rate = lookup("AMER_PROJECT_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerProjectClauseRater::validate(const AmerProjectClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerProjectClauseRater::rateLoading(const AmerProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CLAUSE.LOADING", 0.95);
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

double AmerProjectClauseRater::rateBrokerageForPeril(const AmerProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CLAUSE.BROKERAGEFORPERIL", 0.85);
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

double AmerProjectClauseRater::rateSurchargeByRoute(const AmerProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CLAUSE.SURCHARGEBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectClauseRater::rateLoadingForTerm(const AmerProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CLAUSE.LOADINGFORTERM", 1.25);
    if (in.net_amount > 1000000) {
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
