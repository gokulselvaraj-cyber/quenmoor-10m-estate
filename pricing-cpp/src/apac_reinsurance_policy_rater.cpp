// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsurancePolicyRater::ApacReinsurancePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance policy");
    }
}

double ApacReinsurancePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsurancePolicyRater::baseRate(const ApacReinsurancePolicyInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacReinsurancePolicyRater::validate(const ApacReinsurancePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacReinsurancePolicyRater::rateCommission(const ApacReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_POLICY.COMMISSION", 1.10);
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

double ApacReinsurancePolicyRater::rateExcess(const ApacReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_POLICY.EXCESS", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePolicyRater::rateCommissionForPeril(const ApacReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_POLICY.COMMISSIONFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePolicyRater::rateBrokerageByRoute(const ApacReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_POLICY.BROKERAGEBYROUTE", 1.10);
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

double ApacReinsurancePolicyRater::rateLoadingByAge(const ApacReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_POLICY.LOADINGBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePolicyRater::rateExcessForTerm(const ApacReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_POLICY.EXCESSFORTERM", 1.25);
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

double ApacReinsurancePolicyRater::rateSurchargeForTerm(const ApacReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_POLICY.SURCHARGEFORTERM", 0.95);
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

double ApacReinsurancePolicyRater::rateBrokerageByClass(const ApacReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_POLICY.BROKERAGEBYCLASS", 0.85);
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

double ApacReinsurancePolicyRater::rateLoadingForTerm(const ApacReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_POLICY.LOADINGFORTERM", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePolicyRater::rateLoadingByRoute(const ApacReinsurancePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_POLICY.LOADINGBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
