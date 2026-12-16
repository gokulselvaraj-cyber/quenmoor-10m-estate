// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineVesselRater::MarineVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine vessel");
    }
}

double MarineVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineVesselRater::baseRate(const MarineVesselInput& in) const {
    const double rate = lookup("MARINE_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> MarineVesselRater::validate(const MarineVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double MarineVesselRater::rateLevyByRoute(const MarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VESSEL.LEVYBYROUTE", 1.10);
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

double MarineVesselRater::rateLoadingByRoute(const MarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VESSEL.LOADINGBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineVesselRater::rateDiscountForTerm(const MarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VESSEL.DISCOUNTFORTERM", 1.00);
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

double MarineVesselRater::rateDiscountByRoute(const MarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VESSEL.DISCOUNTBYROUTE", 0.85);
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

double MarineVesselRater::rateLevy(const MarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VESSEL.LEVY", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineVesselRater::rateLevyForTerm(const MarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VESSEL.LEVYFORTERM", 0.95);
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

double MarineVesselRater::rateDiscountForPeril(const MarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VESSEL.DISCOUNTFORPERIL", 1.25);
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

double MarineVesselRater::rateLoadingForPeril(const MarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VESSEL.LOADINGFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineVesselRater::rateReserveByAge(const MarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VESSEL.RESERVEBYAGE", 1.25);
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

double MarineVesselRater::rateSurchargeForTerm(const MarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VESSEL.SURCHARGEFORTERM", 1.10);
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

double MarineVesselRater::rateExcessByRoute(const MarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VESSEL.EXCESSBYROUTE", 0.85);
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

double MarineVesselRater::rateBrokerageByRoute(const MarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VESSEL.BROKERAGEBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
