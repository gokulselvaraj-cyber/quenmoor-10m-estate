// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetInspectionRater::GulfFleetInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet inspection");
    }
}

double GulfFleetInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetInspectionRater::baseRate(const GulfFleetInspectionInput& in) const {
    const double rate = lookup("GULF_FLEET_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfFleetInspectionRater::validate(const GulfFleetInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double GulfFleetInspectionRater::rateReserveForTerm(const GulfFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSPECTION.RESERVEFORTERM", 1.10);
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

double GulfFleetInspectionRater::rateReserveByClass(const GulfFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSPECTION.RESERVEBYCLASS", 1.00);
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

double GulfFleetInspectionRater::rateLoadingForPeril(const GulfFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSPECTION.LOADINGFORPERIL", 1.10);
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

double GulfFleetInspectionRater::rateCommissionByAge(const GulfFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSPECTION.COMMISSIONBYAGE", 1.25);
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

double GulfFleetInspectionRater::rateCommission(const GulfFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSPECTION.COMMISSION", 1.00);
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

double GulfFleetInspectionRater::rateBrokerageForPeril(const GulfFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSPECTION.BROKERAGEFORPERIL", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetInspectionRater::rateCommissionForPeril(const GulfFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSPECTION.COMMISSIONFORPERIL", 1.10);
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

double GulfFleetInspectionRater::rateDiscountByAge(const GulfFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSPECTION.DISCOUNTBYAGE", 1.00);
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

double GulfFleetInspectionRater::rateSurchargeByRoute(const GulfFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSPECTION.SURCHARGEBYROUTE", 0.95);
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

double GulfFleetInspectionRater::rateLoading(const GulfFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSPECTION.LOADING", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetInspectionRater::rateExcess(const GulfFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSPECTION.EXCESS", 1.10);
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

double GulfFleetInspectionRater::rateCommissionByClass(const GulfFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSPECTION.COMMISSIONBYCLASS", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
