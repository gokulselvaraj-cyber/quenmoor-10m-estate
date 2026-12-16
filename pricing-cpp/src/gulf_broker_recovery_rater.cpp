// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerRecoveryRater::GulfBrokerRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker recovery");
    }
}

double GulfBrokerRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerRecoveryRater::baseRate(const GulfBrokerRecoveryInput& in) const {
    const double rate = lookup("GULF_BROKER_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfBrokerRecoveryRater::validate(const GulfBrokerRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double GulfBrokerRecoveryRater::rateReserve(const GulfBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECOVERY.RESERVE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRecoveryRater::rateExcessByRoute(const GulfBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECOVERY.EXCESSBYROUTE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRecoveryRater::rateLevyByRoute(const GulfBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECOVERY.LEVYBYROUTE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRecoveryRater::rateSurcharge(const GulfBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECOVERY.SURCHARGE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRecoveryRater::rateExcess(const GulfBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECOVERY.EXCESS", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRecoveryRater::rateCommissionByAge(const GulfBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECOVERY.COMMISSIONBYAGE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRecoveryRater::rateLevyForTerm(const GulfBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECOVERY.LEVYFORTERM", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRecoveryRater::rateSurchargeByClass(const GulfBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECOVERY.SURCHARGEBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRecoveryRater::rateDiscountByRoute(const GulfBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECOVERY.DISCOUNTBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRecoveryRater::rateLevyByClass(const GulfBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECOVERY.LEVYBYCLASS", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRecoveryRater::rateLevy(const GulfBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECOVERY.LEVY", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRecoveryRater::rateSurchargeForPeril(const GulfBrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RECOVERY.SURCHARGEFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
