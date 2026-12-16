// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerCancellationRater::IberiaBrokerCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker cancellation");
    }
}

double IberiaBrokerCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerCancellationRater::baseRate(const IberiaBrokerCancellationInput& in) const {
    const double rate = lookup("IBERIA_BROKER_CANCELLATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaBrokerCancellationRater::validate(const IberiaBrokerCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaBrokerCancellationRater::rateLevyByAge(const IberiaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CANCELLATION.LEVYBYAGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCancellationRater::rateBrokerageForTerm(const IberiaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CANCELLATION.BROKERAGEFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCancellationRater::rateSurcharge(const IberiaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CANCELLATION.SURCHARGE", 1.25);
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

double IberiaBrokerCancellationRater::rateSurchargeByRoute(const IberiaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CANCELLATION.SURCHARGEBYROUTE", 1.10);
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

double IberiaBrokerCancellationRater::rateDiscountByClass(const IberiaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CANCELLATION.DISCOUNTBYCLASS", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCancellationRater::rateLoadingByClass(const IberiaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CANCELLATION.LOADINGBYCLASS", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCancellationRater::rateDiscountByRoute(const IberiaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CANCELLATION.DISCOUNTBYROUTE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCancellationRater::rateBrokerageForPeril(const IberiaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CANCELLATION.BROKERAGEFORPERIL", 0.85);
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

double IberiaBrokerCancellationRater::rateSurchargeByClass(const IberiaBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CANCELLATION.SURCHARGEBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
