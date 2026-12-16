// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStoragePolicyRater::AmerStoragePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage policy");
    }
}

double AmerStoragePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStoragePolicyRater::baseRate(const AmerStoragePolicyInput& in) const {
    const double rate = lookup("AMER_STORAGE_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerStoragePolicyRater::validate(const AmerStoragePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerStoragePolicyRater::rateLevyForTerm(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.LEVYFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePolicyRater::rateLoadingForPeril(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.LOADINGFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePolicyRater::rateReserveForTerm(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.RESERVEFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePolicyRater::rateBrokerageForTerm(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.BROKERAGEFORTERM", 1.10);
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

double AmerStoragePolicyRater::rateExcessForPeril(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.EXCESSFORPERIL", 0.85);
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

double AmerStoragePolicyRater::rateExcessByClass(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.EXCESSBYCLASS", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePolicyRater::rateDiscountForPeril(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.DISCOUNTFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePolicyRater::rateSurchargeForPeril(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.SURCHARGEFORPERIL", 0.85);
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

double AmerStoragePolicyRater::rateSurcharge(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.SURCHARGE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePolicyRater::rateDiscountByAge(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.DISCOUNTBYAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePolicyRater::rateDiscount(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.DISCOUNT", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePolicyRater::rateLevyByAge(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.LEVYBYAGE", 1.25);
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

double AmerStoragePolicyRater::rateCommissionByClass(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.COMMISSIONBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStoragePolicyRater::rateBrokerageByClass(const AmerStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_POLICY.BROKERAGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
