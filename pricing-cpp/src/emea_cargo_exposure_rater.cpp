// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoExposureRater::EmeaCargoExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo exposure");
    }
}

double EmeaCargoExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoExposureRater::baseRate(const EmeaCargoExposureInput& in) const {
    const double rate = lookup("EMEA_CARGO_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaCargoExposureRater::validate(const EmeaCargoExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaCargoExposureRater::rateBrokerageByRoute(const EmeaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXPOSURE.BROKERAGEBYROUTE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoExposureRater::rateLevyByClass(const EmeaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXPOSURE.LEVYBYCLASS", 1.10);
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

double EmeaCargoExposureRater::rateLoading(const EmeaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXPOSURE.LOADING", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoExposureRater::rateReserveForPeril(const EmeaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXPOSURE.RESERVEFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoExposureRater::rateReserveForTerm(const EmeaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXPOSURE.RESERVEFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoExposureRater::rateLoadingForTerm(const EmeaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXPOSURE.LOADINGFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoExposureRater::rateLoadingByRoute(const EmeaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXPOSURE.LOADINGBYROUTE", 0.95);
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

double EmeaCargoExposureRater::rateReserveByRoute(const EmeaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXPOSURE.RESERVEBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoExposureRater::rateExcessForTerm(const EmeaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_EXPOSURE.EXCESSFORTERM", 1.25);
    if (in.net_amount > 1000000) {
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
