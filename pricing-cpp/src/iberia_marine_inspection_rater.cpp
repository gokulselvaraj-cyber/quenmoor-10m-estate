// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineInspectionRater::IberiaMarineInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine inspection");
    }
}

double IberiaMarineInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineInspectionRater::baseRate(const IberiaMarineInspectionInput& in) const {
    const double rate = lookup("IBERIA_MARINE_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaMarineInspectionRater::validate(const IberiaMarineInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double IberiaMarineInspectionRater::rateBrokerageForPeril(const IberiaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSPECTION.BROKERAGEFORPERIL", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineInspectionRater::rateLevyForTerm(const IberiaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSPECTION.LEVYFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineInspectionRater::rateLevy(const IberiaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSPECTION.LEVY", 0.85);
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

double IberiaMarineInspectionRater::rateExcessForTerm(const IberiaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSPECTION.EXCESSFORTERM", 0.85);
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

double IberiaMarineInspectionRater::rateLoadingByClass(const IberiaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSPECTION.LOADINGBYCLASS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineInspectionRater::rateDiscountForTerm(const IberiaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSPECTION.DISCOUNTFORTERM", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineInspectionRater::rateBrokerageByClass(const IberiaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSPECTION.BROKERAGEBYCLASS", 0.95);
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

double IberiaMarineInspectionRater::rateExcessByRoute(const IberiaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSPECTION.EXCESSBYROUTE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineInspectionRater::rateExcessForPeril(const IberiaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSPECTION.EXCESSFORPERIL", 1.10);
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

double IberiaMarineInspectionRater::rateCommissionByRoute(const IberiaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSPECTION.COMMISSIONBYROUTE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineInspectionRater::rateReserveForPeril(const IberiaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSPECTION.RESERVEFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineInspectionRater::rateLoadingByAge(const IberiaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSPECTION.LOADINGBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
