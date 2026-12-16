// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectClauseRater::IberiaProjectClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project clause");
    }
}

double IberiaProjectClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectClauseRater::baseRate(const IberiaProjectClauseInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaProjectClauseRater::validate(const IberiaProjectClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double IberiaProjectClauseRater::rateSurchargeByClass(const IberiaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAUSE.SURCHARGEBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectClauseRater::rateExcessByClass(const IberiaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAUSE.EXCESSBYCLASS", 1.10);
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

double IberiaProjectClauseRater::rateLoading(const IberiaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAUSE.LOADING", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectClauseRater::rateExcess(const IberiaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAUSE.EXCESS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectClauseRater::rateReserve(const IberiaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAUSE.RESERVE", 1.10);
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

double IberiaProjectClauseRater::rateLoadingForTerm(const IberiaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAUSE.LOADINGFORTERM", 0.85);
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

double IberiaProjectClauseRater::rateSurchargeForPeril(const IberiaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAUSE.SURCHARGEFORPERIL", 0.85);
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

double IberiaProjectClauseRater::rateExcessByRoute(const IberiaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAUSE.EXCESSBYROUTE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectClauseRater::rateLevyByRoute(const IberiaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAUSE.LEVYBYROUTE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectClauseRater::rateDiscountByClass(const IberiaProjectClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAUSE.DISCOUNTBYCLASS", 0.85);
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

}  // namespace qnm::pricing
