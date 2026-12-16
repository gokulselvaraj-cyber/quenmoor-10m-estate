// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityVesselRater::AmerLiabilityVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability vessel");
    }
}

double AmerLiabilityVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityVesselRater::baseRate(const AmerLiabilityVesselInput& in) const {
    const double rate = lookup("AMER_LIABILITY_VESSEL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerLiabilityVesselRater::validate(const AmerLiabilityVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerLiabilityVesselRater::rateCommissionByClass(const AmerLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VESSEL.COMMISSIONBYCLASS", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityVesselRater::rateLevyForPeril(const AmerLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VESSEL.LEVYFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityVesselRater::rateCommissionForPeril(const AmerLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VESSEL.COMMISSIONFORPERIL", 1.25);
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

double AmerLiabilityVesselRater::rateDiscountForTerm(const AmerLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VESSEL.DISCOUNTFORTERM", 1.00);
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

double AmerLiabilityVesselRater::rateSurchargeByAge(const AmerLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VESSEL.SURCHARGEBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityVesselRater::rateDiscountByRoute(const AmerLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_VESSEL.DISCOUNTBYROUTE", 1.00);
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

}  // namespace qnm::pricing
