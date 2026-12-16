// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitReserveRater::EmeaTransitReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit reserve");
    }
}

double EmeaTransitReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitReserveRater::baseRate(const EmeaTransitReserveInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaTransitReserveRater::validate(const EmeaTransitReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaTransitReserveRater::rateLoadingByAge(const EmeaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RESERVE.LOADINGBYAGE", 1.25);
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

double EmeaTransitReserveRater::rateCommissionForPeril(const EmeaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RESERVE.COMMISSIONFORPERIL", 0.85);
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

double EmeaTransitReserveRater::rateSurchargeForTerm(const EmeaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RESERVE.SURCHARGEFORTERM", 1.25);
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

double EmeaTransitReserveRater::rateDiscountByAge(const EmeaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RESERVE.DISCOUNTBYAGE", 0.85);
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

double EmeaTransitReserveRater::rateDiscountByClass(const EmeaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RESERVE.DISCOUNTBYCLASS", 1.25);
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

double EmeaTransitReserveRater::rateSurchargeByRoute(const EmeaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RESERVE.SURCHARGEBYROUTE", 1.00);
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

double EmeaTransitReserveRater::rateLoadingByClass(const EmeaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RESERVE.LOADINGBYCLASS", 1.10);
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

double EmeaTransitReserveRater::rateSurchargeByAge(const EmeaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RESERVE.SURCHARGEBYAGE", 1.10);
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

double EmeaTransitReserveRater::rateExcessByAge(const EmeaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RESERVE.EXCESSBYAGE", 0.95);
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

}  // namespace qnm::pricing
