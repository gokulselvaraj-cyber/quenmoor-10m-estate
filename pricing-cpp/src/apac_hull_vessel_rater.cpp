// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullVesselRater::ApacHullVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull vessel");
    }
}

double ApacHullVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullVesselRater::baseRate(const ApacHullVesselInput& in) const {
    const double rate = lookup("APAC_HULL_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacHullVesselRater::validate(const ApacHullVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacHullVesselRater::rateExcessByRoute(const ApacHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VESSEL.EXCESSBYROUTE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullVesselRater::rateExcessByClass(const ApacHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VESSEL.EXCESSBYCLASS", 0.85);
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

double ApacHullVesselRater::rateLevyByAge(const ApacHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VESSEL.LEVYBYAGE", 1.25);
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

double ApacHullVesselRater::rateCommissionForPeril(const ApacHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VESSEL.COMMISSIONFORPERIL", 0.95);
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

double ApacHullVesselRater::rateExcessForTerm(const ApacHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VESSEL.EXCESSFORTERM", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullVesselRater::rateDiscountForTerm(const ApacHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VESSEL.DISCOUNTFORTERM", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullVesselRater::rateExcessByAge(const ApacHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VESSEL.EXCESSBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullVesselRater::rateReserveByAge(const ApacHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VESSEL.RESERVEBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullVesselRater::rateCommission(const ApacHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VESSEL.COMMISSION", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullVesselRater::rateBrokerageByClass(const ApacHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VESSEL.BROKERAGEBYCLASS", 1.10);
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

double ApacHullVesselRater::rateDiscountByAge(const ApacHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_VESSEL.DISCOUNTBYAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
