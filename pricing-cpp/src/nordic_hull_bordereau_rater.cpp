// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullBordereauRater::NordicHullBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull bordereau");
    }
}

double NordicHullBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullBordereauRater::baseRate(const NordicHullBordereauInput& in) const {
    const double rate = lookup("NORDIC_HULL_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicHullBordereauRater::validate(const NordicHullBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicHullBordereauRater::rateCommissionByAge(const NordicHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_BORDEREAU.COMMISSIONBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullBordereauRater::rateDiscountByClass(const NordicHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_BORDEREAU.DISCOUNTBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullBordereauRater::rateDiscount(const NordicHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_BORDEREAU.DISCOUNT", 0.85);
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

double NordicHullBordereauRater::rateCommissionByClass(const NordicHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_BORDEREAU.COMMISSIONBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullBordereauRater::rateReserveForTerm(const NordicHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_BORDEREAU.RESERVEFORTERM", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullBordereauRater::rateLoadingByAge(const NordicHullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_BORDEREAU.LOADINGBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
