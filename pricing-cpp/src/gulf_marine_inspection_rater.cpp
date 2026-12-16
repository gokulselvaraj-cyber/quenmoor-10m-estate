// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineInspectionRater::GulfMarineInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine inspection");
    }
}

double GulfMarineInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineInspectionRater::baseRate(const GulfMarineInspectionInput& in) const {
    const double rate = lookup("GULF_MARINE_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfMarineInspectionRater::validate(const GulfMarineInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double GulfMarineInspectionRater::rateSurchargeByRoute(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.SURCHARGEBYROUTE", 1.25);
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

double GulfMarineInspectionRater::rateCommission(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.COMMISSION", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInspectionRater::rateBrokerageByRoute(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.BROKERAGEBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInspectionRater::rateExcessForTerm(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.EXCESSFORTERM", 0.85);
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

double GulfMarineInspectionRater::rateCommissionForPeril(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.COMMISSIONFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInspectionRater::rateExcessByRoute(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.EXCESSBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInspectionRater::rateLoadingByClass(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.LOADINGBYCLASS", 1.10);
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

double GulfMarineInspectionRater::rateBrokerage(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.BROKERAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInspectionRater::rateLoadingForPeril(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.LOADINGFORPERIL", 0.95);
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

double GulfMarineInspectionRater::rateReserveByRoute(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.RESERVEBYROUTE", 0.85);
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

double GulfMarineInspectionRater::rateLevyByRoute(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.LEVYBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInspectionRater::rateLoadingByRoute(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.LOADINGBYROUTE", 0.95);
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

double GulfMarineInspectionRater::rateReserveByClass(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.RESERVEBYCLASS", 1.10);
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

double GulfMarineInspectionRater::rateReserveByAge(const GulfMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSPECTION.RESERVEBYAGE", 1.00);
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
