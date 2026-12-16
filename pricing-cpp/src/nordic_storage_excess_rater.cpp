// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageExcessRater::NordicStorageExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage excess");
    }
}

double NordicStorageExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageExcessRater::baseRate(const NordicStorageExcessInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicStorageExcessRater::validate(const NordicStorageExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double NordicStorageExcessRater::rateCommissionForPeril(const NordicStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCESS.COMMISSIONFORPERIL", 0.85);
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

double NordicStorageExcessRater::rateReserveByRoute(const NordicStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCESS.RESERVEBYROUTE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExcessRater::rateReserveByAge(const NordicStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCESS.RESERVEBYAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExcessRater::rateBrokerageForTerm(const NordicStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCESS.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExcessRater::rateExcess(const NordicStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCESS.EXCESS", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExcessRater::rateLoadingForTerm(const NordicStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCESS.LOADINGFORTERM", 1.00);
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

double NordicStorageExcessRater::rateLoadingByClass(const NordicStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCESS.LOADINGBYCLASS", 1.00);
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

double NordicStorageExcessRater::rateCommissionByRoute(const NordicStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCESS.COMMISSIONBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageExcessRater::rateDiscountForTerm(const NordicStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_EXCESS.DISCOUNTFORTERM", 1.00);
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

}  // namespace qnm::pricing
