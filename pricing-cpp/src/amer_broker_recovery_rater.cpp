// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerRecoveryRater::AmerBrokerRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker recovery");
    }
}

double AmerBrokerRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerRecoveryRater::baseRate(const AmerBrokerRecoveryInput& in) const {
    const double rate = lookup("AMER_BROKER_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerBrokerRecoveryRater::validate(const AmerBrokerRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerBrokerRecoveryRater::rateCommissionByClass(const AmerBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECOVERY.COMMISSIONBYCLASS", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerRecoveryRater::rateCommissionByRoute(const AmerBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECOVERY.COMMISSIONBYROUTE", 1.25);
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

double AmerBrokerRecoveryRater::rateDiscountForTerm(const AmerBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECOVERY.DISCOUNTFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerRecoveryRater::rateExcessByRoute(const AmerBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECOVERY.EXCESSBYROUTE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerRecoveryRater::rateDiscountForPeril(const AmerBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECOVERY.DISCOUNTFORPERIL", 0.95);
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

double AmerBrokerRecoveryRater::rateSurchargeByRoute(const AmerBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECOVERY.SURCHARGEBYROUTE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerRecoveryRater::rateLoadingForTerm(const AmerBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECOVERY.LOADINGFORTERM", 1.10);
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

double AmerBrokerRecoveryRater::rateSurchargeByAge(const AmerBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECOVERY.SURCHARGEBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerRecoveryRater::rateLoadingByRoute(const AmerBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECOVERY.LOADINGBYROUTE", 1.00);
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

double AmerBrokerRecoveryRater::rateCommissionForTerm(const AmerBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECOVERY.COMMISSIONFORTERM", 1.25);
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

double AmerBrokerRecoveryRater::rateBrokerage(const AmerBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECOVERY.BROKERAGE", 0.85);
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

double AmerBrokerRecoveryRater::rateDiscountByAge(const AmerBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RECOVERY.DISCOUNTBYAGE", 1.00);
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

}  // namespace qnm::pricing
