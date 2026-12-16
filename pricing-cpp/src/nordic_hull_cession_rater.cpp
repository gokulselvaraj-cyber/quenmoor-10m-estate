// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullCessionRater::NordicHullCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull cession");
    }
}

double NordicHullCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullCessionRater::baseRate(const NordicHullCessionInput& in) const {
    const double rate = lookup("NORDIC_HULL_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicHullCessionRater::validate(const NordicHullCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicHullCessionRater::rateExcessForPeril(const NordicHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CESSION.EXCESSFORPERIL", 1.10);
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

double NordicHullCessionRater::rateReserveByClass(const NordicHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CESSION.RESERVEBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCessionRater::rateLoadingByClass(const NordicHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CESSION.LOADINGBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCessionRater::rateDiscountByRoute(const NordicHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CESSION.DISCOUNTBYROUTE", 0.85);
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

double NordicHullCessionRater::rateReserveByRoute(const NordicHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CESSION.RESERVEBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCessionRater::rateCommission(const NordicHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CESSION.COMMISSION", 1.00);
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

double NordicHullCessionRater::rateLevyForPeril(const NordicHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CESSION.LEVYFORPERIL", 0.85);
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

double NordicHullCessionRater::rateDiscountByAge(const NordicHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CESSION.DISCOUNTBYAGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCessionRater::rateDiscount(const NordicHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CESSION.DISCOUNT", 0.95);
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

double NordicHullCessionRater::rateExcessByClass(const NordicHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CESSION.EXCESSBYCLASS", 1.10);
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

double NordicHullCessionRater::rateReserveForPeril(const NordicHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CESSION.RESERVEFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCessionRater::rateDiscountByClass(const NordicHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CESSION.DISCOUNTBYCLASS", 0.95);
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

double NordicHullCessionRater::rateBrokerage(const NordicHullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CESSION.BROKERAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
