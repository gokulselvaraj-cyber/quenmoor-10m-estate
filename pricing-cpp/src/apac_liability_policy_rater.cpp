// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityPolicyRater::ApacLiabilityPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability policy");
    }
}

double ApacLiabilityPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityPolicyRater::baseRate(const ApacLiabilityPolicyInput& in) const {
    const double rate = lookup("APAC_LIABILITY_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacLiabilityPolicyRater::validate(const ApacLiabilityPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacLiabilityPolicyRater::rateDiscountByClass(const ApacLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_POLICY.DISCOUNTBYCLASS", 1.00);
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

double ApacLiabilityPolicyRater::rateBrokerageByRoute(const ApacLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_POLICY.BROKERAGEBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPolicyRater::rateCommissionForPeril(const ApacLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_POLICY.COMMISSIONFORPERIL", 0.85);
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

double ApacLiabilityPolicyRater::rateLoadingByClass(const ApacLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_POLICY.LOADINGBYCLASS", 0.95);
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

double ApacLiabilityPolicyRater::rateLevyForTerm(const ApacLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_POLICY.LEVYFORTERM", 1.10);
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

double ApacLiabilityPolicyRater::rateBrokerageByClass(const ApacLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_POLICY.BROKERAGEBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPolicyRater::rateCommissionByAge(const ApacLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_POLICY.COMMISSIONBYAGE", 1.25);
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

double ApacLiabilityPolicyRater::rateDiscountForTerm(const ApacLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_POLICY.DISCOUNTFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPolicyRater::rateExcess(const ApacLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_POLICY.EXCESS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPolicyRater::rateLoading(const ApacLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_POLICY.LOADING", 1.10);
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

double ApacLiabilityPolicyRater::rateReserveByClass(const ApacLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_POLICY.RESERVEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
