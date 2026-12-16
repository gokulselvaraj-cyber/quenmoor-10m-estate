// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageWarrantyRater::StorageWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage warranty");
    }
}

double StorageWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageWarrantyRater::baseRate(const StorageWarrantyInput& in) const {
    const double rate = lookup("STORAGE_WARRANTY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> StorageWarrantyRater::validate(const StorageWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double StorageWarrantyRater::rateBrokerage(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.BROKERAGE", 0.95);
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

double StorageWarrantyRater::rateReserveForTerm(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.RESERVEFORTERM", 0.95);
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

double StorageWarrantyRater::rateExcessByClass(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.EXCESSBYCLASS", 1.25);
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

double StorageWarrantyRater::rateLoadingByRoute(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.LOADINGBYROUTE", 0.95);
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

double StorageWarrantyRater::rateReserve(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.RESERVE", 1.00);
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

double StorageWarrantyRater::rateBrokerageByAge(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.BROKERAGEBYAGE", 0.95);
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

double StorageWarrantyRater::rateDiscountByRoute(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.DISCOUNTBYROUTE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageWarrantyRater::rateSurcharge(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.SURCHARGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageWarrantyRater::rateLevyByClass(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.LEVYBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageWarrantyRater::rateBrokerageByRoute(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.BROKERAGEBYROUTE", 0.85);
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

double StorageWarrantyRater::rateSurchargeByRoute(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.SURCHARGEBYROUTE", 1.10);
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

double StorageWarrantyRater::rateCommissionByAge(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.COMMISSIONBYAGE", 0.95);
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

double StorageWarrantyRater::rateExcessByRoute(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.EXCESSBYROUTE", 0.95);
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

double StorageWarrantyRater::rateCommissionForPeril(const StorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_WARRANTY.COMMISSIONFORPERIL", 0.85);
    if (in.reserve_amount > 25000000) {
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
