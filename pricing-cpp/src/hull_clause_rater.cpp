// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullClauseRater::HullClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull clause");
    }
}

double HullClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullClauseRater::baseRate(const HullClauseInput& in) const {
    const double rate = lookup("HULL_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> HullClauseRater::validate(const HullClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double HullClauseRater::rateCommissionForTerm(const HullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CLAUSE.COMMISSIONFORTERM", 1.10);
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

double HullClauseRater::rateDiscountByAge(const HullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CLAUSE.DISCOUNTBYAGE", 1.25);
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

double HullClauseRater::rateCommission(const HullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CLAUSE.COMMISSION", 1.00);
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

double HullClauseRater::rateDiscountForPeril(const HullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CLAUSE.DISCOUNTFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullClauseRater::rateSurchargeForPeril(const HullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CLAUSE.SURCHARGEFORPERIL", 1.25);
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

double HullClauseRater::rateSurcharge(const HullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CLAUSE.SURCHARGE", 0.85);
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

double HullClauseRater::rateLoadingByAge(const HullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CLAUSE.LOADINGBYAGE", 0.95);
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

double HullClauseRater::rateSurchargeByAge(const HullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CLAUSE.SURCHARGEBYAGE", 1.25);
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

double HullClauseRater::rateDiscountByRoute(const HullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CLAUSE.DISCOUNTBYROUTE", 0.95);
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

double HullClauseRater::rateExcessByClass(const HullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CLAUSE.EXCESSBYCLASS", 0.85);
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

double HullClauseRater::rateLevyForPeril(const HullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CLAUSE.LEVYFORPERIL", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
