// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoClauseRater::CargoClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo clause");
    }
}

double CargoClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoClauseRater::baseRate(const CargoClauseInput& in) const {
    const double rate = lookup("CARGO_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> CargoClauseRater::validate(const CargoClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double CargoClauseRater::rateCommissionForTerm(const CargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CLAUSE.COMMISSIONFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoClauseRater::rateBrokerageForTerm(const CargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CLAUSE.BROKERAGEFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoClauseRater::rateLoading(const CargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CLAUSE.LOADING", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoClauseRater::rateDiscountForPeril(const CargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CLAUSE.DISCOUNTFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoClauseRater::rateDiscountForTerm(const CargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CLAUSE.DISCOUNTFORTERM", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoClauseRater::rateDiscountByAge(const CargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CLAUSE.DISCOUNTBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoClauseRater::rateLoadingByAge(const CargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CLAUSE.LOADINGBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoClauseRater::rateLoadingByClass(const CargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CLAUSE.LOADINGBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoClauseRater::rateExcessByClass(const CargoClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CLAUSE.EXCESSBYCLASS", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
