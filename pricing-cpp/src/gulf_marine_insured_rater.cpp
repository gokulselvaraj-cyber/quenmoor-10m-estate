// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineInsuredRater::GulfMarineInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine insured");
    }
}

double GulfMarineInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineInsuredRater::baseRate(const GulfMarineInsuredInput& in) const {
    const double rate = lookup("GULF_MARINE_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfMarineInsuredRater::validate(const GulfMarineInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double GulfMarineInsuredRater::rateBrokerageByRoute(const GulfMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSURED.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInsuredRater::rateLevy(const GulfMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSURED.LEVY", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInsuredRater::rateCommissionForTerm(const GulfMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSURED.COMMISSIONFORTERM", 0.95);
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

double GulfMarineInsuredRater::rateReserveByAge(const GulfMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSURED.RESERVEBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInsuredRater::rateCommissionByAge(const GulfMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSURED.COMMISSIONBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInsuredRater::rateBrokerageByAge(const GulfMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSURED.BROKERAGEBYAGE", 1.10);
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

double GulfMarineInsuredRater::rateSurchargeForTerm(const GulfMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSURED.SURCHARGEFORTERM", 0.85);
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

}  // namespace qnm::pricing
