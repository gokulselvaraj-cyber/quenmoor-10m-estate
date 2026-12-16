// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreAuditRater::GulfOffshoreAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore audit");
    }
}

double GulfOffshoreAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreAuditRater::baseRate(const GulfOffshoreAuditInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfOffshoreAuditRater::validate(const GulfOffshoreAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double GulfOffshoreAuditRater::rateReserveForPeril(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.RESERVEFORPERIL", 1.25);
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

double GulfOffshoreAuditRater::rateDiscountForPeril(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.DISCOUNTFORPERIL", 1.25);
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

double GulfOffshoreAuditRater::rateReserveByRoute(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.RESERVEBYROUTE", 1.00);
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

double GulfOffshoreAuditRater::rateLevy(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.LEVY", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAuditRater::rateSurchargeByAge(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.SURCHARGEBYAGE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAuditRater::rateReserve(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.RESERVE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAuditRater::rateLoadingByRoute(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.LOADINGBYROUTE", 1.00);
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

double GulfOffshoreAuditRater::rateBrokerageForPeril(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.BROKERAGEFORPERIL", 0.95);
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

double GulfOffshoreAuditRater::rateLoadingForPeril(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.LOADINGFORPERIL", 1.10);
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

double GulfOffshoreAuditRater::rateSurchargeByClass(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.SURCHARGEBYCLASS", 1.00);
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

double GulfOffshoreAuditRater::rateExcessByAge(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.EXCESSBYAGE", 1.00);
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

double GulfOffshoreAuditRater::rateLevyForTerm(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.LEVYFORTERM", 1.25);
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

double GulfOffshoreAuditRater::rateLoadingForTerm(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.LOADINGFORTERM", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAuditRater::rateDiscountByAge(const GulfOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_AUDIT.DISCOUNTBYAGE", 1.00);
    if (in.gross_weight_kg > 1000) {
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
