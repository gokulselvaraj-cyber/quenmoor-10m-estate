// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullStatementRater::NordicHullStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull statement");
    }
}

double NordicHullStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullStatementRater::baseRate(const NordicHullStatementInput& in) const {
    const double rate = lookup("NORDIC_HULL_STATEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicHullStatementRater::validate(const NordicHullStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicHullStatementRater::rateDiscountForPeril(const NordicHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_STATEMENT.DISCOUNTFORPERIL", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullStatementRater::rateLoadingByRoute(const NordicHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_STATEMENT.LOADINGBYROUTE", 0.95);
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

double NordicHullStatementRater::rateDiscountByAge(const NordicHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_STATEMENT.DISCOUNTBYAGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullStatementRater::rateExcess(const NordicHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_STATEMENT.EXCESS", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullStatementRater::rateReserveByAge(const NordicHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_STATEMENT.RESERVEBYAGE", 1.25);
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

double NordicHullStatementRater::rateLevyForPeril(const NordicHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_STATEMENT.LEVYFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullStatementRater::rateExcessByRoute(const NordicHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_STATEMENT.EXCESSBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullStatementRater::rateBrokerageForPeril(const NordicHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_STATEMENT.BROKERAGEFORPERIL", 0.95);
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

double NordicHullStatementRater::rateSurchargeByAge(const NordicHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_STATEMENT.SURCHARGEBYAGE", 0.85);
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

double NordicHullStatementRater::rateDiscountByClass(const NordicHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_STATEMENT.DISCOUNTBYCLASS", 0.85);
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

double NordicHullStatementRater::rateReserveByClass(const NordicHullStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_STATEMENT.RESERVEBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
