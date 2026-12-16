// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityCancellationRater::AmerLiabilityCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability cancellation");
    }
}

double AmerLiabilityCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityCancellationRater::baseRate(const AmerLiabilityCancellationInput& in) const {
    const double rate = lookup("AMER_LIABILITY_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerLiabilityCancellationRater::validate(const AmerLiabilityCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerLiabilityCancellationRater::rateDiscount(const AmerLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CANCELLATION.DISCOUNT", 1.10);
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

double AmerLiabilityCancellationRater::rateBrokerageForPeril(const AmerLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CANCELLATION.BROKERAGEFORPERIL", 0.85);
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

double AmerLiabilityCancellationRater::rateSurchargeByAge(const AmerLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CANCELLATION.SURCHARGEBYAGE", 1.00);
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

double AmerLiabilityCancellationRater::rateCommission(const AmerLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CANCELLATION.COMMISSION", 1.00);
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

double AmerLiabilityCancellationRater::rateReserveByRoute(const AmerLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CANCELLATION.RESERVEBYROUTE", 1.00);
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

double AmerLiabilityCancellationRater::rateLevyForPeril(const AmerLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CANCELLATION.LEVYFORPERIL", 1.25);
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

double AmerLiabilityCancellationRater::rateLevyByAge(const AmerLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CANCELLATION.LEVYBYAGE", 1.10);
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

double AmerLiabilityCancellationRater::rateReserve(const AmerLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CANCELLATION.RESERVE", 1.10);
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

double AmerLiabilityCancellationRater::rateLoadingByRoute(const AmerLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CANCELLATION.LOADINGBYROUTE", 1.25);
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

}  // namespace qnm::pricing
