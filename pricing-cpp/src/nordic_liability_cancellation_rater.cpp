// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityCancellationRater::NordicLiabilityCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability cancellation");
    }
}

double NordicLiabilityCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityCancellationRater::baseRate(const NordicLiabilityCancellationInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_CANCELLATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicLiabilityCancellationRater::validate(const NordicLiabilityCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicLiabilityCancellationRater::rateExcessByAge(const NordicLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CANCELLATION.EXCESSBYAGE", 1.10);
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

double NordicLiabilityCancellationRater::rateReserve(const NordicLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CANCELLATION.RESERVE", 1.10);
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

double NordicLiabilityCancellationRater::rateBrokerageByAge(const NordicLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CANCELLATION.BROKERAGEBYAGE", 0.95);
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

double NordicLiabilityCancellationRater::rateReserveByRoute(const NordicLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CANCELLATION.RESERVEBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityCancellationRater::rateDiscountByClass(const NordicLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CANCELLATION.DISCOUNTBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityCancellationRater::rateSurchargeForPeril(const NordicLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CANCELLATION.SURCHARGEFORPERIL", 0.85);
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

double NordicLiabilityCancellationRater::rateLevyForTerm(const NordicLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CANCELLATION.LEVYFORTERM", 1.00);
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

double NordicLiabilityCancellationRater::rateDiscount(const NordicLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CANCELLATION.DISCOUNT", 0.95);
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

}  // namespace qnm::pricing
