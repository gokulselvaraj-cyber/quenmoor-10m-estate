// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandRecoveryRater::NordicInlandRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland recovery");
    }
}

double NordicInlandRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandRecoveryRater::baseRate(const NordicInlandRecoveryInput& in) const {
    const double rate = lookup("NORDIC_INLAND_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicInlandRecoveryRater::validate(const NordicInlandRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicInlandRecoveryRater::rateSurchargeByAge(const NordicInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECOVERY.SURCHARGEBYAGE", 0.85);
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

double NordicInlandRecoveryRater::rateLoadingByClass(const NordicInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECOVERY.LOADINGBYCLASS", 0.95);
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

double NordicInlandRecoveryRater::rateCommissionByAge(const NordicInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECOVERY.COMMISSIONBYAGE", 0.95);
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

double NordicInlandRecoveryRater::rateLoading(const NordicInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECOVERY.LOADING", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandRecoveryRater::rateDiscountForTerm(const NordicInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECOVERY.DISCOUNTFORTERM", 1.25);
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

double NordicInlandRecoveryRater::rateSurcharge(const NordicInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECOVERY.SURCHARGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandRecoveryRater::rateExcessByAge(const NordicInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECOVERY.EXCESSBYAGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandRecoveryRater::rateLoadingForPeril(const NordicInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECOVERY.LOADINGFORPERIL", 0.85);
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

double NordicInlandRecoveryRater::rateCommissionForPeril(const NordicInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_RECOVERY.COMMISSIONFORPERIL", 0.95);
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

}  // namespace qnm::pricing
