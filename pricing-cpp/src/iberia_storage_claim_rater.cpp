// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageClaimRater::IberiaStorageClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage claim");
    }
}

double IberiaStorageClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageClaimRater::baseRate(const IberiaStorageClaimInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_CLAIM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaStorageClaimRater::validate(const IberiaStorageClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double IberiaStorageClaimRater::rateExcess(const IberiaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAIM.EXCESS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageClaimRater::rateLoadingForTerm(const IberiaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAIM.LOADINGFORTERM", 1.25);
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

double IberiaStorageClaimRater::rateCommissionForPeril(const IberiaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAIM.COMMISSIONFORPERIL", 1.00);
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

double IberiaStorageClaimRater::rateBrokerageByRoute(const IberiaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAIM.BROKERAGEBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageClaimRater::rateCommissionForTerm(const IberiaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAIM.COMMISSIONFORTERM", 1.25);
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

double IberiaStorageClaimRater::rateSurchargeByClass(const IberiaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAIM.SURCHARGEBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageClaimRater::rateLevyByRoute(const IberiaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAIM.LEVYBYROUTE", 1.25);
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

double IberiaStorageClaimRater::rateExcessForTerm(const IberiaStorageClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAIM.EXCESSFORTERM", 0.95);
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

}  // namespace qnm::pricing
