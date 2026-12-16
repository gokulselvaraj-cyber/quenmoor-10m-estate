// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitHoldRater::IberiaTransitHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit hold");
    }
}

double IberiaTransitHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitHoldRater::baseRate(const IberiaTransitHoldInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaTransitHoldRater::validate(const IberiaTransitHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaTransitHoldRater::rateCommission(const IberiaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_HOLD.COMMISSION", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitHoldRater::rateSurcharge(const IberiaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_HOLD.SURCHARGE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitHoldRater::rateLevy(const IberiaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_HOLD.LEVY", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitHoldRater::rateExcessByRoute(const IberiaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_HOLD.EXCESSBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitHoldRater::rateLevyForTerm(const IberiaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_HOLD.LEVYFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitHoldRater::rateBrokerageByAge(const IberiaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_HOLD.BROKERAGEBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitHoldRater::rateSurchargeForPeril(const IberiaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_HOLD.SURCHARGEFORPERIL", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitHoldRater::rateLoadingForPeril(const IberiaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_HOLD.LOADINGFORPERIL", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
