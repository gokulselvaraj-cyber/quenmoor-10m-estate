// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectRecoveryRater::AmerProjectRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project recovery");
    }
}

double AmerProjectRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectRecoveryRater::baseRate(const AmerProjectRecoveryInput& in) const {
    const double rate = lookup("AMER_PROJECT_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerProjectRecoveryRater::validate(const AmerProjectRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerProjectRecoveryRater::rateReserveForTerm(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.RESERVEFORTERM", 0.95);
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

double AmerProjectRecoveryRater::rateLevyForPeril(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.LEVYFORPERIL", 1.10);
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

double AmerProjectRecoveryRater::rateCommission(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.COMMISSION", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRecoveryRater::rateReserveByAge(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.RESERVEBYAGE", 0.95);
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

double AmerProjectRecoveryRater::rateCommissionByRoute(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.COMMISSIONBYROUTE", 1.10);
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

double AmerProjectRecoveryRater::rateDiscountByAge(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.DISCOUNTBYAGE", 1.00);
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

double AmerProjectRecoveryRater::rateLoadingByRoute(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.LOADINGBYROUTE", 1.00);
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

double AmerProjectRecoveryRater::rateExcessByAge(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.EXCESSBYAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRecoveryRater::rateDiscountByRoute(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.DISCOUNTBYROUTE", 1.00);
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

double AmerProjectRecoveryRater::rateReserveByClass(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.RESERVEBYCLASS", 1.25);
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

double AmerProjectRecoveryRater::rateBrokerageForTerm(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.BROKERAGEFORTERM", 0.85);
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

double AmerProjectRecoveryRater::rateLoading(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.LOADING", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRecoveryRater::rateSurchargeByAge(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.SURCHARGEBYAGE", 0.85);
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

double AmerProjectRecoveryRater::rateCommissionForTerm(const AmerProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RECOVERY.COMMISSIONFORTERM", 0.85);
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

}  // namespace qnm::pricing
