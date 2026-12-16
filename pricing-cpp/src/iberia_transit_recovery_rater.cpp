// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitRecoveryRater::IberiaTransitRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit recovery");
    }
}

double IberiaTransitRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitRecoveryRater::baseRate(const IberiaTransitRecoveryInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaTransitRecoveryRater::validate(const IberiaTransitRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaTransitRecoveryRater::rateSurchargeForPeril(const IberiaTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RECOVERY.SURCHARGEFORPERIL", 0.95);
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

double IberiaTransitRecoveryRater::rateLoadingForTerm(const IberiaTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RECOVERY.LOADINGFORTERM", 1.25);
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

double IberiaTransitRecoveryRater::rateBrokerageForTerm(const IberiaTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RECOVERY.BROKERAGEFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitRecoveryRater::rateCommissionByRoute(const IberiaTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RECOVERY.COMMISSIONBYROUTE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitRecoveryRater::rateSurchargeForTerm(const IberiaTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RECOVERY.SURCHARGEFORTERM", 0.85);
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
