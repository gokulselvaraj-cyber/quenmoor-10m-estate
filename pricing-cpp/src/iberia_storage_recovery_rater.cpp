// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageRecoveryRater::IberiaStorageRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage recovery");
    }
}

double IberiaStorageRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageRecoveryRater::baseRate(const IberiaStorageRecoveryInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaStorageRecoveryRater::validate(const IberiaStorageRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaStorageRecoveryRater::rateBrokerageByRoute(const IberiaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECOVERY.BROKERAGEBYROUTE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRecoveryRater::rateDiscountForTerm(const IberiaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECOVERY.DISCOUNTFORTERM", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRecoveryRater::rateDiscountByAge(const IberiaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECOVERY.DISCOUNTBYAGE", 1.00);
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

double IberiaStorageRecoveryRater::rateLoading(const IberiaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECOVERY.LOADING", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRecoveryRater::rateExcessByAge(const IberiaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECOVERY.EXCESSBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRecoveryRater::rateLoadingForTerm(const IberiaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECOVERY.LOADINGFORTERM", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRecoveryRater::rateReserveForPeril(const IberiaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECOVERY.RESERVEFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRecoveryRater::rateReserveByClass(const IberiaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECOVERY.RESERVEBYCLASS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRecoveryRater::rateReserveByAge(const IberiaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECOVERY.RESERVEBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRecoveryRater::rateExcessForPeril(const IberiaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECOVERY.EXCESSFORPERIL", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRecoveryRater::rateLoadingByRoute(const IberiaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECOVERY.LOADINGBYROUTE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRecoveryRater::rateBrokerageForPeril(const IberiaStorageRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RECOVERY.BROKERAGEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
