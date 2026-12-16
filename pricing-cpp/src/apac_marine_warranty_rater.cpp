// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineWarrantyRater::ApacMarineWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine warranty");
    }
}

double ApacMarineWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineWarrantyRater::baseRate(const ApacMarineWarrantyInput& in) const {
    const double rate = lookup("APAC_MARINE_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacMarineWarrantyRater::validate(const ApacMarineWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacMarineWarrantyRater::rateReserve(const ApacMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_WARRANTY.RESERVE", 0.85);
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

double ApacMarineWarrantyRater::rateBrokerageByRoute(const ApacMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_WARRANTY.BROKERAGEBYROUTE", 1.25);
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

double ApacMarineWarrantyRater::rateLoadingByClass(const ApacMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_WARRANTY.LOADINGBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineWarrantyRater::rateExcessForTerm(const ApacMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_WARRANTY.EXCESSFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineWarrantyRater::rateLoadingByAge(const ApacMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_WARRANTY.LOADINGBYAGE", 0.95);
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

double ApacMarineWarrantyRater::rateDiscountForPeril(const ApacMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_WARRANTY.DISCOUNTFORPERIL", 1.00);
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

double ApacMarineWarrantyRater::rateDiscountByClass(const ApacMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_WARRANTY.DISCOUNTBYCLASS", 0.95);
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

double ApacMarineWarrantyRater::rateLoading(const ApacMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_WARRANTY.LOADING", 1.00);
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

double ApacMarineWarrantyRater::rateCommissionForPeril(const ApacMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_WARRANTY.COMMISSIONFORPERIL", 1.10);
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

double ApacMarineWarrantyRater::rateBrokerageForPeril(const ApacMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_WARRANTY.BROKERAGEFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
