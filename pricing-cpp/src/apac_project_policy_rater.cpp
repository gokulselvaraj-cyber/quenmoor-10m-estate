// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectPolicyRater::ApacProjectPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project policy");
    }
}

double ApacProjectPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectPolicyRater::baseRate(const ApacProjectPolicyInput& in) const {
    const double rate = lookup("APAC_PROJECT_POLICY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacProjectPolicyRater::validate(const ApacProjectPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacProjectPolicyRater::rateReserveForTerm(const ApacProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_POLICY.RESERVEFORTERM", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPolicyRater::rateLevyByRoute(const ApacProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_POLICY.LEVYBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPolicyRater::rateReserveForPeril(const ApacProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_POLICY.RESERVEFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPolicyRater::rateExcessByRoute(const ApacProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_POLICY.EXCESSBYROUTE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPolicyRater::rateExcess(const ApacProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_POLICY.EXCESS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPolicyRater::rateBrokerageByAge(const ApacProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_POLICY.BROKERAGEBYAGE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPolicyRater::rateDiscountByRoute(const ApacProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_POLICY.DISCOUNTBYROUTE", 1.00);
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

double ApacProjectPolicyRater::rateCommissionByClass(const ApacProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_POLICY.COMMISSIONBYCLASS", 1.00);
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

double ApacProjectPolicyRater::rateSurchargeByClass(const ApacProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_POLICY.SURCHARGEBYCLASS", 0.85);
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

double ApacProjectPolicyRater::rateBrokerageForPeril(const ApacProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_POLICY.BROKERAGEFORPERIL", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
