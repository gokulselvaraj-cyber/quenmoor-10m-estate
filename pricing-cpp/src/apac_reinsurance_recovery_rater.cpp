// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceRecoveryRater::ApacReinsuranceRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance recovery");
    }
}

double ApacReinsuranceRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceRecoveryRater::baseRate(const ApacReinsuranceRecoveryInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacReinsuranceRecoveryRater::validate(const ApacReinsuranceRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacReinsuranceRecoveryRater::rateExcessForTerm(const ApacReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECOVERY.EXCESSFORTERM", 0.85);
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

double ApacReinsuranceRecoveryRater::rateDiscountForPeril(const ApacReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECOVERY.DISCOUNTFORPERIL", 1.00);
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

double ApacReinsuranceRecoveryRater::rateSurchargeForPeril(const ApacReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECOVERY.SURCHARGEFORPERIL", 1.10);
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

double ApacReinsuranceRecoveryRater::rateLevy(const ApacReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECOVERY.LEVY", 1.10);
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

double ApacReinsuranceRecoveryRater::rateReserveByRoute(const ApacReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECOVERY.RESERVEBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRecoveryRater::rateDiscountByClass(const ApacReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RECOVERY.DISCOUNTBYCLASS", 0.85);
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
