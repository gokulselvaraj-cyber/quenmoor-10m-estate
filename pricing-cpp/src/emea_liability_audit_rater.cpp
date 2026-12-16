// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityAuditRater::EmeaLiabilityAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability audit");
    }
}

double EmeaLiabilityAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityAuditRater::baseRate(const EmeaLiabilityAuditInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_AUDIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaLiabilityAuditRater::validate(const EmeaLiabilityAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaLiabilityAuditRater::rateCommissionByAge(const EmeaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_AUDIT.COMMISSIONBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAuditRater::rateExcessByClass(const EmeaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_AUDIT.EXCESSBYCLASS", 0.95);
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

double EmeaLiabilityAuditRater::rateBrokerageByAge(const EmeaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_AUDIT.BROKERAGEBYAGE", 1.25);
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

double EmeaLiabilityAuditRater::rateReserveForPeril(const EmeaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_AUDIT.RESERVEFORPERIL", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAuditRater::rateCommissionForTerm(const EmeaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_AUDIT.COMMISSIONFORTERM", 1.00);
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

double EmeaLiabilityAuditRater::rateReserveForTerm(const EmeaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_AUDIT.RESERVEFORTERM", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAuditRater::rateSurchargeByRoute(const EmeaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_AUDIT.SURCHARGEBYROUTE", 1.25);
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

double EmeaLiabilityAuditRater::rateBrokerageForTerm(const EmeaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_AUDIT.BROKERAGEFORTERM", 1.25);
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

double EmeaLiabilityAuditRater::rateBrokerage(const EmeaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_AUDIT.BROKERAGE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
