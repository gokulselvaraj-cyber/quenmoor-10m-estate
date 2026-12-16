// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerExcessRater::NordicBrokerExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker excess");
    }
}

double NordicBrokerExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerExcessRater::baseRate(const NordicBrokerExcessInput& in) const {
    const double rate = lookup("NORDIC_BROKER_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicBrokerExcessRater::validate(const NordicBrokerExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicBrokerExcessRater::rateBrokerageByRoute(const NordicBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCESS.BROKERAGEBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerExcessRater::rateCommissionByRoute(const NordicBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCESS.COMMISSIONBYROUTE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerExcessRater::rateSurchargeByClass(const NordicBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCESS.SURCHARGEBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerExcessRater::rateReserveByClass(const NordicBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCESS.RESERVEBYCLASS", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerExcessRater::rateLoadingByAge(const NordicBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCESS.LOADINGBYAGE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerExcessRater::rateExcessByAge(const NordicBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCESS.EXCESSBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerExcessRater::rateSurchargeForTerm(const NordicBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCESS.SURCHARGEFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerExcessRater::rateExcessForTerm(const NordicBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCESS.EXCESSFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
