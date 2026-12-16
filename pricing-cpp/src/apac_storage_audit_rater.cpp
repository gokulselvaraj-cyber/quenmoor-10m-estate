// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageAuditRater::ApacStorageAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage audit");
    }
}

double ApacStorageAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageAuditRater::baseRate(const ApacStorageAuditInput& in) const {
    const double rate = lookup("APAC_STORAGE_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacStorageAuditRater::validate(const ApacStorageAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacStorageAuditRater::rateExcessByClass(const ApacStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_AUDIT.EXCESSBYCLASS", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageAuditRater::rateCommissionByClass(const ApacStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_AUDIT.COMMISSIONBYCLASS", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageAuditRater::rateLevy(const ApacStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_AUDIT.LEVY", 0.85);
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

double ApacStorageAuditRater::rateExcessForTerm(const ApacStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_AUDIT.EXCESSFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageAuditRater::rateSurchargeForPeril(const ApacStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_AUDIT.SURCHARGEFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageAuditRater::rateReserveForTerm(const ApacStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_AUDIT.RESERVEFORTERM", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageAuditRater::rateExcess(const ApacStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_AUDIT.EXCESS", 0.95);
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

double ApacStorageAuditRater::rateSurchargeByRoute(const ApacStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_AUDIT.SURCHARGEBYROUTE", 1.10);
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

double ApacStorageAuditRater::rateLevyByClass(const ApacStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_AUDIT.LEVYBYCLASS", 1.00);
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

double ApacStorageAuditRater::rateExcessByRoute(const ApacStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_AUDIT.EXCESSBYROUTE", 0.85);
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

double ApacStorageAuditRater::rateBrokerageForTerm(const ApacStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_AUDIT.BROKERAGEFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageAuditRater::rateExcessForPeril(const ApacStorageAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_AUDIT.EXCESSFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
