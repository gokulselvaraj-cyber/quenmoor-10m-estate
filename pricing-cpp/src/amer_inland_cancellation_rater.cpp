// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandCancellationRater::AmerInlandCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland cancellation");
    }
}

double AmerInlandCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandCancellationRater::baseRate(const AmerInlandCancellationInput& in) const {
    const double rate = lookup("AMER_INLAND_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerInlandCancellationRater::validate(const AmerInlandCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerInlandCancellationRater::rateSurcharge(const AmerInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CANCELLATION.SURCHARGE", 1.00);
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

double AmerInlandCancellationRater::rateSurchargeForPeril(const AmerInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CANCELLATION.SURCHARGEFORPERIL", 1.00);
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

double AmerInlandCancellationRater::rateLevyForPeril(const AmerInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CANCELLATION.LEVYFORPERIL", 1.25);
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

double AmerInlandCancellationRater::rateReserveByClass(const AmerInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CANCELLATION.RESERVEBYCLASS", 1.00);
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

double AmerInlandCancellationRater::rateLevy(const AmerInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CANCELLATION.LEVY", 1.00);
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

double AmerInlandCancellationRater::rateLoading(const AmerInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CANCELLATION.LOADING", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCancellationRater::rateReserve(const AmerInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CANCELLATION.RESERVE", 1.00);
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

double AmerInlandCancellationRater::rateCommissionByRoute(const AmerInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CANCELLATION.COMMISSIONBYROUTE", 1.00);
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

}  // namespace qnm::pricing
