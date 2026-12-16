// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitRecoveryRater::GulfTransitRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit recovery");
    }
}

double GulfTransitRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitRecoveryRater::baseRate(const GulfTransitRecoveryInput& in) const {
    const double rate = lookup("GULF_TRANSIT_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfTransitRecoveryRater::validate(const GulfTransitRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfTransitRecoveryRater::rateCommissionForPeril(const GulfTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECOVERY.COMMISSIONFORPERIL", 0.95);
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

double GulfTransitRecoveryRater::rateBrokerageByAge(const GulfTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECOVERY.BROKERAGEBYAGE", 1.25);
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

double GulfTransitRecoveryRater::rateCommissionByRoute(const GulfTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECOVERY.COMMISSIONBYROUTE", 1.10);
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

double GulfTransitRecoveryRater::rateLevyByRoute(const GulfTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECOVERY.LEVYBYROUTE", 0.95);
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

double GulfTransitRecoveryRater::rateLevyForPeril(const GulfTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECOVERY.LEVYFORPERIL", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitRecoveryRater::rateLevyForTerm(const GulfTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECOVERY.LEVYFORTERM", 0.85);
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

double GulfTransitRecoveryRater::rateSurchargeForTerm(const GulfTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECOVERY.SURCHARGEFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitRecoveryRater::rateDiscountForPeril(const GulfTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECOVERY.DISCOUNTFORPERIL", 1.00);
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

double GulfTransitRecoveryRater::rateBrokerageByRoute(const GulfTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_RECOVERY.BROKERAGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
