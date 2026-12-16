// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitRecoveryRater::AmerTransitRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit recovery");
    }
}

double AmerTransitRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitRecoveryRater::baseRate(const AmerTransitRecoveryInput& in) const {
    const double rate = lookup("AMER_TRANSIT_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerTransitRecoveryRater::validate(const AmerTransitRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerTransitRecoveryRater::rateLoadingForPeril(const AmerTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECOVERY.LOADINGFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRecoveryRater::rateReserve(const AmerTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECOVERY.RESERVE", 1.10);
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

double AmerTransitRecoveryRater::rateExcess(const AmerTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECOVERY.EXCESS", 0.95);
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

double AmerTransitRecoveryRater::rateLoading(const AmerTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECOVERY.LOADING", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRecoveryRater::rateExcessByClass(const AmerTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECOVERY.EXCESSBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRecoveryRater::rateBrokerageForPeril(const AmerTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECOVERY.BROKERAGEFORPERIL", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRecoveryRater::rateBrokerageByAge(const AmerTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECOVERY.BROKERAGEBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRecoveryRater::rateExcessByRoute(const AmerTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECOVERY.EXCESSBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRecoveryRater::rateCommissionForPeril(const AmerTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RECOVERY.COMMISSIONFORPERIL", 1.10);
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

}  // namespace qnm::pricing
