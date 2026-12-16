// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineRecoveryRater::GulfMarineRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine recovery");
    }
}

double GulfMarineRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineRecoveryRater::baseRate(const GulfMarineRecoveryInput& in) const {
    const double rate = lookup("GULF_MARINE_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfMarineRecoveryRater::validate(const GulfMarineRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfMarineRecoveryRater::rateDiscountForTerm(const GulfMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECOVERY.DISCOUNTFORTERM", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineRecoveryRater::rateReserveForTerm(const GulfMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECOVERY.RESERVEFORTERM", 0.85);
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

double GulfMarineRecoveryRater::rateExcessByClass(const GulfMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECOVERY.EXCESSBYCLASS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineRecoveryRater::rateBrokerageByRoute(const GulfMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECOVERY.BROKERAGEBYROUTE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineRecoveryRater::rateBrokerage(const GulfMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECOVERY.BROKERAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineRecoveryRater::rateDiscountByRoute(const GulfMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECOVERY.DISCOUNTBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineRecoveryRater::rateCommissionForPeril(const GulfMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECOVERY.COMMISSIONFORPERIL", 0.85);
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

double GulfMarineRecoveryRater::rateLoadingByAge(const GulfMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECOVERY.LOADINGBYAGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineRecoveryRater::rateCommissionByRoute(const GulfMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECOVERY.COMMISSIONBYROUTE", 0.85);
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

double GulfMarineRecoveryRater::rateExcessByAge(const GulfMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECOVERY.EXCESSBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineRecoveryRater::rateCommissionByAge(const GulfMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECOVERY.COMMISSIONBYAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineRecoveryRater::rateDiscountByAge(const GulfMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECOVERY.DISCOUNTBYAGE", 1.00);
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

}  // namespace qnm::pricing
