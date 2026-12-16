// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitStatementRater::ApacTransitStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit statement");
    }
}

double ApacTransitStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitStatementRater::baseRate(const ApacTransitStatementInput& in) const {
    const double rate = lookup("APAC_TRANSIT_STATEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacTransitStatementRater::validate(const ApacTransitStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacTransitStatementRater::rateExcessByClass(const ApacTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_STATEMENT.EXCESSBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitStatementRater::rateLoadingForPeril(const ApacTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_STATEMENT.LOADINGFORPERIL", 0.85);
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

double ApacTransitStatementRater::rateLevyForTerm(const ApacTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_STATEMENT.LEVYFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitStatementRater::rateReserve(const ApacTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_STATEMENT.RESERVE", 0.85);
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

double ApacTransitStatementRater::rateDiscountByClass(const ApacTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_STATEMENT.DISCOUNTBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitStatementRater::rateExcessByRoute(const ApacTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_STATEMENT.EXCESSBYROUTE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitStatementRater::rateExcessForTerm(const ApacTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_STATEMENT.EXCESSFORTERM", 0.95);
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

double ApacTransitStatementRater::rateCommissionByAge(const ApacTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_STATEMENT.COMMISSIONBYAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitStatementRater::rateBrokerageForTerm(const ApacTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_STATEMENT.BROKERAGEFORTERM", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitStatementRater::rateCommission(const ApacTransitStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_STATEMENT.COMMISSION", 0.85);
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

}  // namespace qnm::pricing
