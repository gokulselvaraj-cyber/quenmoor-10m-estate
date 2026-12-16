// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitStatementRater::AmerTransitStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit statement");
    }
}

double AmerTransitStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitStatementRater::baseRate(const AmerTransitStatementInput& in) const {
    const double rate = lookup("AMER_TRANSIT_STATEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerTransitStatementRater::validate(const AmerTransitStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerTransitStatementRater::rateLoadingByAge(const AmerTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_STATEMENT.LOADINGBYAGE", 0.95);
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

double AmerTransitStatementRater::rateSurchargeByRoute(const AmerTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_STATEMENT.SURCHARGEBYROUTE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitStatementRater::rateReserveByRoute(const AmerTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_STATEMENT.RESERVEBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitStatementRater::rateCommissionByAge(const AmerTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_STATEMENT.COMMISSIONBYAGE", 0.95);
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

double AmerTransitStatementRater::rateReserve(const AmerTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_STATEMENT.RESERVE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitStatementRater::rateBrokerageByClass(const AmerTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_STATEMENT.BROKERAGEBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitStatementRater::rateDiscountByAge(const AmerTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_STATEMENT.DISCOUNTBYAGE", 1.00);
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

double AmerTransitStatementRater::rateExcessForPeril(const AmerTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_STATEMENT.EXCESSFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitStatementRater::rateDiscountForPeril(const AmerTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_STATEMENT.DISCOUNTFORPERIL", 1.00);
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

}  // namespace qnm::pricing
