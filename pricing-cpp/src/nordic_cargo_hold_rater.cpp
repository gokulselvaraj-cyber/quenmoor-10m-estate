// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoHoldRater::NordicCargoHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo hold");
    }
}

double NordicCargoHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoHoldRater::baseRate(const NordicCargoHoldInput& in) const {
    const double rate = lookup("NORDIC_CARGO_HOLD.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicCargoHoldRater::validate(const NordicCargoHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicCargoHoldRater::rateBrokerageByClass(const NordicCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_HOLD.BROKERAGEBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoHoldRater::rateCommissionForTerm(const NordicCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_HOLD.COMMISSIONFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoHoldRater::rateExcessForPeril(const NordicCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_HOLD.EXCESSFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoHoldRater::rateSurcharge(const NordicCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_HOLD.SURCHARGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoHoldRater::rateLoadingByClass(const NordicCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_HOLD.LOADINGBYCLASS", 1.00);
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

double NordicCargoHoldRater::rateDiscountByRoute(const NordicCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_HOLD.DISCOUNTBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoHoldRater::rateReserveByAge(const NordicCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_HOLD.RESERVEBYAGE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoHoldRater::rateLevyForTerm(const NordicCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_HOLD.LEVYFORTERM", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoHoldRater::rateDiscountByClass(const NordicCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_HOLD.DISCOUNTBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
