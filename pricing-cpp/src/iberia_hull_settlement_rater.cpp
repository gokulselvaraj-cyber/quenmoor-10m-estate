// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullSettlementRater::IberiaHullSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull settlement");
    }
}

double IberiaHullSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullSettlementRater::baseRate(const IberiaHullSettlementInput& in) const {
    const double rate = lookup("IBERIA_HULL_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaHullSettlementRater::validate(const IberiaHullSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaHullSettlementRater::rateLevyByAge(const IberiaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SETTLEMENT.LEVYBYAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSettlementRater::rateCommissionByAge(const IberiaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SETTLEMENT.COMMISSIONBYAGE", 1.00);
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

double IberiaHullSettlementRater::rateSurchargeByClass(const IberiaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SETTLEMENT.SURCHARGEBYCLASS", 1.25);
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

double IberiaHullSettlementRater::rateCommissionByClass(const IberiaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SETTLEMENT.COMMISSIONBYCLASS", 1.10);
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

double IberiaHullSettlementRater::rateDiscountByClass(const IberiaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SETTLEMENT.DISCOUNTBYCLASS", 0.85);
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

double IberiaHullSettlementRater::rateLevy(const IberiaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SETTLEMENT.LEVY", 1.10);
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

double IberiaHullSettlementRater::rateExcess(const IberiaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SETTLEMENT.EXCESS", 0.85);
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

double IberiaHullSettlementRater::rateBrokerageByClass(const IberiaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SETTLEMENT.BROKERAGEBYCLASS", 0.85);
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

double IberiaHullSettlementRater::rateBrokerageForPeril(const IberiaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SETTLEMENT.BROKERAGEFORPERIL", 0.95);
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

double IberiaHullSettlementRater::rateBrokerageByAge(const IberiaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SETTLEMENT.BROKERAGEBYAGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSettlementRater::rateLoadingForPeril(const IberiaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SETTLEMENT.LOADINGFORPERIL", 0.95);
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

}  // namespace qnm::pricing
