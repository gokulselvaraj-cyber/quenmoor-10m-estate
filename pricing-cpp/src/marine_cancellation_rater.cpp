// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineCancellationRater::MarineCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine cancellation");
    }
}

double MarineCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineCancellationRater::baseRate(const MarineCancellationInput& in) const {
    const double rate = lookup("MARINE_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> MarineCancellationRater::validate(const MarineCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double MarineCancellationRater::rateLevyForPeril(const MarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CANCELLATION.LEVYFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCancellationRater::rateLevyByClass(const MarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CANCELLATION.LEVYBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCancellationRater::rateExcess(const MarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CANCELLATION.EXCESS", 1.25);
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

double MarineCancellationRater::rateReserveByRoute(const MarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CANCELLATION.RESERVEBYROUTE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCancellationRater::rateCommissionForTerm(const MarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CANCELLATION.COMMISSIONFORTERM", 0.85);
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

double MarineCancellationRater::rateDiscountForTerm(const MarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CANCELLATION.DISCOUNTFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCancellationRater::rateSurchargeByClass(const MarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CANCELLATION.SURCHARGEBYCLASS", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCancellationRater::rateLoading(const MarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CANCELLATION.LOADING", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCancellationRater::rateBrokerageByRoute(const MarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CANCELLATION.BROKERAGEBYROUTE", 1.25);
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

double MarineCancellationRater::rateBrokerage(const MarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CANCELLATION.BROKERAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
