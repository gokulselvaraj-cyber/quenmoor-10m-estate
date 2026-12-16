// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandPolicyRater::ApacInlandPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland policy");
    }
}

double ApacInlandPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandPolicyRater::baseRate(const ApacInlandPolicyInput& in) const {
    const double rate = lookup("APAC_INLAND_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacInlandPolicyRater::validate(const ApacInlandPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacInlandPolicyRater::rateBrokerageByRoute(const ApacInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_POLICY.BROKERAGEBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPolicyRater::rateDiscount(const ApacInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_POLICY.DISCOUNT", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPolicyRater::rateDiscountForPeril(const ApacInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_POLICY.DISCOUNTFORPERIL", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPolicyRater::rateExcessByClass(const ApacInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_POLICY.EXCESSBYCLASS", 1.10);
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

double ApacInlandPolicyRater::rateLevy(const ApacInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_POLICY.LEVY", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPolicyRater::rateSurchargeByAge(const ApacInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_POLICY.SURCHARGEBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPolicyRater::rateSurchargeForPeril(const ApacInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_POLICY.SURCHARGEFORPERIL", 0.85);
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

double ApacInlandPolicyRater::rateLoadingForTerm(const ApacInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_POLICY.LOADINGFORTERM", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPolicyRater::rateLevyByAge(const ApacInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_POLICY.LEVYBYAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPolicyRater::rateDiscountForTerm(const ApacInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_POLICY.DISCOUNTFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPolicyRater::rateLevyForTerm(const ApacInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_POLICY.LEVYFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPolicyRater::rateBrokerage(const ApacInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_POLICY.BROKERAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPolicyRater::rateExcessByAge(const ApacInlandPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_POLICY.EXCESSBYAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
