// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageWarrantyRater::ApacStorageWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage warranty");
    }
}

double ApacStorageWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageWarrantyRater::baseRate(const ApacStorageWarrantyInput& in) const {
    const double rate = lookup("APAC_STORAGE_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacStorageWarrantyRater::validate(const ApacStorageWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacStorageWarrantyRater::rateBrokerageByRoute(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.BROKERAGEBYROUTE", 1.25);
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

double ApacStorageWarrantyRater::rateDiscountByClass(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.DISCOUNTBYCLASS", 1.00);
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

double ApacStorageWarrantyRater::rateReserveForTerm(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.RESERVEFORTERM", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageWarrantyRater::rateDiscountForPeril(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.DISCOUNTFORPERIL", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageWarrantyRater::rateSurchargeForTerm(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.SURCHARGEFORTERM", 1.10);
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

double ApacStorageWarrantyRater::rateLevyByClass(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.LEVYBYCLASS", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageWarrantyRater::rateLevyForPeril(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.LEVYFORPERIL", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageWarrantyRater::rateSurchargeByClass(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.SURCHARGEBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageWarrantyRater::rateExcessByRoute(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.EXCESSBYROUTE", 0.85);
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

double ApacStorageWarrantyRater::rateLevyByRoute(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.LEVYBYROUTE", 0.95);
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

double ApacStorageWarrantyRater::rateCommissionByRoute(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.COMMISSIONBYROUTE", 0.85);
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

double ApacStorageWarrantyRater::rateExcessByAge(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.EXCESSBYAGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageWarrantyRater::rateDiscount(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.DISCOUNT", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageWarrantyRater::rateLoading(const ApacStorageWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_WARRANTY.LOADING", 0.95);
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

}  // namespace qnm::pricing
