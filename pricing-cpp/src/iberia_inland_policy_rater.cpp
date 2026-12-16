// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandPolicyRater::IberiaInlandPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland policy");
    }
}

double IberiaInlandPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandPolicyRater::baseRate(const IberiaInlandPolicyInput& in) const {
    const double rate = lookup("IBERIA_INLAND_POLICY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaInlandPolicyRater::validate(const IberiaInlandPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaInlandPolicyRater::rateBrokerageByClass(const IberiaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_POLICY.BROKERAGEBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPolicyRater::rateBrokerageForTerm(const IberiaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_POLICY.BROKERAGEFORTERM", 1.10);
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

double IberiaInlandPolicyRater::rateCommission(const IberiaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_POLICY.COMMISSION", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPolicyRater::rateExcessForTerm(const IberiaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_POLICY.EXCESSFORTERM", 0.95);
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

double IberiaInlandPolicyRater::rateSurchargeByAge(const IberiaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_POLICY.SURCHARGEBYAGE", 1.10);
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

double IberiaInlandPolicyRater::rateBrokerage(const IberiaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_POLICY.BROKERAGE", 0.95);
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

double IberiaInlandPolicyRater::rateLoading(const IberiaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_POLICY.LOADING", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPolicyRater::rateSurchargeByRoute(const IberiaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_POLICY.SURCHARGEBYROUTE", 0.95);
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

double IberiaInlandPolicyRater::rateCommissionByAge(const IberiaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_POLICY.COMMISSIONBYAGE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPolicyRater::rateLevyForPeril(const IberiaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_POLICY.LEVYFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPolicyRater::rateLevyByAge(const IberiaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_POLICY.LEVYBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPolicyRater::rateReserve(const IberiaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_POLICY.RESERVE", 0.85);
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

double IberiaInlandPolicyRater::rateExcessForPeril(const IberiaInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_POLICY.EXCESSFORPERIL", 1.10);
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
