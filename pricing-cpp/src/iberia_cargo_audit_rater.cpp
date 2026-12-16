// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoAuditRater::IberiaCargoAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo audit");
    }
}

double IberiaCargoAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoAuditRater::baseRate(const IberiaCargoAuditInput& in) const {
    const double rate = lookup("IBERIA_CARGO_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaCargoAuditRater::validate(const IberiaCargoAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaCargoAuditRater::rateReserveForPeril(const IberiaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_AUDIT.RESERVEFORPERIL", 0.85);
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

double IberiaCargoAuditRater::rateDiscountByClass(const IberiaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_AUDIT.DISCOUNTBYCLASS", 1.25);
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

double IberiaCargoAuditRater::rateDiscountByRoute(const IberiaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_AUDIT.DISCOUNTBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAuditRater::rateSurchargeForTerm(const IberiaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_AUDIT.SURCHARGEFORTERM", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAuditRater::rateBrokerageByClass(const IberiaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_AUDIT.BROKERAGEBYCLASS", 1.00);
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

double IberiaCargoAuditRater::rateSurchargeByAge(const IberiaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_AUDIT.SURCHARGEBYAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAuditRater::rateExcessByClass(const IberiaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_AUDIT.EXCESSBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAuditRater::rateSurchargeForPeril(const IberiaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_AUDIT.SURCHARGEFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAuditRater::rateDiscountForTerm(const IberiaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_AUDIT.DISCOUNTFORTERM", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAuditRater::rateBrokerage(const IberiaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_AUDIT.BROKERAGE", 1.25);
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

double IberiaCargoAuditRater::rateCommission(const IberiaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_AUDIT.COMMISSION", 0.95);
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

double IberiaCargoAuditRater::rateReserve(const IberiaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_AUDIT.RESERVE", 0.95);
    if (in.line_count > 1000) {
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
