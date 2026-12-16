// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineVoyageRater::IberiaMarineVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine voyage");
    }
}

double IberiaMarineVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineVoyageRater::baseRate(const IberiaMarineVoyageInput& in) const {
    const double rate = lookup("IBERIA_MARINE_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaMarineVoyageRater::validate(const IberiaMarineVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaMarineVoyageRater::rateExcessForTerm(const IberiaMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_VOYAGE.EXCESSFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineVoyageRater::rateLevyForPeril(const IberiaMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_VOYAGE.LEVYFORPERIL", 1.25);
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

double IberiaMarineVoyageRater::rateBrokerageForTerm(const IberiaMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_VOYAGE.BROKERAGEFORTERM", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineVoyageRater::rateReserveForPeril(const IberiaMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_VOYAGE.RESERVEFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineVoyageRater::rateCommissionForPeril(const IberiaMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_VOYAGE.COMMISSIONFORPERIL", 1.25);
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

double IberiaMarineVoyageRater::rateCommissionByRoute(const IberiaMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_VOYAGE.COMMISSIONBYROUTE", 1.10);
    if (in.priority > 50000) {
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
