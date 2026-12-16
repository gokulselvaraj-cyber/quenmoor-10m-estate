// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectClauseRater::ProjectClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project clause");
    }
}

double ProjectClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectClauseRater::baseRate(const ProjectClauseInput& in) const {
    const double rate = lookup("PROJECT_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ProjectClauseRater::validate(const ProjectClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ProjectClauseRater::rateReserveByAge(const ProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAUSE.RESERVEBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectClauseRater::rateCommission(const ProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAUSE.COMMISSION", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectClauseRater::rateReserveByRoute(const ProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAUSE.RESERVEBYROUTE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectClauseRater::rateBrokerageByClass(const ProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAUSE.BROKERAGEBYCLASS", 0.95);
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

double ProjectClauseRater::rateLoadingForTerm(const ProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAUSE.LOADINGFORTERM", 0.95);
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

double ProjectClauseRater::rateExcess(const ProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAUSE.EXCESS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
