// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitRecoveryRater::TransitRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit recovery");
    }
}

double TransitRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitRecoveryRater::baseRate(const TransitRecoveryInput& in) const {
    const double rate = lookup("TRANSIT_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> TransitRecoveryRater::validate(const TransitRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double TransitRecoveryRater::rateExcessForTerm(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.EXCESSFORTERM", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRecoveryRater::rateLoadingForPeril(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.LOADINGFORPERIL", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRecoveryRater::rateBrokerageForTerm(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.BROKERAGEFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRecoveryRater::rateBrokerageByRoute(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.BROKERAGEBYROUTE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRecoveryRater::rateExcessByRoute(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.EXCESSBYROUTE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRecoveryRater::rateSurchargeByAge(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.SURCHARGEBYAGE", 0.85);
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

double TransitRecoveryRater::rateCommissionForPeril(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.COMMISSIONFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRecoveryRater::rateLoadingByRoute(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.LOADINGBYROUTE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRecoveryRater::rateDiscountByClass(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.DISCOUNTBYCLASS", 1.10);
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

double TransitRecoveryRater::rateLevy(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.LEVY", 1.25);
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

double TransitRecoveryRater::rateBrokerageForPeril(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.BROKERAGEFORPERIL", 0.95);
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

double TransitRecoveryRater::rateDiscountByRoute(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.DISCOUNTBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRecoveryRater::rateCommissionByClass(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.COMMISSIONBYCLASS", 1.00);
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

double TransitRecoveryRater::rateSurchargeByClass(const TransitRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RECOVERY.SURCHARGEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
