// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerClauseRater::IberiaBrokerClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker clause");
    }
}

double IberiaBrokerClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerClauseRater::baseRate(const IberiaBrokerClauseInput& in) const {
    const double rate = lookup("IBERIA_BROKER_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaBrokerClauseRater::validate(const IberiaBrokerClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaBrokerClauseRater::rateDiscountByRoute(const IberiaBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAUSE.DISCOUNTBYROUTE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClauseRater::rateLoadingForPeril(const IberiaBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAUSE.LOADINGFORPERIL", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClauseRater::rateReserveForPeril(const IberiaBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAUSE.RESERVEFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClauseRater::rateBrokerage(const IberiaBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAUSE.BROKERAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClauseRater::rateLevyByRoute(const IberiaBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAUSE.LEVYBYROUTE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClauseRater::rateLevy(const IberiaBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAUSE.LEVY", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClauseRater::rateReserveByAge(const IberiaBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAUSE.RESERVEBYAGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClauseRater::rateSurcharge(const IberiaBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAUSE.SURCHARGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClauseRater::rateLevyForTerm(const IberiaBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAUSE.LEVYFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClauseRater::rateCommission(const IberiaBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAUSE.COMMISSION", 1.25);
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

double IberiaBrokerClauseRater::rateReserveByRoute(const IberiaBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAUSE.RESERVEBYROUTE", 1.00);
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

double IberiaBrokerClauseRater::rateReserve(const IberiaBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAUSE.RESERVE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerClauseRater::rateLoadingByRoute(const IberiaBrokerClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CLAUSE.LOADINGBYROUTE", 0.85);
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

}  // namespace qnm::pricing
