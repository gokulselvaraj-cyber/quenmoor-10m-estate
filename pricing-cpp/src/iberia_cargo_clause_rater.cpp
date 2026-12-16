// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoClauseRater::IberiaCargoClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo clause");
    }
}

double IberiaCargoClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoClauseRater::baseRate(const IberiaCargoClauseInput& in) const {
    const double rate = lookup("IBERIA_CARGO_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> IberiaCargoClauseRater::validate(const IberiaCargoClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaCargoClauseRater::rateBrokerageByClass(const IberiaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CLAUSE.BROKERAGEBYCLASS", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoClauseRater::rateLoadingByAge(const IberiaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CLAUSE.LOADINGBYAGE", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoClauseRater::rateCommissionByRoute(const IberiaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CLAUSE.COMMISSIONBYROUTE", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoClauseRater::rateCommissionForTerm(const IberiaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CLAUSE.COMMISSIONFORTERM", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoClauseRater::rateExcess(const IberiaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CLAUSE.EXCESS", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoClauseRater::rateExcessForTerm(const IberiaCargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CLAUSE.EXCESSFORTERM", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
