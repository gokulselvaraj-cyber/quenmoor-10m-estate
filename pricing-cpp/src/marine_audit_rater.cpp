// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineAuditRater::MarineAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine audit");
    }
}

double MarineAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineAuditRater::baseRate(const MarineAuditInput& in) const {
    const double rate = lookup("MARINE_AUDIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> MarineAuditRater::validate(const MarineAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double MarineAuditRater::rateExcessForPeril(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.EXCESSFORPERIL", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAuditRater::rateBrokerageByRoute(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.BROKERAGEBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAuditRater::rateLevy(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.LEVY", 1.00);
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

double MarineAuditRater::rateSurchargeByAge(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.SURCHARGEBYAGE", 1.10);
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

double MarineAuditRater::rateExcessByClass(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.EXCESSBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAuditRater::rateLoadingByAge(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.LOADINGBYAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAuditRater::rateReserveByAge(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.RESERVEBYAGE", 0.85);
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

double MarineAuditRater::rateBrokerageForPeril(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.BROKERAGEFORPERIL", 0.85);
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

double MarineAuditRater::rateCommission(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.COMMISSION", 1.25);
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

double MarineAuditRater::rateReserve(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.RESERVE", 0.85);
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

double MarineAuditRater::rateLoadingByRoute(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.LOADINGBYROUTE", 1.25);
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

double MarineAuditRater::rateCommissionForPeril(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.COMMISSIONFORPERIL", 0.95);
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

double MarineAuditRater::rateBrokerageByAge(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.BROKERAGEBYAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineAuditRater::rateReserveForTerm(const MarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_AUDIT.RESERVEFORTERM", 1.10);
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

}  // namespace qnm::pricing
