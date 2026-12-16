// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityDeductibleRater::NordicLiabilityDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability deductible");
    }
}

double NordicLiabilityDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityDeductibleRater::baseRate(const NordicLiabilityDeductibleInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicLiabilityDeductibleRater::validate(const NordicLiabilityDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicLiabilityDeductibleRater::rateLevy(const NordicLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEDUCTIBLE.LEVY", 1.00);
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

double NordicLiabilityDeductibleRater::rateReserve(const NordicLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEDUCTIBLE.RESERVE", 1.10);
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

double NordicLiabilityDeductibleRater::rateDiscountForPeril(const NordicLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEDUCTIBLE.DISCOUNTFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityDeductibleRater::rateExcessForPeril(const NordicLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEDUCTIBLE.EXCESSFORPERIL", 1.10);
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

double NordicLiabilityDeductibleRater::rateLoadingByClass(const NordicLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEDUCTIBLE.LOADINGBYCLASS", 0.95);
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

double NordicLiabilityDeductibleRater::rateCommissionByAge(const NordicLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEDUCTIBLE.COMMISSIONBYAGE", 1.25);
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

double NordicLiabilityDeductibleRater::rateCommissionForPeril(const NordicLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEDUCTIBLE.COMMISSIONFORPERIL", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityDeductibleRater::rateReserveByAge(const NordicLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEDUCTIBLE.RESERVEBYAGE", 1.10);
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

}  // namespace qnm::pricing
