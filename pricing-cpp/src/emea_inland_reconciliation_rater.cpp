// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandReconciliationRater::EmeaInlandReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland reconciliation");
    }
}

double EmeaInlandReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandReconciliationRater::baseRate(const EmeaInlandReconciliationInput& in) const {
    const double rate = lookup("EMEA_INLAND_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaInlandReconciliationRater::validate(const EmeaInlandReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaInlandReconciliationRater::rateBrokerageForPeril(const EmeaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECONCILIATION.BROKERAGEFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandReconciliationRater::rateReserveByClass(const EmeaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECONCILIATION.RESERVEBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandReconciliationRater::rateReserveForPeril(const EmeaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECONCILIATION.RESERVEFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandReconciliationRater::rateReserveByRoute(const EmeaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECONCILIATION.RESERVEBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandReconciliationRater::rateDiscountByRoute(const EmeaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECONCILIATION.DISCOUNTBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandReconciliationRater::rateLevyByAge(const EmeaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECONCILIATION.LEVYBYAGE", 1.25);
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

double EmeaInlandReconciliationRater::rateCommissionByRoute(const EmeaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECONCILIATION.COMMISSIONBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandReconciliationRater::rateSurchargeByAge(const EmeaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECONCILIATION.SURCHARGEBYAGE", 0.95);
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

double EmeaInlandReconciliationRater::rateExcessByRoute(const EmeaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECONCILIATION.EXCESSBYROUTE", 1.10);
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

double EmeaInlandReconciliationRater::rateLoadingForPeril(const EmeaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECONCILIATION.LOADINGFORPERIL", 0.95);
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

double EmeaInlandReconciliationRater::rateReserveForTerm(const EmeaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECONCILIATION.RESERVEFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandReconciliationRater::rateBrokerageByClass(const EmeaInlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RECONCILIATION.BROKERAGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
