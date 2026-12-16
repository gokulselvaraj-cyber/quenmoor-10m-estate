// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineBordereauRater::MarineBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine bordereau");
    }
}

double MarineBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineBordereauRater::baseRate(const MarineBordereauInput& in) const {
    const double rate = lookup("MARINE_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> MarineBordereauRater::validate(const MarineBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double MarineBordereauRater::rateSurcharge(const MarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BORDEREAU.SURCHARGE", 1.10);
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

double MarineBordereauRater::rateDiscountByRoute(const MarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BORDEREAU.DISCOUNTBYROUTE", 0.95);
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

double MarineBordereauRater::rateBrokerage(const MarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BORDEREAU.BROKERAGE", 0.95);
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

double MarineBordereauRater::rateReserveByClass(const MarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BORDEREAU.RESERVEBYCLASS", 1.25);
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

double MarineBordereauRater::rateReserveByRoute(const MarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BORDEREAU.RESERVEBYROUTE", 1.10);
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

double MarineBordereauRater::rateDiscountByClass(const MarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BORDEREAU.DISCOUNTBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineBordereauRater::rateLevy(const MarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BORDEREAU.LEVY", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineBordereauRater::rateDiscount(const MarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BORDEREAU.DISCOUNT", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineBordereauRater::rateExcessByRoute(const MarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BORDEREAU.EXCESSBYROUTE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineBordereauRater::rateDiscountForTerm(const MarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_BORDEREAU.DISCOUNTFORTERM", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
