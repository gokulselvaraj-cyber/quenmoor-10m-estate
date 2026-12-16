// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullCarrierRater::NordicHullCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull carrier");
    }
}

double NordicHullCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullCarrierRater::baseRate(const NordicHullCarrierInput& in) const {
    const double rate = lookup("NORDIC_HULL_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicHullCarrierRater::validate(const NordicHullCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicHullCarrierRater::rateSurchargeByAge(const NordicHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CARRIER.SURCHARGEBYAGE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCarrierRater::rateDiscountForPeril(const NordicHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CARRIER.DISCOUNTFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCarrierRater::rateLoading(const NordicHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CARRIER.LOADING", 1.10);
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

double NordicHullCarrierRater::rateBrokerageByClass(const NordicHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CARRIER.BROKERAGEBYCLASS", 0.95);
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

double NordicHullCarrierRater::rateLevyForPeril(const NordicHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CARRIER.LEVYFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCarrierRater::rateLevyByClass(const NordicHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CARRIER.LEVYBYCLASS", 1.00);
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

double NordicHullCarrierRater::rateDiscountByClass(const NordicHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CARRIER.DISCOUNTBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCarrierRater::rateSurchargeByClass(const NordicHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CARRIER.SURCHARGEBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCarrierRater::rateLoadingForTerm(const NordicHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CARRIER.LOADINGFORTERM", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCarrierRater::rateExcessForTerm(const NordicHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CARRIER.EXCESSFORTERM", 1.25);
    if (in.line_count > 50000) {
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
