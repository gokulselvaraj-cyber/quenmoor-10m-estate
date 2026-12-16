// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageHoldRater::AmerStorageHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage hold");
    }
}

double AmerStorageHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageHoldRater::baseRate(const AmerStorageHoldInput& in) const {
    const double rate = lookup("AMER_STORAGE_HOLD.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerStorageHoldRater::validate(const AmerStorageHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerStorageHoldRater::rateLoadingForPeril(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.LOADINGFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageHoldRater::rateReserve(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.RESERVE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageHoldRater::rateDiscountForPeril(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.DISCOUNTFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageHoldRater::rateLevyByClass(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.LEVYBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageHoldRater::rateSurchargeForPeril(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.SURCHARGEFORPERIL", 0.95);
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

double AmerStorageHoldRater::rateLevyForPeril(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.LEVYFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageHoldRater::rateLoadingByRoute(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.LOADINGBYROUTE", 1.10);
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

double AmerStorageHoldRater::rateBrokerageByRoute(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.BROKERAGEBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageHoldRater::rateBrokerageByClass(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.BROKERAGEBYCLASS", 0.85);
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

double AmerStorageHoldRater::rateLoading(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.LOADING", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageHoldRater::rateDiscountForTerm(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.DISCOUNTFORTERM", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageHoldRater::rateExcessForPeril(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.EXCESSFORPERIL", 1.25);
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

double AmerStorageHoldRater::rateDiscountByRoute(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.DISCOUNTBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageHoldRater::rateReserveForTerm(const AmerStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_HOLD.RESERVEFORTERM", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
