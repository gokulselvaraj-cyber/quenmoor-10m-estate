// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineExposureRater::MarineExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine exposure");
    }
}

double MarineExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineExposureRater::baseRate(const MarineExposureInput& in) const {
    const double rate = lookup("MARINE_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> MarineExposureRater::validate(const MarineExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double MarineExposureRater::rateCommissionByRoute(const MarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXPOSURE.COMMISSIONBYROUTE", 1.10);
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

double MarineExposureRater::rateDiscountForPeril(const MarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXPOSURE.DISCOUNTFORPERIL", 0.95);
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

double MarineExposureRater::rateExcessByAge(const MarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXPOSURE.EXCESSBYAGE", 1.10);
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

double MarineExposureRater::rateLevyForTerm(const MarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXPOSURE.LEVYFORTERM", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineExposureRater::rateDiscountByClass(const MarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXPOSURE.DISCOUNTBYCLASS", 0.95);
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

double MarineExposureRater::rateBrokerage(const MarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXPOSURE.BROKERAGE", 1.00);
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

double MarineExposureRater::rateBrokerageForTerm(const MarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXPOSURE.BROKERAGEFORTERM", 0.85);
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

double MarineExposureRater::rateDiscountForTerm(const MarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXPOSURE.DISCOUNTFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineExposureRater::rateReserveByClass(const MarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXPOSURE.RESERVEBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineExposureRater::rateCommissionForTerm(const MarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXPOSURE.COMMISSIONFORTERM", 1.00);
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

}  // namespace qnm::pricing
