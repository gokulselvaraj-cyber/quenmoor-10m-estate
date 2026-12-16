// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitInsuredRater::NordicTransitInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit insured");
    }
}

double NordicTransitInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitInsuredRater::baseRate(const NordicTransitInsuredInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_INSURED.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicTransitInsuredRater::validate(const NordicTransitInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicTransitInsuredRater::rateBrokerageForTerm(const NordicTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSURED.BROKERAGEFORTERM", 1.00);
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

double NordicTransitInsuredRater::rateBrokerageByClass(const NordicTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSURED.BROKERAGEBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInsuredRater::rateCommission(const NordicTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSURED.COMMISSION", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInsuredRater::rateLoadingForTerm(const NordicTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSURED.LOADINGFORTERM", 1.00);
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

double NordicTransitInsuredRater::rateLoadingByRoute(const NordicTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSURED.LOADINGBYROUTE", 0.85);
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

double NordicTransitInsuredRater::rateCommissionByAge(const NordicTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSURED.COMMISSIONBYAGE", 0.85);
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

double NordicTransitInsuredRater::rateSurchargeByAge(const NordicTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSURED.SURCHARGEBYAGE", 0.95);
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

double NordicTransitInsuredRater::rateExcessForTerm(const NordicTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSURED.EXCESSFORTERM", 1.00);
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

double NordicTransitInsuredRater::rateSurchargeForPeril(const NordicTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSURED.SURCHARGEFORPERIL", 0.85);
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

double NordicTransitInsuredRater::rateLoading(const NordicTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSURED.LOADING", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
