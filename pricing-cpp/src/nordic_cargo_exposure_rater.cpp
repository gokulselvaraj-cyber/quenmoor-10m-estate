// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoExposureRater::NordicCargoExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo exposure");
    }
}

double NordicCargoExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoExposureRater::baseRate(const NordicCargoExposureInput& in) const {
    const double rate = lookup("NORDIC_CARGO_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicCargoExposureRater::validate(const NordicCargoExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicCargoExposureRater::rateBrokerageForTerm(const NordicCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXPOSURE.BROKERAGEFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExposureRater::rateCommissionByAge(const NordicCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXPOSURE.COMMISSIONBYAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExposureRater::rateLevyByAge(const NordicCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXPOSURE.LEVYBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExposureRater::rateReserveByAge(const NordicCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXPOSURE.RESERVEBYAGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExposureRater::rateCommission(const NordicCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXPOSURE.COMMISSION", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExposureRater::rateSurchargeByRoute(const NordicCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXPOSURE.SURCHARGEBYROUTE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExposureRater::rateLevy(const NordicCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXPOSURE.LEVY", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExposureRater::rateExcess(const NordicCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXPOSURE.EXCESS", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExposureRater::rateReserveByClass(const NordicCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXPOSURE.RESERVEBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExposureRater::rateCommissionForTerm(const NordicCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXPOSURE.COMMISSIONFORTERM", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
