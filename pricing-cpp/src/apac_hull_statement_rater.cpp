// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullStatementRater::ApacHullStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull statement");
    }
}

double ApacHullStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullStatementRater::baseRate(const ApacHullStatementInput& in) const {
    const double rate = lookup("APAC_HULL_STATEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacHullStatementRater::validate(const ApacHullStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacHullStatementRater::rateLevyForPeril(const ApacHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_STATEMENT.LEVYFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullStatementRater::rateLoading(const ApacHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_STATEMENT.LOADING", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullStatementRater::rateReserveByClass(const ApacHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_STATEMENT.RESERVEBYCLASS", 1.00);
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

double ApacHullStatementRater::rateExcessByRoute(const ApacHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_STATEMENT.EXCESSBYROUTE", 1.25);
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

double ApacHullStatementRater::rateLoadingByAge(const ApacHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_STATEMENT.LOADINGBYAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullStatementRater::rateDiscountByAge(const ApacHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_STATEMENT.DISCOUNTBYAGE", 1.25);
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

double ApacHullStatementRater::rateDiscount(const ApacHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_STATEMENT.DISCOUNT", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullStatementRater::rateBrokerageForTerm(const ApacHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_STATEMENT.BROKERAGEFORTERM", 1.10);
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

double ApacHullStatementRater::rateExcessByAge(const ApacHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_STATEMENT.EXCESSBYAGE", 1.10);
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

}  // namespace qnm::pricing
