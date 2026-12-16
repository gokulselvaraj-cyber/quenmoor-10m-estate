// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStoragePolicyRater::EmeaStoragePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage policy");
    }
}

double EmeaStoragePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStoragePolicyRater::baseRate(const EmeaStoragePolicyInput& in) const {
    const double rate = lookup("EMEA_STORAGE_POLICY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaStoragePolicyRater::validate(const EmeaStoragePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaStoragePolicyRater::rateExcessByClass(const EmeaStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_POLICY.EXCESSBYCLASS", 1.00);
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

double EmeaStoragePolicyRater::rateReserveForPeril(const EmeaStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_POLICY.RESERVEFORPERIL", 1.00);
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

double EmeaStoragePolicyRater::rateSurchargeForTerm(const EmeaStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_POLICY.SURCHARGEFORTERM", 1.00);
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

double EmeaStoragePolicyRater::rateLevyByAge(const EmeaStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_POLICY.LEVYBYAGE", 0.95);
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

double EmeaStoragePolicyRater::rateLoadingByAge(const EmeaStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_POLICY.LOADINGBYAGE", 1.00);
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

double EmeaStoragePolicyRater::rateSurchargeForPeril(const EmeaStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_POLICY.SURCHARGEFORPERIL", 0.95);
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

double EmeaStoragePolicyRater::rateCommission(const EmeaStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_POLICY.COMMISSION", 1.00);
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

double EmeaStoragePolicyRater::rateReserveByAge(const EmeaStoragePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_POLICY.RESERVEBYAGE", 0.85);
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

}  // namespace qnm::pricing
