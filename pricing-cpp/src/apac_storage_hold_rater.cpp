// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageHoldRater::ApacStorageHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage hold");
    }
}

double ApacStorageHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageHoldRater::baseRate(const ApacStorageHoldInput& in) const {
    const double rate = lookup("APAC_STORAGE_HOLD.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacStorageHoldRater::validate(const ApacStorageHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacStorageHoldRater::rateCommission(const ApacStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_HOLD.COMMISSION", 1.10);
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

double ApacStorageHoldRater::rateLevyByRoute(const ApacStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_HOLD.LEVYBYROUTE", 0.95);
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

double ApacStorageHoldRater::rateExcessByRoute(const ApacStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_HOLD.EXCESSBYROUTE", 1.25);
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

double ApacStorageHoldRater::rateReserveByClass(const ApacStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_HOLD.RESERVEBYCLASS", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageHoldRater::rateBrokerageByClass(const ApacStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_HOLD.BROKERAGEBYCLASS", 1.00);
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

double ApacStorageHoldRater::rateBrokerageByRoute(const ApacStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_HOLD.BROKERAGEBYROUTE", 1.10);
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

double ApacStorageHoldRater::rateLoadingByRoute(const ApacStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_HOLD.LOADINGBYROUTE", 1.10);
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

double ApacStorageHoldRater::rateExcess(const ApacStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_HOLD.EXCESS", 1.10);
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

double ApacStorageHoldRater::rateExcessByAge(const ApacStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_HOLD.EXCESSBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageHoldRater::rateCommissionByAge(const ApacStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_HOLD.COMMISSIONBYAGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageHoldRater::rateCommissionByRoute(const ApacStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_HOLD.COMMISSIONBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
