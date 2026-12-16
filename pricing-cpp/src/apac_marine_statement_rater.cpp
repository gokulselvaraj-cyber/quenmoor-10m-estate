// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineStatementRater::ApacMarineStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine statement");
    }
}

double ApacMarineStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineStatementRater::baseRate(const ApacMarineStatementInput& in) const {
    const double rate = lookup("APAC_MARINE_STATEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacMarineStatementRater::validate(const ApacMarineStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacMarineStatementRater::rateLevyByRoute(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.LEVYBYROUTE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineStatementRater::rateCommissionByClass(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.COMMISSIONBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineStatementRater::rateBrokerageByRoute(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.BROKERAGEBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineStatementRater::rateDiscountForTerm(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.DISCOUNTFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineStatementRater::rateDiscountByAge(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.DISCOUNTBYAGE", 1.10);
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

double ApacMarineStatementRater::rateLoadingByRoute(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.LOADINGBYROUTE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineStatementRater::rateLoadingByClass(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.LOADINGBYCLASS", 1.25);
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

double ApacMarineStatementRater::rateSurchargeByRoute(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.SURCHARGEBYROUTE", 0.95);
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

double ApacMarineStatementRater::rateCommissionByRoute(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.COMMISSIONBYROUTE", 1.25);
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

double ApacMarineStatementRater::rateBrokerageByClass(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.BROKERAGEBYCLASS", 0.95);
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

double ApacMarineStatementRater::rateLevyByAge(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.LEVYBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineStatementRater::rateExcess(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.EXCESS", 0.85);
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

double ApacMarineStatementRater::rateExcessByRoute(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.EXCESSBYROUTE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineStatementRater::rateBrokerageForTerm(const ApacMarineStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_STATEMENT.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
