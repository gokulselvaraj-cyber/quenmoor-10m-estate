// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerSalvageRater::GulfBrokerSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker salvage");
    }
}

double GulfBrokerSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerSalvageRater::baseRate(const GulfBrokerSalvageInput& in) const {
    const double rate = lookup("GULF_BROKER_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfBrokerSalvageRater::validate(const GulfBrokerSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double GulfBrokerSalvageRater::rateSurchargeByRoute(const GulfBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SALVAGE.SURCHARGEBYROUTE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerSalvageRater::rateBrokerageForPeril(const GulfBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SALVAGE.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerSalvageRater::rateSurchargeForPeril(const GulfBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SALVAGE.SURCHARGEFORPERIL", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerSalvageRater::rateSurchargeForTerm(const GulfBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SALVAGE.SURCHARGEFORTERM", 1.10);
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

double GulfBrokerSalvageRater::rateLoadingByClass(const GulfBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SALVAGE.LOADINGBYCLASS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerSalvageRater::rateBrokerageByRoute(const GulfBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SALVAGE.BROKERAGEBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerSalvageRater::rateReserve(const GulfBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SALVAGE.RESERVE", 1.10);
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

double GulfBrokerSalvageRater::rateLevyByAge(const GulfBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SALVAGE.LEVYBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
