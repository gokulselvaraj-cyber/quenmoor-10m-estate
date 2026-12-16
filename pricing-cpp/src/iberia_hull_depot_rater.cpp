// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullDepotRater::IberiaHullDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull depot");
    }
}

double IberiaHullDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullDepotRater::baseRate(const IberiaHullDepotInput& in) const {
    const double rate = lookup("IBERIA_HULL_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaHullDepotRater::validate(const IberiaHullDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaHullDepotRater::rateDiscountByRoute(const IberiaHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEPOT.DISCOUNTBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullDepotRater::rateExcess(const IberiaHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEPOT.EXCESS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullDepotRater::rateCommissionForPeril(const IberiaHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEPOT.COMMISSIONFORPERIL", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullDepotRater::rateBrokerageByRoute(const IberiaHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEPOT.BROKERAGEBYROUTE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullDepotRater::rateBrokerageByClass(const IberiaHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_DEPOT.BROKERAGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
