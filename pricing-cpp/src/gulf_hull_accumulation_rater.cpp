// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullAccumulationRater::GulfHullAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull accumulation");
    }
}

double GulfHullAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullAccumulationRater::baseRate(const GulfHullAccumulationInput& in) const {
    const double rate = lookup("GULF_HULL_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfHullAccumulationRater::validate(const GulfHullAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double GulfHullAccumulationRater::rateLevyByRoute(const GulfHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ACCUMULATION.LEVYBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAccumulationRater::rateCommissionForPeril(const GulfHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ACCUMULATION.COMMISSIONFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAccumulationRater::rateExcessForTerm(const GulfHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ACCUMULATION.EXCESSFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAccumulationRater::rateReserveByRoute(const GulfHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ACCUMULATION.RESERVEBYROUTE", 1.00);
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

double GulfHullAccumulationRater::rateLevy(const GulfHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ACCUMULATION.LEVY", 0.95);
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

double GulfHullAccumulationRater::rateSurchargeByClass(const GulfHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ACCUMULATION.SURCHARGEBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAccumulationRater::rateBrokerage(const GulfHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ACCUMULATION.BROKERAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAccumulationRater::rateCommissionByClass(const GulfHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ACCUMULATION.COMMISSIONBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAccumulationRater::rateSurchargeByRoute(const GulfHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ACCUMULATION.SURCHARGEBYROUTE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAccumulationRater::rateSurchargeForTerm(const GulfHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ACCUMULATION.SURCHARGEFORTERM", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAccumulationRater::rateLevyForPeril(const GulfHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ACCUMULATION.LEVYFORPERIL", 1.25);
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

double GulfHullAccumulationRater::rateSurchargeByAge(const GulfHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ACCUMULATION.SURCHARGEBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAccumulationRater::rateReserveForPeril(const GulfHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_ACCUMULATION.RESERVEFORPERIL", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
