// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerReconciliationRater::ApacBrokerReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker reconciliation");
    }
}

double ApacBrokerReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerReconciliationRater::baseRate(const ApacBrokerReconciliationInput& in) const {
    const double rate = lookup("APAC_BROKER_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacBrokerReconciliationRater::validate(const ApacBrokerReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacBrokerReconciliationRater::rateLoading(const ApacBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECONCILIATION.LOADING", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReconciliationRater::rateExcess(const ApacBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECONCILIATION.EXCESS", 1.10);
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

double ApacBrokerReconciliationRater::rateCommission(const ApacBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECONCILIATION.COMMISSION", 1.00);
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

double ApacBrokerReconciliationRater::rateDiscountByAge(const ApacBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECONCILIATION.DISCOUNTBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReconciliationRater::rateBrokerageByRoute(const ApacBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECONCILIATION.BROKERAGEBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReconciliationRater::rateBrokerageByAge(const ApacBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECONCILIATION.BROKERAGEBYAGE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReconciliationRater::rateSurchargeForTerm(const ApacBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECONCILIATION.SURCHARGEFORTERM", 1.10);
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

double ApacBrokerReconciliationRater::rateCommissionByRoute(const ApacBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECONCILIATION.COMMISSIONBYROUTE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReconciliationRater::rateSurchargeByClass(const ApacBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECONCILIATION.SURCHARGEBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReconciliationRater::rateReserve(const ApacBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECONCILIATION.RESERVE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReconciliationRater::rateReserveForTerm(const ApacBrokerReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RECONCILIATION.RESERVEFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
