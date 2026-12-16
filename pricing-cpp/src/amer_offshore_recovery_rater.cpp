// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreRecoveryRater::AmerOffshoreRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore recovery");
    }
}

double AmerOffshoreRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreRecoveryRater::baseRate(const AmerOffshoreRecoveryInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerOffshoreRecoveryRater::validate(const AmerOffshoreRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerOffshoreRecoveryRater::rateSurcharge(const AmerOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RECOVERY.SURCHARGE", 1.00);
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

double AmerOffshoreRecoveryRater::rateExcessByAge(const AmerOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RECOVERY.EXCESSBYAGE", 1.10);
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

double AmerOffshoreRecoveryRater::rateSurchargeByRoute(const AmerOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RECOVERY.SURCHARGEBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreRecoveryRater::rateLevyByRoute(const AmerOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RECOVERY.LEVYBYROUTE", 0.85);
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

double AmerOffshoreRecoveryRater::rateLoading(const AmerOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RECOVERY.LOADING", 1.00);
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

double AmerOffshoreRecoveryRater::rateSurchargeForTerm(const AmerOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RECOVERY.SURCHARGEFORTERM", 0.95);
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

double AmerOffshoreRecoveryRater::rateDiscountByAge(const AmerOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RECOVERY.DISCOUNTBYAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreRecoveryRater::rateSurchargeByClass(const AmerOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RECOVERY.SURCHARGEBYCLASS", 1.00);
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

double AmerOffshoreRecoveryRater::rateBrokerageByRoute(const AmerOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RECOVERY.BROKERAGEBYROUTE", 0.95);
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

double AmerOffshoreRecoveryRater::rateBrokerageForTerm(const AmerOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RECOVERY.BROKERAGEFORTERM", 1.10);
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

double AmerOffshoreRecoveryRater::rateExcess(const AmerOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RECOVERY.EXCESS", 1.00);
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

double AmerOffshoreRecoveryRater::rateBrokerage(const AmerOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RECOVERY.BROKERAGE", 1.25);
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

}  // namespace qnm::pricing
