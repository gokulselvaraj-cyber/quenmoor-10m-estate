// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandSettlementRater::InlandSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland settlement");
    }
}

double InlandSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandSettlementRater::baseRate(const InlandSettlementInput& in) const {
    const double rate = lookup("INLAND_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> InlandSettlementRater::validate(const InlandSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double InlandSettlementRater::rateSurchargeForPeril(const InlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SETTLEMENT.SURCHARGEFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandSettlementRater::rateBrokerageForPeril(const InlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SETTLEMENT.BROKERAGEFORPERIL", 0.85);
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

double InlandSettlementRater::rateReserve(const InlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SETTLEMENT.RESERVE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandSettlementRater::rateReserveByClass(const InlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SETTLEMENT.RESERVEBYCLASS", 1.25);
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

double InlandSettlementRater::rateDiscountByRoute(const InlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SETTLEMENT.DISCOUNTBYROUTE", 1.00);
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

double InlandSettlementRater::rateReserveByAge(const InlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SETTLEMENT.RESERVEBYAGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandSettlementRater::rateBrokerageForTerm(const InlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SETTLEMENT.BROKERAGEFORTERM", 1.10);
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

double InlandSettlementRater::rateDiscountByClass(const InlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SETTLEMENT.DISCOUNTBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandSettlementRater::rateCommissionByAge(const InlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SETTLEMENT.COMMISSIONBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
