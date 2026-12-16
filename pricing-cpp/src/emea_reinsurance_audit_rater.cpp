// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceAuditRater::EmeaReinsuranceAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance audit");
    }
}

double EmeaReinsuranceAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceAuditRater::baseRate(const EmeaReinsuranceAuditInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_AUDIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaReinsuranceAuditRater::validate(const EmeaReinsuranceAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaReinsuranceAuditRater::rateLoadingForPeril(const EmeaReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_AUDIT.LOADINGFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAuditRater::rateReserveByAge(const EmeaReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_AUDIT.RESERVEBYAGE", 1.10);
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

double EmeaReinsuranceAuditRater::rateLoading(const EmeaReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_AUDIT.LOADING", 0.95);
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

double EmeaReinsuranceAuditRater::rateLevy(const EmeaReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_AUDIT.LEVY", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAuditRater::rateExcessByAge(const EmeaReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_AUDIT.EXCESSBYAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAuditRater::rateLoadingForTerm(const EmeaReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_AUDIT.LOADINGFORTERM", 1.25);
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

double EmeaReinsuranceAuditRater::rateBrokerageByClass(const EmeaReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_AUDIT.BROKERAGEBYCLASS", 0.85);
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

double EmeaReinsuranceAuditRater::rateLevyByRoute(const EmeaReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_AUDIT.LEVYBYROUTE", 0.85);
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

double EmeaReinsuranceAuditRater::rateDiscountByClass(const EmeaReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_AUDIT.DISCOUNTBYCLASS", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAuditRater::rateLevyByClass(const EmeaReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_AUDIT.LEVYBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAuditRater::rateExcess(const EmeaReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_AUDIT.EXCESS", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAuditRater::rateExcessByRoute(const EmeaReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_AUDIT.EXCESSBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
