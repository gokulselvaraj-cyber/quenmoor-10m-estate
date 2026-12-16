// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageCarrierRater::EmeaStorageCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage carrier");
    }
}

double EmeaStorageCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageCarrierRater::baseRate(const EmeaStorageCarrierInput& in) const {
    const double rate = lookup("EMEA_STORAGE_CARRIER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaStorageCarrierRater::validate(const EmeaStorageCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaStorageCarrierRater::rateLoadingForPeril(const EmeaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CARRIER.LOADINGFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCarrierRater::rateExcessForPeril(const EmeaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CARRIER.EXCESSFORPERIL", 0.85);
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

double EmeaStorageCarrierRater::rateExcessByAge(const EmeaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CARRIER.EXCESSBYAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCarrierRater::rateReserveByClass(const EmeaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CARRIER.RESERVEBYCLASS", 1.00);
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

double EmeaStorageCarrierRater::rateDiscount(const EmeaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CARRIER.DISCOUNT", 1.25);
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

double EmeaStorageCarrierRater::rateDiscountForPeril(const EmeaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CARRIER.DISCOUNTFORPERIL", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCarrierRater::rateDiscountForTerm(const EmeaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CARRIER.DISCOUNTFORTERM", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCarrierRater::rateBrokerage(const EmeaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CARRIER.BROKERAGE", 0.85);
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

double EmeaStorageCarrierRater::rateCommissionByRoute(const EmeaStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CARRIER.COMMISSIONBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
