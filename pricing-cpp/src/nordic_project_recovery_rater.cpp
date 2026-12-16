// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectRecoveryRater::NordicProjectRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project recovery");
    }
}

double NordicProjectRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectRecoveryRater::baseRate(const NordicProjectRecoveryInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicProjectRecoveryRater::validate(const NordicProjectRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicProjectRecoveryRater::rateLevyByAge(const NordicProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECOVERY.LEVYBYAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRecoveryRater::rateBrokerageByRoute(const NordicProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECOVERY.BROKERAGEBYROUTE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRecoveryRater::rateCommissionByAge(const NordicProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECOVERY.COMMISSIONBYAGE", 1.00);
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

double NordicProjectRecoveryRater::rateBrokerageForPeril(const NordicProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECOVERY.BROKERAGEFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRecoveryRater::rateExcessByRoute(const NordicProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECOVERY.EXCESSBYROUTE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRecoveryRater::rateLevy(const NordicProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECOVERY.LEVY", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRecoveryRater::rateDiscountByClass(const NordicProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECOVERY.DISCOUNTBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRecoveryRater::rateExcess(const NordicProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECOVERY.EXCESS", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRecoveryRater::rateExcessForTerm(const NordicProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECOVERY.EXCESSFORTERM", 0.85);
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

double NordicProjectRecoveryRater::rateDiscount(const NordicProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECOVERY.DISCOUNT", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRecoveryRater::rateDiscountByAge(const NordicProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECOVERY.DISCOUNTBYAGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRecoveryRater::rateCommissionByRoute(const NordicProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECOVERY.COMMISSIONBYROUTE", 0.95);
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

double NordicProjectRecoveryRater::rateReserve(const NordicProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RECOVERY.RESERVE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
