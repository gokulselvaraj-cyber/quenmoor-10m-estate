// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageInstalmentRater::NordicStorageInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage instalment");
    }
}

double NordicStorageInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageInstalmentRater::baseRate(const NordicStorageInstalmentInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicStorageInstalmentRater::validate(const NordicStorageInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double NordicStorageInstalmentRater::rateSurchargeByClass(const NordicStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSTALMENT.SURCHARGEBYCLASS", 0.85);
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

double NordicStorageInstalmentRater::rateBrokerage(const NordicStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSTALMENT.BROKERAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInstalmentRater::rateReserveByClass(const NordicStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSTALMENT.RESERVEBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInstalmentRater::rateLevyByRoute(const NordicStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSTALMENT.LEVYBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInstalmentRater::rateDiscountForTerm(const NordicStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSTALMENT.DISCOUNTFORTERM", 1.25);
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

double NordicStorageInstalmentRater::rateCommissionByClass(const NordicStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSTALMENT.COMMISSIONBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInstalmentRater::rateSurchargeByRoute(const NordicStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSTALMENT.SURCHARGEBYROUTE", 0.95);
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

double NordicStorageInstalmentRater::rateCommissionByRoute(const NordicStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSTALMENT.COMMISSIONBYROUTE", 1.00);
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

double NordicStorageInstalmentRater::rateExcessByClass(const NordicStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSTALMENT.EXCESSBYCLASS", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInstalmentRater::rateSurchargeForTerm(const NordicStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSTALMENT.SURCHARGEFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInstalmentRater::rateSurchargeForPeril(const NordicStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INSTALMENT.SURCHARGEFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
