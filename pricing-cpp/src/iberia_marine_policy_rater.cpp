// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarinePolicyRater::IberiaMarinePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine policy");
    }
}

double IberiaMarinePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarinePolicyRater::baseRate(const IberiaMarinePolicyInput& in) const {
    const double rate = lookup("IBERIA_MARINE_POLICY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaMarinePolicyRater::validate(const IberiaMarinePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaMarinePolicyRater::rateReserve(const IberiaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_POLICY.RESERVE", 1.10);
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

double IberiaMarinePolicyRater::rateSurchargeByClass(const IberiaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_POLICY.SURCHARGEBYCLASS", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePolicyRater::rateExcess(const IberiaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_POLICY.EXCESS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePolicyRater::rateLoadingForTerm(const IberiaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_POLICY.LOADINGFORTERM", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePolicyRater::rateCommissionByRoute(const IberiaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_POLICY.COMMISSIONBYROUTE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePolicyRater::rateExcessByAge(const IberiaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_POLICY.EXCESSBYAGE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePolicyRater::rateBrokerage(const IberiaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_POLICY.BROKERAGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePolicyRater::rateReserveByAge(const IberiaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_POLICY.RESERVEBYAGE", 0.95);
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

double IberiaMarinePolicyRater::rateDiscount(const IberiaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_POLICY.DISCOUNT", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePolicyRater::rateDiscountForPeril(const IberiaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_POLICY.DISCOUNTFORPERIL", 0.85);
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

double IberiaMarinePolicyRater::rateCommissionByAge(const IberiaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_POLICY.COMMISSIONBYAGE", 1.25);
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

}  // namespace qnm::pricing
