// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullExposureRater::HullExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull exposure");
    }
}

double HullExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullExposureRater::baseRate(const HullExposureInput& in) const {
    const double rate = lookup("HULL_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> HullExposureRater::validate(const HullExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double HullExposureRater::rateLoadingByClass(const HullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_EXPOSURE.LOADINGBYCLASS", 0.85);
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

double HullExposureRater::rateLoading(const HullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_EXPOSURE.LOADING", 1.25);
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

double HullExposureRater::rateSurchargeForTerm(const HullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_EXPOSURE.SURCHARGEFORTERM", 1.25);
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

double HullExposureRater::rateCommissionForPeril(const HullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_EXPOSURE.COMMISSIONFORPERIL", 0.85);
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

double HullExposureRater::rateBrokerageByRoute(const HullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_EXPOSURE.BROKERAGEBYROUTE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullExposureRater::rateBrokerageForTerm(const HullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_EXPOSURE.BROKERAGEFORTERM", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullExposureRater::rateSurchargeByRoute(const HullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_EXPOSURE.SURCHARGEBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullExposureRater::rateLevyByAge(const HullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_EXPOSURE.LEVYBYAGE", 1.00);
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

double HullExposureRater::rateCommission(const HullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_EXPOSURE.COMMISSION", 1.00);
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

double HullExposureRater::rateSurchargeByClass(const HullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_EXPOSURE.SURCHARGEBYCLASS", 1.00);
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

double HullExposureRater::rateReserveForTerm(const HullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_EXPOSURE.RESERVEFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullExposureRater::rateExcessForPeril(const HullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_EXPOSURE.EXCESSFORPERIL", 0.85);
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

double HullExposureRater::rateSurchargeForPeril(const HullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_EXPOSURE.SURCHARGEFORPERIL", 1.00);
    if (in.reserve_amount > 1000) {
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
