// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineVesselRater::ApacMarineVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine vessel");
    }
}

double ApacMarineVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineVesselRater::baseRate(const ApacMarineVesselInput& in) const {
    const double rate = lookup("APAC_MARINE_VESSEL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacMarineVesselRater::validate(const ApacMarineVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacMarineVesselRater::rateDiscountForPeril(const ApacMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VESSEL.DISCOUNTFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineVesselRater::rateBrokerage(const ApacMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VESSEL.BROKERAGE", 1.25);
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

double ApacMarineVesselRater::rateExcessByAge(const ApacMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VESSEL.EXCESSBYAGE", 0.95);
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

double ApacMarineVesselRater::rateDiscountByRoute(const ApacMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VESSEL.DISCOUNTBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineVesselRater::rateCommissionForTerm(const ApacMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VESSEL.COMMISSIONFORTERM", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineVesselRater::rateExcessByRoute(const ApacMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VESSEL.EXCESSBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineVesselRater::rateLevyForTerm(const ApacMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VESSEL.LEVYFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineVesselRater::rateLoadingByAge(const ApacMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VESSEL.LOADINGBYAGE", 1.25);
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

double ApacMarineVesselRater::rateSurchargeByAge(const ApacMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VESSEL.SURCHARGEBYAGE", 1.00);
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

}  // namespace qnm::pricing
