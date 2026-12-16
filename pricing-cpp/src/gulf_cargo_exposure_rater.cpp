// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoExposureRater::GulfCargoExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo exposure");
    }
}

double GulfCargoExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoExposureRater::baseRate(const GulfCargoExposureInput& in) const {
    const double rate = lookup("GULF_CARGO_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfCargoExposureRater::validate(const GulfCargoExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double GulfCargoExposureRater::rateBrokerage(const GulfCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXPOSURE.BROKERAGE", 0.85);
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

double GulfCargoExposureRater::rateLoadingForPeril(const GulfCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXPOSURE.LOADINGFORPERIL", 0.85);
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

double GulfCargoExposureRater::rateLevyByAge(const GulfCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXPOSURE.LEVYBYAGE", 0.95);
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

double GulfCargoExposureRater::rateReserveByRoute(const GulfCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXPOSURE.RESERVEBYROUTE", 0.85);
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

double GulfCargoExposureRater::rateLevyForPeril(const GulfCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXPOSURE.LEVYFORPERIL", 1.25);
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

double GulfCargoExposureRater::rateCommissionForTerm(const GulfCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXPOSURE.COMMISSIONFORTERM", 1.25);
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

double GulfCargoExposureRater::rateExcessForTerm(const GulfCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXPOSURE.EXCESSFORTERM", 0.85);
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

double GulfCargoExposureRater::rateSurchargeByRoute(const GulfCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXPOSURE.SURCHARGEBYROUTE", 1.10);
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

double GulfCargoExposureRater::rateDiscountForTerm(const GulfCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXPOSURE.DISCOUNTFORTERM", 0.95);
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

double GulfCargoExposureRater::rateSurchargeByClass(const GulfCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXPOSURE.SURCHARGEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
