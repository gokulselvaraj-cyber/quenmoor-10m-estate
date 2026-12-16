// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityRecoveryRater::ApacLiabilityRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability recovery");
    }
}

double ApacLiabilityRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityRecoveryRater::baseRate(const ApacLiabilityRecoveryInput& in) const {
    const double rate = lookup("APAC_LIABILITY_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacLiabilityRecoveryRater::validate(const ApacLiabilityRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacLiabilityRecoveryRater::rateLevyByRoute(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.LEVYBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRecoveryRater::rateReserveByRoute(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.RESERVEBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRecoveryRater::rateCommissionForPeril(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.COMMISSIONFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRecoveryRater::rateSurcharge(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.SURCHARGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRecoveryRater::rateBrokerageByRoute(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.BROKERAGEBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRecoveryRater::rateBrokerageForPeril(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.BROKERAGEFORPERIL", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRecoveryRater::rateReserveForTerm(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.RESERVEFORTERM", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRecoveryRater::rateBrokerage(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.BROKERAGE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRecoveryRater::rateLevyByClass(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.LEVYBYCLASS", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRecoveryRater::rateDiscountForTerm(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.DISCOUNTFORTERM", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRecoveryRater::rateLoadingForTerm(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.LOADINGFORTERM", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRecoveryRater::rateCommissionByClass(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.COMMISSIONBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRecoveryRater::rateLoadingByClass(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.LOADINGBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRecoveryRater::rateExcessForTerm(const ApacLiabilityRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECOVERY.EXCESSFORTERM", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
