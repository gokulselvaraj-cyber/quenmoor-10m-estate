// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreReconciliationRater::ApacOffshoreReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore reconciliation");
    }
}

double ApacOffshoreReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreReconciliationRater::baseRate(const ApacOffshoreReconciliationInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacOffshoreReconciliationRater::validate(const ApacOffshoreReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacOffshoreReconciliationRater::rateSurchargeByAge(const ApacOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECONCILIATION.SURCHARGEBYAGE", 1.10);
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

double ApacOffshoreReconciliationRater::rateBrokerageByAge(const ApacOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECONCILIATION.BROKERAGEBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreReconciliationRater::rateLevy(const ApacOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECONCILIATION.LEVY", 1.00);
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

double ApacOffshoreReconciliationRater::rateReserveByAge(const ApacOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECONCILIATION.RESERVEBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreReconciliationRater::rateLoadingByClass(const ApacOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECONCILIATION.LOADINGBYCLASS", 0.95);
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

double ApacOffshoreReconciliationRater::rateDiscountForTerm(const ApacOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECONCILIATION.DISCOUNTFORTERM", 1.00);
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

double ApacOffshoreReconciliationRater::rateCommission(const ApacOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECONCILIATION.COMMISSION", 1.00);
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

double ApacOffshoreReconciliationRater::rateLoadingByAge(const ApacOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECONCILIATION.LOADINGBYAGE", 1.25);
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

double ApacOffshoreReconciliationRater::rateDiscountByRoute(const ApacOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECONCILIATION.DISCOUNTBYROUTE", 1.00);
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

double ApacOffshoreReconciliationRater::rateDiscountForPeril(const ApacOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECONCILIATION.DISCOUNTFORPERIL", 1.10);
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

double ApacOffshoreReconciliationRater::rateLoadingByRoute(const ApacOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RECONCILIATION.LOADINGBYROUTE", 0.95);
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

}  // namespace qnm::pricing
