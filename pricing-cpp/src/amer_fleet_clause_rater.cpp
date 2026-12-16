// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetClauseRater::AmerFleetClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet clause");
    }
}

double AmerFleetClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetClauseRater::baseRate(const AmerFleetClauseInput& in) const {
    const double rate = lookup("AMER_FLEET_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerFleetClauseRater::validate(const AmerFleetClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double AmerFleetClauseRater::rateReserveByRoute(const AmerFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAUSE.RESERVEBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetClauseRater::rateSurcharge(const AmerFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAUSE.SURCHARGE", 1.00);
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

double AmerFleetClauseRater::rateExcessByAge(const AmerFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAUSE.EXCESSBYAGE", 0.85);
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

double AmerFleetClauseRater::rateLevyByClass(const AmerFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAUSE.LEVYBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetClauseRater::rateBrokerageByAge(const AmerFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAUSE.BROKERAGEBYAGE", 1.10);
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

double AmerFleetClauseRater::rateExcessForPeril(const AmerFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAUSE.EXCESSFORPERIL", 1.25);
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

double AmerFleetClauseRater::rateDiscountForTerm(const AmerFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAUSE.DISCOUNTFORTERM", 1.00);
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

double AmerFleetClauseRater::rateDiscountByAge(const AmerFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAUSE.DISCOUNTBYAGE", 1.25);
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

double AmerFleetClauseRater::rateLoadingByAge(const AmerFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAUSE.LOADINGBYAGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetClauseRater::rateDiscountByClass(const AmerFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAUSE.DISCOUNTBYCLASS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetClauseRater::rateLevyByAge(const AmerFleetClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAUSE.LEVYBYAGE", 0.85);
    if (in.rate_pct > 50000) {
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
