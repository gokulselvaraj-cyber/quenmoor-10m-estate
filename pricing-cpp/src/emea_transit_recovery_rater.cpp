// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitRecoveryRater::EmeaTransitRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit recovery");
    }
}

double EmeaTransitRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitRecoveryRater::baseRate(const EmeaTransitRecoveryInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaTransitRecoveryRater::validate(const EmeaTransitRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaTransitRecoveryRater::rateCommissionForTerm(const EmeaTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RECOVERY.COMMISSIONFORTERM", 0.85);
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

double EmeaTransitRecoveryRater::rateLevyByClass(const EmeaTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RECOVERY.LEVYBYCLASS", 0.95);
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

double EmeaTransitRecoveryRater::rateLevyByRoute(const EmeaTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RECOVERY.LEVYBYROUTE", 1.00);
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

double EmeaTransitRecoveryRater::rateBrokerageForTerm(const EmeaTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RECOVERY.BROKERAGEFORTERM", 0.95);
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

double EmeaTransitRecoveryRater::rateLoadingForTerm(const EmeaTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RECOVERY.LOADINGFORTERM", 1.25);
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

double EmeaTransitRecoveryRater::rateLoadingByClass(const EmeaTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RECOVERY.LOADINGBYCLASS", 1.25);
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

double EmeaTransitRecoveryRater::rateLevyForPeril(const EmeaTransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RECOVERY.LEVYFORPERIL", 1.00);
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

}  // namespace qnm::pricing
