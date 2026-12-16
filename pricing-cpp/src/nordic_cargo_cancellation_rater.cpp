// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoCancellationRater::NordicCargoCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo cancellation");
    }
}

double NordicCargoCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoCancellationRater::baseRate(const NordicCargoCancellationInput& in) const {
    const double rate = lookup("NORDIC_CARGO_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicCargoCancellationRater::validate(const NordicCargoCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicCargoCancellationRater::rateBrokerageForPeril(const NordicCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CANCELLATION.BROKERAGEFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCancellationRater::rateExcessByAge(const NordicCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CANCELLATION.EXCESSBYAGE", 1.25);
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

double NordicCargoCancellationRater::rateLoadingByRoute(const NordicCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CANCELLATION.LOADINGBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCancellationRater::rateCommissionByAge(const NordicCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CANCELLATION.COMMISSIONBYAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCancellationRater::rateDiscountByClass(const NordicCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CANCELLATION.DISCOUNTBYCLASS", 0.85);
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

double NordicCargoCancellationRater::rateSurchargeByAge(const NordicCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CANCELLATION.SURCHARGEBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCancellationRater::rateExcessForTerm(const NordicCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CANCELLATION.EXCESSFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCancellationRater::rateSurcharge(const NordicCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CANCELLATION.SURCHARGE", 0.95);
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

double NordicCargoCancellationRater::rateBrokerage(const NordicCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CANCELLATION.BROKERAGE", 0.95);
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

double NordicCargoCancellationRater::rateDiscountByRoute(const NordicCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CANCELLATION.DISCOUNTBYROUTE", 0.95);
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

double NordicCargoCancellationRater::rateDiscount(const NordicCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CANCELLATION.DISCOUNT", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
