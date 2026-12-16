// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreAllocationRater::ApacOffshoreAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore allocation");
    }
}

double ApacOffshoreAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreAllocationRater::baseRate(const ApacOffshoreAllocationInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacOffshoreAllocationRater::validate(const ApacOffshoreAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacOffshoreAllocationRater::rateCommissionByClass(const ApacOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ALLOCATION.COMMISSIONBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreAllocationRater::rateCommission(const ApacOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ALLOCATION.COMMISSION", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreAllocationRater::rateDiscountForPeril(const ApacOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ALLOCATION.DISCOUNTFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreAllocationRater::rateLevyByClass(const ApacOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ALLOCATION.LEVYBYCLASS", 1.00);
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

double ApacOffshoreAllocationRater::rateExcessForPeril(const ApacOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ALLOCATION.EXCESSFORPERIL", 1.25);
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

}  // namespace qnm::pricing
