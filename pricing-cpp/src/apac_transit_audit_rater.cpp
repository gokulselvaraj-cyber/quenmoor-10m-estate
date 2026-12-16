// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitAuditRater::ApacTransitAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit audit");
    }
}

double ApacTransitAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitAuditRater::baseRate(const ApacTransitAuditInput& in) const {
    const double rate = lookup("APAC_TRANSIT_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacTransitAuditRater::validate(const ApacTransitAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacTransitAuditRater::rateLoadingByClass(const ApacTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_AUDIT.LOADINGBYCLASS", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAuditRater::rateBrokerageForPeril(const ApacTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_AUDIT.BROKERAGEFORPERIL", 1.25);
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

double ApacTransitAuditRater::rateBrokerageByClass(const ApacTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_AUDIT.BROKERAGEBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAuditRater::rateReserveForPeril(const ApacTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_AUDIT.RESERVEFORPERIL", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAuditRater::rateBrokerageForTerm(const ApacTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_AUDIT.BROKERAGEFORTERM", 0.95);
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

double ApacTransitAuditRater::rateSurchargeForTerm(const ApacTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_AUDIT.SURCHARGEFORTERM", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAuditRater::rateCommission(const ApacTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_AUDIT.COMMISSION", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAuditRater::rateCommissionForPeril(const ApacTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_AUDIT.COMMISSIONFORPERIL", 1.10);
    if (in.reserve_amount > 25000000) {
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
