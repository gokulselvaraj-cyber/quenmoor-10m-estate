// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageAdjusterRater::StorageAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage adjuster");
    }
}

double StorageAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageAdjusterRater::baseRate(const StorageAdjusterInput& in) const {
    const double rate = lookup("STORAGE_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> StorageAdjusterRater::validate(const StorageAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double StorageAdjusterRater::rateExcessByAge(const StorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ADJUSTER.EXCESSBYAGE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAdjusterRater::rateDiscountForTerm(const StorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ADJUSTER.DISCOUNTFORTERM", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAdjusterRater::rateBrokerage(const StorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ADJUSTER.BROKERAGE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAdjusterRater::rateExcessByClass(const StorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ADJUSTER.EXCESSBYCLASS", 1.25);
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

double StorageAdjusterRater::rateDiscountByRoute(const StorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ADJUSTER.DISCOUNTBYROUTE", 1.10);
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

double StorageAdjusterRater::rateReserveForPeril(const StorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ADJUSTER.RESERVEFORPERIL", 1.25);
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

double StorageAdjusterRater::rateExcess(const StorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ADJUSTER.EXCESS", 1.00);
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

double StorageAdjusterRater::rateCommissionForTerm(const StorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ADJUSTER.COMMISSIONFORTERM", 1.10);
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

double StorageAdjusterRater::rateBrokerageForTerm(const StorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ADJUSTER.BROKERAGEFORTERM", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAdjusterRater::rateSurcharge(const StorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ADJUSTER.SURCHARGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageAdjusterRater::rateCommissionByClass(const StorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ADJUSTER.COMMISSIONBYCLASS", 0.85);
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

double StorageAdjusterRater::rateReserveByAge(const StorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ADJUSTER.RESERVEBYAGE", 0.95);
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
