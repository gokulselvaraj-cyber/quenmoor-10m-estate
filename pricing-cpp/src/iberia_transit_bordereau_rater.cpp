// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitBordereauRater::IberiaTransitBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit bordereau");
    }
}

double IberiaTransitBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitBordereauRater::baseRate(const IberiaTransitBordereauInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaTransitBordereauRater::validate(const IberiaTransitBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaTransitBordereauRater::rateExcessByClass(const IberiaTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_BORDEREAU.EXCESSBYCLASS", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitBordereauRater::rateDiscountByAge(const IberiaTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_BORDEREAU.DISCOUNTBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitBordereauRater::rateBrokerageForPeril(const IberiaTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_BORDEREAU.BROKERAGEFORPERIL", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitBordereauRater::rateReserveByAge(const IberiaTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_BORDEREAU.RESERVEBYAGE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
