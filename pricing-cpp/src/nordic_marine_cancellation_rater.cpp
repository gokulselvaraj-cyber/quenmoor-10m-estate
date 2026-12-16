// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineCancellationRater::NordicMarineCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine cancellation");
    }
}

double NordicMarineCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineCancellationRater::baseRate(const NordicMarineCancellationInput& in) const {
    const double rate = lookup("NORDIC_MARINE_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicMarineCancellationRater::validate(const NordicMarineCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicMarineCancellationRater::rateCommissionByAge(const NordicMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CANCELLATION.COMMISSIONBYAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineCancellationRater::rateLevyByClass(const NordicMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CANCELLATION.LEVYBYCLASS", 0.85);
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

double NordicMarineCancellationRater::rateLevyByAge(const NordicMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CANCELLATION.LEVYBYAGE", 1.10);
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

double NordicMarineCancellationRater::rateCommissionForTerm(const NordicMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CANCELLATION.COMMISSIONFORTERM", 0.95);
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

double NordicMarineCancellationRater::rateReserveByAge(const NordicMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CANCELLATION.RESERVEBYAGE", 0.85);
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

double NordicMarineCancellationRater::rateLoadingByRoute(const NordicMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CANCELLATION.LOADINGBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineCancellationRater::rateSurchargeByClass(const NordicMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CANCELLATION.SURCHARGEBYCLASS", 1.10);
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

double NordicMarineCancellationRater::rateDiscountByRoute(const NordicMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CANCELLATION.DISCOUNTBYROUTE", 1.00);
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

double NordicMarineCancellationRater::rateSurcharge(const NordicMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CANCELLATION.SURCHARGE", 0.95);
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

double NordicMarineCancellationRater::rateBrokerageByAge(const NordicMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CANCELLATION.BROKERAGEBYAGE", 0.85);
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

double NordicMarineCancellationRater::rateCommissionByRoute(const NordicMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CANCELLATION.COMMISSIONBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineCancellationRater::rateReserveByClass(const NordicMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CANCELLATION.RESERVEBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineCancellationRater::rateExcessByRoute(const NordicMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CANCELLATION.EXCESSBYROUTE", 0.85);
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

}  // namespace qnm::pricing
