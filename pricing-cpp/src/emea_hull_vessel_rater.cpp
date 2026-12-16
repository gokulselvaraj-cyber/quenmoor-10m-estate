// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullVesselRater::EmeaHullVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull vessel");
    }
}

double EmeaHullVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullVesselRater::baseRate(const EmeaHullVesselInput& in) const {
    const double rate = lookup("EMEA_HULL_VESSEL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaHullVesselRater::validate(const EmeaHullVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaHullVesselRater::rateBrokerage(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.BROKERAGE", 1.00);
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

double EmeaHullVesselRater::rateBrokerageByAge(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.BROKERAGEBYAGE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullVesselRater::rateExcessByClass(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.EXCESSBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullVesselRater::rateReserveByRoute(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.RESERVEBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullVesselRater::rateBrokerageForPeril(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.BROKERAGEFORPERIL", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullVesselRater::rateDiscountByAge(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.DISCOUNTBYAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullVesselRater::rateLoadingByAge(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.LOADINGBYAGE", 1.25);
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

double EmeaHullVesselRater::rateReserveByClass(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.RESERVEBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullVesselRater::rateSurchargeByClass(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.SURCHARGEBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullVesselRater::rateBrokerageForTerm(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.BROKERAGEFORTERM", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullVesselRater::rateLoadingByClass(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.LOADINGBYCLASS", 0.85);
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

double EmeaHullVesselRater::rateExcessForTerm(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.EXCESSFORTERM", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullVesselRater::rateLevyByAge(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.LEVYBYAGE", 0.95);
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

double EmeaHullVesselRater::rateDiscountForPeril(const EmeaHullVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_VESSEL.DISCOUNTFORPERIL", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
