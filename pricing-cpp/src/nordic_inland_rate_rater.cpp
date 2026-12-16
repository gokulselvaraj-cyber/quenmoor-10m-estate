// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandRateRater::NordicInlandRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland rate");
    }
}

double NordicInlandRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandRateRater::baseRate(const NordicInlandRateInput& in) const {
    const double rate = lookup("NORDIC_INLAND_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicInlandRateRater::validate(const NordicInlandRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicInlandRateRater::rateDiscountByClass(const NordicInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RATE.DISCOUNTBYCLASS", 0.85);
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

double NordicInlandRateRater::rateBrokerageByAge(const NordicInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RATE.BROKERAGEBYAGE", 0.85);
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

double NordicInlandRateRater::rateLoadingByClass(const NordicInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RATE.LOADINGBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandRateRater::rateDiscountByAge(const NordicInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RATE.DISCOUNTBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandRateRater::rateSurchargeByAge(const NordicInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RATE.SURCHARGEBYAGE", 1.25);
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

double NordicInlandRateRater::rateLevyByClass(const NordicInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RATE.LEVYBYCLASS", 0.85);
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

double NordicInlandRateRater::rateSurcharge(const NordicInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RATE.SURCHARGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandRateRater::rateExcessByRoute(const NordicInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RATE.EXCESSBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandRateRater::rateLoadingForPeril(const NordicInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RATE.LOADINGFORPERIL", 1.00);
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

double NordicInlandRateRater::rateBrokerageByClass(const NordicInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RATE.BROKERAGEBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandRateRater::rateCommissionByRoute(const NordicInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RATE.COMMISSIONBYROUTE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
