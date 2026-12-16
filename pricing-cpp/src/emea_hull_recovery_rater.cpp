// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullRecoveryRater::EmeaHullRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull recovery");
    }
}

double EmeaHullRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullRecoveryRater::baseRate(const EmeaHullRecoveryInput& in) const {
    const double rate = lookup("EMEA_HULL_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaHullRecoveryRater::validate(const EmeaHullRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double EmeaHullRecoveryRater::rateCommission(const EmeaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECOVERY.COMMISSION", 1.10);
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

double EmeaHullRecoveryRater::rateLoadingByRoute(const EmeaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECOVERY.LOADINGBYROUTE", 0.95);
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

double EmeaHullRecoveryRater::rateDiscountByAge(const EmeaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECOVERY.DISCOUNTBYAGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRecoveryRater::rateExcessByClass(const EmeaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECOVERY.EXCESSBYCLASS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRecoveryRater::rateLoadingForPeril(const EmeaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECOVERY.LOADINGFORPERIL", 1.25);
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

double EmeaHullRecoveryRater::rateLoadingForTerm(const EmeaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECOVERY.LOADINGFORTERM", 1.00);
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

double EmeaHullRecoveryRater::rateBrokerageForTerm(const EmeaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECOVERY.BROKERAGEFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRecoveryRater::rateDiscountForTerm(const EmeaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECOVERY.DISCOUNTFORTERM", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRecoveryRater::rateDiscount(const EmeaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECOVERY.DISCOUNT", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRecoveryRater::rateReserveByAge(const EmeaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECOVERY.RESERVEBYAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRecoveryRater::rateSurchargeByAge(const EmeaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECOVERY.SURCHARGEBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullRecoveryRater::rateDiscountByClass(const EmeaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECOVERY.DISCOUNTBYCLASS", 1.25);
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

double EmeaHullRecoveryRater::rateLoadingByClass(const EmeaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RECOVERY.LOADINGBYCLASS", 0.95);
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

}  // namespace qnm::pricing
