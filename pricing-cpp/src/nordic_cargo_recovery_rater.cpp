// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoRecoveryRater::NordicCargoRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo recovery");
    }
}

double NordicCargoRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoRecoveryRater::baseRate(const NordicCargoRecoveryInput& in) const {
    const double rate = lookup("NORDIC_CARGO_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicCargoRecoveryRater::validate(const NordicCargoRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicCargoRecoveryRater::rateCommissionByAge(const NordicCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECOVERY.COMMISSIONBYAGE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRecoveryRater::rateLevyForPeril(const NordicCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECOVERY.LEVYFORPERIL", 1.25);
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

double NordicCargoRecoveryRater::rateLoadingByAge(const NordicCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECOVERY.LOADINGBYAGE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRecoveryRater::rateSurchargeForTerm(const NordicCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECOVERY.SURCHARGEFORTERM", 0.95);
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

double NordicCargoRecoveryRater::rateCommission(const NordicCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECOVERY.COMMISSION", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRecoveryRater::rateCommissionByRoute(const NordicCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECOVERY.COMMISSIONBYROUTE", 1.10);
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

double NordicCargoRecoveryRater::rateDiscountForPeril(const NordicCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECOVERY.DISCOUNTFORPERIL", 0.85);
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

double NordicCargoRecoveryRater::rateLevyByClass(const NordicCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECOVERY.LEVYBYCLASS", 1.25);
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

double NordicCargoRecoveryRater::rateLoading(const NordicCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECOVERY.LOADING", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRecoveryRater::rateReserveByRoute(const NordicCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECOVERY.RESERVEBYROUTE", 0.95);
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

double NordicCargoRecoveryRater::rateDiscountForTerm(const NordicCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RECOVERY.DISCOUNTFORTERM", 1.10);
    if (in.quantity > 1000000) {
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
