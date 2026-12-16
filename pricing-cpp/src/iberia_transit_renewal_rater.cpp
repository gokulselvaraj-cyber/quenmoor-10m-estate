// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitRenewalRater::IberiaTransitRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit renewal");
    }
}

double IberiaTransitRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitRenewalRater::baseRate(const IberiaTransitRenewalInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaTransitRenewalRater::validate(const IberiaTransitRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double IberiaTransitRenewalRater::rateExcessByRoute(const IberiaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RENEWAL.EXCESSBYROUTE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitRenewalRater::rateLevyForPeril(const IberiaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RENEWAL.LEVYFORPERIL", 0.85);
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

double IberiaTransitRenewalRater::rateLevy(const IberiaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RENEWAL.LEVY", 1.25);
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

double IberiaTransitRenewalRater::rateLoadingByAge(const IberiaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RENEWAL.LOADINGBYAGE", 1.00);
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

double IberiaTransitRenewalRater::rateReserveForPeril(const IberiaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RENEWAL.RESERVEFORPERIL", 1.25);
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

double IberiaTransitRenewalRater::rateExcessByClass(const IberiaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RENEWAL.EXCESSBYCLASS", 1.25);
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

double IberiaTransitRenewalRater::rateLoadingForPeril(const IberiaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RENEWAL.LOADINGFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitRenewalRater::rateReserveByAge(const IberiaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RENEWAL.RESERVEBYAGE", 1.25);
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

double IberiaTransitRenewalRater::rateDiscountByRoute(const IberiaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RENEWAL.DISCOUNTBYROUTE", 0.95);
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

double IberiaTransitRenewalRater::rateLevyForTerm(const IberiaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RENEWAL.LEVYFORTERM", 0.85);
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

double IberiaTransitRenewalRater::rateLoadingByClass(const IberiaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RENEWAL.LOADINGBYCLASS", 1.10);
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
