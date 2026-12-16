// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreCancellationRater::OffshoreCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore cancellation");
    }
}

double OffshoreCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreCancellationRater::baseRate(const OffshoreCancellationInput& in) const {
    const double rate = lookup("OFFSHORE_CANCELLATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> OffshoreCancellationRater::validate(const OffshoreCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double OffshoreCancellationRater::rateLevyByClass(const OffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CANCELLATION.LEVYBYCLASS", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCancellationRater::rateSurcharge(const OffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CANCELLATION.SURCHARGE", 0.95);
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

double OffshoreCancellationRater::rateSurchargeByClass(const OffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CANCELLATION.SURCHARGEBYCLASS", 1.10);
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

double OffshoreCancellationRater::rateLoadingForPeril(const OffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CANCELLATION.LOADINGFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCancellationRater::rateLevyByAge(const OffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CANCELLATION.LEVYBYAGE", 0.95);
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

double OffshoreCancellationRater::rateReserveByClass(const OffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CANCELLATION.RESERVEBYCLASS", 0.85);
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

double OffshoreCancellationRater::rateLoadingByAge(const OffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CANCELLATION.LOADINGBYAGE", 0.85);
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

double OffshoreCancellationRater::rateSurchargeForPeril(const OffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CANCELLATION.SURCHARGEFORPERIL", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
