// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageExclusionRater::NordicStorageExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage exclusion");
    }
}

double NordicStorageExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageExclusionRater::baseRate(const NordicStorageExclusionInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicStorageExclusionRater::validate(const NordicStorageExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicStorageExclusionRater::rateReserveForTerm(const NordicStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCLUSION.RESERVEFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExclusionRater::rateDiscountByClass(const NordicStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCLUSION.DISCOUNTBYCLASS", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExclusionRater::rateSurchargeForPeril(const NordicStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCLUSION.SURCHARGEFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExclusionRater::rateDiscountForPeril(const NordicStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCLUSION.DISCOUNTFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExclusionRater::rateReserveByAge(const NordicStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCLUSION.RESERVEBYAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExclusionRater::rateReserveByClass(const NordicStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCLUSION.RESERVEBYCLASS", 1.00);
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

double NordicStorageExclusionRater::rateSurchargeForTerm(const NordicStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCLUSION.SURCHARGEFORTERM", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExclusionRater::rateBrokerageByClass(const NordicStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCLUSION.BROKERAGEBYCLASS", 0.85);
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

double NordicStorageExclusionRater::rateLevyForTerm(const NordicStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCLUSION.LEVYFORTERM", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExclusionRater::rateSurchargeByAge(const NordicStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCLUSION.SURCHARGEBYAGE", 0.85);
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

double NordicStorageExclusionRater::rateExcessByRoute(const NordicStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCLUSION.EXCESSBYROUTE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExclusionRater::rateDiscount(const NordicStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCLUSION.DISCOUNT", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
