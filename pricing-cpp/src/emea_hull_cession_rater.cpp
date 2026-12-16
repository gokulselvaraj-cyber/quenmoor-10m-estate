// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullCessionRater::EmeaHullCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull cession");
    }
}

double EmeaHullCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullCessionRater::baseRate(const EmeaHullCessionInput& in) const {
    const double rate = lookup("EMEA_HULL_CESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaHullCessionRater::validate(const EmeaHullCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaHullCessionRater::rateCommissionForTerm(const EmeaHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CESSION.COMMISSIONFORTERM", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCessionRater::rateLevyByAge(const EmeaHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CESSION.LEVYBYAGE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCessionRater::rateLoadingByRoute(const EmeaHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CESSION.LOADINGBYROUTE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCessionRater::rateBrokerageForPeril(const EmeaHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CESSION.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCessionRater::rateReserveByRoute(const EmeaHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CESSION.RESERVEBYROUTE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCessionRater::rateCommissionForPeril(const EmeaHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CESSION.COMMISSIONFORPERIL", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCessionRater::rateCommissionByClass(const EmeaHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CESSION.COMMISSIONBYCLASS", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCessionRater::rateLevyByRoute(const EmeaHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CESSION.LEVYBYROUTE", 0.95);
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

double EmeaHullCessionRater::rateSurcharge(const EmeaHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CESSION.SURCHARGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCessionRater::rateBrokerageByRoute(const EmeaHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CESSION.BROKERAGEBYROUTE", 1.10);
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

double EmeaHullCessionRater::rateDiscountByRoute(const EmeaHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CESSION.DISCOUNTBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullCessionRater::rateLevyByClass(const EmeaHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CESSION.LEVYBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
