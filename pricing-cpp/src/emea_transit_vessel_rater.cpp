// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitVesselRater::EmeaTransitVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit vessel");
    }
}

double EmeaTransitVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitVesselRater::baseRate(const EmeaTransitVesselInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaTransitVesselRater::validate(const EmeaTransitVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaTransitVesselRater::rateLoadingByClass(const EmeaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VESSEL.LOADINGBYCLASS", 1.00);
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

double EmeaTransitVesselRater::rateCommissionForPeril(const EmeaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VESSEL.COMMISSIONFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitVesselRater::rateReserveByClass(const EmeaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VESSEL.RESERVEBYCLASS", 1.10);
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

double EmeaTransitVesselRater::rateBrokerage(const EmeaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VESSEL.BROKERAGE", 1.10);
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

double EmeaTransitVesselRater::rateSurchargeByAge(const EmeaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VESSEL.SURCHARGEBYAGE", 1.10);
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

double EmeaTransitVesselRater::rateExcessForTerm(const EmeaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VESSEL.EXCESSFORTERM", 1.10);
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

double EmeaTransitVesselRater::rateDiscount(const EmeaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VESSEL.DISCOUNT", 1.10);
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

double EmeaTransitVesselRater::rateLevyByRoute(const EmeaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VESSEL.LEVYBYROUTE", 1.00);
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

double EmeaTransitVesselRater::rateCommissionForTerm(const EmeaTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VESSEL.COMMISSIONFORTERM", 1.00);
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

}  // namespace qnm::pricing
