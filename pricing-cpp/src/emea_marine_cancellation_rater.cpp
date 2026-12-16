// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineCancellationRater::EmeaMarineCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine cancellation");
    }
}

double EmeaMarineCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineCancellationRater::baseRate(const EmeaMarineCancellationInput& in) const {
    const double rate = lookup("EMEA_MARINE_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaMarineCancellationRater::validate(const EmeaMarineCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaMarineCancellationRater::rateCommissionForPeril(const EmeaMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CANCELLATION.COMMISSIONFORPERIL", 1.00);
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

double EmeaMarineCancellationRater::rateReserveByRoute(const EmeaMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CANCELLATION.RESERVEBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCancellationRater::rateReserveByClass(const EmeaMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CANCELLATION.RESERVEBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCancellationRater::rateExcessForPeril(const EmeaMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CANCELLATION.EXCESSFORPERIL", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCancellationRater::rateBrokerageForPeril(const EmeaMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CANCELLATION.BROKERAGEFORPERIL", 0.85);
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

double EmeaMarineCancellationRater::rateExcessByAge(const EmeaMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CANCELLATION.EXCESSBYAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCancellationRater::rateSurchargeForTerm(const EmeaMarineCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CANCELLATION.SURCHARGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
