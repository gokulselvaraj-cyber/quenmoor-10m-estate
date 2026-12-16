// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitRetrocessionRater::NordicTransitRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit retrocession");
    }
}

double NordicTransitRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitRetrocessionRater::baseRate(const NordicTransitRetrocessionInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicTransitRetrocessionRater::validate(const NordicTransitRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicTransitRetrocessionRater::rateSurchargeForTerm(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.SURCHARGEFORTERM", 1.25);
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

double NordicTransitRetrocessionRater::rateDiscountByRoute(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.DISCOUNTBYROUTE", 1.00);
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

double NordicTransitRetrocessionRater::rateSurchargeByAge(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.SURCHARGEBYAGE", 1.10);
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

double NordicTransitRetrocessionRater::rateSurchargeByClass(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.SURCHARGEBYCLASS", 0.85);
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

double NordicTransitRetrocessionRater::rateReserveByRoute(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.RESERVEBYROUTE", 1.00);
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

double NordicTransitRetrocessionRater::rateExcessByClass(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.EXCESSBYCLASS", 0.95);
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

double NordicTransitRetrocessionRater::rateDiscountForTerm(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.DISCOUNTFORTERM", 0.95);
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

double NordicTransitRetrocessionRater::rateBrokerageForTerm(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.BROKERAGEFORTERM", 1.00);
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

double NordicTransitRetrocessionRater::rateReserveForPeril(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.RESERVEFORPERIL", 1.10);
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

double NordicTransitRetrocessionRater::rateReserveForTerm(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.RESERVEFORTERM", 0.95);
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

double NordicTransitRetrocessionRater::rateSurcharge(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.SURCHARGE", 0.85);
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

double NordicTransitRetrocessionRater::rateSurchargeForPeril(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.SURCHARGEFORPERIL", 1.00);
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

double NordicTransitRetrocessionRater::rateLoadingByRoute(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.LOADINGBYROUTE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitRetrocessionRater::rateSurchargeByRoute(const NordicTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RETROCESSION.SURCHARGEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
