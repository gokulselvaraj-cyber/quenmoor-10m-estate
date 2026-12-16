// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageSalvageRater::NordicStorageSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage salvage");
    }
}

double NordicStorageSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageSalvageRater::baseRate(const NordicStorageSalvageInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicStorageSalvageRater::validate(const NordicStorageSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicStorageSalvageRater::rateLoadingForPeril(const NordicStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SALVAGE.LOADINGFORPERIL", 0.85);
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

double NordicStorageSalvageRater::rateReserveForPeril(const NordicStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SALVAGE.RESERVEFORPERIL", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSalvageRater::rateCommissionByAge(const NordicStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SALVAGE.COMMISSIONBYAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSalvageRater::rateReserveByAge(const NordicStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SALVAGE.RESERVEBYAGE", 1.10);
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

double NordicStorageSalvageRater::rateDiscount(const NordicStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SALVAGE.DISCOUNT", 0.95);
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

double NordicStorageSalvageRater::rateExcessForPeril(const NordicStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SALVAGE.EXCESSFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSalvageRater::rateLoadingByClass(const NordicStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SALVAGE.LOADINGBYCLASS", 1.10);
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

double NordicStorageSalvageRater::rateSurchargeByAge(const NordicStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SALVAGE.SURCHARGEBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSalvageRater::rateDiscountForTerm(const NordicStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SALVAGE.DISCOUNTFORTERM", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSalvageRater::rateLoadingByAge(const NordicStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SALVAGE.LOADINGBYAGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSalvageRater::rateLoadingForTerm(const NordicStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SALVAGE.LOADINGFORTERM", 0.95);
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

double NordicStorageSalvageRater::rateBrokerageByAge(const NordicStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SALVAGE.BROKERAGEBYAGE", 1.10);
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

double NordicStorageSalvageRater::rateSurchargeByRoute(const NordicStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SALVAGE.SURCHARGEBYROUTE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
