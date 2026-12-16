// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreRecoveryRater::ApacOffshoreRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore recovery");
    }
}

double ApacOffshoreRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreRecoveryRater::baseRate(const ApacOffshoreRecoveryInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacOffshoreRecoveryRater::validate(const ApacOffshoreRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacOffshoreRecoveryRater::rateLoadingForTerm(const ApacOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECOVERY.LOADINGFORTERM", 0.95);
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

double ApacOffshoreRecoveryRater::rateCommissionByClass(const ApacOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECOVERY.COMMISSIONBYCLASS", 0.85);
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

double ApacOffshoreRecoveryRater::rateReserveForPeril(const ApacOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECOVERY.RESERVEFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRecoveryRater::rateBrokerageForPeril(const ApacOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECOVERY.BROKERAGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRecoveryRater::rateBrokerageByClass(const ApacOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECOVERY.BROKERAGEBYCLASS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRecoveryRater::rateSurchargeForPeril(const ApacOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECOVERY.SURCHARGEFORPERIL", 1.10);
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

double ApacOffshoreRecoveryRater::rateLoadingForPeril(const ApacOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECOVERY.LOADINGFORPERIL", 1.00);
    if (in.quantity > 25000000) {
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
