// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreStatementRater::ApacOffshoreStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore statement");
    }
}

double ApacOffshoreStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreStatementRater::baseRate(const ApacOffshoreStatementInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacOffshoreStatementRater::validate(const ApacOffshoreStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacOffshoreStatementRater::rateDiscount(const ApacOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_STATEMENT.DISCOUNT", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreStatementRater::rateDiscountByAge(const ApacOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_STATEMENT.DISCOUNTBYAGE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreStatementRater::rateBrokerageForTerm(const ApacOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_STATEMENT.BROKERAGEFORTERM", 1.25);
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

double ApacOffshoreStatementRater::rateCommission(const ApacOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_STATEMENT.COMMISSION", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreStatementRater::rateLevyByAge(const ApacOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_STATEMENT.LEVYBYAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreStatementRater::rateBrokerageByAge(const ApacOffshoreStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_STATEMENT.BROKERAGEBYAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
