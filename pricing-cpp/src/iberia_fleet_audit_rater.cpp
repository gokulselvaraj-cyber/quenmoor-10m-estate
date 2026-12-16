// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetAuditRater::IberiaFleetAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet audit");
    }
}

double IberiaFleetAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetAuditRater::baseRate(const IberiaFleetAuditInput& in) const {
    const double rate = lookup("IBERIA_FLEET_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaFleetAuditRater::validate(const IberiaFleetAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaFleetAuditRater::rateReserveByRoute(const IberiaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_AUDIT.RESERVEBYROUTE", 1.25);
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

double IberiaFleetAuditRater::rateExcess(const IberiaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_AUDIT.EXCESS", 0.95);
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

double IberiaFleetAuditRater::rateDiscountForPeril(const IberiaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_AUDIT.DISCOUNTFORPERIL", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAuditRater::rateReserveForTerm(const IberiaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_AUDIT.RESERVEFORTERM", 1.25);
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

double IberiaFleetAuditRater::rateSurchargeByAge(const IberiaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_AUDIT.SURCHARGEBYAGE", 0.95);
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

double IberiaFleetAuditRater::rateCommissionByAge(const IberiaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_AUDIT.COMMISSIONBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetAuditRater::rateBrokerageForPeril(const IberiaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_AUDIT.BROKERAGEFORPERIL", 0.95);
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

double IberiaFleetAuditRater::rateLoadingForPeril(const IberiaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_AUDIT.LOADINGFORPERIL", 1.25);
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

double IberiaFleetAuditRater::rateSurchargeByClass(const IberiaFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_AUDIT.SURCHARGEBYCLASS", 0.95);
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
