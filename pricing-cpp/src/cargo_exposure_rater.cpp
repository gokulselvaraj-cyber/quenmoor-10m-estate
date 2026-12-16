// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoExposureRater::CargoExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo exposure");
    }
}

double CargoExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoExposureRater::baseRate(const CargoExposureInput& in) const {
    const double rate = lookup("CARGO_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> CargoExposureRater::validate(const CargoExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double CargoExposureRater::rateLevyByClass(const CargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXPOSURE.LEVYBYCLASS", 1.10);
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

double CargoExposureRater::rateReserveByAge(const CargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXPOSURE.RESERVEBYAGE", 0.85);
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

double CargoExposureRater::rateSurchargeByAge(const CargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXPOSURE.SURCHARGEBYAGE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoExposureRater::rateDiscountForTerm(const CargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXPOSURE.DISCOUNTFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoExposureRater::rateLoadingByRoute(const CargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXPOSURE.LOADINGBYROUTE", 1.00);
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

double CargoExposureRater::rateSurchargeByRoute(const CargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXPOSURE.SURCHARGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
