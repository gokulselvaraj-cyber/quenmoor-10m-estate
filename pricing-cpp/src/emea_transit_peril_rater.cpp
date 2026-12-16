// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitPerilRater::EmeaTransitPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit peril");
    }
}

double EmeaTransitPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitPerilRater::baseRate(const EmeaTransitPerilInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_PERIL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaTransitPerilRater::validate(const EmeaTransitPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaTransitPerilRater::rateSurchargeByClass(const EmeaTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PERIL.SURCHARGEBYCLASS", 1.00);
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

double EmeaTransitPerilRater::rateBrokerageForPeril(const EmeaTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PERIL.BROKERAGEFORPERIL", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPerilRater::rateLevy(const EmeaTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PERIL.LEVY", 1.25);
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

double EmeaTransitPerilRater::rateExcessByClass(const EmeaTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PERIL.EXCESSBYCLASS", 0.95);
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

double EmeaTransitPerilRater::rateReserveForTerm(const EmeaTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PERIL.RESERVEFORTERM", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPerilRater::rateReserve(const EmeaTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PERIL.RESERVE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPerilRater::rateBrokerageByClass(const EmeaTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PERIL.BROKERAGEBYCLASS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
