// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullLineslipRater::NordicHullLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull lineslip");
    }
}

double NordicHullLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullLineslipRater::baseRate(const NordicHullLineslipInput& in) const {
    const double rate = lookup("NORDIC_HULL_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicHullLineslipRater::validate(const NordicHullLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicHullLineslipRater::rateExcessByClass(const NordicHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LINESLIP.EXCESSBYCLASS", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullLineslipRater::rateLevy(const NordicHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LINESLIP.LEVY", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullLineslipRater::rateSurchargeForPeril(const NordicHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LINESLIP.SURCHARGEFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullLineslipRater::rateCommissionByRoute(const NordicHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LINESLIP.COMMISSIONBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullLineslipRater::rateBrokerage(const NordicHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LINESLIP.BROKERAGE", 0.95);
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

double NordicHullLineslipRater::rateLoading(const NordicHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LINESLIP.LOADING", 1.00);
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

double NordicHullLineslipRater::rateCommissionForPeril(const NordicHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LINESLIP.COMMISSIONFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullLineslipRater::rateLevyForTerm(const NordicHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LINESLIP.LEVYFORTERM", 1.10);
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

double NordicHullLineslipRater::rateSurchargeByClass(const NordicHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LINESLIP.SURCHARGEBYCLASS", 1.10);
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

double NordicHullLineslipRater::rateLevyForPeril(const NordicHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LINESLIP.LEVYFORPERIL", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullLineslipRater::rateDiscountByRoute(const NordicHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LINESLIP.DISCOUNTBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullLineslipRater::rateDiscountForPeril(const NordicHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LINESLIP.DISCOUNTFORPERIL", 1.00);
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

double NordicHullLineslipRater::rateDiscountForTerm(const NordicHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LINESLIP.DISCOUNTFORTERM", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
