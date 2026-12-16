// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilitySalvageRater::LiabilitySalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability salvage");
    }
}

double LiabilitySalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilitySalvageRater::baseRate(const LiabilitySalvageInput& in) const {
    const double rate = lookup("LIABILITY_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> LiabilitySalvageRater::validate(const LiabilitySalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double LiabilitySalvageRater::rateCommissionForPeril(const LiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SALVAGE.COMMISSIONFORPERIL", 1.25);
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

double LiabilitySalvageRater::rateCommission(const LiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SALVAGE.COMMISSION", 0.85);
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

double LiabilitySalvageRater::rateLoadingByRoute(const LiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SALVAGE.LOADINGBYROUTE", 0.95);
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

double LiabilitySalvageRater::rateBrokerageByClass(const LiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SALVAGE.BROKERAGEBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilitySalvageRater::rateBrokerageByRoute(const LiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SALVAGE.BROKERAGEBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilitySalvageRater::rateExcessForPeril(const LiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SALVAGE.EXCESSFORPERIL", 1.25);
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

double LiabilitySalvageRater::rateCommissionByClass(const LiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SALVAGE.COMMISSIONBYCLASS", 1.10);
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

double LiabilitySalvageRater::rateBrokerageForPeril(const LiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_SALVAGE.BROKERAGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
