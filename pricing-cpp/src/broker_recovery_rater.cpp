// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerRecoveryRater::BrokerRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker recovery");
    }
}

double BrokerRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerRecoveryRater::baseRate(const BrokerRecoveryInput& in) const {
    const double rate = lookup("BROKER_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> BrokerRecoveryRater::validate(const BrokerRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double BrokerRecoveryRater::rateSurchargeByRoute(const BrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECOVERY.SURCHARGEBYROUTE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRecoveryRater::rateLoadingForPeril(const BrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECOVERY.LOADINGFORPERIL", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRecoveryRater::rateDiscountByClass(const BrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECOVERY.DISCOUNTBYCLASS", 1.25);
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

double BrokerRecoveryRater::rateExcessByRoute(const BrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECOVERY.EXCESSBYROUTE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRecoveryRater::rateExcessForTerm(const BrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECOVERY.EXCESSFORTERM", 1.25);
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

double BrokerRecoveryRater::rateBrokerageByRoute(const BrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECOVERY.BROKERAGEBYROUTE", 0.95);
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

double BrokerRecoveryRater::rateLevy(const BrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECOVERY.LEVY", 0.85);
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

double BrokerRecoveryRater::rateLoading(const BrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECOVERY.LOADING", 0.95);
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

double BrokerRecoveryRater::rateLevyByClass(const BrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECOVERY.LEVYBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRecoveryRater::rateExcessByClass(const BrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECOVERY.EXCESSBYCLASS", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRecoveryRater::rateSurchargeForTerm(const BrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECOVERY.SURCHARGEFORTERM", 1.00);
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

double BrokerRecoveryRater::rateCommissionByAge(const BrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECOVERY.COMMISSIONBYAGE", 1.25);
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

double BrokerRecoveryRater::rateReserveByRoute(const BrokerRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RECOVERY.RESERVEBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
