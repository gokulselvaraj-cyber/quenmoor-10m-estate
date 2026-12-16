// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectVesselRater::NordicProjectVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project vessel");
    }
}

double NordicProjectVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectVesselRater::baseRate(const NordicProjectVesselInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicProjectVesselRater::validate(const NordicProjectVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicProjectVesselRater::rateReserve(const NordicProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VESSEL.RESERVE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectVesselRater::rateBrokerageByAge(const NordicProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VESSEL.BROKERAGEBYAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectVesselRater::rateBrokerageForPeril(const NordicProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VESSEL.BROKERAGEFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectVesselRater::rateLevyForTerm(const NordicProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VESSEL.LEVYFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectVesselRater::rateSurchargeForTerm(const NordicProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VESSEL.SURCHARGEFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectVesselRater::rateDiscountByRoute(const NordicProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VESSEL.DISCOUNTBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectVesselRater::rateExcessByRoute(const NordicProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VESSEL.EXCESSBYROUTE", 1.00);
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

double NordicProjectVesselRater::rateReserveByRoute(const NordicProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VESSEL.RESERVEBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectVesselRater::rateCommissionForPeril(const NordicProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VESSEL.COMMISSIONFORPERIL", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectVesselRater::rateCommissionByClass(const NordicProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VESSEL.COMMISSIONBYCLASS", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectVesselRater::rateReserveByClass(const NordicProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VESSEL.RESERVEBYCLASS", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectVesselRater::rateSurchargeByClass(const NordicProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VESSEL.SURCHARGEBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
