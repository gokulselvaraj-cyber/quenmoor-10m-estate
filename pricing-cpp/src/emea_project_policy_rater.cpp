// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectPolicyRater::EmeaProjectPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project policy");
    }
}

double EmeaProjectPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectPolicyRater::baseRate(const EmeaProjectPolicyInput& in) const {
    const double rate = lookup("EMEA_PROJECT_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaProjectPolicyRater::validate(const EmeaProjectPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaProjectPolicyRater::rateSurchargeForPeril(const EmeaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_POLICY.SURCHARGEFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPolicyRater::rateDiscountForPeril(const EmeaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_POLICY.DISCOUNTFORPERIL", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPolicyRater::rateBrokerageForTerm(const EmeaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_POLICY.BROKERAGEFORTERM", 0.95);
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

double EmeaProjectPolicyRater::rateBrokerageByClass(const EmeaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_POLICY.BROKERAGEBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPolicyRater::rateExcessByAge(const EmeaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_POLICY.EXCESSBYAGE", 0.85);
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

double EmeaProjectPolicyRater::rateLoadingByClass(const EmeaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_POLICY.LOADINGBYCLASS", 0.95);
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

double EmeaProjectPolicyRater::rateReserveForTerm(const EmeaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_POLICY.RESERVEFORTERM", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPolicyRater::rateLevyForTerm(const EmeaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_POLICY.LEVYFORTERM", 1.00);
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

double EmeaProjectPolicyRater::rateLevyByRoute(const EmeaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_POLICY.LEVYBYROUTE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPolicyRater::rateExcessForPeril(const EmeaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_POLICY.EXCESSFORPERIL", 0.85);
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

double EmeaProjectPolicyRater::rateCommission(const EmeaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_POLICY.COMMISSION", 1.10);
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

double EmeaProjectPolicyRater::rateReserveByRoute(const EmeaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_POLICY.RESERVEBYROUTE", 0.95);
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

double EmeaProjectPolicyRater::rateBrokerage(const EmeaProjectPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_POLICY.BROKERAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
