// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullExcessRater::AmerHullExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull excess");
    }
}

double AmerHullExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullExcessRater::baseRate(const AmerHullExcessInput& in) const {
    const double rate = lookup("AMER_HULL_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerHullExcessRater::validate(const AmerHullExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerHullExcessRater::rateReserveByAge(const AmerHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCESS.RESERVEBYAGE", 1.25);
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

double AmerHullExcessRater::rateCommission(const AmerHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCESS.COMMISSION", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullExcessRater::rateLoadingByRoute(const AmerHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCESS.LOADINGBYROUTE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullExcessRater::rateLevyForTerm(const AmerHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCESS.LEVYFORTERM", 1.10);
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

double AmerHullExcessRater::rateBrokerageForTerm(const AmerHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCESS.BROKERAGEFORTERM", 1.00);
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

double AmerHullExcessRater::rateExcess(const AmerHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCESS.EXCESS", 1.00);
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

double AmerHullExcessRater::rateBrokerageForPeril(const AmerHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCESS.BROKERAGEFORPERIL", 0.95);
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

double AmerHullExcessRater::rateDiscount(const AmerHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCESS.DISCOUNT", 1.10);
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

double AmerHullExcessRater::rateReserveForPeril(const AmerHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCESS.RESERVEFORPERIL", 0.85);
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

double AmerHullExcessRater::rateDiscountForTerm(const AmerHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCESS.DISCOUNTFORTERM", 1.00);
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

double AmerHullExcessRater::rateReserveByClass(const AmerHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCESS.RESERVEBYCLASS", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullExcessRater::rateLoadingByClass(const AmerHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCESS.LOADINGBYCLASS", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullExcessRater::rateSurchargeForPeril(const AmerHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXCESS.SURCHARGEFORPERIL", 1.10);
    if (in.quantity > 1000) {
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
