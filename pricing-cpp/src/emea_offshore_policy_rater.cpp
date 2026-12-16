// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshorePolicyRater::EmeaOffshorePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore policy");
    }
}

double EmeaOffshorePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshorePolicyRater::baseRate(const EmeaOffshorePolicyInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaOffshorePolicyRater::validate(const EmeaOffshorePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaOffshorePolicyRater::rateLevyByRoute(const EmeaOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_POLICY.LEVYBYROUTE", 0.85);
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

double EmeaOffshorePolicyRater::rateLoadingForTerm(const EmeaOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_POLICY.LOADINGFORTERM", 1.25);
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

double EmeaOffshorePolicyRater::rateReserveByRoute(const EmeaOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_POLICY.RESERVEBYROUTE", 1.10);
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

double EmeaOffshorePolicyRater::rateBrokerageForPeril(const EmeaOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_POLICY.BROKERAGEFORPERIL", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePolicyRater::rateExcessByClass(const EmeaOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_POLICY.EXCESSBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePolicyRater::rateDiscountByAge(const EmeaOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_POLICY.DISCOUNTBYAGE", 1.10);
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

double EmeaOffshorePolicyRater::rateBrokerage(const EmeaOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_POLICY.BROKERAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePolicyRater::rateSurchargeByAge(const EmeaOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_POLICY.SURCHARGEBYAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePolicyRater::rateExcess(const EmeaOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_POLICY.EXCESS", 0.95);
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

double EmeaOffshorePolicyRater::rateExcessByRoute(const EmeaOffshorePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_POLICY.EXCESSBYROUTE", 0.85);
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

}  // namespace qnm::pricing
