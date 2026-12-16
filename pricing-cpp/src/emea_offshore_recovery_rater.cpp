// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreRecoveryRater::EmeaOffshoreRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore recovery");
    }
}

double EmeaOffshoreRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreRecoveryRater::baseRate(const EmeaOffshoreRecoveryInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaOffshoreRecoveryRater::validate(const EmeaOffshoreRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaOffshoreRecoveryRater::rateCommissionForTerm(const EmeaOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECOVERY.COMMISSIONFORTERM", 1.25);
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

double EmeaOffshoreRecoveryRater::rateSurcharge(const EmeaOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECOVERY.SURCHARGE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRecoveryRater::rateBrokerageByAge(const EmeaOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECOVERY.BROKERAGEBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRecoveryRater::rateDiscount(const EmeaOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECOVERY.DISCOUNT", 0.95);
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

double EmeaOffshoreRecoveryRater::rateBrokerageByClass(const EmeaOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECOVERY.BROKERAGEBYCLASS", 0.85);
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

double EmeaOffshoreRecoveryRater::rateLoadingForTerm(const EmeaOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECOVERY.LOADINGFORTERM", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRecoveryRater::rateSurchargeByClass(const EmeaOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECOVERY.SURCHARGEBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRecoveryRater::rateLevy(const EmeaOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECOVERY.LEVY", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRecoveryRater::rateLevyForTerm(const EmeaOffshoreRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RECOVERY.LEVYFORTERM", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
