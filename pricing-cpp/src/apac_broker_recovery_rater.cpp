// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerRecoveryRater::ApacBrokerRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker recovery");
    }
}

double ApacBrokerRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerRecoveryRater::baseRate(const ApacBrokerRecoveryInput& in) const {
    const double rate = lookup("APAC_BROKER_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacBrokerRecoveryRater::validate(const ApacBrokerRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacBrokerRecoveryRater::rateReserveByRoute(const ApacBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECOVERY.RESERVEBYROUTE", 0.85);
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

double ApacBrokerRecoveryRater::rateLevy(const ApacBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECOVERY.LEVY", 1.10);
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

double ApacBrokerRecoveryRater::rateExcessForPeril(const ApacBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECOVERY.EXCESSFORPERIL", 1.25);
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

double ApacBrokerRecoveryRater::rateDiscount(const ApacBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECOVERY.DISCOUNT", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerRecoveryRater::rateSurcharge(const ApacBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECOVERY.SURCHARGE", 1.00);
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

double ApacBrokerRecoveryRater::rateReserveByAge(const ApacBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECOVERY.RESERVEBYAGE", 0.85);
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

double ApacBrokerRecoveryRater::rateCommissionByClass(const ApacBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECOVERY.COMMISSIONBYCLASS", 1.10);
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

double ApacBrokerRecoveryRater::rateExcessByClass(const ApacBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECOVERY.EXCESSBYCLASS", 1.00);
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

double ApacBrokerRecoveryRater::rateDiscountByAge(const ApacBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECOVERY.DISCOUNTBYAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerRecoveryRater::rateExcessByAge(const ApacBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECOVERY.EXCESSBYAGE", 0.95);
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

double ApacBrokerRecoveryRater::rateLevyByAge(const ApacBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECOVERY.LEVYBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
