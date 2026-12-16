// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandRecoveryRater::EmeaInlandRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland recovery");
    }
}

double EmeaInlandRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandRecoveryRater::baseRate(const EmeaInlandRecoveryInput& in) const {
    const double rate = lookup("EMEA_INLAND_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaInlandRecoveryRater::validate(const EmeaInlandRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaInlandRecoveryRater::rateLoadingByRoute(const EmeaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECOVERY.LOADINGBYROUTE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRecoveryRater::rateLevyByRoute(const EmeaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECOVERY.LEVYBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRecoveryRater::rateSurchargeByClass(const EmeaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECOVERY.SURCHARGEBYCLASS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRecoveryRater::rateBrokerageForTerm(const EmeaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECOVERY.BROKERAGEFORTERM", 1.25);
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

double EmeaInlandRecoveryRater::rateReserveForPeril(const EmeaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECOVERY.RESERVEFORPERIL", 1.10);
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

double EmeaInlandRecoveryRater::rateSurcharge(const EmeaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECOVERY.SURCHARGE", 1.00);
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

double EmeaInlandRecoveryRater::rateReserveByRoute(const EmeaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECOVERY.RESERVEBYROUTE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRecoveryRater::rateDiscountForPeril(const EmeaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECOVERY.DISCOUNTFORPERIL", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRecoveryRater::rateCommissionByClass(const EmeaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECOVERY.COMMISSIONBYCLASS", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRecoveryRater::rateBrokerageForPeril(const EmeaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECOVERY.BROKERAGEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRecoveryRater::rateDiscountByAge(const EmeaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECOVERY.DISCOUNTBYAGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRecoveryRater::rateDiscountByClass(const EmeaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECOVERY.DISCOUNTBYCLASS", 0.95);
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

double EmeaInlandRecoveryRater::rateBrokerage(const EmeaInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECOVERY.BROKERAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
