// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreRenewalRater::EmeaOffshoreRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore renewal");
    }
}

double EmeaOffshoreRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreRenewalRater::baseRate(const EmeaOffshoreRenewalInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreRenewalRater::validate(const EmeaOffshoreRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaOffshoreRenewalRater::rateReserveByAge(const EmeaOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RENEWAL.RESERVEBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRenewalRater::rateLoadingForTerm(const EmeaOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RENEWAL.LOADINGFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRenewalRater::rateSurchargeForTerm(const EmeaOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RENEWAL.SURCHARGEFORTERM", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRenewalRater::rateLevyForTerm(const EmeaOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RENEWAL.LEVYFORTERM", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRenewalRater::rateLevyByClass(const EmeaOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RENEWAL.LEVYBYCLASS", 1.25);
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

double EmeaOffshoreRenewalRater::rateDiscountByAge(const EmeaOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RENEWAL.DISCOUNTBYAGE", 1.10);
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

double EmeaOffshoreRenewalRater::rateReserveForPeril(const EmeaOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RENEWAL.RESERVEFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRenewalRater::rateReserveForTerm(const EmeaOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RENEWAL.RESERVEFORTERM", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
