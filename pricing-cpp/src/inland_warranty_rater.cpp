// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandWarrantyRater::InlandWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland warranty");
    }
}

double InlandWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandWarrantyRater::baseRate(const InlandWarrantyInput& in) const {
    const double rate = lookup("INLAND_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> InlandWarrantyRater::validate(const InlandWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double InlandWarrantyRater::rateSurchargeByAge(const InlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_WARRANTY.SURCHARGEBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandWarrantyRater::rateBrokerageByAge(const InlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_WARRANTY.BROKERAGEBYAGE", 1.25);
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

double InlandWarrantyRater::rateLevyByRoute(const InlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_WARRANTY.LEVYBYROUTE", 0.85);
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

double InlandWarrantyRater::rateDiscountForPeril(const InlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_WARRANTY.DISCOUNTFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandWarrantyRater::rateCommissionByAge(const InlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_WARRANTY.COMMISSIONBYAGE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandWarrantyRater::rateReserveForPeril(const InlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_WARRANTY.RESERVEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandWarrantyRater::rateSurcharge(const InlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_WARRANTY.SURCHARGE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandWarrantyRater::rateLoadingByRoute(const InlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_WARRANTY.LOADINGBYROUTE", 1.25);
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

double InlandWarrantyRater::rateLoadingByClass(const InlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_WARRANTY.LOADINGBYCLASS", 0.95);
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

double InlandWarrantyRater::rateDiscountByAge(const InlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_WARRANTY.DISCOUNTBYAGE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandWarrantyRater::rateExcess(const InlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_WARRANTY.EXCESS", 0.95);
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
