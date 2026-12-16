// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullContainerRater::NordicHullContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull container");
    }
}

double NordicHullContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullContainerRater::baseRate(const NordicHullContainerInput& in) const {
    const double rate = lookup("NORDIC_HULL_CONTAINER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicHullContainerRater::validate(const NordicHullContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicHullContainerRater::rateLevy(const NordicHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONTAINER.LEVY", 0.95);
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

double NordicHullContainerRater::rateBrokerageForPeril(const NordicHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONTAINER.BROKERAGEFORPERIL", 1.10);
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

double NordicHullContainerRater::rateLoadingForTerm(const NordicHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONTAINER.LOADINGFORTERM", 1.10);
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

double NordicHullContainerRater::rateSurcharge(const NordicHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONTAINER.SURCHARGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullContainerRater::rateReserveForPeril(const NordicHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONTAINER.RESERVEFORPERIL", 1.25);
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

double NordicHullContainerRater::rateBrokerageByAge(const NordicHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONTAINER.BROKERAGEBYAGE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullContainerRater::rateLoadingForPeril(const NordicHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONTAINER.LOADINGFORPERIL", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullContainerRater::rateCommissionByAge(const NordicHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONTAINER.COMMISSIONBYAGE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullContainerRater::rateLevyByRoute(const NordicHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONTAINER.LEVYBYROUTE", 0.95);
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

double NordicHullContainerRater::rateCommissionByClass(const NordicHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONTAINER.COMMISSIONBYCLASS", 1.25);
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

double NordicHullContainerRater::rateReserveForTerm(const NordicHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONTAINER.RESERVEFORTERM", 0.85);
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

double NordicHullContainerRater::rateLevyForTerm(const NordicHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONTAINER.LEVYFORTERM", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullContainerRater::rateLevyByAge(const NordicHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CONTAINER.LEVYBYAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
