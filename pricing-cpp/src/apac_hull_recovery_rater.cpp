// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullRecoveryRater::ApacHullRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull recovery");
    }
}

double ApacHullRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullRecoveryRater::baseRate(const ApacHullRecoveryInput& in) const {
    const double rate = lookup("APAC_HULL_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacHullRecoveryRater::validate(const ApacHullRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacHullRecoveryRater::rateExcessByClass(const ApacHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECOVERY.EXCESSBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRecoveryRater::rateReserve(const ApacHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECOVERY.RESERVE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRecoveryRater::rateCommissionForPeril(const ApacHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECOVERY.COMMISSIONFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRecoveryRater::rateLoadingByRoute(const ApacHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECOVERY.LOADINGBYROUTE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRecoveryRater::rateLoading(const ApacHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECOVERY.LOADING", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRecoveryRater::rateReserveByRoute(const ApacHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECOVERY.RESERVEBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRecoveryRater::rateExcess(const ApacHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECOVERY.EXCESS", 1.10);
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

double ApacHullRecoveryRater::rateReserveByClass(const ApacHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECOVERY.RESERVEBYCLASS", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRecoveryRater::rateCommissionByAge(const ApacHullRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RECOVERY.COMMISSIONBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
