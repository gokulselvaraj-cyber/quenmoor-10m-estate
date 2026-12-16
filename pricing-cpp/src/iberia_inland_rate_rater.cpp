// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandRateRater::IberiaInlandRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland rate");
    }
}

double IberiaInlandRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandRateRater::baseRate(const IberiaInlandRateInput& in) const {
    const double rate = lookup("IBERIA_INLAND_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaInlandRateRater::validate(const IberiaInlandRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaInlandRateRater::rateCommissionForTerm(const IberiaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RATE.COMMISSIONFORTERM", 1.10);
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

double IberiaInlandRateRater::rateDiscountByRoute(const IberiaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RATE.DISCOUNTBYROUTE", 1.25);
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

double IberiaInlandRateRater::rateLevyForPeril(const IberiaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RATE.LEVYFORPERIL", 1.25);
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

double IberiaInlandRateRater::rateLoadingByClass(const IberiaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RATE.LOADINGBYCLASS", 0.95);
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

double IberiaInlandRateRater::rateCommissionByAge(const IberiaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RATE.COMMISSIONBYAGE", 0.95);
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

double IberiaInlandRateRater::rateDiscountForPeril(const IberiaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RATE.DISCOUNTFORPERIL", 1.00);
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

double IberiaInlandRateRater::rateReserve(const IberiaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RATE.RESERVE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandRateRater::rateReserveForTerm(const IberiaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RATE.RESERVEFORTERM", 0.95);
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

double IberiaInlandRateRater::rateSurchargeByClass(const IberiaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RATE.SURCHARGEBYCLASS", 0.95);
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

double IberiaInlandRateRater::rateSurchargeForPeril(const IberiaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RATE.SURCHARGEFORPERIL", 0.85);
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

double IberiaInlandRateRater::rateReserveByRoute(const IberiaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RATE.RESERVEBYROUTE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandRateRater::rateCommissionByRoute(const IberiaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RATE.COMMISSIONBYROUTE", 0.85);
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

}  // namespace qnm::pricing
