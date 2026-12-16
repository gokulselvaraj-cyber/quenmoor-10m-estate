// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceRecoveryRater::EmeaReinsuranceRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance recovery");
    }
}

double EmeaReinsuranceRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceRecoveryRater::baseRate(const EmeaReinsuranceRecoveryInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceRecoveryRater::validate(const EmeaReinsuranceRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaReinsuranceRecoveryRater::rateLoadingForPeril(const EmeaReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RECOVERY.LOADINGFORPERIL", 1.25);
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

double EmeaReinsuranceRecoveryRater::rateBrokerageForPeril(const EmeaReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RECOVERY.BROKERAGEFORPERIL", 1.25);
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

double EmeaReinsuranceRecoveryRater::rateSurchargeForTerm(const EmeaReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RECOVERY.SURCHARGEFORTERM", 0.85);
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

double EmeaReinsuranceRecoveryRater::rateDiscountForPeril(const EmeaReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RECOVERY.DISCOUNTFORPERIL", 1.25);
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

double EmeaReinsuranceRecoveryRater::rateDiscountForTerm(const EmeaReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RECOVERY.DISCOUNTFORTERM", 1.00);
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

double EmeaReinsuranceRecoveryRater::rateExcessForTerm(const EmeaReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RECOVERY.EXCESSFORTERM", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceRecoveryRater::rateBrokerageByClass(const EmeaReinsuranceRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RECOVERY.BROKERAGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
