// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandRenewalRater::EmeaInlandRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland renewal");
    }
}

double EmeaInlandRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandRenewalRater::baseRate(const EmeaInlandRenewalInput& in) const {
    const double rate = lookup("EMEA_INLAND_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaInlandRenewalRater::validate(const EmeaInlandRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaInlandRenewalRater::rateDiscountForTerm(const EmeaInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RENEWAL.DISCOUNTFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRenewalRater::rateCommissionForTerm(const EmeaInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RENEWAL.COMMISSIONFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRenewalRater::rateReserveForPeril(const EmeaInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RENEWAL.RESERVEFORPERIL", 0.85);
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

double EmeaInlandRenewalRater::rateReserve(const EmeaInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RENEWAL.RESERVE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRenewalRater::rateLoadingByClass(const EmeaInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RENEWAL.LOADINGBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRenewalRater::rateSurchargeByClass(const EmeaInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RENEWAL.SURCHARGEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
