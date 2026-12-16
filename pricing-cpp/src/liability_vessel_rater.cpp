// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityVesselRater::LiabilityVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability vessel");
    }
}

double LiabilityVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityVesselRater::baseRate(const LiabilityVesselInput& in) const {
    const double rate = lookup("LIABILITY_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> LiabilityVesselRater::validate(const LiabilityVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double LiabilityVesselRater::rateCommissionByRoute(const LiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VESSEL.COMMISSIONBYROUTE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVesselRater::rateReserveByRoute(const LiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VESSEL.RESERVEBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVesselRater::rateLoadingForPeril(const LiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VESSEL.LOADINGFORPERIL", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVesselRater::rateExcessByClass(const LiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VESSEL.EXCESSBYCLASS", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVesselRater::rateLoadingByAge(const LiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VESSEL.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVesselRater::rateDiscountByAge(const LiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VESSEL.DISCOUNTBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVesselRater::rateSurcharge(const LiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VESSEL.SURCHARGE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVesselRater::rateBrokerageForPeril(const LiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VESSEL.BROKERAGEFORPERIL", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVesselRater::rateDiscount(const LiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VESSEL.DISCOUNT", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVesselRater::rateReserve(const LiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VESSEL.RESERVE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVesselRater::rateExcessByRoute(const LiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VESSEL.EXCESSBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityVesselRater::rateSurchargeByRoute(const LiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_VESSEL.SURCHARGEBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
