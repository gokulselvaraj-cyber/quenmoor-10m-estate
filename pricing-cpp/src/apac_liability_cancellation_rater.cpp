// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityCancellationRater::ApacLiabilityCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability cancellation");
    }
}

double ApacLiabilityCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityCancellationRater::baseRate(const ApacLiabilityCancellationInput& in) const {
    const double rate = lookup("APAC_LIABILITY_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacLiabilityCancellationRater::validate(const ApacLiabilityCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacLiabilityCancellationRater::rateLoadingByAge(const ApacLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CANCELLATION.LOADINGBYAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCancellationRater::rateReserveByAge(const ApacLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CANCELLATION.RESERVEBYAGE", 1.00);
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

double ApacLiabilityCancellationRater::rateSurchargeByAge(const ApacLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CANCELLATION.SURCHARGEBYAGE", 0.95);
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

double ApacLiabilityCancellationRater::rateBrokerageByClass(const ApacLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CANCELLATION.BROKERAGEBYCLASS", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCancellationRater::rateLevyByClass(const ApacLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CANCELLATION.LEVYBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCancellationRater::rateSurcharge(const ApacLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CANCELLATION.SURCHARGE", 1.25);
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

double ApacLiabilityCancellationRater::rateReserveForPeril(const ApacLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CANCELLATION.RESERVEFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCancellationRater::rateDiscountByAge(const ApacLiabilityCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CANCELLATION.DISCOUNTBYAGE", 0.85);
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

}  // namespace qnm::pricing
