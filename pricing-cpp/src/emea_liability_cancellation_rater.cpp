// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityCancellationRater::EmeaLiabilityCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability cancellation");
    }
}

double EmeaLiabilityCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityCancellationRater::baseRate(const EmeaLiabilityCancellationInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaLiabilityCancellationRater::validate(const EmeaLiabilityCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaLiabilityCancellationRater::rateDiscountForTerm(const EmeaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CANCELLATION.DISCOUNTFORTERM", 1.00);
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

double EmeaLiabilityCancellationRater::rateCommissionByAge(const EmeaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CANCELLATION.COMMISSIONBYAGE", 1.00);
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

double EmeaLiabilityCancellationRater::rateLevyByAge(const EmeaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CANCELLATION.LEVYBYAGE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCancellationRater::rateLevyForTerm(const EmeaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CANCELLATION.LEVYFORTERM", 0.95);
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

double EmeaLiabilityCancellationRater::rateReserve(const EmeaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CANCELLATION.RESERVE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCancellationRater::rateLoadingForTerm(const EmeaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CANCELLATION.LOADINGFORTERM", 0.95);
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

double EmeaLiabilityCancellationRater::rateReserveForPeril(const EmeaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CANCELLATION.RESERVEFORPERIL", 0.85);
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

double EmeaLiabilityCancellationRater::rateBrokerageForTerm(const EmeaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CANCELLATION.BROKERAGEFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCancellationRater::rateSurchargeByClass(const EmeaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CANCELLATION.SURCHARGEBYCLASS", 1.10);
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

double EmeaLiabilityCancellationRater::rateLevyByRoute(const EmeaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CANCELLATION.LEVYBYROUTE", 0.95);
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

double EmeaLiabilityCancellationRater::rateReserveForTerm(const EmeaLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CANCELLATION.RESERVEFORTERM", 0.85);
    if (in.reserve_amount > 1000) {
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
