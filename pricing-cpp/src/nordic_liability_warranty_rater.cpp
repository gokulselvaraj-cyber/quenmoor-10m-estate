// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityWarrantyRater::NordicLiabilityWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability warranty");
    }
}

double NordicLiabilityWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityWarrantyRater::baseRate(const NordicLiabilityWarrantyInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicLiabilityWarrantyRater::validate(const NordicLiabilityWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicLiabilityWarrantyRater::rateCommissionForTerm(const NordicLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_WARRANTY.COMMISSIONFORTERM", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityWarrantyRater::rateCommissionByClass(const NordicLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_WARRANTY.COMMISSIONBYCLASS", 1.00);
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

double NordicLiabilityWarrantyRater::rateDiscountForPeril(const NordicLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_WARRANTY.DISCOUNTFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityWarrantyRater::rateLoadingByAge(const NordicLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_WARRANTY.LOADINGBYAGE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityWarrantyRater::rateLoadingForPeril(const NordicLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_WARRANTY.LOADINGFORPERIL", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityWarrantyRater::rateLoadingForTerm(const NordicLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_WARRANTY.LOADINGFORTERM", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityWarrantyRater::rateDiscountByAge(const NordicLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_WARRANTY.DISCOUNTBYAGE", 1.10);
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

double NordicLiabilityWarrantyRater::rateExcessByAge(const NordicLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_WARRANTY.EXCESSBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityWarrantyRater::rateDiscountByClass(const NordicLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_WARRANTY.DISCOUNTBYCLASS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityWarrantyRater::rateDiscount(const NordicLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_WARRANTY.DISCOUNT", 1.25);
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

double NordicLiabilityWarrantyRater::rateBrokerageForPeril(const NordicLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_WARRANTY.BROKERAGEFORPERIL", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
