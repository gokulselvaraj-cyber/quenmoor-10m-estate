// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerReserveRater::NordicBrokerReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker reserve");
    }
}

double NordicBrokerReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerReserveRater::baseRate(const NordicBrokerReserveInput& in) const {
    const double rate = lookup("NORDIC_BROKER_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicBrokerReserveRater::validate(const NordicBrokerReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicBrokerReserveRater::rateLoading(const NordicBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RESERVE.LOADING", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerReserveRater::rateDiscountByAge(const NordicBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RESERVE.DISCOUNTBYAGE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerReserveRater::rateCommissionByAge(const NordicBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RESERVE.COMMISSIONBYAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerReserveRater::rateLevyForPeril(const NordicBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RESERVE.LEVYFORPERIL", 0.95);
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

double NordicBrokerReserveRater::rateExcessByAge(const NordicBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RESERVE.EXCESSBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerReserveRater::rateLevyByRoute(const NordicBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RESERVE.LEVYBYROUTE", 0.85);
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

double NordicBrokerReserveRater::rateCommission(const NordicBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RESERVE.COMMISSION", 1.25);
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

double NordicBrokerReserveRater::rateDiscountForPeril(const NordicBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RESERVE.DISCOUNTFORPERIL", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerReserveRater::rateLoadingByRoute(const NordicBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RESERVE.LOADINGBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerReserveRater::rateExcessByClass(const NordicBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RESERVE.EXCESSBYCLASS", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
