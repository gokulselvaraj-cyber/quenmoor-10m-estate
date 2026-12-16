// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitExposureRater::NordicTransitExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit exposure");
    }
}

double NordicTransitExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitExposureRater::baseRate(const NordicTransitExposureInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_EXPOSURE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicTransitExposureRater::validate(const NordicTransitExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicTransitExposureRater::rateBrokerageByAge(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.BROKERAGEBYAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitExposureRater::rateSurchargeForPeril(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.SURCHARGEFORPERIL", 0.85);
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

double NordicTransitExposureRater::rateLevyByClass(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.LEVYBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitExposureRater::rateLoading(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.LOADING", 0.85);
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

double NordicTransitExposureRater::rateReserveByClass(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.RESERVEBYCLASS", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitExposureRater::rateDiscount(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.DISCOUNT", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitExposureRater::rateLoadingByAge(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.LOADINGBYAGE", 1.00);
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

double NordicTransitExposureRater::rateReserveByRoute(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.RESERVEBYROUTE", 0.85);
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

double NordicTransitExposureRater::rateBrokerageForPeril(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.BROKERAGEFORPERIL", 0.85);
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

double NordicTransitExposureRater::rateCommissionForPeril(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.COMMISSIONFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitExposureRater::rateExcessForPeril(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.EXCESSFORPERIL", 0.95);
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

double NordicTransitExposureRater::rateDiscountForTerm(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.DISCOUNTFORTERM", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitExposureRater::rateLoadingByRoute(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.LOADINGBYROUTE", 0.85);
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

double NordicTransitExposureRater::rateLevy(const NordicTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXPOSURE.LEVY", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
