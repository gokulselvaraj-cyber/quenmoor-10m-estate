// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerDepotRater::NordicBrokerDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker depot");
    }
}

double NordicBrokerDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerDepotRater::baseRate(const NordicBrokerDepotInput& in) const {
    const double rate = lookup("NORDIC_BROKER_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> NordicBrokerDepotRater::validate(const NordicBrokerDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicBrokerDepotRater::rateExcessByAge(const NordicBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEPOT.EXCESSBYAGE", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDepotRater::rateExcessByRoute(const NordicBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEPOT.EXCESSBYROUTE", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDepotRater::rateLoading(const NordicBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEPOT.LOADING", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDepotRater::rateBrokerage(const NordicBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEPOT.BROKERAGE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDepotRater::rateBrokerageByRoute(const NordicBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEPOT.BROKERAGEBYROUTE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDepotRater::rateLoadingByAge(const NordicBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEPOT.LOADINGBYAGE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDepotRater::rateExcessForTerm(const NordicBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEPOT.EXCESSFORTERM", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDepotRater::rateCommissionForPeril(const NordicBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEPOT.COMMISSIONFORPERIL", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDepotRater::rateLoadingForPeril(const NordicBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEPOT.LOADINGFORPERIL", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDepotRater::rateBrokerageByAge(const NordicBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEPOT.BROKERAGEBYAGE", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDepotRater::rateLoadingByClass(const NordicBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEPOT.LOADINGBYCLASS", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDepotRater::rateSurcharge(const NordicBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEPOT.SURCHARGE", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerDepotRater::rateLoadingByRoute(const NordicBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DEPOT.LOADINGBYROUTE", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
