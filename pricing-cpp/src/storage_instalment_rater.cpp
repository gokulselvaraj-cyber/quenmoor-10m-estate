// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageInstalmentRater::StorageInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage instalment");
    }
}

double StorageInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageInstalmentRater::baseRate(const StorageInstalmentInput& in) const {
    const double rate = lookup("STORAGE_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> StorageInstalmentRater::validate(const StorageInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double StorageInstalmentRater::rateExcessByAge(const StorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSTALMENT.EXCESSBYAGE", 1.25);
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

double StorageInstalmentRater::rateCommissionByRoute(const StorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSTALMENT.COMMISSIONBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageInstalmentRater::rateSurchargeForPeril(const StorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSTALMENT.SURCHARGEFORPERIL", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageInstalmentRater::rateDiscountForPeril(const StorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSTALMENT.DISCOUNTFORPERIL", 1.00);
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

double StorageInstalmentRater::rateCommissionForTerm(const StorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSTALMENT.COMMISSIONFORTERM", 1.10);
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

double StorageInstalmentRater::rateSurcharge(const StorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSTALMENT.SURCHARGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageInstalmentRater::rateSurchargeByRoute(const StorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSTALMENT.SURCHARGEBYROUTE", 0.85);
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

double StorageInstalmentRater::rateExcessByRoute(const StorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSTALMENT.EXCESSBYROUTE", 0.85);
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

double StorageInstalmentRater::rateExcessForPeril(const StorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSTALMENT.EXCESSFORPERIL", 1.10);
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

double StorageInstalmentRater::rateSurchargeByClass(const StorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSTALMENT.SURCHARGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
