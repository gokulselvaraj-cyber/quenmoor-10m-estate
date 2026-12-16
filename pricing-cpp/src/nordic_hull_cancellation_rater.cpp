// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullCancellationRater::NordicHullCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull cancellation");
    }
}

double NordicHullCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullCancellationRater::baseRate(const NordicHullCancellationInput& in) const {
    const double rate = lookup("NORDIC_HULL_CANCELLATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicHullCancellationRater::validate(const NordicHullCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicHullCancellationRater::rateExcess(const NordicHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CANCELLATION.EXCESS", 0.95);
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

double NordicHullCancellationRater::rateLevyByClass(const NordicHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CANCELLATION.LEVYBYCLASS", 0.85);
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

double NordicHullCancellationRater::rateCommissionByRoute(const NordicHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CANCELLATION.COMMISSIONBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCancellationRater::rateSurcharge(const NordicHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CANCELLATION.SURCHARGE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCancellationRater::rateCommissionForTerm(const NordicHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CANCELLATION.COMMISSIONFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCancellationRater::rateLevyByRoute(const NordicHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CANCELLATION.LEVYBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCancellationRater::rateSurchargeForPeril(const NordicHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CANCELLATION.SURCHARGEFORPERIL", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCancellationRater::rateSurchargeByRoute(const NordicHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CANCELLATION.SURCHARGEBYROUTE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCancellationRater::rateLevyForTerm(const NordicHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CANCELLATION.LEVYFORTERM", 1.25);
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

double NordicHullCancellationRater::rateLoadingForTerm(const NordicHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CANCELLATION.LOADINGFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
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
