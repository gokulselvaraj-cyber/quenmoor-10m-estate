// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullRecoveryRater::IberiaHullRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull recovery");
    }
}

double IberiaHullRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullRecoveryRater::baseRate(const IberiaHullRecoveryInput& in) const {
    const double rate = lookup("IBERIA_HULL_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaHullRecoveryRater::validate(const IberiaHullRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaHullRecoveryRater::rateCommissionByRoute(const IberiaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECOVERY.COMMISSIONBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRecoveryRater::rateSurchargeByRoute(const IberiaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECOVERY.SURCHARGEBYROUTE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRecoveryRater::rateLoadingForTerm(const IberiaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECOVERY.LOADINGFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRecoveryRater::rateDiscountForPeril(const IberiaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECOVERY.DISCOUNTFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRecoveryRater::rateSurchargeByAge(const IberiaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECOVERY.SURCHARGEBYAGE", 1.25);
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

double IberiaHullRecoveryRater::rateReserveByClass(const IberiaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECOVERY.RESERVEBYCLASS", 1.10);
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

double IberiaHullRecoveryRater::rateReserveByRoute(const IberiaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECOVERY.RESERVEBYROUTE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRecoveryRater::rateCommissionByAge(const IberiaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECOVERY.COMMISSIONBYAGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRecoveryRater::rateDiscountByClass(const IberiaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECOVERY.DISCOUNTBYCLASS", 1.10);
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

double IberiaHullRecoveryRater::rateLevyByRoute(const IberiaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECOVERY.LEVYBYROUTE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRecoveryRater::rateBrokerageByAge(const IberiaHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RECOVERY.BROKERAGEBYAGE", 1.10);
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

}  // namespace qnm::pricing
