// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreAuditRater::EmeaOffshoreAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore audit");
    }
}

double EmeaOffshoreAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreAuditRater::baseRate(const EmeaOffshoreAuditInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaOffshoreAuditRater::validate(const EmeaOffshoreAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaOffshoreAuditRater::rateExcessForPeril(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.EXCESSFORPERIL", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAuditRater::rateDiscountForTerm(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.DISCOUNTFORTERM", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAuditRater::rateSurchargeByAge(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.SURCHARGEBYAGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAuditRater::rateLoadingForPeril(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.LOADINGFORPERIL", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAuditRater::rateReserveForTerm(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.RESERVEFORTERM", 1.25);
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

double EmeaOffshoreAuditRater::rateDiscount(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.DISCOUNT", 0.85);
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

double EmeaOffshoreAuditRater::rateCommissionByClass(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.COMMISSIONBYCLASS", 1.10);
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

double EmeaOffshoreAuditRater::rateLoading(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.LOADING", 0.85);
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

double EmeaOffshoreAuditRater::rateCommissionByAge(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.COMMISSIONBYAGE", 1.00);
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

double EmeaOffshoreAuditRater::rateLevyByAge(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.LEVYBYAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAuditRater::rateReserveByAge(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.RESERVEBYAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAuditRater::rateBrokerageByClass(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.BROKERAGEBYCLASS", 1.10);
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

double EmeaOffshoreAuditRater::rateLoadingByAge(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.LOADINGBYAGE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAuditRater::rateCommission(const EmeaOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_AUDIT.COMMISSION", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
