// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreRecoveryRater::OffshoreRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore recovery");
    }
}

double OffshoreRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreRecoveryRater::baseRate(const OffshoreRecoveryInput& in) const {
    const double rate = lookup("OFFSHORE_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> OffshoreRecoveryRater::validate(const OffshoreRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double OffshoreRecoveryRater::rateReserveByAge(const OffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECOVERY.RESERVEBYAGE", 1.10);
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

double OffshoreRecoveryRater::rateLevyForPeril(const OffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECOVERY.LEVYFORPERIL", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRecoveryRater::rateCommissionByRoute(const OffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECOVERY.COMMISSIONBYROUTE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRecoveryRater::rateBrokerageForPeril(const OffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECOVERY.BROKERAGEFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRecoveryRater::rateLevyByClass(const OffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECOVERY.LEVYBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRecoveryRater::rateExcessByRoute(const OffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECOVERY.EXCESSBYROUTE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
